/*
 * DC_Interface.h
 *
 *  Created on: Sep 20, 2026
 *      Author: Developer
 */

#ifndef HAL_DCMOTOR_DC_INTERFACE_H_
#define HAL_DCMOTOR_DC_INTERFACE_H_


#include "../../Mcal/DIO/DIO_Interface.h"
#include "DC_Private.h"
#include "DC_Config.h"


void DC_Init(DC_Config_t * MyConfig);
void DC_Off(DC_Config_t *MyConfig);

void DC_On(DC_Config_t *MyConfig);

void DC_OnCW(DC_Config_t *MyConfig);
void DC_OnCCW(DC_Config_t *MyConfig);

#endif /* HAL_DCMOTOR_DC_INTERFACE_H_ */
