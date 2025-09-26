/*
 * ARINC825.h
 *
 *  Created on: 2025Äê3ÔÂ13ÈÕ
 *      Author: sz-p1159
 */

#ifndef SW_CONFIG_CRC_ARINC825_H_
#define SW_CONFIG_CRC_ARINC825_H_
#include <stdio.h>
// #include <stdint.h>
#include <stdbool.h>
#include "Platform_Types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern uint16 calcA825CRC(uint32 canId,  uint8 dataLen, const uint8 *pData);

extern bool checkA825CRC(uint32 canId, uint8 dataLen, const uint8 *pData);

extern void setA825CRC(uint32 canId, uint8 dataLen, uint8 *pData);

#ifdef __cplusplus
}
#endif


#endif /* SW_CONFIG_CRC_ARINC825_H_ */
