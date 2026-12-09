/*
 * ADC_Program.c
 *
 *  Created on: Oct 2, 2026
 *      Author: Developer
 */


#include "ADC_Interface.h"

static void (*GlobalAdcCallBack)(void) = NULL;

void ADC_Init(void)
{
	/*Configuration ADMUX
	 * 	voltage reference selection
	 * 	adjust result (right or left)*/
	ADMUX_Reg=Adc_VrefSelection|Adc_AdjustSelection;
	/*Configuration ADCSRA
	 * 	ADC Enable
	 * 	Mode select
	 * 	Interrupt state
	 * 	Division factor*/
	ADCSRA_Reg=Adc_InitialState|
			   Adc_ModeSelect|
			   Adc_InterruptState|
			   Adc_DivisionFactorSelection;
	/*configuration SFIOR
	 *	select auto trigger source 	*/
#if Adc_ModeSelect==Adc_AutoMode
	SFIOR_Reg=(SFIOR_Reg&~Adc_TriggerSourceMask)|Adc_TriggerSource;
#endif
}

void ADC_Enable(void)
{
	ADCSRA_Reg =(ADCSRA_Reg&~((1<<ADIF)|(1<<ADSC)))  /*clears the start conversion and don't effect on flag*/
			|(1<<ADEN);                              /*enable*/
}
void ADC_Disable(void)
{
	ADCSRA_Reg = (ADCSRA_Reg&~((1<<ADIF)|(1<<ADSC)))  /*clears the start conversion and don't effect on flag*/
			& ~(1<<ADEN);                             /*disable*/
}


ADC_Status_t  ADC_SelectChannel(uint8_t channel)
{
	if(channel > Adc_SingelEndedChannel7)      /* 8..31 would select differential/gain inputs */
		{
			return ADC_INVALID_CHANNEL;
		}
	/*Bit MUX0 to MUX4 in ADMUX Reg
	 	 reg=(reg&~Mask)|value*/
	ADMUX_Reg=(ADMUX_Reg&~Adc_ChannelMask)|(channel&Adc_ChannelMask);

	return ADC_OK;
}

void ADC_StartConversion(void)
{
	ADCSRA_Reg=(ADCSRA_Reg&~((1<<ADIF)|(1<<ADSC)))
			|(1<<ADSC);
}

uint8_t ADC_IsBusy(void)
{
	return (uint8_t)(ReadBit(ADCSRA_Reg,ADSC));
}

uint16_t ADC_ReadResult(void)
{
	return ADCData_Reg;
}

uint8_t ADC_ReadResult8(void)
{
#if Adc_AdjustSelection == Adc_RightAdjust
	return (uint8_t)(ADCData_Reg >> 2);
#else
	return (uint8_t)(ADCData_Reg >> 8);
#endif
}



uint16_t ADC_GetDigitalVolt(uint8_t channel,uint32_t MaxTimeOut)
{
	uint32_t LocalTimeOut=0;
	uint16_t ADC_Result=Adc_TimeOutError;
	if(ADC_SelectChannel(channel) == ADC_OK)
	{
		ADC_StartConversion();
		/* ADSC is cleared by hardware when the conversion ends */
		while(((ReadBit(ADCSRA_Reg,ADSC))!= 0)&&(LocalTimeOut<MaxTimeOut))
		{
			LocalTimeOut++;
		}
		if((ReadBit(ADCSRA_Reg,ADSC))==0)
		{
			ADC_Result=ADCData_Reg;
			ADCSRA_Reg=(ADCSRA_Reg&~((1<<ADIF)|(1<<ADSC)))
					|(1<<ADIF);   /* clear flag (write one) */
		}
	}
	return ADC_Result;
}

void ADC_SetCallBack(void (*PF)(void))
{
	GlobalAdcCallBack=PF;
}

void ADC_InterruptEnable(void)
{
	ADCSRA_Reg=(ADCSRA_Reg&~((1<<ADIF)|(1<<ADSC)))
			|(1<<ADIE)|(1<<ADIF);   /* ADIF=1 clears a stale flag */
}

void ADC_InterruptDisable(void)
{
	ADCSRA_Reg=(ADCSRA_Reg&~((1<<ADIF)|(1<<ADSC)))
			&~(1<<ADIE);
}

void __vector_16(void) __attribute__((signal));      /* ADC conversion complete */
void __vector_16(void)
{
	if(GlobalAdcCallBack != NULL)
	{
		GlobalAdcCallBack();
	}
}





