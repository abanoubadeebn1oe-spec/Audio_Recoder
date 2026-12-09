/*
 * TrafficLightApp.c
 *
 *  Created on: Sep 11, 2026
 *      Author: Developer
 */


#include "TrafficLightApp_interface.h"


void TrafficApp_Init()
{
	SSD_Init(SSD_Units);
	SSD_Init(SSD_Tens);

	DIO_WriteValueForGroup(SSD_Units, 0 );
	DIO_WriteValueForGroup(SSD_Tens, 0 );

	Led_Init(LedGroup,RedLedPin);
	Led_Init(LedGroup,YellowLedPin);
	Led_Init(LedGroup,GreenLedPin);

	Btn_Init(StopButtonGroup, StopButtonPin, Btn_InternalPullup);


}

static void SSD_DisplayNumber2Digit(uint8_t Number)
{
	uint8_t Units = Number%10;
	uint8_t Tens  =  Number/10;
	SSD_DisplayNumber1Digit(SSD_Units,Units,SSD_Anode);
	SSD_DisplayNumber1Digit(SSD_Tens,Tens,SSD_Anode);
}

void TrafficApp_Run()
{
	Led_On(LedGroup,GreenLedPin,Led_SourceConnection);
	Led_Off(LedGroup,YellowLedPin,Led_SourceConnection);
	Led_Off(LedGroup,RedLedPin,Led_SourceConnection);
	uint8_t DigitCount=0;
	uint8_t StopRequestFlag=0;
	for(DigitCount = 99 ;DigitCount>0;DigitCount--)
	{
		SSD_DisplayNumber2Digit(DigitCount);
		for(uint8_t j = 0 ; j<10;j++)
		{
			if(Btn_IsPressed(StopButtonGroup,StopButtonPin,Btn_InternalPullup)
					==PullUp_Pressed)
			{
				StopRequestFlag=1;
				break;
			}
			_delay_ms(100);

		}
		if(StopRequestFlag==1)
		{
			break;
		}
		if(DigitCount == 0) break;
	}
	Led_Off(LedGroup,GreenLedPin,Led_SourceConnection);
	Led_On(LedGroup,YellowLedPin,Led_SourceConnection);
	Led_Off(LedGroup,RedLedPin,Led_SourceConnection);

	for (DigitCount=10;DigitCount>0;DigitCount--)
	{
		SSD_DisplayNumber2Digit(DigitCount);
		_delay_ms(1000);
		if(DigitCount==0){break;}
	}

	Led_Off(LedGroup,GreenLedPin,Led_SourceConnection);
	Led_Off(LedGroup,YellowLedPin,Led_SourceConnection);
	Led_On(LedGroup,RedLedPin,Led_SourceConnection);

	for (DigitCount=50;DigitCount>0;DigitCount--)
	{
		SSD_DisplayNumber2Digit(DigitCount);
		_delay_ms(1000);
		if(DigitCount==0){break;}

	}

}

