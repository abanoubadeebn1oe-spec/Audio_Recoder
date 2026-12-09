/*
 * SD_Private.h
 *
 *  Created on: Dec 9, 2026
 *      Author: Developer
 */

#ifndef HAL_SD_CARD_SD_PRIVATE_H_
#define HAL_SD_CARD_SD_PRIVATE_H_

typedef enum
{
	SD_OK = 0,
	SD_ERR_CMD0,            /* 1  no valid reply to CMD0                */
	SD_ERR_CMD8,            /* 2  CMD8 reply wrong                      */
	SD_ERR_INIT_TIMEOUT,    /* 3  ACMD41 never completed                */
	SD_ERR_CMD58,           /* 4  CMD58 failed                          */
	SD_ERR_CMD,             /* 5  a command was rejected                */
	SD_ERR_TIMEOUT,         /* 6  card stuck busy                       */
	SD_ERR_READ_TOKEN,      /* 7  no data start token                   */
	SD_ERR_WRITE_RESP,      /* 8  card rejected the written block       */
	SD_ERR_SPI,             /* 9  SPI timeout                           */
	SD_ERR_NOT_INIT,        /* 10 SD_Init not done / failed             */
	SD_ERR_PARAM,           /* 11 NULL pointer                          */
	SD_ERR_SEQUENCE         /* 12 wrong call order (multi-block)        */
}SD_Status_t;

typedef enum { SD_TYPE_UNKNOWN, SD_TYPE_V1, SD_TYPE_V2, SD_TYPE_SDHC }SD_CardType_t;

#define Sd_BlockSize        512U

/* commands */
#define Sd_CMD0    0
#define Sd_CMD8    8
#define Sd_CMD9    9
#define Sd_CMD12   12
#define Sd_CMD16   16
#define Sd_CMD17   17
#define Sd_CMD18   18
#define Sd_CMD24   24
#define Sd_CMD25   25
#define Sd_CMD55   55
#define Sd_CMD58   58
#define Sd_ACMD23  23
#define Sd_ACMD41  41

#define Sd_R1_Idle         0x01
#define Sd_R1_IllegalCmd   0x04
#define Sd_Token_Start     0xFE      /* read data start / CMD24 start */
#define Sd_Token_MultiWrite 0xFC
#define Sd_Token_StopTran  0xFD

#define Sd_ModeIdle        0
#define Sd_ModeMultiWrite  1
#define Sd_ModeMultiRead   2

#endif /* HAL_SD_CARD_SD_PRIVATE_H_ */
