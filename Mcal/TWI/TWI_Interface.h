/*
 * TWI_Interface.h
 *
 *  Created on: Nov 27, 2026
 *      Author: Abanob
 */

#ifndef MCAL_TWI_TWI_INTERFACE_H_
#define MCAL_TWI_TWI_INTERFACE_H_

#include <stdint.h>
#include "../../Common/BitMath.h"
#include "../../Common/Definition.h"
#include "../../Common/StdTypes.h"

#include "../Atmega32Registers.h"

#include "TWI_Config.h"
#include "TWI_Private.h"

/*Master Mode */
void TWI_InitMaster(void);
uint8_t Master_SendStart(void);
uint8_t Master_SendRepeatStart(void);
uint8_t Master_SendSLA_W(uint8_t SlaveAddress);
uint8_t Master_SendSLA_R(uint8_t SlaveAddress);
uint8_t Master_SendDataByte(uint8_t Data);
uint8_t Master_ReceiveDataByte(uint8_t *Data);
void TWI_SendStop(void);
/*Slave Mode */
void TWI_InitSlave(void);
uint8_t TWI_SlaveListen(uint8_t StatusCode);
uint8_t Slave_SendDataByte(uint8_t Data);
uint8_t Slave_ReceiveDataByte(uint8_t *Data);

#endif /* MCAL_TWI_TWI_INTERFACE_H_ */
