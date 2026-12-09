/*
 * T0_Interface.h
 *
 *  Created on: Oct 8, 2026
 *      Author: Developer
 */

#ifndef MCAL_TIMER0_T0_INTERFACE_H_
#define MCAL_TIMER0_T0_INTERFACE_H_

#include <stdint.h>
#include "../../Common/BitMath.h"
#include "../../Common/Definition.h"
#include "../Atmega32Registers.h"

#include "T0_Private.h"
#include "T0_Config.h"


void T0_ClockSelect(uint8_t ClockSelect);
void T0_Disable();
void T0_InterruptControl(uint8_t InterruptState);

/*Normal*/
void T0_NormalInit();
void T0_SetPreload(uint8_t PreloadValue);
void T0_NormalCallBack(void(*PF)(void));

/*CTC*/
void T0_CTCInit();
void T0_CTCStart(void);
void T0_CTCCallBack(void(*PF)(void));
void T0_SetCompareValue(uint8_t CompareValue);
T0_Status_t T0_CTCSetFrequencyHz(uint16_t FrequencyHz);


/*PWM*/
void T0_PWMInit();
void T0_SetDutyCycle(uint8_t DutyCycle);

#endif /* MCAL_TIMER0_T0_INTERFACE_H_ */
