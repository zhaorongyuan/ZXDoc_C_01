#ifndef PROTOCOL_VOLANT_H_
#define PROTOCOL_VOLANT_H_

// =========================================================================
// CAN报文协议数据结构定义
//
// 此文件定义了用于GUI和CAN通信之间数据转换的C语言结构体和联合体。
// 包括从GUI发送的控制参数，以及符合CANFD报文格式的原始数据结构。
// =========================================================================

#include "Platform_Types.h"

// -------------------------------------------------------------------------
// 结构体和联合体定义
// -------------------------------------------------------------------------

/**
 * @brief GUI控制参数结构体
 *
 * 该结构体用于暂存从上位机GUI界面获取的各种控制参数，
 * 是CAN报文生成函数的输入。
 */
struct Ctrl_current
{
	uint32_t can_id;                  // CAN报文ID
	int MotorNum;                     // 电机编号 (1-11)
	int PFCC_x;                       // 控制源编号
	int PFCC_IsPrimaryChannel;        // 主控通道状态
	int PFCC_HiVltgSW;				  // 整机下高压指令
	int PFCC_DisplayHVState;          // 高压状态显示
	int PFCC_ReqMCUWorkMod;           // 工作模式请求
	int PFCC_ReqMCUSpdCtrl;           // 转速控制请求值
	bool isSending;                   // 报文发送状态
};

/**
 * @brief CANFD报文数据结构体
 *
 * 这是一个联合体，提供两种方式来访问同一块32字节的内存：
 * 1. 作为一个原始的64位数组（ALL），便于直接操作原始字节流。
 * 2. 作为一个带有位字段的结构体（Data），便于按协议规范访问特定字段。
 */
typedef union
{
	uint64 ALL[4];

	struct
	{
		// ----------------------------- 报文通用信息 (ALL[0]) -----------------------------
		// Byte0
		uint8 PFCC_IsPrimaryChannel :	1;    // 主控通道 (0:非主控, 1:主控)
		uint8 Rsvd_Byte0_Bit1_3 :		3;    // 保留位
		uint8 PFCC_HiVltgSW :			2;    // 整机下高压指令 (0:unknow , 1:High Voltage Switch Off , 2 : High Voltage Switch On)
		
		uint8 PFCC_DisplayHVState :		2;    // 高压状态 (0:未知, 1:不可用, 2:可用, 3:可用但电池丢包)
		// Byte1
		uint8 PFCC_CmdCommunicationConfirm_H : 8;  // 通信确认命令高8位
		// Byte2
		uint8 PFCC_CmdCommunicationConfirm_L : 8;  // 通信确认命令低8位

		// ----------------------------- MCU1-11 控制数据 -----------------------------
		// Byte3-4: MCU1
		uint8 PFCC_ReqMCU1SpdCtrl_H :	5;    // MCU1转速请求高5位
		uint8 PFCC_ReqMCU1WorkMod :		3;      // MCU1工作模式请求
		uint8 PFCC_ReqMCU1SpdCtrl_L :	8;    // MCU1转速请求低8位

		// Byte5-6: MCU2
		uint8 PFCC_ReqMCU2SpdCtrl_H :	5;
		uint8 PFCC_ReqMCU2WorkMod :		3;
		uint8 PFCC_ReqMCU2SpdCtrl_L :	8;

		// Byte7-8: MCU3
		uint8 PFCC_ReqMCU3SpdCtrl_H :	5;
		uint8 PFCC_ReqMCU3WorkMod :		3;
		uint8 PFCC_ReqMCU3SpdCtrl_L :	8;

		// Byte9-10: MCU4
		uint8 PFCC_ReqMCU4SpdCtrl_H :	5;
		uint8 PFCC_ReqMCU4WorkMod :		3;
		uint8 PFCC_ReqMCU4SpdCtrl_L :	8;

		// Byte11-12: MCU5
		uint8 PFCC_ReqMCU5SpdCtrl_H :	5;
		uint8 PFCC_ReqMCU5WorkMod :		3;
		uint8 PFCC_ReqMCU5SpdCtrl_L :	8;

		// Byte13-14: MCU6
		uint8 PFCC_ReqMCU6SpdCtrl_H :	5;
		uint8 PFCC_ReqMCU6WorkMod :		3;
		uint8 PFCC_ReqMCU6SpdCtrl_L :	8;

		// Byte15-16: MCU7
		uint8 PFCC_ReqMCU7SpdCtrl_H :	5;
		uint8 PFCC_ReqMCU7WorkMod :		3;
		uint8 PFCC_ReqMCU7SpdCtrl_L :	8;

		// Byte17-18: MCU8
		uint8 PFCC_ReqMCU8SpdCtrl_H :	5;
		uint8 PFCC_ReqMCU8WorkMod :		3;
		uint8 PFCC_ReqMCU8SpdCtrl_L :	8;

		// Byte19-20: MCU9
		uint8 PFCC_ReqMCU9SpdCtrl_H :	5;
		uint8 PFCC_ReqMCU9WorkMod :		3;
		uint8 PFCC_ReqMCU9SpdCtrl_L :	8;

		// Byte21-22: MCU10
		uint8 PFCC_ReqMCU10SpdCtrl_H :	5;
		uint8 PFCC_ReqMCU10WorkMod :	3;
		uint8 PFCC_ReqMCU10SpdCtrl_L :	8;

		// Byte23-24: MCU11
		uint8 PFCC_ReqMCU11SpdCtrl_H :	5;
		uint8 PFCC_ReqMCU11WorkMod :	3;
		uint8 PFCC_ReqMCU11SpdCtrl_L :	8;

		// ----------------------------- 报文尾部信息 -----------------------------
		// Byte25-28
		uint8 Rsvd_Byte25 :				8;  // 保留字节
		uint8 Rsvd_Byte26 :				8;
		uint8 Rsvd_Byte27 :				8;
		uint8 Rsvd_Byte28 :				8;
		// Byte29
		uint8 RollingCounter :			8;   // 滚动计数器
		// Byte30
		uint8 CRC_H :					8;    // CRC校验高8位
		// Byte31
		uint8 CRC_L :					8;    // CRC校验低8位
	}Data;
}CANFD_EXT_RX1_OBJ;

// -------------------------------------------------------------------------
// 函数原型
// -------------------------------------------------------------------------

/**
 * @brief CANFD报文生成函数原型
 *
 * 根据GUI控制参数生成CANFD报文数据。
 * @param ctrl_current 包含当前控制信息的结构体。
 * @return CANFD_EXT_RX1_OBJ 填充好的CANFD报文数据结构体。
 */
CANFD_EXT_RX1_OBJ PFCCx_CtrlMsg_MCU(Ctrl_current ctrl_current);


#endif /* PROTOCOL_VOLANT_H_ */
