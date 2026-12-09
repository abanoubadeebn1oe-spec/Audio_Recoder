/*
 * MIC_Program.c
 *
 *  Created on: Dec 6, 2026
 *      Author: Abanob
 */

#include "MicTest_Interface.h"

static volatile uint8_t Min = 255, Max = 0, LastMin, LastMax, Ready = 0;
static volatile uint16_t Count = 0;

static void MicTest_OnSample(uint8_t Sample)       /* ISR context */
{
	if(Sample < Min) Min = Sample;
	if(Sample > Max) Max = Sample;
	if(++Count == 800)                             /* 100 ms at 8 kHz */
	{
		LastMin = Min; LastMax = Max;
		Min = 255; Max = 0; Count = 0; Ready = 1;
	}
}
void MicTest_Init(void)
{
	LCD_Init();
	MIC_Init();
	MIC_SetSampleCallBack(MicTest_OnSample);
	LCD_MoveTo(Lcd_Line1,0); LCD_WriteString((uint8_t*)"Min:");
	LCD_MoveTo(Lcd_Line2,0); LCD_WriteString((uint8_t*)"Max:");
	GIE_Enable();
	MIC_Start();
}

void MicTest_Run(void)
{
	if(Ready)
	{
		Ready = 0;
		LCD_MoveTo(Lcd_Line1,4); LCD_WriteNumber(LastMin); LCD_WriteString((uint8_t*)"    ");
		LCD_MoveTo(Lcd_Line2,4); LCD_WriteNumber(LastMax); LCD_WriteString((uint8_t*)"    ");
	}
}
