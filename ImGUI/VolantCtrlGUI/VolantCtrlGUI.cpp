#include "main.h"
#include "VolantCtrlGUI.h"
#include "Protocal_Volant.h"

// =========================================================================
// 全局和静态变量定义
// =========================================================================

static GLFWwindow* window = nullptr;
static Ctrl_current ctrl_current;

// UI 状态变量，使用 static 保持其在函数调用间的状态
static int MotorNum_current = 0;				// 电机编号
static int PFCC_x_current = 0;					// 控制源
static int PFCC_IsPrimaryChannel_current = 1;	// 主通道
static int PFCC_DisplayHVState_current = 0;		// 高压状态
static int PFCC_HiVltgSW_current = 0;					// 整机高压信号
static int PFCC_ReqMCUWorkMod_current = 0;		// 工作模式
static int PFCC_ReqMCUSpdCtrl_current = 0;		// 转速设定
static bool isSending = false;					// 控制报文发送状态
static bool is_imguitopmost = true;				// 窗口置顶状态
static int temp_input_speed = 0;				// 同步转速设定（转速设定输入框的值）

// UI 选项，使用 u8 前缀确保中文字符串以UTF-8编码，避免乱码
const char* MotorNum_items[] = { u8"一号电机", u8"二号电机", u8"三号电机" , u8"四号电机" , u8"五号电机", u8"六号电机", u8"七号电机", u8"八号电机", u8"九号电机", u8"十号电机", u8"十一号电机" };
const char* PFCC_x_items[] = { u8"PFCC1", u8"PFCC2", u8"PFCC3" };
const char* PFCC_IsPrimaryChannel_items[] = { u8"0-非主控通道", u8"1-主控通道" };
const char* PFCC_DisplayHVState_items[] = { u8"0-高压状态未知", u8"1-高压不可用", u8"2-高压可用" , u8"3-高压可用，电池丢包" };
const char* PFCC_ReqMCUWorkMod_items[] = { u8"0-不开管请求", u8"1-转速控制请求", u8"2-锁桨控制请求" , u8"3-主动放电请求" , u8"4-零位自学习请求" , u8"5-预留位请求", u8"6-预留位请求", u8"7-预留位请求" };
const char* PFCC_HiVltgSW_items[] = { u8"0-unknow", u8"1-整机高压OFF", u8"2-整机高压ON", u8"3-预留" };
// =========================================================================
// 内部辅助函数
// =========================================================================

/**
 * @brief 从UI状态更新全局控制数据结构
 *
 * 将当前UI界面的选择和输入值同步到`ctrl_current`结构体中。
 */
static void ctrl_current_give()
{
	// 根据UI选择的控制源设置CAN ID
	switch (PFCC_x_current)
	{
	case 0:
		ctrl_current.can_id = 0x08520204;
		break;
	case 1:
		ctrl_current.can_id = 0x08520205;
		break;
	case 2:
		ctrl_current.can_id = 0x08520206;
		break;
	default:
		break;
	}

	// 同步其他UI状态到`ctrl_current`
	ctrl_current.MotorNum = MotorNum_current + 1; // 电机编号从0开始，实际从1开始
	ctrl_current.PFCC_DisplayHVState = PFCC_DisplayHVState_current;
	ctrl_current.PFCC_HiVltgSW = PFCC_HiVltgSW_current;
	ctrl_current.PFCC_IsPrimaryChannel = PFCC_IsPrimaryChannel_current;
	ctrl_current.PFCC_ReqMCUWorkMod = PFCC_ReqMCUWorkMod_current;
	// 将转速设定加上4000，符合协议要求
	ctrl_current.PFCC_ReqMCUSpdCtrl = PFCC_ReqMCUSpdCtrl_current + 4000;
	ctrl_current.PFCC_x = PFCC_x_current;
	ctrl_current.isSending = isSending;
}

/**
 * @brief 更新线程间共享数据
 *
 * 此函数在GUI线程中被调用，用于将最新的CAN报文数据传递给CAN发送线程。
 *
 * @param message_id 报文ID
 * @param payload 报文数据负载的指针
 * @param dlc 数据长度码
 * @param isSending 发送状态标志
 */
static void update_gui_data(uint32_t message_id, const uint8_t* payload, uint8_t dlc, bool isSending) {
	// 加锁，确保线程安全地访问共享数据
	std::lock_guard<std::mutex> lock(g_shared_data_mutex);

	// 更新共享数据
	//g_shared_can_data.canfd_id = message_id;
	g_shared_can_data.canfd_data_dlc = dlc;
	//g_shared_can_data.isSending = isSending;s
	memcpy(g_shared_can_data.canfd_data, payload, dlc);

	// 设置标志位，通知CAN线程数据已更新
	//g_shared_can_data.data_updated = true;
} // lock_guard在此处超出作用域，锁自动释放

/**
 * @brief 初始化GLFW库
 */
