/*
 * dc4_DSL_Globals.c
 *
 *  Created on: 12. 2. 2019
 *      Author: J�n Harman
 */

#include <dc5_SPL_Globals.h>

unsigned int				DMX_XLR_Value[MAX_USED_DMX_CHANNELS];
unsigned int				DMX_CRMX_Value[MAX_USED_DMX_CHANNELS];
unsigned int		 		HTP_value[MAX_USED_DMX_CHANNELS];
unsigned int		 		OUT_value[MAX_USED_DMX_CHANNELS];
unsigned int		 		BAR_value[MAX_USED_DMX_CHANNELS];

unsigned char				DmxXLR_Data[MAX_USED_DMX_CHANNELS+1];
unsigned int				RDM_Calibration_Data_4CH[4];			// Calibration data recived by RDM
unsigned int				MaxPowerAchieved;
unsigned int				CWGR_Output_PWM_for_PC[4];				// Returned value for PC calibration application
unsigned int				DispChannelValType;


/* END */
