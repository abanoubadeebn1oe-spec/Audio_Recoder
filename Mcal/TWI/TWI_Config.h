/*
 * TWI_Config.h
 *
 *  Created on: Nov 27, 2026
 *      Author: Abanob
 */

#ifndef MCAL_TWI_TWI_CONFIG_H_
#define MCAL_TWI_TWI_CONFIG_H_


/*
 * TWI Mode
 * Master / Slave*/
/*
 * if you work on Master
 * - TWPS -> Prescaler (4^0 / 4^1 / 4^2 /4^3)
 * - Select the BitRate -> TWBR
 * - SCLFreq= CPUFreq / 16+(2+TWBR * 4^TWPS) */

/*if you master or Slave must be Select my Own Address
 * TWI_MyOwnAddress */

#endif /* MCAL_TWI_TWI_CONFIG_H_ */
