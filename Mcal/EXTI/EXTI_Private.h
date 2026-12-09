/*
 * EXTI_Private.h
 *
 *  Created on: Sep 27, 2026
 *      Author: Developer
 */

#ifndef MCAL_EXTI_EXTI_PRIVATE_H_
#define MCAL_EXTI_EXTI_PRIVATE_H_

typedef enum
{
	/*MCUCR Register -> Interrupt Sense Control*/
	ISC00,
	ISC01,
	ISC10,
	ISC11,
	/*MCUCSR Register -> Interrupt Sense Control*/
	ISC2=6,
	/*GICR Register ->  Interrupt Request Enable*/
	INT2=5,
	INT0,
	INT1,
	/*GIFR Register -> General Interrupt Flag*/
	INTF2=5,
	INTF0,
	INTF1,

}EXTI_BitName_t;


typedef enum
{
	EXTI_LowLevel,
	EXTI_AnyLogic,
	EXTI_Falling,
	EXTI_Rising,
}Exti_SensControl;

#endif /* MCAL_EXTI_EXTI_PRIVATE_H_ */
