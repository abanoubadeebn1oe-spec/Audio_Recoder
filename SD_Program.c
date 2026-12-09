/*
 * SD_Program.c
 *
 *  Created on: Dec 9, 2026
 *      Author: Developer
 */


#include "SD_Interface.h"

static SD_CardType_t SdType  = SD_TYPE_UNKNOWN;
static uint8_t       SdReady = 0;
static uint8_t       SdMode  = Sd_ModeIdle;

/* ================= low level helpers ================= */
static uint8_t Sd_Rx(void)
{
	uint8_t Byte = 0xFF;               /* stays 0xFF if the SPI times out */
	(void)SPI_Receive(&Byte);
	return Byte;
}

static void Sd_Tx(uint8_t Byte)
{
	(void)SPI_Transmit(Byte);
}

static SD_Status_t Sd_WaitReady(void)  /* card holds MISO low while busy */
{
	uint32_t t;
	for(t = 0; t < Sd_BusyTimeOutBytes; t++)
	{
		if(Sd_Rx() == 0xFF)
		{
			return SD_OK;
		}
	}
	return SD_ERR_TIMEOUT;
}

static void Sd_Deselect(void)
{
	SPI_DeSelectSlave(Sd_CsGroup, Sd_CsPin);
	(void)Sd_Rx();                     /* 8 extra clocks so the card releases MISO */
}

static SD_Status_t Sd_Select(void)
{
	SPI_SelectSlave(Sd_CsGroup, Sd_CsPin);
	return Sd_WaitReady();
}

static uint32_t Sd_Addr(uint32_t Sector)   /* SDHC: block address, older cards: byte address */
{
	return (SdType == SD_TYPE_SDHC) ? Sector : (Sector << 9);
}

/* Sends a command, leaves CS low, returns R1 (bit 7 set = no reply) */
static uint8_t Sd_SendCommand(uint8_t Cmd, uint32_t Arg)
{
	uint8_t Crc = 0x01;                /* CRC is ignored in SPI mode except for CMD0 and CMD8 */
	uint8_t R1  = 0xFF;
	uint8_t i;

	if(Cmd != Sd_CMD12)                /* CMD12 is sent while the card is mid-transfer */
	{
		Sd_Deselect();
		if(Sd_Select() != SD_OK)
		{
			return 0xFF;
		}
	}
	if(Cmd == Sd_CMD0)      { Crc = 0x95; }
	else if(Cmd == Sd_CMD8) { Crc = 0x87; }

	Sd_Tx(0x40 | Cmd);
	Sd_Tx((uint8_t)(Arg >> 24));
	Sd_Tx((uint8_t)(Arg >> 16));
	Sd_Tx((uint8_t)(Arg >> 8));
	Sd_Tx((uint8_t)Arg);
	Sd_Tx(Crc);

	if(Cmd == Sd_CMD12)
	{
		(void)Sd_Rx();                 /* skip the stuff byte */
	}
	for(i = 0; i < 10; i++)            /* R1 arrives within 8 bytes */
	{
		R1 = Sd_Rx();
		if((R1 & 0x80) == 0)
		{
			break;
		}
	}
	return R1;
}

static uint8_t Sd_SendAppCommand(uint8_t Cmd, uint32_t Arg)
{
	uint8_t R1 = Sd_SendCommand(Sd_CMD55, 0);
	if(R1 > Sd_R1_Idle)
	{
		return R1;
	}
	return Sd_SendCommand(Cmd, Arg);
}

static SD_Status_t Sd_ReceiveDataBlock(uint8_t *Buf, uint16_t Len)
{
	uint8_t  Token = 0xFF;
	uint32_t t;

	for(t = 0; t < Sd_TokenTimeOutBytes; t++)
	{
		Token = Sd_Rx();
		if(Token != 0xFF)
		{
			break;
		}
	}
	if(Token != Sd_Token_Start)
	{
		return SD_ERR_READ_TOKEN;
	}
	if(SPI_ReceiveBlock(Buf, Len) != Spi_NoError)
	{
		return SD_ERR_SPI;
	}
	(void)Sd_Rx();                     /* CRC16, not checked */
	(void)Sd_Rx();
	return SD_OK;
}

static SD_Status_t Sd_TransmitDataBlock(const uint8_t *Buf, uint8_t Token)
{
	uint8_t Resp;

	if(Sd_WaitReady() != SD_OK)        /* also gives the card its required gap after R1 */
	{
		return SD_ERR_TIMEOUT;
	}
	Sd_Tx(Token);
	if(Token != Sd_Token_StopTran)
	{
		if(SPI_TransmitBlock(Buf, Sd_BlockSize) != Spi_NoError)
		{
			return SD_ERR_SPI;
		}
		Sd_Tx(0xFF);                   /* dummy CRC16 */
		Sd_Tx(0xFF);
		Resp = Sd_Rx();
		if((Resp & 0x1F) != 0x05)      /* xxx00101 = data accepted */
		{
			return SD_ERR_WRITE_RESP;
		}
	}
	return SD_OK;
}