static int imgui_glfw_init()
{
	if (!glfwInit())
		return -1;
	return 0;
}

/**
 * @brief 设置OpenGL版本
 */
static void imgui_openGL_init_versions()
{
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
}

/**
 * @brief 创建GLFW窗口
 */
static int imgui_window_init()
{
	window = glfwCreateWindow(360, 370, u8"ZXDoc外部上位机", NULL, NULL);
	if (window == NULL)
		return -1;
	glfwMakeContextCurrent(window);
	glfwSwapInterval(1); // 启用垂直同步
	return 0;
}

/**
 * @brief 初始化OpenGL加载器
 */
static int imgui_openGL_loader_init()
{
	if (imgl3wInit() != 0)
	{
		fprintf(stderr, u8"Failed to initialize OpenGL loader!\n");
		return -1;
	}
	return 0;
}

/**
 * @brief 初始化ImGui上下文和风格
 */
static void imgui_init()
{
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

	// 从内存加载自定义字体，支持中文
	ImFont* font = io.Fonts->AddFontFromMemoryTTF((void*)Font_data, Font_size, 20.0f, NULL, io.Fonts->GetGlyphRangesChineseFull());
	if (!font) {
		fprintf(stderr, u8"无法从内存加载字体，将使用默认字体。\n");
		io.Fonts->AddFontDefault();
	}

	// 设置ImGui风格
	ImGui::StyleColorsLight();
	ImGuiStyle& style = ImGui::GetStyle();
	style.ItemSpacing.y = 10.0f;

	// 设置平台/渲染器后端
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 330");
}

/**
 * @brief 设置窗口始终置顶
 */
