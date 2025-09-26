#ifndef _VOLANTCTRLGUI_H
#define _VOLANTCTRLGUI_H

// =========================================================================
// ImGui GUI主循环和生命周期函数声明
//
// 此文件声明了用于初始化、运行和结束ImGui界面的公共函数。
// =========================================================================

/**
 * @brief 初始化ImGui界面。
 *
 * 此函数负责设置GLFW、OpenGL以及ImGui的上下文。
 * 在应用程序启动时调用一次。
 */
void imgui_main_init();

/**
 * @brief 运行ImGui主循环。
 *
 * 此函数包含一个阻塞循环，用于持续渲染GUI界面并处理事件，
 * 直到窗口被关闭。它还会更新并发送CAN报文数据。
 */
void imgui_main_loop();

/**
 * @brief 清理所有ImGui和GLFW资源。
 *
 * 此函数负责销毁ImGui上下文、窗口和终止GLFW。
 * 在应用程序退出前调用一次。
 */
void imgui_main_end();

#endif // _VOLANTCTRLGUI_H
