/*
 * ADC_Interface.h
 *
 *  Created on: Oct 2, 2026
 *      Author: Developer
 */

#ifndef MCAL_ADC_ADC_INTERFACE_H_
#define MCAL_ADC_ADC_INTERFACE_H_

#include <stdint.h>
#include "../../Common/BitMath.h"
#include "../../Common/Definition.h"
#include "../../Common/StdTypes.h"

#include "../Atmega32Registers.h"
#include "ADC_Private.h"
#include "ADC_Config.h"

void ADC_Init(void);
void         ADC_Enable(void);
void         ADC_Disable(void);
ADC_Status_t ADC_SelectChannel(uint8_t channel);

/*bolling*/
uint16_t ADC_GetDigitalVolt(uint8_t channel,uint32_t MaxTimeOut);

/* Non-blocking / interrupt driven */
void         ADC_StartConversion(void);
uint8_t      ADC_IsBusy(void);
uint16_t     ADC_ReadResult(void);      /* 10-bit */
uint8_t      ADC_ReadResult8(void);     /* top 8 bits */
void         ADC_SetCallBack(void (*PF)(void));   /* call while interrupt is disabled */
void         ADC_InterruptEnable(void);
void         ADC_InterruptDisable(void);

#endif /* MCAL_ADC_ADC_INTERFACE_H_ */
