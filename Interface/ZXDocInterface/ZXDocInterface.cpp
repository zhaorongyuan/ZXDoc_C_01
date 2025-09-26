#include "ZXDocInterface.h" // 外部接口定义
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// =========================================================================
// 宏定义和类型别名
// =========================================================================

// 定义用于API调用的句柄和无效句柄宏
#define CANAPI_HANDEL ZXDocHandle
#define CANAPI_INVALID_HANDLE ZXDOC_INVALID_HANDLE

// =========================================================================
// ZXDoc API封装函数
//
// 这些函数是对底层ZXDoc库接口的简单封装，提供了统一的CANAPI接口。
// =========================================================================

/**
 * @brief 创建ZXDoc实例。
 * @return 实例句柄。若创建失败返回 ZXDOC_INVALID_HANDLE。
 */
ZXDocHandle CANAPI_Create()
{
	return ZXDoc_Create();
}

/**
 * @brief 释放ZXDoc实例。
 * @param[in] handle 实例的句柄。
 * @return 错误码。成功返回ZXDOC_E_OK，失败则返回对应的错误码值。
 */
ZXDocErrorCode CANAPI_Free(ZXDocHandle ZXDocHandle)
{
	return ZXDoc_Free(ZXDocHandle);
}

/**
 * @brief 设置服务器名称和地址。
 * @param[in] handle 实例的句柄。
 * @param[in] serverName 服务器名称/IP地址。
 * @return 错误码。成功返回 ZXDOC_E_OK，失败则返回 ZXDOC_E_FAILED。
 */
ZXDocErrorCode CANAPI_SetServer(ZXDocHandle handle, const char* serverName)
{
	return ZXDoc_SetServerName(handle, serverName);
}

/**
 * @brief 连接到ZXDoc服务器。
 * @param[in] handle 实例的句柄。
 * @return 错误码。成功返回ZXDOC_E_OK，失败则返回对应的错误码值。
 */
ZXDocErrorCode CANAPI_Connect(ZXDocHandle handle)
{
	return ZXDoc_Connect(handle);
}

/**
 * @brief 与ZXDoc服务器断开连接。
 * @param[in] handle 实例的句柄。
 * @return 错误码。成功返回ZXDOC_E_OK，失败则返回对应的错误码值。
 */
ZXDocErrorCode CANAPI_Disconnect(ZXDocHandle handle)
{
	return ZXDoc_Disonnect(handle);
}

/**
 * @brief 发送CANFD数据。
 *
 * @param[in] handle 实例的句柄。
 * @param[in] datas 指向要发送的ZXDoc_RawData实例对象的指针数组。
 * @param[in,out] count ZXDoc_RawData实例对象的数量。入参为待发送数量，成功返回实际发送数量。
 * @return 错误码。成功返回ZXDOC_E_OK，失败则返回对应的错误码值。
 */
ZXDocErrorCode CANAPI_Chnl_Transmit(ZXDocHandle handle, const ZXDoc_RawData* const* datas, uint32_t* count)
{
	return ZXDoc_Chnl_Transmit(handle, datas, count);
}

/**
 * @brief 设置数据接收回调函数。
 *
 * @param[in] handle 实例的句柄。
 * @param[in] func 回调函数指针。
 * @param[in] context 传递给回调函数的上下文参数。
 * @return 错误码。成功返回ZXDOC_E_OK，失败则返回对应的错误码值。
 */
ZXDocErrorCode CANAPI_Chnl_SetDataSinkCallback(ZXDocHandle handle, ZXDoc_OnDataSinkFunc func, void* context)
{
	return ZXDoc_Chnl_SetDataSinkCallback(handle, func, context);
}

/**
 * @brief 启动测量，开始数据流。
 * @param[in] handle 实例的句柄。
 * @return 错误码。成功返回ZXDOC_E_OK，失败则返回对应的错误码值。
 */
ZXDocErrorCode CANAPI_Meas_Start(ZXDocHandle handle)
{
	return ZXDoc_Meas_Start(handle);
}

/**
 * @brief 停止测量。
 * @param[in] handle 实例的句柄。
 * @return 错误码。成功返回ZXDOC_E_OK，失败则返回对应的错误码值。
 */
ZXDocErrorCode CANAPI_Meas_Stop(ZXDocHandle handle)
{
	return ZXDoc_Meas_Stop(handle);
}

/**
 * @brief 获取所有可用的通道列表。
 *
 * @param[in] handle 实例的句柄。
 * @param[in] busType 通道类型，如ZXDoc_BusType_CAN。
 * @param[in,out] channels 通道实例对象的数组。
 * @param[in,out] count 通道实例对象的数量。入参为数组容量，成功返回实际通道数量。
 * @return 错误码。成功返回ZXDOC_E_OK，失败则返回对应的错误码值。
 */
ZXDocErrorCode CANAPI_Chnl_GetChannels(ZXDocHandle handle, ZXDoc_BusType busType, ZXDoc_Channel* channels, uint32_t* count)
{
	return ZXDoc_Chnl_GetChannels(handle, busType, channels, count);
}


// =========================================================================
// 错误处理和回调函数
// =========================================================================

