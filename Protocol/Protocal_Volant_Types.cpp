///*
// * Protocal_Volant_Types.c
// *
// *  Created on: 2024Äê12ÔÂ6ÈÕ
// *      Author: sz-p1159
// */
//
//#include "Protocal_Volant_Types.h"
//#include "MotParm_VOLANT_PHASE12.h"
//
//#define CONCAT(a, b, c, d) a "_" b "_" c "_" d
//#define CONCAT_EXPAND(a, b, c, d) CONCAT(a, b, c, d)
//
//const uint32 SantrollSoftwareVersion __attribute__((section(".Santroll_software_version")))	= SANTROLLVER;
//const uint8 Volant_SW_VERSION[15] __attribute__((section(".Volant_software_version"))) = \
//CONCAT_EXPAND(VOLANT_SW_VERSION_AVIATIONSW, VOLANT_SW_VERSION_POWERMOTOR,VOLANT_SW_VERSION_VOLANTVER, VOLANT_SW_VERSION_INTERNALVER);
//
//uint8 CRC_Length[16] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 12, 16, 20, 24, 32, 48, 64};
//
//CanVolantData_t CanVolantData								=
//				{
//						.McuC								= 0,
//						.IsMasterMCU						= 0,
//						.LocNum								= 0,
//						.SoftwareVersion					= 0,
//						.McuID								= 0,
//						.LocID								= 0,
//						.IdOffset							= 0,
//						.HandshakeCnt						= 0,
//						.ArbitrateNum						= 0,
//						.ArbitrateFlag						= 0,
//						.ArbitrateFault						= 0,
//						.NVM_SendFlag						= 0,
//						.NVM_SendNum						= 0,
//						.NVM_BlockNum						= 0,
//						.InjectSlowFaultFlag				= 0,
//						.InjectSlowFaultState				= 0,
//						.InjectFastFaultFlag				= 0,
//						.InjectFastFaultState				= 0,
//						.Heart								= 0,
//						.PFCC_PrimaryChannelNum				= 0xFF,
//#if SPEED_PI_SUBLEVEL_MODE
//						.CAN_Kp								= KP_SPDM1,
//						.CAN_Ki								= KI_SPDM1,
//#else
//						.CAN_Kp								= KP_SPDM0,
//						.CAN_Ki								= KI_SPDM0,
//#endif
//						.CanVolantArbitrateData				=
//						{
//							.McuBit							= 0,
//							.MasterSlaveBit					= 0,
//							.LocationBit					= 0,
//							.HandshakeBit					= 0,
//							.SoftwareVersion				= 0,
//							.McuBitFbk						= 0,
//							.MasterSlaveBitFbk				= 0,
//							.LocationBitFbk					= 0,
//							.HandshakeBitFbk				= 0,
//							.SoftwareVersionFbk				= 0,
//							.RollingCounterFbk				= 0,
//						},
//						.CanVolantModuleData_1				=
//						{
//							.MsgAB_Flag						= 0,
//							.EXT_RollingCounter_N			= 0,
//							.EXT_RollingCounter_F			= 0,
//							.INT_RollingCounter_C			= 0,
//							.INT_RollingCounter_S			= 0,
//							.EXT_IsPrimaryModule			= 0,
//							.INT_IsPrimaryModule			= 0,
//							.EXT_RollingCounterFbk			= 0,
//							.INT_RollingCounter_Ctrl_Fbk	= 0,
//							.INT_RollingCounter_State_Fbk	= 0,
//							.EXT_CRC_PFCC1_Fault			= 0,
//							.EXT_CRC_PFCC2_Fault			= 0,
//							.EXT_CRC_PFCC3_Fault			= 0,
//							.INT_CRC_Ctrl_Fault				= 0,
//							.INT_CRC_State_Fault			= 0,
//						},
//						.CanVolantModuleData_2				=
//						{
//							.MsgAB_Flag	= 0,
//							.EXT_RollingCounter_N			= 0,
//							.EXT_RollingCounter_F			= 0,
//							.INT_RollingCounter_C			= 0,
//							.INT_RollingCounter_S			= 0,
//							.EXT_IsPrimaryModule			= 0,
//							.INT_IsPrimaryModule			= 0,
//							.EXT_RollingCounterFbk			= 0,
//							.INT_RollingCounter_Ctrl_Fbk	= 0,
//							.INT_RollingCounter_State_Fbk	= 0,
//							.EXT_CRC_PFCC1_Fault			= 0,
//							.EXT_CRC_PFCC2_Fault			= 0,
//							.EXT_CRC_PFCC3_Fault			= 0,
//							.INT_CRC_Ctrl_Fault				= 0,
//							.INT_CRC_State_Fault			= 0,
//							.PFCC_PrimaryChannelAvailable	= 0,
//						},
//						.CanDebugData						=
//						{
//							.FunctionRequest				= 0,
//							.SecurityKey					= 0,
//							.MCU_LocNum						= 0,
//							.MCU_AOrB						= 0,
//							.MCUA_DebugMsgEnable			= 0,
//							.MCUB_DebugMsgEnable			= 0,
//							.SilenceAll						= 0,
//							.NVM_Block_Num					= 0,
//							.Spd_Kp							= 0,
//							.Spd_Ki							= 0,
//							.ElecZeroComp					= 0,
//							.SwapEncoderDir					= 0,
//							.SwapPhase						= 0,
//							.SlpTheta						= 0,
//						},
//				};
