/*
 * main.c
 *
 *  Created on: Nov 27, 2026
 *      Author: Abanob
 */

#include "App/MicTest/MicTest_Interface.h"

void main()
{
	MicTest_Init();
	while(1)
	{
		MicTest_Run();
	}
}




























//
//	static uint8_t Count=0;
//	Count++;
//
//	if(Count==1)
//	{
//		/*Set edge select*/
//		T1ICU_EdgeSelect(T1_FallingEdge);
//		/*Timer reset*/
//		T1_TimerReset();
//
//	}
//	else if(Count==2)
//	{
//		/*reading1->ICR1*/
//		OnTimeValue=T1ICU_GetCaptureValue();
//		/*Edge select rising*/
//		T1ICU_EdgeSelect(T1_RisingEdge);
//	}
//	else if(Count==3)
//	{
//		/*Reading2->ICR1*/
//		PeriodicTimeValue=T1ICU_GetCaptureValue();
//		T1ICU_DisableInterrupt();
//		MeasureIsDone=1;
//		Count=0;
//
//	}
//}





































//static volatile uint32_t SystemTick =  0 ;
//void App_TickUpdate()
//{
//	SystemTick++;
//}
//
//void main()
//{
//	Led_Init(DIO_GroupA,DIO_Pin0);
//	Buzzer_Init(DIO_GroupC,DIO_Pin0);
//	T0_NormalCallBack(App_TickUpdate);
//	T0_NormalInit();
//	GIE_Enable();
//	uint32_t LastTimeofLed     = 0;
//	uint32_t LastTimeofBuzzer  = 0;
//
//	while(1)
//	{
//		if((SystemTick-LastTimeofLed)>=20)
//		{
//			Led_Toggle(DIO_GroupA,DIO_Pin0);
//			LastTimeofLed = SystemTick;
//		}
//		if((SystemTick-LastTimeofBuzzer)>=3)
//		{
//			Buzzer_Toggle(DIO_GroupC, DIO_Pin0);
//			LastTimeofBuzzer = SystemTick;
//		}
//	}
//
//
//}



