/*
 * SdTest.c
 *
 *  Created on: Dec 9, 2026
 *      Author: Developer
 */


#include <util/delay.h>
#include "../../Hal/SD_Card/SD_Interface.h"
#include "../../Hal/LCD/LCD_Interface.h"
#include "SdTest.h"

#define SdTest_Sector       1000UL   /* raw test area: this sector up to +13 */
#define SdTest_MultiCount   4U
#define SdTest_VerifyError  100U
#define SdTest_UnsafeError  101U

static uint8_t Buf[Sd_BlockSize];

/* ---------- helpers ---------- */
static uint8_t SdTest_Pattern(uint16_t Index, uint8_t Seed)
{
	return (uint8_t)((Index * 3U) + Seed);
}

static void SdTest_Fill(uint8_t Seed)
{
	uint16_t i;
	for(i = 0; i < Sd_BlockSize; i++) { Buf[i] = SdTest_Pattern(i, Seed); }
}

static void SdTest_Clear(void)
{
	uint16_t i;
	for(i = 0; i < Sd_BlockSize; i++) { Buf[i] = 0; }
}

static uint8_t SdTest_Check(uint8_t Seed)            /* 1 = OK */
{
	uint16_t i;
	for(i = 0; i < Sd_BlockSize; i++)
	{
		if(Buf[i] != SdTest_Pattern(i, Seed)) { return 0; }
	}
	return 1;
}

static void SdTest_Line(uint8_t Line, const char *Text)
{
	LCD_MoveTo(Line, 0);
	LCD_WriteString((uint8_t*)"                ");
	LCD_MoveTo(Line, 0);
	LCD_WriteString((uint8_t*)Text);
}

static void SdTest_Result(uint8_t Line, const char *Name, uint8_t Err)
{
	SdTest_Line(Line, Name);
	if(Err == 0)
	{
		LCD_WriteString((uint8_t*)" PASS");
	}
	else
	{
		LCD_WriteString((uint8_t*)" ERR");
		LCD_WriteNumber(Err);
	}
}

static const char *SdTest_TypeText(SD_CardType_t Type)
{
	switch(Type)
	{
		case SD_TYPE_SDHC: return "Init OK  SDHC";
		case SD_TYPE_V2:   return "Init OK  SDv2";
		case SD_TYPE_V1:   return "Init OK  SDv1";
		default:           return "Init OK  ?";
	}
}

/* returns 0 if the test sectors lie before every partition (or the card has no partition table) */
static uint8_t SdTest_CheckMbr(void)
{
	SD_Status_t St;
	uint8_t     k;
	uint32_t    Start;

	St = SD_ReadBlock(0, Buf);                        /* read only: safe */
	if(St != SD_OK)                                   { return (uint8_t)St; }
	if((Buf[510] != 0x55) || (Buf[511] != 0xAA))      { return 0; }                /* blank card */
	if((Buf[0] == 0xEB) || (Buf[0] == 0xE9))          { return SdTest_UnsafeError; } /* filesystem at sector 0 */

	for(k = 0; k < 4; k++)
	{
		if(Buf[446 + 16*k + 4] != 0)                  /* partition type not empty */
		{
			Start = (uint32_t)Buf[446 + 16*k + 8]
			      | ((uint32_t)Buf[446 + 16*k + 9]  << 8)
			      | ((uint32_t)Buf[446 + 16*k + 10] << 16)
			      | ((uint32_t)Buf[446 + 16*k + 11] << 24);
			if(Start <= (SdTest_Sector + 16UL))
			{
				return SdTest_UnsafeError;
			}
		}
	}
	return 0;
}

/* ---------- app ---------- */
void SdTest_Init(void)
{
	LCD_Init();
	SdTest_Line(Lcd_Line1, "SD test...");
}

void SdTest_Run(void)
{
	SD_Status_t St;
	uint32_t    Sectors = 0;
	uint8_t     Err, i;

	/* 1. init + capacity */
	St = SD_Init();
	if(St != SD_OK)
	{
		SdTest_Result(Lcd_Line1, "Init", (uint8_t)St);
		return;
	}
	SdTest_Line(Lcd_Line1, SdTest_TypeText(SD_GetCardType()));
	St = SD_GetSectorCount(&Sectors);
	if(St == SD_OK)
	{
		SdTest_Line(Lcd_Line2, "");
		LCD_MoveTo(Lcd_Line2, 0);
		LCD_WriteNumber(Sectors >> 11);              /* 2048 sectors = 1 MB */
		LCD_WriteString((uint8_t*)" MB");
	}
	else
	{
		SdTest_Result(Lcd_Line2, "Size", (uint8_t)St);
	}
	_delay_ms(2000);

	/* 2. safety check (also a first read test) */
	Err = SdTest_CheckMbr();
	if(Err != 0)
	{
		SdTest_Result(Lcd_Line1, "Safety", Err);
		SdTest_Line(Lcd_Line2, "no write done");
		return;
	}

	/* 3. single block write + read back */
	SdTest_Fill(0x11);
	Err = (uint8_t)SD_WriteBlock(SdTest_Sector, Buf);
	if(Err == 0)
	{
		SdTest_Clear();
		Err = (uint8_t)SD_ReadBlock(SdTest_Sector, Buf);
	}
	if((Err == 0) && !SdTest_Check(0x11))
	{
		Err = SdTest_VerifyError;
	}
	SdTest_Result(Lcd_Line1, "1 Block", Err);
	if(Err != 0) { return; }

	/* 4. streaming write, streaming read, verify */
	St = SD_WriteStart(SdTest_Sector + 10UL, SdTest_MultiCount);
	for(i = 0; (St == SD_OK) && (i < SdTest_MultiCount); i++)
	{
		SdTest_Fill(0x20 + i);
		St = SD_WriteNext(Buf);
	}
	if(St == SD_OK)
	{
		St = SD_WriteStop();
	}
	Err = (uint8_t)St;

	if(Err == 0)
	{
		St = SD_ReadStart(SdTest_Sector + 10UL);
		for(i = 0; (St == SD_OK) && (i < SdTest_MultiCount); i++)
		{
			SdTest_Clear();
			St = SD_ReadNext(Buf);
			if((St == SD_OK) && !SdTest_Check(0x20 + i))
			{
				Err = SdTest_VerifyError;
			}
		}
		(void)SD_ReadStop();                         /* ends CMD18 even after an error */
		if(Err == 0) { Err = (uint8_t)St; }
	}
	SdTest_Result(Lcd_Line2, "Multi", Err);
}
