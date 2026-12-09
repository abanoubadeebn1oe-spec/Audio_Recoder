/*
 * MIC_Interface.h
 *
 *  Created on: Dec 6, 2026
 *      Author: Abanob
 */

#ifndef HAL_MIC_MIC_INTERFACE_H_
#define HAL_MIC_MIC_INTERFACE_H_

#include <stdint.h>
#include "../../Common/Definition.h"
#include "../../Mcal/DIO/DIO_Interface.h"
#include "../../Mcal/ADC/ADC_Interface.h"
#include "../../Mcal/Timer0/T0_Interface.h"
#include "MIC_Config.h"

void     MIC_Init();
void     MIC_SetSampleCallBack(void (*PF)(uint8_t Sample));  /* runs in ISR context: keep it short */
void     MIC_Start();
void     MIC_Stop();                 /* one last sample may still arrive */
uint8_t  MIC_SetSampleRate(uint16_t Hz); /* stopped only; returns 1 on success */
uint8_t  MIC_ReadBlocking();         /* for tests, only while the MIC is stopped */
uint16_t MIC_GetMissedSamples();     /* ticks that found the ADC still busy */


#endif /* HAL_MIC_MIC_INTERFACE_H_ */
