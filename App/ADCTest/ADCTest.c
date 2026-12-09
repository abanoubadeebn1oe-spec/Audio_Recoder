/*
 * ADCTest.c
 *
 *  Created on: Oct 4, 2026
 *      Author: Developer
 */


#include "../../Mcal/ADC/ADC_Interface.h"
#include "../../Hal/LCD/LCD_Interface.h"

void ADCTest_Init()
{
	ADC_Init();
	LCD_Init();
	DIO_DirectionSetForPin(DIO_GroupA, DIO_Pin0, DIO_Input);
	DIO_DirectionSetForPin(DIO_GroupA, DIO_Pin1, DIO_Input);

	LCD_MoveTo(0,0);
	LCD_WriteString((uint8_t*)"ADC0 Val:");
	LCD_MoveTo(1,0);
	LCD_WriteString((uint8_t*)"ADC1 Val:");
}
void ADCTest_Run()
{
	uint16_t ADC0DigitalVolt=0;
	uint16_t ADC1DigitalVolt=0;

	uint16_t ADC0AnalogVolt=0;
	uint16_t ADC1AnalogVolt=0;

	ADC0DigitalVolt=ADC_GetDigitalVolt(Adc_SingelEndedChannel0, 50000UL);
	LCD_MoveTo(Lcd_Line1,10);
	if(ADC0DigitalVolt==Adc_TimeOutError)
	{
		LCD_WriteString((uint8_t*)"Error!");
	}
	else
	{
		ADC0AnalogVolt=((uint32_t)ADC0DigitalVolt*5000UL)/1024UL;
		LCD_WriteNumber(ADC0AnalogVolt);
		LCD_WriteString((uint8_t*)"     ");
	}


	ADC1DigitalVolt=ADC_GetDigitalVolt(Adc_SingelEndedChannel1, 50000UL);
	LCD_MoveTo(Lcd_Line2,10);
	if(ADC1DigitalVolt==Adc_TimeOutError)
	{
		LCD_WriteString((uint8_t*)"Error!");
	}
	else
	{
		ADC1AnalogVolt=((uint32_t)ADC1DigitalVolt*5000UL)/1024UL;
		LCD_WriteNumber(ADC1AnalogVolt);
		LCD_WriteString((uint8_t*)"     ");
	}

}
