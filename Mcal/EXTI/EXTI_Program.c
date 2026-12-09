/*
 * EXTI_Program.c
 *
 *  Created on: Sep 27, 2026
 *      Author: Developer
 */

#include "EXTI_Interface.h"

/*PostBuild*/


/*EXTI0*/
void (*GlobalPFEXTI0)(void)=NULL;

void EXTI0_Init(uint8_t SensControl)
{
	/*Select the SensControl Configuration
	  MCUCR -> ISC01, ISC00

	  Reg = Reg & ~ Mask | Value << StartBit
	  MCUCR
	  Bit 0 ,1  , ISC00
	  Mask =  0000 0011*/

	   MCUCR_Reg = (MCUCR_Reg&~0x03)|(SensControl<<ISC00);
}
void EXTI0_Enable()
{
	/* Enable the PIE for Exti0
	  GICR -> INT0 -> 1*/
	SetBit(GICR_Reg,INT0);
}
void EXTI0_Disable()
{
	/* Disable the PIE for Exti0
	   GICR -> INT0 -> 0*/
	ClearBit(GICR_Reg,INT0);
}
void EXTI0_CallBackFunction(void (*PF)(void))
{
	if(PF!=NULL)
	{
		GlobalPFEXTI0=PF;
	}
}
void __vector_1(void) __attribute__((signal));
void __vector_1(void)
{
	if(GlobalPFEXTI0!=NULL)
	{
		GlobalPFEXTI0();
	}
}


/*EXTI1*/
void (*GlobalPFEXTI1)(void)=NULL;

void EXTI1_Init(uint8_t SensControl)
{
	/* Select the SensControl Configuration
	   MCUCR -> ISC11, ISC10

	  Reg = Reg & ~ Mask | Value << StartBit
	  MCUCR
	  Bit 2 ,3  , ISC10
	  Mask =  0000 1100*/

	   MCUCR_Reg = (MCUCR_Reg&~0x0C)|(SensControl<<ISC10);

}
void EXTI1_Enable()
{
	/* Enable the PIE for Exti1
	   GICR -> INT1*/
	SetBit(GICR_Reg,INT1);
}
void EXTI1_Disable()
{
	/* Disable the PIE for Exti1
	   GICR -> INT1 -> 0*/
	ClearBit(GICR_Reg,INT1);
}
void EXTI1_CallBackFunction(void (*PF)(void))
{
	if(PF!=NULL)
	{
		GlobalPFEXTI1=PF;
	}
}
void __vector_2(void) __attribute__((signal));
void __vector_2(void)
{
	if(GlobalPFEXTI1!=NULL)
	{
		GlobalPFEXTI1();
	}
}

/*EXTI2*/
void (*GlobalPFEXTI2)(void)=NULL;

void EXTI2_Init(uint8_t SensControl)
{
	/* Select the SensControl Configuration
		   MCUCSR -> ISC2 */

	if(SensControl==EXTI_Falling)
	{
		ClearBit(MCUCSR_Reg,ISC2);
	}
	else if(SensControl==EXTI_Rising)
	{
		SetBit(MCUCSR_Reg,ISC2);
	}
}
void EXTI2_Enable()
{
	/* Enable the PIE for Exti2
	   GICR -> INT2*/
	SetBit(GICR_Reg,INT2);
}
void EXTI2_Disable()
{
	/* Disable the PIE for Exti2
	   GICR -> INT2 -> 0*/
	ClearBit(GICR_Reg,INT2);
}
void EXTI2_CallBackFunction(void (*PF)(void))
{
	if(PF!=NULL)
	{
		GlobalPFEXTI2=PF;
	}
}
void __vector_3(void) __attribute__((signal));
void __vector_3(void)
{
	if(GlobalPFEXTI2!=NULL)
	{
		GlobalPFEXTI2();
	}
}
