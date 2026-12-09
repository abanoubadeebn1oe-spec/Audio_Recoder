/*

 * ADC_Private.h
 *
 *  Created on: Oct 2, 2026
 *      Author: Developer
 */

#ifndef MCAL_ADC_ADC_PRIVATE_H_
#define MCAL_ADC_ADC_PRIVATE_H_

typedef enum
{
	//ADC Multiplexer Selection Register (ADCMUX).
	MUX0,
	MUX1,
	MUX2,
	MUX3,
	MUX4,
	ADLAR,
	REFS0,
	REFS1,
	//ADC Control and Status Register (ADCSRA).
	ADPS0=0,
	ADPS1,
	ADPS2,
	ADIE,
	ADIF,
	ADATE,
	ADSC,
	ADEN,
	// special function IO Register (SFIOR).
	ADTS0=5,
	ADT1,
	ADT2,

}ADC_BitName_t;


typedef enum
{
	Adc_SingelEndedChannel0,
	Adc_SingelEndedChannel1,
	Adc_SingelEndedChannel2,
	Adc_SingelEndedChannel3,
	Adc_SingelEndedChannel4,
	Adc_SingelEndedChannel5,
	Adc_SingelEndedChannel6,
	Adc_SingelEndedChannel7,
}ADC_Channel_t;

typedef enum
{
	ADC_OK,
	ADC_BUSY,
	ADC_TIMEOUT,
	ADC_INVALID_CHANNEL,
    ADC_NOT_INITIALIZED,
    ADC_NULL_POINTER,
    ADC_CONVERSION_NOT_COMPLETE
}ADC_Status_t;

#define Adc_Aref              0x00
#define Adc_Avcc              0x40
#define Adc_Internal          0xC0
#define Adc_RightAdjust       0x00
#define Adc_LeftAdjust        0x20
#define Adc_Disable           0x00
#define Adc_Enable            0x80
#define Adc_InterruptDisable  0x00
#define Adc_InterruptEnable   0x08
#define Adc_SingleMode        0x00
#define Adc_AutoMode          0x20
#define Adc_DivisionFactor2   1
#define Adc_DivisionFactor4   2
#define Adc_DivisionFactor8   3
#define Adc_DivisionFactor16  4
#define Adc_DivisionFactor32  5
#define Adc_DivisionFactor64  6
#define Adc_DivisionFactor128 7
#define Adc_FreeRunning       0x00
#define Adc_AnalogComparator  0x20
#define Adc_EXTI0             0x40
#define Adc_T0CM              0x60
#define Adc_T0OV              0x80
#define Adc_T1CMB             0xA0
#define Adc_T1OV              0xC0
#define Adc_T1CaptureEvent    0xE0

#define Adc_TriggerSourceMask 0xE0
#define Adc_ChannelMask       0x1F
#define Adc_TimeOutError      0xFFFF



#endif /* MCAL_ADC_ADC_PRIVATE_H_ */
