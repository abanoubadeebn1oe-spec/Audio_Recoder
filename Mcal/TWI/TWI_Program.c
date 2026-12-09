/*
 * TWI_Program.c
 *
 *  Created on: Nov 27, 2026
 *      Author: Abanob
 */

//#include "TWI_Interface.h"
//
///*Master Mode */
//void TWI_InitMaster(void)
//{
//	/*
//	 * 1. Select the Bit Rate (SCL-Freq)
//	 * 2. Select the Prescaler value by BitMasking Law
//	 * 3. Assign Master's Own Address in the TWAR (b7:b1)
//	 * 		TWAR = TWI_MyOwnAddress << 1 ;
//	 * 4. Enable the TWI peripheral
//	 * */
//
//}
///*   0 1 2 -> 0x07
// *   1 1 1
// *
// *   reading ->  3 4 5 6 7
// * (Reg & ~Mask) | New Value  ;
// * (Reg & ~Mask) -> Clear for My Secific Bits (0 1 2 )
//				  -> Read Value for Another Bits  (3 4 5 6 7 )
//*/
//uint8_t Master_SendStart(void)
//{
//	uint8_t ErrorState = TWI_NoError;
//	/*1. Sent Start Condition : Clear Flag , Enable Start Bit , Enable TWI*/
//	TWCR = (1<<TWINT) | (1<<TWSTA) | (1<<TWEN);
//	/* 2. wait until Start Condition is Transmitted (TWINT flag is set)*/
//	while(GetBit(TWCR,TWINT)==0)
//	{
//		/*TimeOut*/
//	}
//	/*Check if the TWI Status indicates a successful start condition */
//	if((TWSR & ~ 0x07) != 0x08)
//	{
//		ErrorState = TWI_StartError ;
//	}
//
//	return ErrorState ;
//}
//uint8_t Master_SendRepeatStart(void)
//{
//	/* 1. Sent Start Condition : Clear Flag , Enable Start Bit , Enable TWI*/
//	/* 2. wait until Start Condition is Transmitted (TWINT flag is set)*/
//	/* 3. Check if the TWI Status indicates a successful start condition */
//	/* 4. return Error Status */
//}
//uint8_t Master_SendSLA_W(uint8_t SlaveAddress)
//{
//	/* Start-SLA+R/W
//	 * 1. Handle the Slave Address In Data Register And Handle the Write Bit*/
//		TWDR =  SlaveAddress <<1 ; /*SLA from B7:B1*/
//		ClearBit(TWDR,0);
//	/* 2.Sent the SLA With Write : Clear Flag , Enable TWI*/
//		TWCR = (1<<TWINT) | (1<<TWEN);
//	/* 3. Wait for the Transmission to Complete*/
//		while(GetBit(TWCR,TWINT)==0)
//		{
//
//		}
//	/* 4. Check if SlA+W Req was Transmitted and ACK Received*/
//		if((TWSR &~0x07)!=0x18)
//		{
//			ErrorState = TWI_SLAWithWriteReqError;
//		}
//
//		return ErrorState;
//}
//uint8_t Master_SendSLA_R(uint8_t SlaveAddress)
//{
//	/* Start-SLA+R/W - Data
//	 * 1. Handle the Slave Address In Data Register And Handle the Write Bit*/
//		TWDR =  SlaveAddress <<1 ; /*SLA from B7:B1*/
//		SetBit(TWDR,0);
//	/* 2.Sent the SLA With Write : Clear Flag , Enable TWI*/
//		TWCR = (1<<TWINT) | (1<<TWEN);
//	/* 3. Wait for the Transmission to Complete*/
//		while(GetBit(TWCR,TWINT)==0)
//		{
//
//		}
//	/* 4. Check if SlA+W Req was Transmitted and ACK Received*/
//		if((TWSR &~0x07)!=0x40)
//		{
//			ErrorState = TWI_SLAWithReadReqError;
//		}
//
//		return ErrorState;
//}
//uint8_t Master_SendDataByte(uint8_t Data)
//{
//	/*
//	 * 1. Load the Data byte into Data Reg (TWDR)
//	 * 2. Sent Data : Clear Flag , Enable TWI
//	 * 3. Wait for the Transmission to Complete
//	 * 4. Check if Data was Transmitted and ACK Received*/
//}
//uint8_t Master_ReceiveDataByte(uint8_t *Data)
//{
//	uint8_t ErrorState = TWI_NoError;
//	if(Data !=NULL)
//	{
//		/*Clear Data Register Before Rx*/
//		TWDR = 0 ;
//		/*Clear Flag & Enable TWI & Enable ACK Generation*/
//		TWCR = (1<<TWINT)|(1<<TWEN)|(1<<TWEA);
//		/*Wait for the Rx Complete*/
//		while(GetBit(TWCR,TWINT)==0)
//		{
//
//		}
//		/*Check if Data was Received*/
//		if((TWSR &~0x07)!=0x50)
//		{
//			ErrorState = TWI_RXDataWithACKError;
//		}
//		else
//		{
//			*Data = TWDR
//		}
//	}
//	else
//	{
//
//	}
//	return ErrorState ;
//}
//void TWI_SendStop(void)
//{
//
//	/*
//	 * 1. Sent Stop Condition : Clear Flag , Enable Stop Bit , Enable TWI
//	 * 2. Wait until Stop Condition is executed (TWSTO is Clear Automatically)
//	 *  */
//
//
//}
