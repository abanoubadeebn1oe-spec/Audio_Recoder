/*
 * SPI_Program.c
 *
 *  Created on: Dec 9, 2026
 *      Author: Developer
 */


#include "SPI_Interface.h"

/* SPIF is cleared by reading SPSR (with SPIF set) and then accessing SPDR */
static void Spi_ClearFlag(void)
{
	volatile uint8_t Dummy;
	Dummy = SPSR_Reg;
	Dummy = SPDR_Reg;
	(void)Dummy;
}

static uint8_t Spi_WaitFlag(void)
{
	uint32_t t = Spi_TimeOutCount;
	while(!(SPSR_Reg & (1<<SPIF)))
	{
		if(--t == 0)
		{
			return Spi_TimeOutError;
		}
	}
	return Spi_NoError;
}

void SPI_Init(void)
{
	/* SS (PB4) must be an output (or held high): if it ever reads low while MSTR is set,
	   the hardware silently drops out of master mode. */
	DIO_WriteValueForPin(DIO_GroupB, DIO_Pin4, DIO_High);      /* high before output: no glitch */
	DIO_DirectionSetForPin(DIO_GroupB, DIO_Pin4, DIO_Output);  /* SS / CS   */
	DIO_DirectionSetForPin(DIO_GroupB, DIO_Pin5, DIO_Output);  /* MOSI      */
	DIO_DirectionSetForPin(DIO_GroupB, DIO_Pin7, DIO_Output);  /* SCK       */
	DIO_DirectionSetForPin(DIO_GroupB, DIO_Pin6, DIO_Input);   /* MISO      */
	DIO_InternalPullUpControlForPin(DIO_GroupB, DIO_Pin6, Enable);  /* reads 0xFF if the card is absent */

	SPCR_Reg = (1<<SPE) | (1<<MSTR) | Spi_DataOrder | Spi_Mode | (Spi_ClockSelect & 0x03);
	SPSR_Reg = (Spi_ClockSelect >> 2) & 0x01;                  /* SPI2X */
	Spi_ClearFlag();
}

void SPI_SetClock(uint8_t Divider)       /* only between transfers */
{
	SPCR_Reg = (SPCR_Reg & ~0x03) | (Divider & 0x03);
	SPSR_Reg = (Divider >> 2) & 0x01;
}

void SPI_SelectSlave(uint8_t SlaveGroup, uint8_t SlavePin)
{
	DIO_WriteValueForPin(SlaveGroup, SlavePin, DIO_Low);
}

void SPI_DeSelectSlave(uint8_t SlaveGroup, uint8_t SlavePin)
{
	DIO_WriteValueForPin(SlaveGroup, SlavePin, DIO_High);
}

uint8_t SPI_TransmitReceive(uint8_t TXData, uint8_t *RXData)
{
	if(RXData == NULL)
	{
		return Spi_NullPointerError;
	}
	if(SPSR_Reg & (1<<SPIF))             /* SPDR not "empty": drop a stale result */
	{
		Spi_ClearFlag();
	}
	SPDR_Reg = TXData;                   /* starts the transfer */
	if(Spi_WaitFlag() != Spi_NoError)
	{
		return Spi_TimeOutError;
	}
	*RXData = SPDR_Reg;                  /* also clears SPIF */
	return Spi_NoError;
}

uint8_t SPI_Transmit(uint8_t TXData)
{
	volatile uint8_t Dummy;
	if(SPSR_Reg & (1<<SPIF))
	{
		Spi_ClearFlag();
	}
	SPDR_Reg = TXData;
	if(Spi_WaitFlag() != Spi_NoError)
	{
		return Spi_TimeOutError;
	}
	Dummy = SPDR_Reg;                    /* clears SPIF */
	(void)Dummy;
	return Spi_NoError;
}

uint8_t SPI_Receive(uint8_t *RXData)
{
	return SPI_TransmitReceive(0xFF, RXData);
}

uint8_t SPI_TransmitBlock(const uint8_t *Buf, uint16_t Len)
{
	volatile uint8_t Dummy;
	uint16_t i;
	if(Buf == NULL)
	{
		return Spi_NullPointerError;
	}
	for(i = 0; i < Len; i++)
	{
		SPDR_Reg = Buf[i];
		if(Spi_WaitFlag() != Spi_NoError)
		{
			return Spi_TimeOutError;
		}
		Dummy = SPDR_Reg;
	}
	(void)Dummy;
	return Spi_NoError;
}

uint8_t SPI_ReceiveBlock(uint8_t *Buf, uint16_t Len)
{
	uint16_t i;
	if(Buf == NULL)
	{
		return Spi_NullPointerError;
	}
	for(i = 0; i < Len; i++)
	{
		SPDR_Reg = 0xFF;
		if(Spi_WaitFlag() != Spi_NoError)
		{
			return Spi_TimeOutError;
		}
		Buf[i] = SPDR_Reg;
	}
	return Spi_NoError;
}
