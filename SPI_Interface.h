/*
 * SPI_Interface.h
 *
 *  Created on: Dec 9, 2026
 *      Author: Developer
 */

#ifndef MCAL_SPI_SPI_INTERFACE_H_
#define MCAL_SPI_SPI_INTERFACE_H_

#include <stdint.h>
#include "../../Common/BitMath.h"
#include "../../Common/Definition.h"
#include "../../Common/StdTypes.h"
#include "../Atmega32Registers.h"
#include "../DIO/DIO_Interface.h"
#include "SPI_Private.h"      /* Private first: Config uses its constants */
#include "SPI_Config.h"

void    SPI_Init(void);
void    SPI_SetClock(uint8_t Divider);                         /* Spi_Div2 ... Spi_Div128 */
void    SPI_SelectSlave(uint8_t SlaveGroup, uint8_t SlavePin);     /* pin low  */
void    SPI_DeSelectSlave(uint8_t SlaveGroup, uint8_t SlavePin);   /* pin high */

/* each returns Spi_NoError, Spi_TimeOutError or Spi_NullPointerError */
uint8_t SPI_TransmitReceive(uint8_t TXData, uint8_t *RXData);
uint8_t SPI_Transmit(uint8_t TXData);
uint8_t SPI_Receive(uint8_t *RXData);                          /* sends dummy 0xFF */
uint8_t SPI_TransmitBlock(const uint8_t *Buf, uint16_t Len);
uint8_t SPI_ReceiveBlock(uint8_t *Buf, uint16_t Len);


#endif /* MCAL_SPI_SPI_INTERFACE_H_ */
