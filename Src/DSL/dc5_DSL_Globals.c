/*
 * dc4_DSL_Globals.c
 *
 *  Created on: 12. 2. 2019
 *      Author: J�n Harman
 */

#ifdef COMPILATION_FOR__DSL

#include <dc5_DSL_Globals.h>

unsigned int		 		IC_htp_value[MAX_USED_DMX_CHANNELS];
int							DisplayAfterCalibr[NUM_OF_DIMMERS] = {0, 0, 0, 0};
int							DisplayTempDiff35;
int							DispChannelOutput[4];					// output data after power sharing
int							DispChaIntstProc[4];					// output data after intensity process / calibration
unsigned int		 		CWGRI_htp_value[MAX_USED_DMX_CHANNELS];
unsigned int				DMX_XLR_Value[MAX_USED_DMX_CHANNELS];
unsigned int				DMX_CRMX_Value[MAX_USED_DMX_CHANNELS];
int							DispPowerCorrection;			// temperature power correction
unsigned char				DmxXLR_Data[MAX_USED_DMX_CHANNELS+1];
const char					SvcDataText[4] = {"XCHN"};
const char *				SvcDataTxt;
int							DispChannelValue[4];					// displayed channel values are switched by user
unsigned int				RDM_Calibration_Data_4CH[4];			// Calibration data recived by RDM
unsigned int				MaxPowerAchieved;
unsigned int				CWGR_Output_PWM_for_PC[4];				// Returned value for PC calibration application
unsigned int				DispChannelValType;

// FLASH - CALIBRATION DATA	(See record structure in header file)
__attribute__((section(".flash_CalibrationData")))
#ifdef DEFAULT_CALIBRATION_DATA
const int FLASH_Calibration_Data[CALIBRATION_DATA_ARR_SIZE] = {
		/* 3200 CW L */ 200000,
		/* 3200 CW D */	10000,
		/* 3200 WW L */	800000,
		/* 3200 WW D */	10000,
		/* 3200 GR L */	300000,
		/* 3200 GR D */	10000,
		/* 3200 RD L */	600000,
		/* 3200 RD D */	10000,
		/* 4400 CW L */ 500000,
		/* 4400 CW D */	10000,
		/* 4400 WW L */	500000,
		/* 4400 WW D */	10000,
		/* 4400 GR L */	500000,
		/* 4400 GR D */	10000,
		/* 4400 RD L */	500000,
		/* 4400 RD D */	10000,
		/* 5600 CW L */ 800000,
		/* 5600 CW D */	10000,
		/* 5600 WW L */	200000,
		/* 5600 WW D */	10000,
		/* 5600 GR L */	600000,
		/* 5600 GR D */	10000,
		/* 5600 RD L */	300000,
		/* 5600 RD D */	10000
};
#else
const int FLASH_Calibration_Data[CALIBRATION_DATA_ARR_SIZE] = {
		/* 3200 CW L */ 140000,
		/* 3200 CW D */	0,
		/* 3200 WW L */	795000,
		/* 3200 WW D */	0,
		/* 3200 GR L */	520000,
		/* 3200 GR D */	0,
		/* 3200 RD L */	710000,
		/* 3200 RD D */	0,
		/* 4400 CW L */ 545000,
		/* 4400 CW D */	0,
		/* 4400 WW L */	470000,
		/* 4400 WW D */	0,
		/* 4400 GR L */	440000,
		/* 4400 GR D */	0,
		/* 4400 RD L */	430000,
		/* 4400 RD D */	0,
		/* 5600 CW L */ 915000,
		/* 5600 CW D */	0,
		/* 5600 WW L */	140000,
		/* 5600 WW D */	0,
		/* 5600 GR L */	200000,
		/* 5600 GR D */	0,
		/* 5600 RD L */	415000,
		/* 5600 RD D */	0
};
#endif

#endif
/* END */
