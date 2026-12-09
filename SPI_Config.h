/*
 * SPI_Config.h
 *
 *  Created on: Dec 9, 2026
 *      Author: Developer
 */

#ifndef MCAL_SPI_SPI_CONFIG_H_
#define MCAL_SPI_SPI_CONFIG_H_

#define Spi_Mode         Spi_Mode0
#define Spi_DataOrder    Spi_MsbFirst
#define Spi_ClockSelect  Spi_Div32      /* 8 MHz / 32 = 250 kHz: legal for SD init (<= 400 kHz) */
#define Spi_TimeOutCount 20000UL        /* loop count per byte before giving up */

#endif /* MCAL_SPI_SPI_CONFIG_H_ */
