#include <stdio.h>    // 用于printf, fprintf
#include <stdlib.h>   // 用于exit()
#include <string.h>   // 用于memcpy, memset
#include <signal.h>   // 用于signal()

#ifdef _WIN32
#include <windows.h>  // 用于Windows上的Sleep(), QueryPerformanceCounter等
#include <mmsystem.h> // 用于多媒体定时器 (timeSetEvent, timeKillEvent)
#pragma comment(lib, "winmm.lib") // 链接winmm.lib库
#else
#include <unistd.h>   // 用于Linux/Unix上的usleep()
#include <sys/time.h> // 用于gettimeofday
#endif

#include "ZXDocCommon.h" // ZXDoc API的公共定义
#include "ZXDocComm.h"   // ZXDoc API的通信接口定义

#include "ARINC825.h"


// 全局变量
static ZXDocHandle g_handle = ZXDOC_INVALID_HANDLE; // 全局唯一的实例句柄
static volatile sig_atomic_t g_keep_running = 1;    // 控制主循环的标志，volatile 防止编译器优化

#ifdef _WIN32
static MMRESULT g_timerID = 0; // 多媒体定时器的ID，用于后续取消定时器
static LARGE_INTEGER g_performanceFrequency; // 存储性能计数器的频率
#endif

// 函数声明
void check_error(ZXDocErrorCode err, const char* message);
void signal_handler(int dummy);
void print_channels(ZXDocHandle handle);
void send_canfd_message(ZXDocHandle handle, uint8_t channel);
void ZXDOC_API on_data_received(const ZXDoc_RawData* const* datas, uint32_t count, void* context);

#ifdef _WIN32
// Windows 多媒体定时器回调函数
// 这个函数将在每次定时器触发时被调用
void CALLBACK TimerCallback(UINT uTimerID, UINT uMsg, DWORD_PTR dwUser, DWORD_PTR dw1, DWORD_PTR dw2) {
    // 避免编译器关于未使用参数的警告
    (void)uTimerID;
    (void)uMsg;
    (void)dw1;
    (void)dw2;

    static LARGE_INTEGER lastSendTime = { 0 }; // 记录上次发送开始的时间，初始化为0
    LARGE_INTEGER currentTime;
    QueryPerformanceCounter(&currentTime); // 获取当前时间

    // 检查上次发送以来的时间间隔，确保周期精度
    if (lastSendTime.QuadPart != 0) { // 第一次发送时不进行检查
        LONGLONG elapsedTimeCounts = currentTime.QuadPart - lastSendTime.QuadPart;
        // 将计数器步长转换为毫秒
        double elapsedTimeMs = (double)elapsedTimeCounts * 1000.0 / g_performanceFrequency.QuadPart;

        //// 如果实际发送周期超过 20 毫秒，则停止发送
        //if (elapsedTimeMs > 20.0) {
        //    fprintf(stderr, "错误: CAN报文发送周期超过20毫秒 (实际间隔: %.2f ms)。自动停止发送。\n", elapsedTimeMs);
        //    g_keep_running = 0; // 通知主线程停止运行
        //    // 立即停止定时器，防止进一步的回调
        //    if (g_timerID != 0) {
        //        timeKillEvent(g_timerID);
        //        g_timerID = 0;
        //    }
        //    return; // 提前退出回调函数
        //}
    }

    // 只有当程序仍在运行时才发送报文
    if (g_keep_running) {
        ZXDocHandle current_handle = (ZXDocHandle)dwUser;
        uint8_t target_channel = 1; // 我们选择在通道 1 上发送。

        if (current_handle != ZXDOC_INVALID_HANDLE) {
            send_canfd_message(current_handle, target_channel);
        }
        lastSendTime = currentTime; // 更新上次发送开始的时间
    }
    else {
        // 如果 g_keep_running 已经为 0，并且回调函数仍在被调用
        // 尝试再次停止定时器，以确保资源被释放
        if (g_timerID != 0) {
            timeKillEvent(g_timerID);
            g_timerID = 0;
        }
    }
}
#endif


/**
 * @brief 程序主入口
 */
