/*
 * UART_Private.h
 *
 *  Created on: Nov 3, 2026
 *      Author: Developer
 */

#ifndef MCAL_USART_UART_PRIVATE_H_
#define MCAL_USART_UART_PRIVATE_H_

#include "../Atmega32Registers.h"

typedef enum
{
	//UCSRA_Reg
	MPCM,
	U2X,
	PE,
	DOR,
	FE,
	UDRE,
	TXC,
	RXC,
	//USCRB_Reg
	TXB8=0,
	RXB8,
	UCSZ2,
	TXEN,
	RXEN,
	UDRIE,
	TXCIE,
	RXCIE,
	//UCSRC_Reg
	UCPOL=0,
	UCSZ0,
	UCSZ1,
	USBS,
	UPM0,
	UPM1,
	UMSEL,
	URSEL,
}Uart_BitName_t;

typedef enum
{
	Asynch_NormalSpeed,
	Asynch_DoubleSpeed=0x02,
}Uart_SpeedMode_t;

typedef enum
{
	Uart_TxDisable=0x00,
	Uart_TxEnable=0x08,
	Uart_RxDisable=0x00,
	Uart_RxEnable=0x10,
	Uart_BothDisable=0x00,
	Uart_BothEnable=0x18,
}Uart_OperationsMode_t;


#endif /* MCAL_USART_UART_PRIVATE_H_ */
