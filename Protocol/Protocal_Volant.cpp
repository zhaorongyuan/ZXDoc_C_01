#include "main.h"
#include "Protocal_Volant.h"

// 宏定义用于数据解析，目前被注释。如果启用，可以用于从CAN数据中解析出具体值。
//#define CAN_DATA_ANSYS(Data, Type, Offset, Factor)		((((Type)Data) / Factor) - Offset)

/**
 * @brief 根据控制参数生成CANFD报文数据结构体
 *
 * 此函数接收一个包含当前控制参数的结构体，并根据电机编号（MotorNum）
 * 将参数映射并填充到对应的CANFD报文数据结构中。
 *
 * @param ctrl_current 包含当前控制信息的结构体。
 * @return CANFD_EXT_RX1_OBJ 填充好的CANFD报文数据结构体。
 */
CANFD_EXT_RX1_OBJ PFCCx_CtrlMsg_MCU(Ctrl_current ctrl_current)
{
	CANFD_EXT_RX1_OBJ pCanFrame;
	// 使用memset将整个报文数据结构体清零，确保所有位都被初始化。
	memset(&pCanFrame, 0, sizeof(pCanFrame));
	Ctrl_current PFCCx_ctrl_current = ctrl_current;

	// 填充共享的报文头信息
	pCanFrame.Data.PFCC_DisplayHVState = PFCCx_ctrl_current.PFCC_DisplayHVState;
	pCanFrame.Data.PFCC_HiVltgSW = PFCCx_ctrl_current.PFCC_HiVltgSW;
	pCanFrame.Data.PFCC_IsPrimaryChannel = PFCCx_ctrl_current.PFCC_IsPrimaryChannel;

	// 根据电机编号（MotorNum）填充对应的报文数据字段
	switch (PFCCx_ctrl_current.MotorNum)
	{
	case 1:
		pCanFrame.Data.PFCC_ReqMCU1WorkMod = PFCCx_ctrl_current.PFCC_ReqMCUWorkMod;
		pCanFrame.Data.PFCC_ReqMCU1SpdCtrl_H = (PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl >> 8) & 0xFF;
		pCanFrame.Data.PFCC_ReqMCU1SpdCtrl_L = PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl & 0xFF;
		break;
	case 2:
		pCanFrame.Data.PFCC_ReqMCU2WorkMod = PFCCx_ctrl_current.PFCC_ReqMCUWorkMod;
		pCanFrame.Data.PFCC_ReqMCU2SpdCtrl_H = (PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl >> 8) & 0xFF;
		pCanFrame.Data.PFCC_ReqMCU2SpdCtrl_L = PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl & 0xFF;
		break;
	case 3:
		pCanFrame.Data.PFCC_ReqMCU3WorkMod = PFCCx_ctrl_current.PFCC_ReqMCUWorkMod;
		pCanFrame.Data.PFCC_ReqMCU3SpdCtrl_H = (PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl >> 8) & 0xFF;
		pCanFrame.Data.PFCC_ReqMCU3SpdCtrl_L = PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl & 0xFF;
		break;
	case 4:
		pCanFrame.Data.PFCC_ReqMCU4WorkMod = PFCCx_ctrl_current.PFCC_ReqMCUWorkMod;
		pCanFrame.Data.PFCC_ReqMCU4SpdCtrl_H = (PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl >> 8) & 0xFF;
		pCanFrame.Data.PFCC_ReqMCU4SpdCtrl_L = PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl & 0xFF;
		break;
	case 5:
		pCanFrame.Data.PFCC_ReqMCU5WorkMod = PFCCx_ctrl_current.PFCC_ReqMCUWorkMod;
		pCanFrame.Data.PFCC_ReqMCU5SpdCtrl_H = (PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl >> 8) & 0xFF;
		pCanFrame.Data.PFCC_ReqMCU5SpdCtrl_L = PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl & 0xFF;
		break;
	case 6:
		pCanFrame.Data.PFCC_ReqMCU6WorkMod = PFCCx_ctrl_current.PFCC_ReqMCUWorkMod;
		pCanFrame.Data.PFCC_ReqMCU6SpdCtrl_H = (PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl >> 8) & 0xFF;
		pCanFrame.Data.PFCC_ReqMCU6SpdCtrl_L = PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl & 0xFF;
		break;
	case 7:
		pCanFrame.Data.PFCC_ReqMCU7WorkMod = PFCCx_ctrl_current.PFCC_ReqMCUWorkMod;
		pCanFrame.Data.PFCC_ReqMCU7SpdCtrl_H = (PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl >> 8) & 0xFF;
		pCanFrame.Data.PFCC_ReqMCU7SpdCtrl_L = PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl & 0xFF;
		break;
	case 8:
		pCanFrame.Data.PFCC_ReqMCU8WorkMod = PFCCx_ctrl_current.PFCC_ReqMCUWorkMod;
		pCanFrame.Data.PFCC_ReqMCU8SpdCtrl_H = (PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl >> 8) & 0xFF;
		pCanFrame.Data.PFCC_ReqMCU8SpdCtrl_L = PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl & 0xFF;
		break;
	case 9:
		pCanFrame.Data.PFCC_ReqMCU9WorkMod = PFCCx_ctrl_current.PFCC_ReqMCUWorkMod;
		pCanFrame.Data.PFCC_ReqMCU9SpdCtrl_H = (PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl >> 8) & 0xFF;
		pCanFrame.Data.PFCC_ReqMCU9SpdCtrl_L = PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl & 0xFF;
		break;
	case 10:
		pCanFrame.Data.PFCC_ReqMCU10WorkMod = PFCCx_ctrl_current.PFCC_ReqMCUWorkMod;
		pCanFrame.Data.PFCC_ReqMCU10SpdCtrl_H = (PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl >> 8) & 0xFF;
		pCanFrame.Data.PFCC_ReqMCU10SpdCtrl_L = PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl & 0xFF;
		break;
	case 11:
		pCanFrame.Data.PFCC_ReqMCU11WorkMod = PFCCx_ctrl_current.PFCC_ReqMCUWorkMod;
		pCanFrame.Data.PFCC_ReqMCU11SpdCtrl_H = (PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl >> 8) & 0xFF;
		pCanFrame.Data.PFCC_ReqMCU11SpdCtrl_L = PFCCx_ctrl_current.PFCC_ReqMCUSpdCtrl & 0xFF;
		break;
	default:
		break;
	}

	return pCanFrame;
}