int main1(void) {
    // 1. 创建并填充一个 CANFD 报文结构体
    ZXDoc_CANFDData canfd_data;
    memset(&canfd_data, 0, sizeof(ZXDoc_CANFDData)); // 初始化结构体内存为0

    canfd_data.can_id = 0x08520204; // 报文 ID (这里使用一个示例ID)
    canfd_data.len = 32;        // 数据长度，最大为64字节（CANFD特性）
    canfd_data.DLC = 32;        // 数据长度码，与len一致

    // 填充数据负载
    // 每次发送时可以更新数据，例如递增一个计数器，使其每次发送的数据都有所不同
    static uint8_t counter = 0;
    uint8_t payload[64] = { 0x02, counter, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, counter, 0x00, 0x00 };
    for (int i = 0; i <= 256; i++)
    {
        payload[1] = counter;
        payload[29] = counter;
        //Sleep(1000); // 休眠 10 毫秒，模拟发送延时
        counter++;
        // CRC
        setA825CRC(canfd_data.can_id, canfd_data.len, payload);
        printf("CANFD 报文数据负载:\n");
        for (int i = 0; i < canfd_data.len; i++) {
            printf("%02X ", payload[i]);
        }
        printf("\n");
    }
    return 0;
}
int main(void) {
    // 注册信号处理函数，用于捕获 Ctrl+C，实现程序的优雅退出
    signal(SIGINT, signal_handler);
    printf("程序已启动。按 Ctrl+C 可优雅地退出程序。\n\n");

    // --- 1. 初始化 ---
    printf("步骤 1: 创建 ZXDoc 实例...\n");
    g_handle = ZXDoc_Create(); // 创建ZXDoc实例
    if (g_handle == ZXDOC_INVALID_HANDLE) {
        fprintf(stderr, "错误: 创建实例失败。\n");
        return -1;
    }
    printf("  实例创建成功，句柄 = %llu\n", g_handle);

    // --- 2. 配置与连接 ---
    printf("\n步骤 2: 配置并连接到服务器...\n");
    const char* serverAddress = "127.0.0.1"; // ZXDoc服务器的IP地址，通常为本地主机
    ZXDocErrorCode err = ZXDoc_SetServerName(g_handle, serverAddress); // 设置服务器地址
    check_error(err, "设置服务器地址失败");
    printf("  服务器地址设置为: %s\n", serverAddress);

    err = ZXDoc_Connect(g_handle); // 连接到ZXDoc服务器
    check_error(err, "连接服务器失败");
    printf("  连接服务器成功。\n");

    // --- 3. 配置通道与注册回调 ---
    printf("\n步骤 3: 枚举通道并注册数据接收回调...\n");
    print_channels(g_handle); // 打印所有可用CAN通道信息

    // 注册数据接收回调函数。这是ZXDoc API接收异步报文的唯一方式。
    // 当有数据到达时，on_data_received 函数将在ZXDoc的内部线程中被调用。
    err = ZXDoc_Chnl_SetDataSinkCallback(g_handle, on_data_received, NULL);
    check_error(err, "注册数据接收回调失败");
    printf("  数据接收回调函数已成功注册。程序将接收并打印报文。\n");

    // --- 4. 启动测量 ---
    printf("\n步骤 4: 启动测量...\n");
    err = ZXDoc_Meas_Start(g_handle); // 启动测量，开始数据流
    check_error(err, "启动测量失败");
    printf("  测量已成功启动。\n");

    // --- 5. 主循环 (发送数据) ---
    printf("\n步骤 5: 启动报文发送定时器 (每10毫秒发送一次)...\n");

#ifdef _WIN32
    // 获取性能计数器的频率，在主线程中只获取一次
    QueryPerformanceFrequency(&g_performanceFrequency);

    // 设置 Windows 多媒体定时器
    // uDelay: 10 毫秒的周期
    // uResolution: 最小分辨率，通常设置为1以获得最高精度
    // lpFunction: 回调函数的指针 (TimerCallback)
    // dwUser: 用户自定义数据，这里传递实例句柄 g_handle
    // fuEvent: 定时器类型标志 (TIME_PERIODIC 表示周期性定时器, TIME_CALLBACK_FUNCTION 表示使用函数回调)
    g_timerID = timeSetEvent(
        10,            // 10 毫秒周期
        1,             // 1 毫秒分辨率
        TimerCallback, // 定时器回调函数
        (DWORD_PTR)g_handle, // 传递 g_handle 作为用户数据
        TIME_PERIODIC | TIME_CALLBACK_FUNCTION // 周期性函数回调
    );

    if (g_timerID == 0) {
        fprintf(stderr, "错误: 设置 Windows 多媒体定时器失败。\n");
        check_error(ZXDOC_E_FAILED, "设置定时器失败"); // 使用自定义错误码退出
    }
    printf("  Windows 多媒体定时器已启动，每 10 毫秒调用一次发送函数。\n");

    // 在 Windows 上，主线程进入一个等待循环，等待退出信号 (Ctrl+C)。
    // 定时器回调函数将在一个独立的线程中执行发送操作。
    while (g_keep_running) {
        Sleep(100); // 主线程短暂休眠，避免忙等待，等待定时器回调和信号处理
    }
#else
    // Linux/Unix 平台：使用 gettimeofday 实现高精度定时和周期检查
    struct timeval lastSendTime;
    gettimeofday(&lastSendTime, NULL); // 初始化上次发送时间

    long long targetIntervalUs = 10 * 1000; // 目标发送间隔 10 毫秒 (微秒为单位)
    long long maxAllowedIntervalUs = 20 * 1000; // 最大允许间隔 20 毫秒 (微秒为单位)

    while (g_keep_running) {
        struct timeval currentTime;
        gettimeofday(&currentTime, NULL); // 获取当前时间

        // 计算自上次发送以来的实际时间间隔
        long long actualIntervalUs = (long long)(currentTime.tv_sec - lastSendTime.tv_sec) * 1000000LL +
            (currentTime.tv_usec - lastSendTime.tv_usec);

        // 如果实际间隔超过 20 毫秒，则停止发送
        if (actualIntervalUs > maxAllowedIntervalUs) {
            fprintf(stderr, "错误: CAN报文发送周期超过20毫秒 (实际间隔: %.2f ms)。自动停止发送。\n", (double)actualIntervalUs / 1000.0);
            g_keep_running = 0; // 通知主循环停止
            break; // 立即退出循环
        }

        uint8_t target_channel = 1;
        send_canfd_message(g_handle, target_channel);

        // 更新上次发送时间，并计算下次发送的精确延时
        // 目标是让下一次发送刚好在 lastSendTime + targetIntervalUs 发生
        lastSendTime.tv_sec += targetIntervalUs / 1000000LL;
        lastSendTime.tv_usec += targetIntervalUs % 1000000LL;
        if (lastSendTime.tv_usec >= 1000000LL) {
            lastSendTime.tv_sec++;
            lastSendTime.tv_usec -= 1000000LL;
        }

        // 计算需要等待的时间
        gettimeofday(&currentTime, NULL);
        long long waitTimeUs = (long long)(lastSendTime.tv_sec - currentTime.tv_sec) * 1000000LL +
            (lastSendTime.tv_usec - currentTime.tv_usec);

        if (waitTimeUs > 0) {
            usleep(waitTimeUs); // 等待直到下次发送时间
        }
        else {
            // 如果已经错过了下次发送时间（waitTimeUs <= 0），则不等待，立即进入下一轮
            // 这种情况下，误差已经累积，我们会尽力追赶
            // 此时应该更新 lastSendTime 到当前时间，以便从当前时间开始计算下一个周期
            gettimeofday(&lastSendTime, NULL);
        }
    }
#endif

    // --- 6. 清理与退出 ---
    printf("\n\n步骤 6: 收到退出信号，开始清理资源...\n");

#ifdef _WIN32
    // 在退出前停止并释放多媒体定时器
    if (g_timerID != 0) {
        timeKillEvent(g_timerID);
        printf("  Windows 多媒体定时器已停止。\n");
    }
#endif

    // 停止测量
    err = ZXDoc_Meas_Stop(g_handle);
    if (err != ZXDOC_E_OK) {
        fprintf(stderr, "警告: 停止测量失败，错误码=%u\n", err);
    }
    else {
        printf("  测量已停止。\n");
    }

    // 断开连接
    err = ZXDoc_Disonnect(g_handle);
    if (err != ZXDOC_E_OK) {
        fprintf(stderr, "警告: 断开连接失败，错误码=%u\n", err);
    }
    else {
        printf("  已断开与服务器的连接。\n");
    }

    // 释放实例句柄
    ZXDoc_Free(g_handle);
    printf("  实例已释放。\n");

    printf("\n程序已安全退出。\n");

    return 0;
}

