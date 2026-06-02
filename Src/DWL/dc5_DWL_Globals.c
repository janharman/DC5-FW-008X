/*
 * dc4_Globals.c
 *
 *  Created on: 12. 2. 2019
 *      Author: J�n Harman
 */

#ifdef COMPILATION_FOR__DWL

#include <dc5_DWL_Globals.h>

unsigned int 				Dimmer_htp_value;
unsigned int				Dimmer_filtered_value;
unsigned int				Display_normalized_linear;
unsigned int				Display_normalized_squared;
unsigned int				Display_normalized_offset;
unsigned int				Display_reduced_power;
unsigned int				Display_pwm_output;

unsigned char				DmxXLR_Data;
unsigned int				DMX_XLR_Value;
unsigned int				DMX_CRMX_Value;

// FLASH - CALIBRATION DATA	(See record structure in header file)
//__attribute__((section(".flash_CalibrationData")))
//const int FLASH_Calibration_Data[CALIBRATION_DATA_ARR_SIZE] = {
//	0
//};

#endif
/* END */
