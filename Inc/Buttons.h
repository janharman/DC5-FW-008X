/*
 * Buttons.h
 *
 *  Created on: 15. 10. 2014
 *      Author: Jan
 */

#ifndef BUTTONS_H_
#define BUTTONS_H_

#include "dc5_Globals.h"

//****************************************************************
// #include MCU aware header files (e.g. reading port...)
//****************************************************************
extern unsigned int Buttons_LongPress;
extern unsigned int Buttons_Pressed;
extern unsigned int Buttons_Released;
extern unsigned int Buttons_Down;

// Call every 10 ms
void Scan_Buttons(void);
// Call for restore autorepeat delay for all buttons
void RestoreAutorepeatDelay(void);

//****************************************************************
// Relocatable definitions
//
// Change #define expressions to fit to your MCU type
//****************************************************************

// Aliases for bits occupy buttons
#define	BUTTON_ESCAPE			0x001
#define BUTTON_DOWN				0x002
#define BUTTON_UP				0x004
#define BUTTON_ENTER			0x008
#define NO_KEY_PRESS_ACTION		0x080;

// Mask for buttons used for autorepeat function
#define AUTOREP_BTNS		(BUTTON_DOWN | BUTTON_UP)
#define ALL_BUTTONS_MASK	(AUTOREP_BTNS | BUTTON_ESCAPE | BUTTON_ENTER)

// Reading all buttons
#define BUTTONS_STATUS		(~(((GPIOB->IDR >>12)&1) | ((GPIOA->IDR >>10)&6) | (GPIOB->IDR & 8)) & ALL_BUTTONS_MASK)

// Display Off Time if no key is pressed. The number is in 10 ms units. Number of seconds * 100
#define DISPLAY_OFF_TIME_NO_KEY_PRESS	1000

// Aliases for button actions
#define BUTTON_ESCAPE_PRESSED		(Buttons_Pressed & BUTTON_ESCAPE)
#define BUTTON_DOWN_PRESSED			(Buttons_Pressed & BUTTON_DOWN)
#define BUTTON_UP_PRESSED			(Buttons_Pressed & BUTTON_UP)
#define BUTTON_ENTER_PRESSED		(Buttons_Pressed & BUTTON_ENTER)
#define BUTTON_ANY_PRESSED			(Buttons_Pressed & ALL_BUTTONS_MASK)

//****************************************************************

#endif /* BUTTONS_H_ */
