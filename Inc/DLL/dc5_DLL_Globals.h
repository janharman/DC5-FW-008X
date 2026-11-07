/*
*********************************************************************************************

*********************************************************************************************
*/
#ifdef COMPILATION_FOR__DLL

#ifndef DC4_DLL_GLOBALS_H_
#define DC4_DLL_GLOBALS_H_

/**************** COMPILATIONS **********************/

//#define DRIVER_VERSION__DSLDH03
#define DRIVER_VERSION__A4DH00

#ifdef DRIVER_VERSION__A4DH00
#define CONFIGURATION_STRING			"CA6L7"
#define CALIBR_ABS_NUM
#define LIGHT_CTRL_FREQUENCY			120
#define NUM_OF_PWM_CHANNELS				6
#endif
#ifdef DRIVER_VERSION__DSLDH03
#define CONFIGURATION_STRING			"CA4L6"
#define CALIBR_ABS_NUM
#define LIGHT_CTRL_FREQUENCY			120
#define NUM_OF_PWM_CHANNELS				4
#endif

/************ END OF COMPILATIONS *******************/

#define MAX_USED_DMX_CHANNELS			7
#define MAX_USED_DIMMING_CHANNELS		5
#define DMX_XLR_BUFFER_SIZE				8		// must be 8 due to copy 2 integers (last 2 bytes are not used)
#define NUMBER_OF_CCT_VALUES			3
#define CCT_3200_K						0
#define CCT_4400_K						1
#define CCT_5600_K						2
#define NUM_OF_DIMMERS					4
#define CALIBRATION_PROCESS				(Actual_Screen_Number == DISP_NR_CCT_CALIBRATION)
#define DMX_CHANNELS__FOR_ICS			3
#define DMX_CHANNELS__FOR_CWGRI			5
#define CALIBRATION_DATA_ARR_SIZE		26
#define FLASH_CALIBRATION_ARR_SIZE		CALIBRATION_DATA_ARR_SIZE*4
#define EXTERNAL_TEMPERATURE_SENSOR_IS_USED
#define IN_OUT_SIGNAL_BAR_WIDTH			25
#define WORKLIGHT_LEVEL_CHANNELLS		5		// RGBWI
#define DEVICE_CAN_BE_CALIBRATED
#define LED_DMX__FLASH_IF_DISPLAY_OFF

#ifdef DEBUG_MODE
//#define GET_EXTERNAL_TEMPERATURE_FROM_DMX_4
//#undef EXTERNAL_TEMPERATURE_SENSOR_IS_USED
#endif

extern int							DisplayAfterCalibr[NUM_OF_DIMMERS];
extern int							DisplayTempDiff25;
extern int							DispChannelOutput[4];					// output data after power sharing
extern unsigned int					DMX_XLR_Value[MAX_USED_DMX_CHANNELS];
extern unsigned int					DMX_CRMX_Value[MAX_USED_DMX_CHANNELS];
extern int							DispPowerCorrection;			// temperature power correction
extern unsigned char				DmxXLR_Data[DMX_XLR_BUFFER_SIZE];
extern const char					SvcDataText[4];
extern const char *					SvcDataTxt;
extern int							DispChannelValue[4];					// displayed channel values are switched by user
extern unsigned int					RDM_Calibration_Data_4CH[4];			// Calibration data recived by RDM
extern unsigned int					MaxPowerAchieved;
extern unsigned int					CWGR_Output_PWM_for_PC[4];				// Returned value for PC calibration application
extern unsigned int					DispChannelValType;						// Switching value on dislpay

extern unsigned int			 		RGBWI_htp_value[MAX_USED_DMX_CHANNELS];
extern float						RGBW_max_normalized_input;
extern float 						RGBW_normalized_squared[NUM_OF_DIMMERS];
extern float						RGBW_relative_normal_input[NUM_OF_DIMMERS];
extern float 						RGBW_calibrated[NUM_OF_DIMMERS];
extern unsigned int					Disp_RGBW_Normal_Sq[NUM_OF_DIMMERS];
extern unsigned int					Disp_RGBW_color_booster[NUM_OF_DIMMERS];
extern const char					UnitCCTTxt[NUMBER_OF_CCT_VALUES][8];


// FLASH - CALIBRATION DATA
/*---------------------------------------------------------------------------------------------------
 * Calibration Data Structure:
 * --------------------------------------------------------------------------------------------------
 *			  3200K	    			|			  4400K					|			  5600k
 * --------------------------------------------------------------------------------------------------
 * 		00:R-32-L	01:R-32-H		|		08:R-44-L	09:R-44-H		|		16:R-56-L	17:R-56-H
 * 		02:G-32-L	03:G-32-H		|		10:G-44-L	11:G-44-H		|		18:G-56-L	19:G-56-H
 * 		04:B-32-L	05:B-32-H		|		12:B-44-L	13:B-44-H		|		20:B-56-L	21:B-56-H
 * 		06:W-32-L	07:W-32-H		|		14:W-44-L	15:W-44-H		|		22:W-56-L	23:W-56-H
 * --------------------------------------------------------------------------------------------------
 */
extern const int FLASH_Calibration_Data[CALIBRATION_DATA_ARR_SIZE];

#endif /* DC4_DLL_GLOBALS_H_ */

#endif
