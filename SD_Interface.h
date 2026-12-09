/*
 * SD_Interface.h
 *
 *  Created on: Dec 9, 2026
 *      Author: Developer
 */

#ifndef HAL_SD_CARD_SD_INTERFACE_H_
#define HAL_SD_CARD_SD_INTERFACE_H_

#include <stdint.h>
#include <util/delay.h>
#include "../../Common/Definition.h"
#include "../../Mcal/DIO/DIO_Interface.h"
#include "../../Mcal/SPI/SPI_Interface.h"
#include "SD_Private.h"
#include "SD_Config.h"

SD_Status_t   SD_Init(void);
SD_CardType_t SD_GetCardType(void);
SD_Status_t   SD_GetSectorCount(uint32_t *Count);                  /* 512-byte sectors */

/* single block */
SD_Status_t   SD_ReadBlock(uint32_t Sector, uint8_t *Buf);
SD_Status_t   SD_WriteBlock(uint32_t Sector, const uint8_t *Buf);

/* streaming write (CMD25). No other SPI traffic between Start and Stop.
   After any error: call SD_Init() again. PreEraseBlocks (ACMD23) is optional, 0 = skip. */
SD_Status_t   SD_WriteStart(uint32_t Sector, uint32_t PreEraseBlocks);
SD_Status_t   SD_WriteNext(const uint8_t *Buf);
SD_Status_t   SD_WriteStop(void);

/* streaming read (CMD18). Call SD_ReadStop even after an error. */
SD_Status_t   SD_ReadStart(uint32_t Sector);
SD_Status_t   SD_ReadNext(uint8_t *Buf);
SD_Status_t   SD_ReadStop(void);
#endif /* HAL_SD_CARD_SD_INTERFACE_H_ */
