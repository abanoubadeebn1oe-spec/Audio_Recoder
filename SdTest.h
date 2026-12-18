/*
 * SdTest.h
 *
 *  Created on: Dec 9, 2026
 *      Author: Developer
 */

#ifndef APP_SDTEST_SDTEST_H_
#define APP_SDTEST_SDTEST_H_

#include <util/delay.h>
#include "../../Hal/SD_Card/SD_Interface.h"
#include "../../Hal/LCD/LCD_Interface.h"
#include "SdTest.h"

#define SdTest_Sector       1000UL   /* raw test area: this sector up to +13 */
#define SdTest_MultiCount   4U
#define SdTest_VerifyError  100U
#define SdTest_UnsafeError  101U

void SdTest_Init(void);
void SdTest_Run(void);



#endif /* APP_SDTEST_SDTEST_H_ */
