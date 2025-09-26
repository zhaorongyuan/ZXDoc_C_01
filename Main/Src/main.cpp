#include "main.h"

// =========================================================================
// 全局变量定义
// =========================================================================

// CANAPI库的全局唯一实例句柄
static ZXDocHandle CANAPI_handle = ZXDOC_INVALID_HANDLE;

// 控制主循环的原子标志，确保多线程安全退出
// `volatile`防止编译器对`g_keep_running`进行激进的优化
static volatile sig_atomic_t g_keep_running = 1;

// 线程间共享的CAN数据结构体
SharedCanData g_shared_can_data;

// 保护共享数据`g_shared_can_data`的互斥锁
std::mutex g_shared_data_mutex;

// =========================================================================
// 线程函数定义
// =========================================================================

/**
 * @brief GUI线程主函数
 *
 * 负责初始化、运行和结束ImGui用户界面循环。
 * 该函数会阻塞，直到GUI窗口关闭。
 */
static void gui_thread_main()
{
	// 使用 try-catch 块来捕获可能在GUI初始化时发生的异常
	try {
		imgui_main_init();
		imgui_main_loop();
		imgui_main_end();
	}
	catch (const std::exception& e) {
		// 打印异常信息到控制台，以便排查问题
		fprintf(stderr, "GUI thread caught an exception: %s\n", e.what());
	}
	catch (...) {
		fprintf(stderr, "GUI thread caught an unknown exception\n");
	}
}

/**
 * @brief CAN数据处理和发送线程主函数
 *
 * 负责CAN设备的初始化、配置、数据处理和发送循环。
 * 线程会定期读取由GUI线程更新的共享数据，并按需发送CAN报文。
 *
 * @return 0 成功退出
 */
static int can_thread_main(void) {

	// --- CANAPI 初始化与配置 ---
	// 1. 初始化CANAPI句柄
	CANAPI_handle = CANAPI_Init(CANAPI_handle);
	// 2. 配置并连接到CAN设备
	CANAPI_ConfigAndConnect(CANAPI_handle);
	// 3. 打印可用通道信息以供调试
	CANAPI_PrintChannels(CANAPI_handle);
	// 4. 启动数据测量，开始接收CAN报文（如果需要）
	CANAPI_StartMeas(CANAPI_handle);

	//// 隐藏控制台窗口，避免在GUI应用中显示额外的命令行窗口
	//HWND consoleWindow = GetConsoleWindow();
	//ShowWindow(consoleWindow, SW_HIDE);

	// --- CAN报文主发送循环 ---
	while (true)
	{
		SharedCanData current_data;
		bool should_send = false;

		// 使用互斥锁保护对共享数据的读操作
		// lock_guard确保在代码块结束时自动解锁，防止死锁
		{
			std::lock_guard<std::mutex> lock(g_shared_data_mutex);
			// 将共享数据拷贝到本地，以便在解锁后继续处理
			current_data = g_shared_can_data;
			if (g_shared_can_data.data_updated) {
				// 如果GUI线程更新了数据，重置标志并标记为应发送
				g_shared_can_data.data_updated = false;
				should_send = true;
			}
		} // 互斥锁在此处自动释放

		static uint8_t counter = 0;
		// 更新数据中的计数器，作为报文有效载荷的一部分
		current_data.canfd_data[1] = counter;
		current_data.canfd_data[29] = counter;
		// 计算并设置CRC校验码，确保数据完整性
		setA825CRC(current_data.canfd_id, current_data.canfd_data_dlc, current_data.canfd_data);

		// 根据`isSending`标志和`should_send`条件判断是否发送报文
		if (current_data.isSending)
		{
			// 如果GUI有数据更新（`should_send`为真），发送最新数据
			if (should_send) {
				send_canfd_message(CANAPI_handle, 1, current_data.canfd_id, current_data.canfd_data, current_data.canfd_data_dlc);
			}
			// 如果GUI没有更新，则发送上一次成功读取到的数据
			else {
				send_canfd_message(CANAPI_handle, 1, current_data.canfd_id, current_data.canfd_data, current_data.canfd_data_dlc);
			}
			// 计数器递增
			counter++;
		}
		else
		{
			// 如果`isSending`为假，不发送任何报文
		}

		// 休眠10毫秒，控制发送频率，避免占用过多CPU资源
		Sleep(10);
	};

	// --- 程序退出时的清理工作 ---
	CANAPI_StopMeas(CANAPI_handle);
	CANAPI_Disconnect_(CANAPI_handle);
	CANAPI_Free_(CANAPI_handle);
	return 0;
}

#define PFCC1 0x08520204;
#define PFCC2 0x08520205;
#define PFCC3 0x08520206;

void test() {
	// 全局变量
	// lock_guard确保在代码块结束时自动解锁，防止死锁
	while (true)
	{
		int t = 90;
		{
			std::lock_guard<std::mutex> lock(g_shared_data_mutex);
			// 将共享数据拷贝到本地，以便在解锁后继续处理
			g_shared_can_data.canfd_id = PFCC1;
			g_shared_can_data.isSending = true;
			g_shared_can_data.data_updated = true;
		}
		Sleep(1000);
		{
			std::lock_guard<std::mutex> lock(g_shared_data_mutex);
			// 将共享数据拷贝到本地，以便在解锁后继续处理
			g_shared_can_data.canfd_id = PFCC1;
			g_shared_can_data.isSending = false;
			g_shared_can_data.data_updated = true;
		}
		Sleep(t);
		{
			std::lock_guard<std::mutex> lock(g_shared_data_mutex);
			// 将共享数据拷贝到本地，以便在解锁后继续处理
			g_shared_can_data.canfd_id = PFCC2;
			g_shared_can_data.isSending = true;
			g_shared_can_data.data_updated = true;
		}
		Sleep(1000);
		{
			std::lock_guard<std::mutex> lock(g_shared_data_mutex);
			// 将共享数据拷贝到本地，以便在解锁后继续处理
			g_shared_can_data.canfd_id = PFCC2;
			g_shared_can_data.isSending = false;
			g_shared_can_data.data_updated = true;
		}
		Sleep(t);
		{
			std::lock_guard<std::mutex> lock(g_shared_data_mutex);
			// 将共享数据拷贝到本地，以便在解锁后继续处理
			g_shared_can_data.canfd_id = PFCC3;
			g_shared_can_data.isSending = true;
			g_shared_can_data.data_updated = true;
		}
		Sleep(1000);
		{
			std::lock_guard<std::mutex> lock(g_shared_data_mutex);
			// 将共享数据拷贝到本地，以便在解锁后继续处理
			g_shared_can_data.canfd_id = PFCC3;
			g_shared_can_data.isSending = false;
			g_shared_can_data.data_updated = true;
		}
		Sleep(t);

	} // 互斥锁在此处自动释放

}

// =========================================================================
// 主函数定义
// =========================================================================
/**
 * @brief 程序主入口
 *
 * 创建并启动CAN数据发送线程，然后在主线程中运行GUI循环。
 * 确保两个线程同步运行并在GUI关闭时安全退出。
 */
int main() {
	// 启动CAN报文发送线程
	std::thread canThread(can_thread_main);
	std::thread testThread(test);

	// 在主线程中运行GUI循环，该函数会阻塞主线程直到GUI窗口关闭
	gui_thread_main();

	// 等待CAN线程完成，确保所有资源被安全释放后再退出程序
	if (canThread.joinable()) {
		canThread.join();
	}
	// 等待CAN线程完成，确保所有资源被安全释放后再退出程序
	if (testThread.joinable()) {
		testThread.join();
	}
	return 0;
}