/* ================= public API ================= */
SD_Status_t SD_Init(void)
{
	uint8_t  R1 = 0xFF, i, Ocr[4];
	uint16_t t;
	uint32_t Hcs = 0;

	SdReady = 0;
	SdMode  = Sd_ModeIdle;
	SdType  = SD_TYPE_UNKNOWN;

	SPI_Init();                                              /* slow clock, SS driven high */
	DIO_WriteValueForPin(Sd_CsGroup, Sd_CsPin, DIO_High);
	DIO_DirectionSetForPin(Sd_CsGroup, Sd_CsPin, DIO_Output);

	_delay_ms(10);                                           /* power settle */
	for(i = 0; i < 10; i++)                                  /* >= 74 clocks with CS high */
	{
		Sd_Tx(0xFF);
	}

	/* CMD0: software reset, enters SPI mode, R1 must be 0x01 (idle) */
	for(i = 0; i < 5; i++)
	{
		R1 = Sd_SendCommand(Sd_CMD0, 0);
		Sd_Deselect();
		if(R1 == Sd_R1_Idle)
		{
			break;
		}
	}
	if(R1 != Sd_R1_Idle)
	{
		return SD_ERR_CMD0;
	}

	/* CMD8: v2 cards echo 0x1AA, v1 cards reject it as illegal */
	R1 = Sd_SendCommand(Sd_CMD8, 0x000001AAUL);
	if(R1 == Sd_R1_Idle)
	{
		for(i = 0; i < 4; i++)
		{
			Ocr[i] = Sd_Rx();
		}
		Sd_Deselect();
		if((Ocr[2] != 0x01) || (Ocr[3] != 0xAA))
		{
			return SD_ERR_CMD8;
		}
		SdType = SD_TYPE_V2;
		Hcs    = 0x40000000UL;                           /* tell the card we support SDHC */
	}
	else if((R1 != 0xFF) && (R1 & Sd_R1_IllegalCmd))
	{
		Sd_Deselect();
		SdType = SD_TYPE_V1;
	}
	else
	{
		Sd_Deselect();
		return SD_ERR_CMD8;
	}

	/* ACMD41 until the card leaves idle */
	for(t = 0; t < Sd_InitTimeOutMs; t++)
	{
		R1 = Sd_SendAppCommand(Sd_ACMD41, Hcs);
		if(R1 == 0x00)
		{
			break;
		}
		_delay_ms(1);
	}
	Sd_Deselect();
	if(R1 != 0x00)
	{
		return SD_ERR_INIT_TIMEOUT;
	}

	if(SdType == SD_TYPE_V2)
	{
		R1 = Sd_SendCommand(Sd_CMD58, 0);                /* read OCR */
		if(R1 != 0x00)
		{
			Sd_Deselect();
			return SD_ERR_CMD58;
		}
		for(i = 0; i < 4; i++)
		{
			Ocr[i] = Sd_Rx();
		}
		Sd_Deselect();
		if(Ocr[0] & 0x40)                                /* CCS: block addressing = SDHC */
		{
			SdType = SD_TYPE_SDHC;
		}
	}
	else
	{
		R1 = Sd_SendCommand(Sd_CMD16, Sd_BlockSize);
		Sd_Deselect();
		if(R1 != 0x00)
		{
			return SD_ERR_CMD;
		}
	}

	SPI_SetClock(Sd_FastClock);
	SdReady = 1;
	return SD_OK;
}

SD_CardType_t SD_GetCardType(void)
{
	return SdType;
}

SD_Status_t SD_GetSectorCount(uint32_t *Count)
{
	uint8_t     Csd[16];
	SD_Status_t St;

	if(!SdReady)              { return SD_ERR_NOT_INIT; }
	if(Count == NULL)         { return SD_ERR_PARAM; }
	if(SdMode != Sd_ModeIdle) { return SD_ERR_SEQUENCE; }

	if(Sd_SendCommand(Sd_CMD9, 0) != 0x00)
	{
		Sd_Deselect();
		return SD_ERR_CMD;
	}
	St = Sd_ReceiveDataBlock(Csd, 16);
	Sd_Deselect();
	if(St != SD_OK)
	{
		return St;
	}

	if((Csd[0] >> 6) == 1)             /* CSD v2 (SDHC/SDXC): (C_SIZE + 1) * 512 KB */
	{
		uint32_t CSize = ((uint32_t)(Csd[7] & 0x3F) << 16) | ((uint32_t)Csd[8] << 8) | Csd[9];
		*Count = (CSize + 1UL) << 10;
	}
	else                               /* CSD v1 */
	{
		uint16_t CSize = ((uint16_t)(Csd[6] & 0x03) << 10) | ((uint16_t)Csd[7] << 2) | (Csd[8] >> 6);
		uint8_t  Mult  = ((Csd[9] & 0x03) << 1) | (Csd[10] >> 7);
		uint8_t  BlLen = Csd[5] & 0x0F;
		*Count = ((uint32_t)CSize + 1UL) << (Mult + 2 + BlLen - 9);
	}
	return SD_OK;
}