/**
 * @brief 统一的错误检查函数
 * 如果发生错误，将打印错误消息并退出程序。
 * @param err API调用的返回值
 * @param message 发生错误时要显示的消息
 */
void check_error(ZXDocErrorCode err, const char* message) {
    if (err != ZXDOC_E_OK) {
        fprintf(stderr, "错误: %s (错误码: %u)\n", message, err);
        if (g_handle != ZXDOC_INVALID_HANDLE) {
            ZXDoc_Free(g_handle); // 如果发生严重错误，尝试释放句柄以避免资源泄露
        }
#ifdef _WIN32
        // 如果定时器已启动，确保在退出前将其关闭
        if (g_timerID != 0) {
            timeKillEvent(g_timerID);
            g_timerID = 0; // 重置定时器ID
        }
#endif
        exit(EXIT_FAILURE); // 退出程序
    }
}


/**
 * @brief 信号处理函数，用于捕获 Ctrl+C (SIGINT 信号)
 * 当接收到Ctrl+C时，设置g_keep_running为0，从而终止主循环。
 * @param dummy 未使用的参数
 */
void signal_handler(int dummy) {
    (void)dummy; // 避免编译器关于未使用参数的警告
    g_keep_running = 0; // 设置标志以终止主循环

#ifdef _WIN32
    // 在信号处理函数中，如果定时器已启动，也尝试立即停止它
    if (g_timerID != 0) {
        timeKillEvent(g_timerID);
        g_timerID = 0; // 重置定时器ID
    }
#endif
}

