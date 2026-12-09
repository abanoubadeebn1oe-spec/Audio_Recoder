/*
 * T0_Config.h
 *
 *  Created on: Oct 8, 2026
 *      Author: Developer
 */

#ifndef MCAL_TIMER0_T0_CONFIG_H_
#define MCAL_TIMER0_T0_CONFIG_H_

#include "T0_Private.h"

#define T0_InterruptState      T0_TOVEnable
#define T0_ClockSelectConfig   T0_Prescaller256
#define T0_InitPreload          203
#define T0_InitNoOfOVFCount     13


/* ---- CTC: sample clock ---- */
#define T0_CTCPrescaler       8          /* 1, 8, 64, 256 or 1024                          */
#define T0_CTCFrequencyHz     8000UL     /* default tick rate; the HAL overrides at run time */
#define T0_OC0ActionInit      OC0_Disconnect   /* keep PB3 as a normal pin                  */



/*
 * 1- T0_PWMFast
 * 2- T0_PWMPhase
 * */
#define T0_PWMMode       T0_PWMFast
/*
 * 1- OC0_Inverting
 * 2- OC0_NonInverting */
#define T0_PWMAction     OC0_NonInverting

#endif /* MCAL_TIMER0_T0_CONFIG_H_ */