SD_Status_t SD_ReadBlock(uint32_t Sector, uint8_t *Buf)
{
	SD_Status_t St;

	if(!SdReady)              { return SD_ERR_NOT_INIT; }
	if(Buf == NULL)           { return SD_ERR_PARAM; }
	if(SdMode != Sd_ModeIdle) { return SD_ERR_SEQUENCE; }

	if(Sd_SendCommand(Sd_CMD17, Sd_Addr(Sector)) != 0x00)
	{
		Sd_Deselect();
		return SD_ERR_CMD;
	}
	St = Sd_ReceiveDataBlock(Buf, Sd_BlockSize);
	Sd_Deselect();
	return St;
}

SD_Status_t SD_WriteBlock(uint32_t Sector, const uint8_t *Buf)
{
	SD_Status_t St;

	if(!SdReady)              { return SD_ERR_NOT_INIT; }
	if(Buf == NULL)           { return SD_ERR_PARAM; }
	if(SdMode != Sd_ModeIdle) { return SD_ERR_SEQUENCE; }

	if(Sd_SendCommand(Sd_CMD24, Sd_Addr(Sector)) != 0x00)
	{
		Sd_Deselect();
		return SD_ERR_CMD;
	}
	St = Sd_TransmitDataBlock(Buf, Sd_Token_Start);
	if(St == SD_OK)
	{
		St = Sd_WaitReady();           /* card is programming: wait for it to finish */
	}
	Sd_Deselect();
	return St;
}

/* ---- streaming write ---- */
SD_Status_t SD_WriteStart(uint32_t Sector, uint32_t PreEraseBlocks)
{
	if(!SdReady)              { return SD_ERR_NOT_INIT; }
	if(SdMode != Sd_ModeIdle) { return SD_ERR_SEQUENCE; }

	if(PreEraseBlocks > 1UL)
	{
		(void)Sd_SendAppCommand(Sd_ACMD23, PreEraseBlocks & 0x007FFFFFUL);   /* speed-up only, errors ignored */
	}
	if(Sd_SendCommand(Sd_CMD25, Sd_Addr(Sector)) != 0x00)
	{
		Sd_Deselect();
		return SD_ERR_CMD;
	}
	SdMode = Sd_ModeMultiWrite;        /* CS stays low */
	return SD_OK;
}

SD_Status_t SD_WriteNext(const uint8_t *Buf)
{
	SD_Status_t St;

	if(SdMode != Sd_ModeMultiWrite) { return SD_ERR_SEQUENCE; }
	if(Buf == NULL)                 { return SD_ERR_PARAM; }

	St = Sd_TransmitDataBlock(Buf, Sd_Token_MultiWrite);
	if(St != SD_OK)
	{
		Sd_Deselect();
		SdMode = Sd_ModeIdle;          /* re-run SD_Init() to recover */
	}
	return St;
}

SD_Status_t SD_WriteStop(void)
{
	SD_Status_t St;

	if(SdMode != Sd_ModeMultiWrite) { return SD_ERR_SEQUENCE; }

	St = Sd_TransmitDataBlock(NULL, Sd_Token_StopTran);
	(void)Sd_Rx();                     /* busy starts after one stuff byte */
	if(St == SD_OK)
	{
		St = Sd_WaitReady();
	}
	Sd_Deselect();
	SdMode = Sd_ModeIdle;
	return St;
}

/* ---- streaming read ---- */
SD_Status_t SD_ReadStart(uint32_t Sector)
{
	if(!SdReady)              { return SD_ERR_NOT_INIT; }
	if(SdMode != Sd_ModeIdle) { return SD_ERR_SEQUENCE; }

	if(Sd_SendCommand(Sd_CMD18, Sd_Addr(Sector)) != 0x00)
	{
		Sd_Deselect();
		return SD_ERR_CMD;
	}
	SdMode = Sd_ModeMultiRead;
	return SD_OK;
}

SD_Status_t SD_ReadNext(uint8_t *Buf)
{
	if(SdMode != Sd_ModeMultiRead) { return SD_ERR_SEQUENCE; }
	if(Buf == NULL)                { return SD_ERR_PARAM; }
	return Sd_ReceiveDataBlock(Buf, Sd_BlockSize);
}

SD_Status_t SD_ReadStop(void)
{
	uint8_t     R1;
	SD_Status_t St;

	if(SdMode != Sd_ModeMultiRead) { return SD_ERR_SEQUENCE; }

	R1 = Sd_SendCommand(Sd_CMD12, 0);
	St = Sd_WaitReady();               /* always wait, even if R1 looked odd */
	if((St == SD_OK) && (R1 != 0x00))
	{
		St = SD_ERR_CMD;
	}
	Sd_Deselect();
	SdMode = Sd_ModeIdle;
	return St;
}
