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
#define CONFIGURATION_STRING			"CT4P7"
#define CALIBR_ABS_NUM
#define LIGHT_CTRL_FREQUENCY			120
#endif

/************ END OF COMPILATIONS *******************/

#define MAX_USED_DMX_CHANNELS			4
#define NUM_OF_DIMMERS					4
#define EXTERNAL_TEMPERATURE_SENSOR_IS_USED
#define IN_OUT_SIGNAL_BAR_WIDTH			108
#define WORKLIGHT_LEVEL_CHANNELLS		2		// IC
#define LED_DMX__FLASH_IF_DISPLAY_OFF
#define LOGO_TSDIMMERS

extern unsigned int					DMX_XLR_Value[MAX_USED_DMX_CHANNELS];
extern unsigned int					DMX_CRMX_Value[MAX_USED_DMX_CHANNELS];
extern unsigned int		 			HTP_value[MAX_USED_DMX_CHANNELS];
extern unsigned int			 		OUT_value[MAX_USED_DMX_CHANNELS];
extern unsigned int			 		BAR_value[MAX_USED_DMX_CHANNELS];

extern unsigned char				DmxXLR_Data[MAX_USED_DMX_CHANNELS+1];
extern unsigned int					RDM_Calibration_Data_4CH[4];			// Calibration data recived by RDM
extern unsigned int					MaxPowerAchieved;
extern unsigned int					CWGR_Output_PWM_for_PC[4];				// Returned value for PC calibration application
extern unsigned int					DispChannelValType;						// Switching value on dislpay

#endif /* DC5_DSL_GLOBALS_H_ */
