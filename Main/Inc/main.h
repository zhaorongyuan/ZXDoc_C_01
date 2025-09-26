#ifndef _MAIN_H
#define _MAIN_H

// =========================================================================
// C/C++标准库头文件
// =========================================================================

#include <stdio.h>
#include <string.h>		// 用于内存操作函数，如`memcpy`和`memset`
#include <thread>		// 用于多线程编程，`std::thread`
#include <mutex>		// 用于互斥锁，`std::mutex`
#include <signal.h>		// 用于处理信号，如`Ctrl+C`
#include <stdlib.h>		// 用于标准函数，如`exit()`
#include <chrono>		// 用于高精度时间点和时钟
#include <ctime>		// 用于C风格的时间函数

#ifdef _WIN32
#include <Windows.h>	// Windows平台特有头文件，用于`Sleep()`等函数
#endif

// =========================================================================
// 外部第三方库头文件
// =========================================================================

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "imgui_impl_opengl3_loader.h"

// 在包含glfw3native.h之前定义，用于窗口置顶等原生功能
#define GLFW_EXPOSE_NATIVE_WIN32

#include <glfw3.h>
#include <glfw3native.h>
#include "../ImGUI/ImGUI_Font/Font.h"

// =========================================================================
// 项目自定义头文件
// =========================================================================

#include "ZXDocComm.h"
#include "ARINC825.h"
#include "ZXDocInterface.h"
//#include "Protocal_Volant_Types.h"
#include "../ImGUI/VolantCtrlGUI/VolantCtrlGUI.h"

// =========================================================================
// 线程间共享数据结构体
// =========================================================================

/**
 * @brief 共享CAN数据结构体
 *
 * 用于在不同的线程（如CAN发送线程和GUI线程）之间传递数据。
 */
struct SharedCanData {
	uint8_t canfd_channel;			// CANFD通道号
	uint32_t canfd_id;				// CANFD报文ID
	uint8_t canfd_data[64];			// CANFD数据负载，最大64字节
	uint8_t canfd_data_dlc;			// CANFD数据长度码（DLC）
	bool isSending = false;			// 控制CAN报文发送的标志位
	bool data_updated = false;		// 标志位，指示数据是否已从GUI更新
};

// =========================================================================
// 全局变量声明
// =========================================================================

// 告诉编译器这些全局变量在其他源文件中定义
extern SharedCanData g_shared_can_data;
extern std::mutex g_shared_data_mutex;

#endif // _MAIN_H
