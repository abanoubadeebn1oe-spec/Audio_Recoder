/*
 * ATmega32Register.h
 *
 *  Created on: Sep 2, 2026
 *      Author: Developer
 */

#ifndef MCAL_ATMEGA32REGISTERS_H_
#define MCAL_ATMEGA32REGISTERS_H_

#include <stdint.h>

//#define _SetAddress8bit(address)  *((volatile uint8_t*)address)


#define SREG_Reg 		*((volatile uint8_t*)0x5F)
//DIO registers
#define DDRA_Reg 		*((volatile uint8_t*)0x3A)
#define DDRB_Reg 		*((volatile uint8_t*)0x37)
#define DDRC_Reg 		*((volatile uint8_t*)0x34)
#define DDRD_Reg 		*((volatile uint8_t*)0x31)

#define PORTA_Reg 		*((volatile uint8_t*)0x3B)
#define PORTB_Reg 		*((volatile uint8_t*)0x38)
#define PORTC_Reg 		*((volatile uint8_t*)0x35)
#define PORTD_Reg 		*((volatile uint8_t*)0x32)

#define PINA_Reg 		*((volatile uint8_t*)0x39)
#define PINB_Reg 		*((volatile uint8_t*)0x36)
#define PINC_Reg 		*((volatile uint8_t*)0x33)
#define PIND_Reg    	*((volatile uint8_t*)0x30)

//EXTI registers
#define MCUCR_Reg      *((volatile uint8_t*)0x55)
#define MCUCSR_Reg	   *((volatile uint8_t*)0x54)
#define GICR_Reg       *((volatile uint8_t*)0x5B)
#define GIFR_Reg       *((volatile uint8_t*)0x5A)

//ADC registers
#define ADMUX_Reg      *((volatile uint8_t*)0x27)
#define ADCSRA_Reg     *((volatile uint8_t*)0x26)
#define ADCH_Reg       *((volatile uint8_t*)0x25)
#define ADCL_Reg       *((volatile uint8_t*)0x24)
#define ADCData_Reg    *((volatile uint16_t*)0x24)
#define SFIOR_Reg      *((volatile uint8_t*)0x50)

//timer0 registers
#define TCCR0_Reg	   *((volatile uint8_t*)0x53)
#define TCNT0_Reg	   *((volatile uint8_t*)0x52)
#define OCR0_Reg	   *((volatile uint8_t*)0x5C)
#define TIMSK_Reg	   *((volatile uint8_t*)0x59)
#define TIFR_Reg	   *((volatile uint8_t*)0x58)

//timer1 registers
#define TCCR1A_Reg	   *((volatile uint8_t*)0x4F)
#define TCCR1B_Reg	   *((volatile uint8_t*)0x4E)
#define TCNT1_Reg	   *((volatile uint16_t*)0x4C)
#define OCR1A_Reg	   *((volatile uint16_t*)0x4A)
#define OCR1B_Reg	   *((volatile uint16_t*)0x48)
#define ICR1_Reg	   *((volatile uint16_t*)0x46)

//UART registers
#define UDR_Reg	       *((volatile uint8_t*)0x2C)
#define UCSRA_Reg	   *((volatile uint8_t*)0x2B)
#define UCSRB_Reg	   *((volatile uint8_t*)0x2A)
#define UCSRC_Reg	   *((volatile uint8_t*)0x40)
#define UBRRH_Reg	   *((volatile uint8_t*)0x40)
#define UBRRL_Reg	   *((volatile uint8_t*)0x29)

/*SPI registers*/
#define SPCR_Reg       *((volatile uint8_t*)0x2D)
#define SPSR_Reg       *((volatile uint8_t*)0x2E)
#define SPDR_Reg       *((volatile uint8_t*)0x2F)

/*TWI registers*/
#define TWDR_Reg       *((volatile uint8_t*)0x23)
#define TWAR_Reg       *((volatile uint8_t*)0x22)
#define TWSR_Reg       *((volatile uint8_t*)0x21)
#define TWBR_Reg       *((volatile uint8_t*)0x20)
#define TWCR_Reg       *((volatile uint8_t*)0x56)

#endif /* MCAL_ATMEGA32REGISTERS_H_ */