/**
 * @brief 数据接收回调函数
 * 此函数在 ZXDoc 的内部线程中被调用，用于处理接收到的数据。
 * 应避免在此函数中执行耗时操作，以防阻塞ZXDoc的内部线程。
 * @param datas 指向 RawData 指针的数组
 * @param count 数组中 RawData 的数量
 * @param context 用户自定义上下文（此处未使用）
 *
 * @note 此函数是异步的，当有数据到达时，它会在后台自动执行。
 */
void ZXDOC_API on_data_received(const ZXDoc_RawData* const* datas, uint32_t count, void* context) {
    (void)context; // 避免编译器警告

    // 遍历所有接收到的 RawData 报文
    for (uint32_t i = 0; i < count; ++i) {
        const ZXDoc_RawData* raw = datas[i];

        // 检查报文类型是否为 CANFD
        if (raw->type == ZXDoc_RawDataType_CANFD) {
            // 从通用 RawData 结构中获取具体的 CANFD 数据
            const ZXDoc_CANFDData* canfd = ZXDoc_RawData_Get_CANFDData(raw);

            // 打印接收到的 CANFD 报文信息
            printf("[接收] 通道 %u | CANFD: ID=0x%03X, DLC=%u, Data: ",
                raw->channel, canfd->can_id, canfd->DLC);

            // 打印报文数据负载
            for (uint8_t j = 0; j < canfd->len; ++j) {
                printf("%02X ", canfd->data[j]);
            }
            printf("\n");
        }
        else {
            // 如果是其他类型的报文，则打印其类型
            printf("[接收] 通道 %u | 其他类型报文: type=%d\n", raw->channel, raw->type);
        }
    }
}

/**
 * @brief 枚举并打印所有可用的 CAN 通道及其状态
 * @param handle 有效的实例句柄
 */
void print_channels(ZXDocHandle handle) {
    ZXDoc_Channel channels[16]; // 定义一个通道数组，假设最多16个CAN通道
    uint32_t ch_count = sizeof(channels) / sizeof(channels[0]); // 获取数组的容量

    // 获取所有CAN总线类型的通道信息
    ZXDocErrorCode err = ZXDoc_Chnl_GetChannels(handle, ZXDoc_BusType_CAN, channels, &ch_count);
    if (err != ZXDOC_E_OK) {
        fprintf(stderr, "获取 CAN 通道列表失败，错误码=%u\n", err);
        return;
    }

    printf("  检测到 %u 个 CAN 通道:\n", ch_count);
    // 遍历并打印每个通道的详细信息
    for (uint32_t i = 0; i < ch_count; ++i) {
        printf("    - 通道[%u]: 逻辑索引=%d, 物理索引=%d, 已启用(Enabled)=%d, 已激活(Activated)=%d\n",
            i,
            channels[i].logicalIndex,
            channels[i].physicalIndex,
            channels[i].enabled,
            channels[i].activated);
    }
}

