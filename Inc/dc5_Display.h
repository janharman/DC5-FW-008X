/*
 * dc4_Display.h
 *
 *  Created on: 12. 2. 2019
 *      Author: J�n Harman
 */

#ifndef DC4_DISPLAY_H_
#define DC4_DISPLAY_H_

/* GLOBAL VARIABLES */
extern unsigned int DispTimeoutCounter;			// display is changed after Timeout elapses

void resetDisplay(void);
void initDisplay(void);
void Refresh_Display_Content(void);
void IconManager(void);
void CopyCalibrationData(void);

#endif /* DC4_DISPLAY_H_ */