/**
 * @brief 统一的错误检查函数。
 *
 * 如果API调用发生错误，将打印错误消息并终止程序运行。
 * @param handle 实例的句柄。
 * @param err API调用的返回值。
 * @param message 发生错误时要显示的消息。
 */
void check_error(ZXDocHandle handle, ZXDocErrorCode err, const char* message) {
	if (err != ZXDOC_E_OK) {
		fprintf(stderr, "错误: %s (错误码: %u)\n", message, err);
		if (handle != CANAPI_INVALID_HANDLE) {
			ZXDoc_Free(handle); // 如果发生严重错误，尝试释放句柄以避免资源泄露
		}
		exit(EXIT_FAILURE); // 退出程序
	}
}

/**
 * @brief 数据接收回调函数。
 *
 * 当接收到新的CAN/CANFD报文时，此函数会被调用，并打印报文内容到控制台。
 * @param datas 接收到的报文指针数组。
 * @param count 接收到的报文数量。
 * @param context 回调时传递给函数的上下文参数。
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

			// 根据报文的方向标志来打印 [发送] 或 [接收]
			const char* direction_str = (canfd->flags.unionVal.direction == 1) ? "发送" : "接收";

			// 打印 CANFD 报文信息
			printf("[%s] 通道 %u | CANFD: ID=0x%03X, DLC=%u, Data: ",
				direction_str, raw->channel, canfd->can_id, canfd->DLC);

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

// =========================================================================
// 报文发送函数
// =========================================================================
uint8_t payload[64] = { 0x01, 0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
							0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
							0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
							0x00, 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0x00 };

/**
 * @brief 构造并发送一个 CAN/CANFD数据报文。
 *
 * @param handle 有效的实例句柄。
 * @param channel 要发送的目标通道号。
 * @param can_id 报文的CAN ID。
 * @param payload 指向要发送数据的指针。
 * @param len 要发送数据的长度。
 */
void send_canfd_message(ZXDocHandle handle, uint8_t channel, uint32_t can_id, const uint8_t* payload, uint32_t len) {
	// 1. 创建并填充一个 CANFD 报文结构体
	ZXDoc_CANFDData canfd_data;
	memset(&canfd_data, 0, sizeof(ZXDoc_CANFDData)); // 初始化结构体内存为0

	canfd_data.can_id = can_id;	 // 报文ID
	canfd_data.len = len;        // 数据长度，最大为64字节（CANFD特性）
	canfd_data.DLC = len;        // 数据长度码，与len一致

	// 设置帧标志位，控制CANFD帧的特性
	canfd_data.flags.unionVal.EFF = 1;	      // 1:扩展帧
	canfd_data.flags.unionVal.FDF = 1;	      // 1:CANFD帧
	canfd_data.flags.unionVal.RTR = 0;	      // 0:数据帧
	canfd_data.flags.unionVal.BRS = 1;	      // 1:启用比特率切换
	canfd_data.flags.unionVal.direction = 1;  // 1:发送
	canfd_data.flags.unionVal.transmitType = 0; // 发送类型: 0:正常发送

	// 填充数据负载
	if (payload != NULL && len > 0) {
		// 检查数据长度是否超过 CANFD 最大限制
		uint32_t copy_len = (len > 64) ? 64 : len;
		memcpy(canfd_data.data, payload, copy_len); // 将payload拷贝到canfd_data的数据区
		canfd_data.len = copy_len; // 更新数据长度
	}

	// 2. 将 CANFD 数据包装进通用的 RawData 结构
	// 使用API提供的函数创建可以保证内存布局正确和管理
	ZXDoc_RawData* raw_data = ZXDoc_RawData_New_CANFDData();
	if (!raw_data) {
		fprintf(stderr, "错误: 创建 RawData 失败。\n");
		return;
	}

	memcpy(ZXDoc_RawData_Get_CANFDData(raw_data), &canfd_data, sizeof(ZXDoc_CANFDData));
	raw_data->type = ZXDoc_RawDataType_CANFD; // 设置数据类型
	raw_data->channel = channel;              // 设置目标通道

	// 3. 发送报文
	const ZXDoc_RawData* datas_to_send[1] = { raw_data };
	uint32_t count = 1;
	ZXDocErrorCode err = CANAPI_Chnl_Transmit(handle, datas_to_send, &count);

	// 4. 检查发送结果并打印警告
	if (err != ZXDOC_E_OK) {
		fprintf(stderr, "发送报文失败，错误码=%u\n", err);
	}
	else if (count == 0) {
		fprintf(stderr, "警告: 报文未被成功发送 (count=0)。请检查通道是否激活或配置是否正确。\n");
	}

	// 5. 释放为 RawData 分配的内存
	ZXDoc_RawData_Free(raw_data);
}


// =========================================================================
// 运行步骤函数
// =========================================================================
// 这些函数定义了使用ZXDoc API的典型工作流程。

/**
 * @brief 步骤 1: 初始化接口。
 *
 * 创建一个全局唯一的实例句柄，并创建一个ZXDoc实例。
 * @param handle 全局唯一的实例句柄。
 * @return 创建成功的实例句柄，失败则返回-1。
 */
