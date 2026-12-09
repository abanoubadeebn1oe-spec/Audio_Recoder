/*
 * T0_Program.c
 *
 *  Created on: Oct 8, 2026
 *      Author: Developer
 */

#include "T0_Interface.h"

#if !T0_DivisorValid(T0_CTCPrescaler)
#error "T0_CTCPrescaler must be 1, 8, 64, 256 or 1024"
#endif
#if ((FCPU / (T0_CTCPrescaler * T0_CTCFrequencyHz)) - 1UL) > 255UL
#error "T0_CTCFrequencyHz is out of range for this prescaler (OCR0 must be 0..255)"
#endif
#define T0_CTCCompareValue  ((uint8_t)((FCPU / ((uint32_t)T0_CTCPrescaler * T0_CTCFrequencyHz)) - 1UL))


void T0_ClockSelect(uint8_t ClockSelect)
{
	/*TCCR030
	 * 7 6 5 4 3 2 1 0
	 * 0 0 0 0 0 1 1 1 -> 0x07
	 * */
	TCCR0_Reg = (TCCR0_Reg &~ T0_ClockSelectMask) | ClockSelect;
}
void T0_Disable()
{
	TCCR0_Reg = (TCCR0_Reg &~ T0_ClockSelectMask) | T0_Stopped;
}
void T0_InterruptControl(uint8_t InterruptState)
{
	/*
	 *  7 6 5 4 3 2 1 0
	 *  0 0 0 0 0 0 1 1 -> 0x03
	 *  */
	if( InterruptState <= T0_BothEnable)
	{
		TIMSK_Reg = (TIMSK_Reg &~ T0_TIMSKMask) | InterruptState;
	}
}

static uint8_t GeneralPreloadValue = T0_InitPreload;
static uint8_t GlobalNoOfOVFCount  = T0_InitNoOfOVFCount;
static void (*GlobalNormalPF)(void)=NULL;
void T0_NormalInit()
{
	/*
	 * 1- Mode
	 * 2- Disconnect Output compare
	 * 3- Clock Select
	 * 4- Enable Interrupt */
	TCNT0_Reg = GeneralPreloadValue;
	TCCR0_Reg = T0_NormalMode | OC0_Disconnect | T0_ClockSelectConfig ;
	T0_InterruptControl(T0_InterruptState);

}
void T0_SetPreload(uint8_t PreloadValue)
{
	TCNT0_Reg =  PreloadValue ;
	GeneralPreloadValue =  PreloadValue;
}
void T0_NormalCallBack(void(*PF)(void))
{
	if(PF!=NULL)
	{
		GlobalNormalPF =  PF;
	}
}
void __vector_11()  __attribute__((signal));
void __vector_11()
{
	/* Code*/
	static uint32_t Counter = 0 ;
	Counter++;
	if(Counter==GlobalNoOfOVFCount)
	{
		/*Action*/
		if(GlobalNormalPF!=NULL)
		{
			GlobalNormalPF();
		}
		Counter=0;
		TCNT0_Reg = GeneralPreloadValue;
	}
}

/*CTC*/
static void (*GlobalCTCPF)(void)=NULL;
void T0_CTCInit()
{
	/*
	 * 1- Output compare Value
	 * 2- Enable Interrupt
	 * 3- Mode -> CTC
	 * 4- Clock Select
	 * 5- Output compare Action (HW)
	 * */

	T0_Disable();
	TCNT0_Reg = 0;
	OCR0_Reg  = T0_CTCCompareValue;
	TIFR_Reg  = (1<<OCF0);                       /* clear stale compare flag (write 1)  */
	TCCR0_Reg = T0_CTCMode | T0_OC0ActionInit;   /* CTC mode, CS bits = 0 (stopped)     */
	T0_InterruptControl(T0_OCEnable);
}

void T0_CTCStart()
{
	TCNT0_Reg = 0;
	TIFR_Reg  = (1<<OCF0);
	T0_ClockSelect(T0_DivisorToCS(T0_CTCPrescaler));
}

void T0_CTCCallBack(void(*PF)(void))
{
	if(PF!=NULL)
	{
		GlobalCTCPF=PF;
	}
}

void T0_SetCompareValue(uint8_t CompareValue)
{
	OCR0_Reg=CompareValue ;
}

T0_Status_t T0_CTCSetFrequencyHz(uint16_t FrequencyHz)
{
	uint32_t Ticks;
	if(FrequencyHz == 0)
	{
		return T0_InvalidFrequency;
	}
	Ticks = FCPU / ((uint32_t)T0_CTCPrescaler * FrequencyHz);   /* = OCR0 + 1 */
	if((Ticks < 1UL) || (Ticks > 256UL))
	{
		return T0_InvalidFrequency;
	}
	T0_SetCompareValue(Ticks-1UL);
	return T0_OK;
}

void __vector_10()  __attribute__((signal));
void __vector_10()
{
	if(GlobalCTCPF!=NULL)
	{
		GlobalCTCPF();
	}
}


void T0_PWMInit()
{
	/*
	 * 1- Select PWM Mode
	 * 2- Select Action (Inverting / Non-Inverting )
	 * 3- Clock Select */
	TCCR0_Reg = T0_PWMMode|T0_PWMAction|T0_ClockSelectConfig;
}
void T0_SetDutyCycle(uint8_t DutyCycle)
{
	if(DutyCycle<= 100)
	{
		if(T0_PWMAction == OC0_NonInverting)
		{
			OCR0_Reg = (256 * (uint16_t)DutyCycle) / 100 ;
		}
		else if (T0_PWMAction == OC0_Inverting)
		{
			OCR0_Reg = (256 - ((256 * (uint16_t)DutyCycle) / 100)) ;
		}
	}
}
