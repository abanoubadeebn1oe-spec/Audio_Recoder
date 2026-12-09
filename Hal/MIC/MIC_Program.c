/*
 * MIC_Program.c
 *
 *  Created on: Dec 6, 2026
 *      Author: Abanob
 */


#include "MIC_Interface.h"

static void (*MicSampleCB)(uint8_t) = NULL;
static volatile uint16_t MicMissed = 0;

static void Mic_OnTick(void)             /* T0 ISR context */
{
	if(ADC_IsBusy())
	{
		MicMissed++;                     /* previous conversion not finished */
	}
	else
	{
		ADC_StartConversion();
	}
}

static void Mic_OnConversionDone(void)   /* ADC ISR context */
{
	if(MicSampleCB != NULL)
	{
		MicSampleCB(ADC_ReadResult8());
	}
}

void MIC_Init(void)
{
	DIO_DirectionSetForPin(DIO_GroupA, Mic_Pin, DIO_Input);          /* ADCn = PAn */
	DIO_InternalPullUpControlForPin(DIO_GroupA,  Mic_Pin, Disable);

	ADC_Init();
	ADC_SelectChannel(Mic_AdcChannel);
	(void)ADC_GetDigitalVolt(Mic_AdcChannel, 50000UL);   /* first conversion after enable is slow: discard */
	ADC_SetCallBack(Mic_OnConversionDone);

	T0_CTCInit();
	T0_CTCSetFrequencyHz(Mic_SampleRateHz);
	T0_CTCCallBack(Mic_OnTick);
}

void MIC_SetSampleCallBack(void (*PF)(uint8_t Sample))
{
	MicSampleCB = PF;
}

void MIC_Start(void)
{
	while(ADC_IsBusy());
	MicMissed = 0;
	ADC_InterruptEnable();
	T0_CTCStart();
}

void MIC_Stop(void)
{
	T0_Disable();
	while(ADC_IsBusy());                 /* let an in-flight conversion finish */
	ADC_InterruptDisable();
}

uint8_t MIC_SetSampleRate(uint16_t Hz)
{
	return (T0_CTCSetFrequencyHz(Hz) == T0_OK);
}

uint8_t MIC_ReadBlocking(void)
{
	uint16_t Value = ADC_GetDigitalVolt(Mic_AdcChannel, 50000UL);
	return (Value == Adc_TimeOutError) ? 0 : (uint8_t)(Value >> 2);
}

uint16_t MIC_GetMissedSamples(void)
{
	return MicMissed;
}
