/*
 * LCD_Config.h
 *
 *  Created on: Sep 8, 2026
 *      Author: Developer
 */

#ifndef HAL_LCD_LCD_CONFIG_H_
#define HAL_LCD_LCD_CONFIG_H_

#define Lcd_Mode      Lcd_8BitMode
#define Lcd_RSPin     DIO_Pin7
#define Lcd_RSGroup   DIO_GroupD

#define Lcd_RWPin     DIO_Pin6
#define Lcd_RWGroup   DIO_GroupD

#define Lcd_EPin      DIO_Pin5
#define Lcd_EGroup    DIO_GroupD

#if Lcd_Mode==Lcd_8BitMode
	#define Lcd_DataGroup   DIO_GroupB
#elif Lcd_Mode==Lcd_4BitMode
	#define Lcd_D4Pin      DIO_Pin4
	#define Lcd_D4Group    DIO_GroupC
	#define Lcd_D5Pin      DIO_Pin5
	#define Lcd_D5Group    DIO_GroupC
	#define Lcd_D6Pin      DIO_Pin6
	#define Lcd_D6Group    DIO_GroupC
	#define Lcd_D7Pin      DIO_Pin7
	#define Lcd_D7Group    DIO_GroupC
#else
	#error "Invalid LCD Mode"
#endif


#define Lcd_FunctionSet     Lcd_8bit2Line5x8F
#define Lcd_DisplayOnOff    Lcd_CursorBlinking
#define Lcd_EntryMode       Lcd_RightNoShift


#endif /* HAL_LCD_LCD_CONFIG_H_ */
