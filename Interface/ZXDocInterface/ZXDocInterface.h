#ifndef CANAPI_INTERFACE_H
#define CANAPI_INTERFACE_H

#ifdef __cplusplus
extern "C" {
#endif

	// =========================================================================
	// 头文件引用
	// =========================================================================

#include "ZXDocComm.h"		// ZXDoc API的通信接口定义
#include "ZXDocCommon.h"	// ZXDoc API的公共定义
#include "stdint.h"			// 标准整数类型定义，如 uint32_t
#include "stdio.h"			// 标准输入输出，用于printf等
#include <windows.h>		// 包含Windows特定函数，例如 Sleep()

// =========================================================================
// ZXDoc API 接口封装函数
//
// 这些函数是对底层ZXDoc库接口的直接封装，用于简化调用。
// =========================================================================

/**
 * @brief 创建ZXDoc实例。
 * @return 返回新创建的实例句柄。如果创建失败，返回 ZXDOC_INVALID_HANDLE。
 */
	ZXDocHandle CANAPI_Create();

	/**
	 * @brief 释放ZXDoc实例。
	 * @param[in] ZXDocHandle 实例的句柄。
	 * @return 错误码。成功返回ZXDOC_E_OK，失败则返回对应的错误码值。
	 */
	ZXDocErrorCode CANAPI_Free(ZXDocHandle ZXDocHandle);

	/**
	 * @brief 设置ZXDoc服务器的名称或IP地址。
	 * @param[in] handle 实例的句柄。
	 * @param[in] serverName 服务器的名称或IP地址。
	 * @return 错误码。成功返回ZXDOC_E_OK，失败则返回对应的错误码值。
	 */
	ZXDocErrorCode CANAPI_SetServer(ZXDocHandle handle, const char* serverName);

	/**
	 * @brief 连接到ZXDoc服务器。
	 * @param[in] handle 实例的句柄。
	 * @return 错误码。成功返回ZXDOC_E_OK，失败则返回对应的错误码值。
	 */
	ZXDocErrorCode CANAPI_Connect(ZXDocHandle handle);

	/**
	 * @brief 断开与ZXDoc服务器的连接。
	 * @param[in] handle 实例的句柄。
	 * @return 错误码。成功返回ZXDOC_E_OK，失败则返回对应的错误码值。
	 */
	ZXDocErrorCode CANAPI_Disconnect(ZXDocHandle handle);

	/**
	 * @brief 设置数据接收回调函数。
	 * @param[in] handle 实例的句柄。
	 * @param[in] func 指向回调函数的指针，用于处理接收到的数据。
	 * @param[in] context 传递给回调函数的上下文参数。
	 * @return 错误码。成功返回ZXDOC_E_OK，失败则返回对应的错误码值。
	 */
	ZXDocErrorCode CANAPI_Chnl_SetDataSinkCallback(ZXDocHandle handle, ZXDoc_OnDataSinkFunc func, void* context);

	/**
	 * @brief 启动测量，开始数据流。
	 * @param[in] handle 实例的句柄。
	 * @return 错误码。成功返回ZXDOC_E_OK，失败则返回对应的错误码值。
	 */
	ZXDocErrorCode CANAPI_Meas_Start(ZXDocHandle handle);

	/**
	 * @brief 停止测量，停止数据流。
	 * @param[in] handle 实例的句柄。
	 * @return 错误码。成功返回ZXDOC_E_OK，失败则返回对应的错误码值。
	 */
	ZXDocErrorCode CANAPI_Meas_Stop(ZXDocHandle handle);

	/**
	 * @brief 发送CANFD报文数据。
	 * @param[in] handle 实例的句柄。
	 * @param[in] datas 指向要发送的报文数据的指针数组。
	 * @param[in,out] count 报文数量。入参值是待发送数量，调用成功后会更新为实际成功发送的数量。
	 * @return 错误码。成功返回ZXDOC_E_OK，失败则返回对应的错误码值。
	 */
	ZXDocErrorCode CANAPI_Chnl_Transmit(ZXDocHandle handle, const ZXDoc_RawData* const* datas, uint32_t* count);

	// =========================================================================
	// 典型运行步骤函数
	//
	// 这些函数定义了使用该API的典型工作流程。
	// =========================================================================

	/**
	 * @brief 步骤1：初始化API接口。
	 * @param[in] CANAPI_handle 实例句柄的指针。
	 * @return 创建成功的实例句柄，失败则返回 -1。
	 */
	ZXDocHandle CANAPI_Init(ZXDocHandle CANAPI_handle);

	/**
	 * @brief 步骤2：配置服务器地址并连接。
	 * @param[in] handle 实例句柄。
	 */
	void CANAPI_ConfigAndConnect(ZXDocHandle handle);

	/**
	 * @brief 步骤3：获取并打印当前可用的通道列表。
	 * @param[in] handle 实例句柄。
	 */
	void CANAPI_PrintChannels(ZXDocHandle handle);

	/**
	 * @brief 步骤4：设置数据收发回调函数。
	 * @param[in] handle 实例句柄。
	 */
	void CANAPI_SetDataSinkCallback(ZXDocHandle handle);

	/**
	 * @brief 步骤5：启动测量。
	 * @param[in] handle 实例句柄。
	 */
	void CANAPI_StartMeas(ZXDocHandle handle);

	/**
	 * @brief 步骤6：进入主循环，等待数据传输。
	 * @param[in] handle 实例句柄。
	 */
	void CANAPI_MainLoop(ZXDocHandle handle);

	/**
	 * @brief 步骤7：停止测量。
	 * @param[in] handle 实例句柄。
	 */
	void CANAPI_StopMeas(ZXDocHandle handle);

	/**
	 * @brief 步骤8：断开连接。
	 * @param[in] handle 实例句柄。
	 */
	void CANAPI_Disconnect_(ZXDocHandle handle);

	/**
	 * @brief 步骤9：释放实例。
	 * @param[in] handle 实例句柄。
	 */
	void CANAPI_Free_(ZXDocHandle handle);

	// =========================================================================
	// 特殊函数（回调和辅助）
	// =========================================================================

	/**
	 * @brief 数据接收回调函数，用于处理接收到的报文并打印到控制台。
	 * @param[in] datas 接收到的报文数据指针数组。
	 * @param[in] count 接收到的报文数量。
	 * @param[in] context 回调上下文参数。
	 */
	void ZXDOC_API on_data_received(const ZXDoc_RawData* const* datas, uint32_t count, void* context);

	/**
	 * @brief 统一的错误检查函数。如果API调用失败，将打印错误信息并退出程序。
	 * @param[in] handle 实例句柄。
	 * @param[in] err API调用的返回值。
	 * @param[in] message 发生错误时要显示的自定义消息。
	 */
	void check_error(ZXDocHandle handle, ZXDocErrorCode err, const char* message);

	/**
	 * @brief 构造并发送一个CAN/CANFD报文。
	 * @param[in] handle 有效的实例句柄。
	 * @param[in] channel 要发送的目标通道号。
	 * @param[in] can_id 报文的CAN ID。
	 * @param[in] payload 指向要发送数据的指针。
	 * @param[in] len 要发送数据的长度。
	 */
	void send_canfd_message(ZXDocHandle handle, uint8_t channel, uint32_t can_id, const uint8_t* payload, uint32_t len);


#ifdef __cplusplus
}
#endif

#endif // CANAPI_INTERFACE_H