ZXDocHandle CANAPI_Init(ZXDocHandle handle)
{
	handle = CANAPI_INVALID_HANDLE; // 全局唯一的实例句柄
	printf("\n步骤 1: 创建 CANAPI 实例...\n");
	handle = CANAPI_Create(); // 创建ZXDoc实例
	if (handle == CANAPI_INVALID_HANDLE) {
		fprintf(stderr, "错误: 创建实例失败。\n");
		return -1;
	}
	else {
		printf("  实例创建成功，句柄 = %llu\n", handle);
	}
	return handle;
}

/**
 * @brief 步骤 2: 配置并连接到服务。
 *
 * 设置ZXDoc服务器的IP地址并连接到服务器。
 * @param handle 实例的句柄。
 */
void CANAPI_ConfigAndConnect(ZXDocHandle handle)
{
	printf("\n步骤 2: 配置并连接到服务器...\n");
	const char* serverAddress = "127.0.0.1"; // ZXDoc服务器的IP地址，通常为本地主机
	ZXDocErrorCode err = CANAPI_SetServer(handle, serverAddress); // 设置服务器地址
	check_error(handle, err, "设置服务器地址失败");
	printf("  服务器地址设置为: %s\n", serverAddress);
	err = ZXDoc_Connect(handle); // 连接到ZXDoc服务器
	check_error(handle, err, "连接到服务器失败");
	printf("  连接到服务器成功。\n");
}

/**
 * @brief 步骤 3: 获取并打印当前可用通道。
 *
 * 获取系统中可用的CAN通道列表，并打印其详细信息。
 * @param handle 实例的句柄。
 */
void CANAPI_PrintChannels(ZXDocHandle handle)
{
	printf("\n步骤 3: 当前可用通道\n");
	ZXDoc_Channel channels[16]; // 定义一个通道数组，假设最多16个CAN通道
	uint32_t ch_count = sizeof(channels) / sizeof(channels[0]); // 获取数组的容量
	ZXDocErrorCode err = CANAPI_Chnl_GetChannels(handle, ZXDoc_BusType_CAN, channels, &ch_count);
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
 * @brief 步骤 4: 设置数据接收回调函数。
 *
 * 注册一个回调函数，以便在接收到数据时自动处理。
 * @param handle 实例的句柄。
 */
void CANAPI_SetDataSinkCallback(ZXDocHandle handle)
{
	printf("\n步骤 4: 注册数据接收回调...\n");
	ZXDocErrorCode err = CANAPI_Chnl_SetDataSinkCallback(handle, on_data_received, NULL);
	check_error(handle, err, "注册数据接收回调失败");
	printf("  数据接收回调函数已成功注册。程序将接收并打印报文。\n");
}

/**
 * @brief 步骤 5: 启动测量。
 *
 * 启动数据流，开始接收和发送报文。
 * @param handle 实例的句柄。
 */
void CANAPI_StartMeas(ZXDocHandle handle)
{
	printf("\n步骤 5: 启动测量...\n");
	ZXDocErrorCode err = CANAPI_Meas_Start(handle); // 启动测量，开始数据流
	check_error(handle, err, "启动测量失败");
	printf("  测量已成功启动。\n");
}

/**
 * @brief 步骤 6: 主循环。
 *
 * 这是一个简单的示例主循环，通过休眠来等待异步事件处理。
 * @param handle 实例的句柄。
 */
void CANAPI_MainLoop(ZXDocHandle handle)
{
	printf("\n步骤 6: 主循环...\n");
	// 示例循环，等待接收数据，实际应用中可以有自己的事件循环
	for (int i = 0; i < 1; ++i)
	{
		Sleep(100); // 主线程短暂休眠，避免忙等待，等待定时器回调和信号处理
	}
}

/**
 * @brief 步骤 7: 停止测量。
 *
 * 停止数据流。
 * @param handle 实例的句柄。
 */
void CANAPI_StopMeas(ZXDocHandle handle)
{
	printf("\n步骤 7: 停止测量...\n");
	ZXDocErrorCode err = CANAPI_Meas_Stop(handle); // 启动测量，开始数据流
	check_error(handle, err, "停止测量失败");
	printf("  测量已停止。\n");
}

/**
 * @brief 步骤 8: 断开连接。
 *
 * 断开与ZXDoc服务器的连接。
 * @param handle 实例的句柄。
 */
void CANAPI_Disconnect_(ZXDocHandle handle)
{
	printf("\n步骤 8: 断开连接...\n");
	ZXDocErrorCode err = CANAPI_Disconnect(handle); // 断开连接
	check_error(handle, err, "断开连接失败");
	printf("  连接已断开。\n");
}

/**
 * @brief 步骤 9: 释放实例。
 *
 * 释放所有与实例相关的资源。
 * @param handle 实例的句柄。
 */
void CANAPI_Free_(ZXDocHandle handle)
{
	printf("\n步骤 9: 释放实例...\n");
	ZXDocErrorCode err = CANAPI_Free(handle); // 释放实例
	check_error(handle, err, "释放实例失败");
	printf("  实例已释放。\n");
}
