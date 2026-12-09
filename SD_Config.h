/*
 * SD_Config.h
 *
 *  Created on: Dec 9, 2026
 *      Author: Developer
 */

#ifndef HAL_SD_CARD_SD_CONFIG_H_
#define HAL_SD_CARD_SD_CONFIG_H_

#define Sd_CsGroup            DIO_GroupB
#define Sd_CsPin              DIO_Pin4
#define Sd_FastClock          Spi_Div2      /* 4 MHz. If you get read/write errors on jumper wires use Spi_Div8 */
#define Sd_InitTimeOutMs      1000U         /* ACMD41 polling limit (card init takes < 1 s) */
#define Sd_BusyTimeOutBytes   100000UL      /* about 0.5 s at 4 MHz (counted in bytes, so approximate) */
#define Sd_TokenTimeOutBytes  30000UL       /* about 100 ms at 4 MHz */


#endif /* HAL_SD_CARD_SD_CONFIG_H_ */