static void imgui_window_top()
{
#if defined(_WIN32)
	HWND hWnd = glfwGetWin32Window(window);
	SetWindowPos(hWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
#endif
}

/**
 * @brief 单帧ImGui渲染循环
 *
 * 负责处理事件、渲染UI和交换缓冲区。
 */
static void imgui_loop()
{
	glfwPollEvents();
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();

	int display_w, display_h;
	glfwGetWindowSize(window, &display_w, &display_h);

	ImGui::SetNextWindowPos(ImVec2(0, 0));
	ImGui::SetNextWindowSize(ImVec2(static_cast<float>(display_w), static_cast<float>(display_h)));

	ImGuiWindowFlags window_flags =
		ImGuiWindowFlags_NoTitleBar |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoCollapse;

	ImGui::Begin(u8"控制界面", NULL, window_flags);

	// 获取并显示当前系统时间
	auto now = std::chrono::system_clock::now();
	auto now_c = std::chrono::system_clock::to_time_t(now);
	std::tm tm{};
	localtime_s(&tm, &now_c);
	char time_buffer[80];
	std::strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", &tm);
	ImGui::Text(u8"%s", time_buffer);

	// 窗口置顶选项
	ImGui::SameLine(ImGui::GetWindowWidth() - ImGui::CalcTextSize(u8"置顶").x - ImGui::CalcTextSize(u8" 0.0 FPS").x - 10.0f);
	if (ImGui::Checkbox(u8"置顶", &is_imguitopmost)) {
#if defined(_WIN32)
		HWND hWnd = glfwGetWin32Window(window);
		SetWindowPos(hWnd, is_imguitopmost ? HWND_TOPMOST : HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
#endif
	}

	ImGui::SameLine();
	ImGui::Text("% .1f", ImGui::GetIO().Framerate); // 帧率显示

	// ------------------------------------------------------------------------
	// UI 元素
	// ------------------------------------------------------------------------
	ImGui::Separator();
	ImGui::Text(u8"控制源"); ImGui::SameLine(); ImGui::SetCursorPosX(102);
	ImGui::Combo(u8"##控制源", &PFCC_x_current, PFCC_x_items, IM_ARRAYSIZE(PFCC_x_items));
	ImGui::Text(u8"主控通道"); ImGui::SameLine(); ImGui::SetCursorPosX(102);
	ImGui::Combo(u8"##主控通道", &PFCC_IsPrimaryChannel_current, PFCC_IsPrimaryChannel_items, IM_ARRAYSIZE(PFCC_IsPrimaryChannel_items));
	ImGui::Text(u8"电机编号"); ImGui::SameLine(); ImGui::SetCursorPosX(102);
	ImGui::Combo(u8"##电机编号", &MotorNum_current, MotorNum_items, IM_ARRAYSIZE(MotorNum_items));
	ImGui::Text(u8"整机高压"); ImGui::SameLine(); ImGui::SetCursorPosX(102);
	ImGui::Combo(u8"##整机高压", &PFCC_HiVltgSW_current, PFCC_HiVltgSW_items, IM_ARRAYSIZE(PFCC_HiVltgSW_items));
	ImGui::Text(u8"高压状态"); ImGui::SameLine(); ImGui::SetCursorPosX(102);
	ImGui::Combo(u8"##高压状态", &PFCC_DisplayHVState_current, PFCC_DisplayHVState_items, IM_ARRAYSIZE(PFCC_DisplayHVState_items));
	ImGui::Text(u8"工作模式"); ImGui::SameLine(); ImGui::SetCursorPosX(102);
	ImGui::Combo(u8"##工作模式", &PFCC_ReqMCUWorkMod_current, PFCC_ReqMCUWorkMod_items, IM_ARRAYSIZE(PFCC_ReqMCUWorkMod_items));
	ImGui::Text(u8"转速请求"); ImGui::SameLine(); ImGui::SetCursorPosX(102);
	ImGui::SliderInt(u8"##转速请求", &PFCC_ReqMCUSpdCtrl_current, 0, 1900, u8"%d rpm");

	ImGui::Text(u8"转速设置"); ImGui::SameLine(); ImGui::SetCursorPosX(102); ImGui::PushItemWidth(120.0f);
	temp_input_speed = PFCC_ReqMCUSpdCtrl_current;	// 增加同步行，确保输入框的数值跟随滑块
	if (ImGui::InputInt(u8"##转速输入", &temp_input_speed, 1, 50, ImGuiInputTextFlags_EnterReturnsTrue)) {
		if (temp_input_speed > 1900) {
			temp_input_speed = 1900;
		}
		else if (temp_input_speed < 0) {
			temp_input_speed = 0;
		}
		PFCC_ReqMCUSpdCtrl_current = temp_input_speed;
	}
	ImGui::PopItemWidth();

	// 动态按钮文本
	ImGui::SameLine(); ImGui::SetCursorPosX(250);
	const char* buttonLabel = isSending ? u8"报文停止" : u8"报文发送";
	if (ImGui::Button(buttonLabel)) {
		isSending = !isSending;
	}

	if (ImGui::Button(u8"关闭")) {
		glfwSetWindowShouldClose(window, true);
	}
	ImGui::End();

	// ------------------------------------------------------------------------
	// 渲染过程
	// ------------------------------------------------------------------------
	ImGui::Render();
	glfwGetFramebufferSize(window, &display_w, &display_h);
	glViewport(0, 0, display_w, display_h);
	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
	glfwSwapBuffers(window);
}

/**
 * @brief 清理ImGui和OpenGL资源
 */
static void imgui_clear()
{
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
}

/**
 * @brief 清理GLFW资源
 */
static void imgui_glfw_clear()
{
	glfwDestroyWindow(window);
	glfwTerminate();
}

// =========================================================================
// 公共入口函数
// =========================================================================

/**
 * @brief 初始化整个GUI界面
 */
void imgui_main_init()
{
	imgui_glfw_init();
	imgui_openGL_init_versions();
	imgui_window_init();
	imgui_openGL_loader_init();
	imgui_init();
	imgui_window_top();
}

/**
 * @brief GUI主循环
 *
 * 在一个while循环中不断调用`imgui_loop`来更新和渲染界面，
 * 并同步UI状态到CAN报文数据中。
 */
void imgui_main_loop()
{
	while (!glfwWindowShouldClose(window))
	{
		imgui_loop();
		ctrl_current_give();

		// 生成 CAN 报文（在栈上的局部变量）
		CANFD_EXT_RX1_OBJ data = PFCCx_CtrlMsg_MCU(ctrl_current);

		// data.ALL 是 uint64 ALL[4]; 我们按字节视图传递
		const uint8_t* p_data_bytes = reinterpret_cast<const uint8_t*>(data.ALL);
		const uint8_t dlc = static_cast<uint8_t>(sizeof(data.ALL)); // 应为32

		// 只有在需要发送或更新时才调用（可选）
		// 例如只在 isSending == true 时发送；如果你仍想持续更新共享缓冲区，可去掉条件
		// if (ctrl_current.isSending) {
		update_gui_data(ctrl_current.can_id, p_data_bytes, dlc, ctrl_current.isSending);
		// }
	}
}

//void imgui_main_loop()
//{
//	while (!glfwWindowShouldClose(window))
//	{
//		imgui_loop();
//		ctrl_current_give();
//
//		CANFD_EXT_RX1_OBJ data = PFCCx_CtrlMsg_MCU(ctrl_current);
//		uint8_t* p_data_bytes = (uint8_t*)data.ALL;
//
//		update_gui_data(ctrl_current.can_id, p_data_bytes, 32, ctrl_current.isSending);
//
//		// 被注释掉的调试代码，可根据需要取消注释
//		//printf("报文ID: 0X%08X  ", ctrl_current.can_id);
//		//printf("报文长度: %d  ", 32);
//		//for (int i = 0; i < 32; i++) {
//		//	printf("%02X ", p_data_bytes[i]);
//		//}
//		//printf("\n");
//	}
//}

/**
 * @brief 清理所有GUI相关资源
 */
void imgui_main_end()
{
	imgui_clear();
	imgui_glfw_clear();
}

