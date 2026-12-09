/*
 * UART_Interface.h
 *
 *  Created on: Nov 3, 2026
 *      Author: Developer
 */

#ifndef MCAL_USART_UART_INTERFACE_H_
#define MCAL_USART_UART_INTERFACE_H_

/* 1-Boud rate
 * 2-asynch
 * 3-Frame config (parity, data size, stopBit)
 * 4-Rx only, Tx only, Tx&Rx
 * 5-Polling/interrupt (which interrupt)*/

void UART_Init();

//polling
void UART_TxRawData(uint16_t Data);
uint16_t UART_RxData();

//control
void UART_EnableRx();
void UART_EnableTx();
void UART_DisableRx();
void UART_DisableTx();

#endif /* MCAL_USART_UART_INTERFACE_H_ */
