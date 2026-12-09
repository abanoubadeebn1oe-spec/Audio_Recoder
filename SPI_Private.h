/*
 * SPI_Private.h
 *
 *  Created on: Dec 9, 2026
 *      Author: Developer
 */

#ifndef MCAL_SPI_SPI_PRIVATE_H_
#define MCAL_SPI_SPI_PRIVATE_H_


typedef enum
{
	/*SPCR*/ SPR0, SPR1, CPHA, CPOL, MSTR, DORD, SPE, SPIE,
	/*SPSR*/ SPI2X=0, WCOL=6, SPIF=7
}SPI_BitName_t;

/* return codes */
#define Spi_NoError           0x00
#define Spi_NullPointerError  0xFE
#define Spi_TimeOutError      0xFF

/* SPCR values */
#define Spi_Mode0      0x00      /* CPOL=0 CPHA=0 (SD card) */
#define Spi_Mode1      0x04
#define Spi_Mode2      0x08
#define Spi_Mode3      0x0C
#define Spi_MsbFirst   0x00
#define Spi_LsbFirst   0x20

/* clock divider = (SPI2X << 2) | (SPR1 << 1) | SPR0   (datasheet table 58) */
#define Spi_Div4       0x00
#define Spi_Div16      0x01
#define Spi_Div64      0x02
#define Spi_Div128     0x03
#define Spi_Div2       0x04
#define Spi_Div8       0x05
#define Spi_Div32      0x06



#endif /* MCAL_SPI_SPI_PRIVATE_H_ */