/**
 * @brief 构造并发送一个 CANFD 报文
 * @param handle 有效的实例句柄
 * @param channel 要发送的目标通道号
 */
void send_canfd_message(ZXDocHandle handle, uint8_t channel) {
    // 1. 创建并填充一个 CANFD 报文结构体
    ZXDoc_CANFDData canfd_data;
    memset(&canfd_data, 0, sizeof(ZXDoc_CANFDData)); // 初始化结构体内存为0

    canfd_data.can_id = 0x08520204; // 报文 ID (这里使用一个示例ID)
    canfd_data.len = 32;        // 数据长度，最大为64字节（CANFD特性）
    canfd_data.DLC = 32;        // 数据长度码，与len一致

    // 设置帧标志位，控制CANFD帧的特性
    canfd_data.flags.unionVal.EFF = 1;       // 0: 标准帧, 1: 扩展帧 (这里使用标准帧)
    canfd_data.flags.unionVal.FDF = 1;       // 1: CANFD 帧, 0: 普通 CAN 帧 (这里使用CANFD帧)
    canfd_data.flags.unionVal.RTR = 0;       // 0: 数据帧, 1: 远程帧 (这里使用数据帧)
    canfd_data.flags.unionVal.BRS = 1;       // 1: 启用比特率切换 (CANFD 特有，开启加速)
    canfd_data.flags.unionVal.direction = 1; // 1: 发送, 0: 接收 (这里设置为发送)
    canfd_data.flags.unionVal.transmitType = 1; // 2: 自发自收 (用于测试，自己能收到自己发送的报文)

    // 填充数据负载
    // 每次发送时可以更新数据，例如递增一个计数器，使其每次发送的数据都有所不同
    static uint8_t counter = 0;
    uint8_t payload[64] = { 0x01, counter, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, counter, 0x00, 0x00 };
    // CRC
    //setA825CRC(canfd_data.can_id, canfd_data.len, payload);
    memcpy(canfd_data.data, payload, canfd_data.len); // 将payload拷贝到canfd_data的数据区
    counter++; // 递增计数器，为下次发送准备新数据

    // 2. 将 CANFD 数据包装进通用的 RawData 结构
    //    使用 API 提供的函数创建可以保证内存布局正确和管理
    ZXDoc_RawData* raw_data = ZXDoc_RawData_New_CANFDData();
    if (!raw_data) {
        fprintf(stderr, "错误: 创建 RawData 失败。\n");
        return;
    }

    // 将填充好的 canfd_data 拷贝到 raw_data 的数据区
    memcpy(ZXDoc_RawData_Get_CANFDData(raw_data), &canfd_data, sizeof(ZXDoc_CANFDData));
    raw_data->type = ZXDoc_RawDataType_CANFD; // 设置数据类型
    raw_data->channel = channel;             // 设置目标通道

    // 3. 打印待发送的报文信息（用于调试）
    // 您可以根据需要取消注释此部分，以在控制台打印发送信息
    //printf("-----------------------------------------------------\n");
    //printf("[发送] 通道 %u | CANFD: ID=0x%03X, DLC=%u, Data: ",
    //    raw_data->channel, canfd_data.can_id, canfd_data.DLC);
    //for (int i = 0; i < canfd_data.len; ++i) {
    //    printf("%02X ", canfd_data.data[i]);
    //}
    //printf("\n");

    // 4. 发送报文
    const ZXDoc_RawData* datas_to_send[1] = { raw_data }; // 创建一个指向 RawData 的指针数组
    uint32_t count = 1; // 待发送报文的数量
    ZXDocErrorCode err = ZXDoc_Chnl_Transmit(handle, datas_to_send, &count); // 调用API发送报文

    if (err != ZXDOC_E_OK) {
        fprintf(stderr, "发送报文失败，错误码=%u\n", err);
    }
    else if (count == 0) {
        fprintf(stderr, "警告: 报文未被成功发送 (count=0)。请检查通道是否激活或配置是否正确。\n");
    }

    // 5. 释放为 RawData 分配的内存
    ZXDoc_RawData_Free(raw_data); // 释放内存以防止内存泄露
}
