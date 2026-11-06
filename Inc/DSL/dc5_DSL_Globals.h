/*
*********************************************************************************************

*********************************************************************************************
*/
#ifndef DC5_DSL_GLOBALS_H_
#define DC5_DSL_GLOBALS_H_

/**************** COMPILATIONS **********************/

#define DSLDH05_VERSION

/* -------------- DSLDH05 -------------------
 *
 */
#ifdef DSLDH05_VERSION
#define CONFIGURATION_STRING			"CA4S7"
#define CALIBR_ABS_NUM
#define LIGHT_CTRL_FREQUENCY			120
#endif

/************ END OF COMPILATIONS *******************/

#define MAX_USED_DMX_CHANNELS			4
#define NUMBER_OF_CCT_VALUES			3
#define CCT_3200_K						0
#define CCT_4400_K						1
#define CCT_5600_K						2
#define NUM_OF_DIMMERS					4
#define CALIBRATION_PROCESS				(Actual_Screen_Number == DISP_NR_CCT_CALIBRATION)
#define DMX_CHANNELS__FOR_ICS			3
#define DMX_CHANNELS__FOR_CWGRI			5
#define CALIBRATION_DATA_ARR_SIZE		24
#define FLASH_CALIBRATION_ARR_SIZE		CALIBRATION_DATA_ARR_SIZE*4
#define EXTERNAL_TEMPERATURE_SENSOR_IS_USED
#define IN_OUT_SIGNAL_BAR_WIDTH			108
#define WORKLIGHT_LEVEL_CHANNELLS		2		// IC
#define DEVICE_CAN_BE_CALIBRATED
#define LED_DMX__FLASH_IF_DISPLAY_OFF
#define WORKLIGHT_IS_PRESENT

#ifdef DEBUG_MODE
//#define GET_EXTERNAL_TEMPERATURE_FROM_DMX_4
//#undef EXTERNAL_TEMPERATURE_SENSOR_IS_USED
#endif
#define SHOW_DISPLAY_OUTPUT_AFTER_INTENSITY_CALBRATION

extern unsigned int		 			IC_htp_value[MAX_USED_DMX_CHANNELS];
extern int							DisplayAfterCalibr[NUM_OF_DIMMERS];
extern int							DisplayTempDiff35;
extern int							DispChannelOutput[4];					// output data after power sharing
extern int							DispChaIntstProc[4];					// output data after intensity process / calibration
extern unsigned int		 			CWGRI_htp_value[MAX_USED_DMX_CHANNELS];
extern unsigned int					DMX_XLR_Value[MAX_USED_DMX_CHANNELS];
extern unsigned int					DMX_CRMX_Value[MAX_USED_DMX_CHANNELS];
extern int							DispPowerCorrection;			// temperature power correction
extern unsigned char				DmxXLR_Data[MAX_USED_DMX_CHANNELS+1];
extern const char					SvcDataText[4];
extern const char *					SvcDataTxt;
extern int							DispChannelValue[4];					// displayed channel values are switched by user
extern unsigned int					RDM_Calibration_Data_4CH[4];			// Calibration data recived by RDM
extern unsigned int					MaxPowerAchieved;
extern unsigned int					CWGR_Output_PWM_for_PC[4];				// Returned value for PC calibration application
extern unsigned int					DispChannelValType;						// Switching value on dislpay

// FLASH - CALIBRATION DATA
/*--------------------------------------------------------------------------------------------
 * Calibration Data Structure:
 * ---------------------------
 * 00:CW-32-L		01:CW-32-H		02:CW-44-L		03:CW-44-H		04:CW-56-L		05:CW-56-H
 * 06:WW-32-L		07:WW-32-H		08:WW-44-L		09:WW-44-H		10:WW-56-L		11:WW-56-H
 * 12:RD-32-L		13:RD-32-H		14:RD-44-L		15:RD-44-H		16:RD-56-L		17:RD-56-H
 * 18:GR-32-L		19:GR-32-H		20:GR-44-L		21:GR-44-H		22:GR-56-L		23:GR-56-H
 * --------------------------------------------------------------------------------------------
 */
extern const int FLASH_Calibration_Data[CALIBRATION_DATA_ARR_SIZE];

#endif /* DC5_DSL_GLOBALS_H_ */

