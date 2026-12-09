/*
 * ADC_Config.h
 *
 *  Created on: Oct 2, 2026
 *      Author: Developer
 */

#ifndef MCAL_ADC_ADC_CONFIG_H_
#define MCAL_ADC_ADC_CONFIG_H_

#include "ADC_Private.h"

#define Adc_InitialState     			Adc_Enable

#define Adc_VrefSelection    			Adc_Avcc

#define Adc_VrefValue_mV      			5000UL

#define Adc_DivisionFactorSelection    	Adc_DivisionFactor8

#define Adc_AdjustSelection    			Adc_RightAdjust

#define Adc_ModeSelect    				Adc_SingleMode

#define Adc_InterruptState           Adc_InterruptDisable

#if Adc_ModeSelect == Adc_AutoMode
#define Adc_TriggerSource    			Adc_FreeRunning

#endif

#define Adc_InterruptState    			Adc_InterruptDisable



#endif /* MCAL_ADC_ADC_CONFIG_H_ */
