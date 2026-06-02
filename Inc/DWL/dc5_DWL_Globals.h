/*
*********************************************************************************************

*********************************************************************************************
*/
#ifdef COMPILATION_FOR__DWL

#ifndef DC4_DWL_GLOBALS_H_
#define DC4_DWL_GLOBALS_H_

/**************** COMPILATIONS **********************/

#define DW3DSH03_VERSION

/* -------------- DW3DSH03 -------------------
 * Driver hardware vylepsena verze DW3DSH02
 */
#ifdef DW3DSH03_VERSION
#define CONFIGURATION_STRING			"CA1W4"
#define CALIBR_ABS_NUM
#define PWM_MINIMUM_VISIBLE_LIGHT		10
#define CALIBRATION_MINIMUM_VALUE		100
#define LIGHT_CTRL_FREQUENCY			120
#endif

/************ END OF COMPILATIONS *******************/

#define MAX_USED_DMX_CHANNELS			3
#define NUM_OF_DIMMERS					1
#define CALIBRATION_DATA_ARR_SIZE		1		// not used
#define IN_OUT_SIGNAL_BAR_WIDTH			108
#define LED_DMX__NORMAL_FUNCTION

extern unsigned int		 		Dimmer_htp_value;
extern unsigned int				Dimmer_filtered_value;
extern unsigned int				Display_normalized_linear;
extern unsigned int				Display_normalized_squared;
extern unsigned int				Display_normalized_offset;
extern unsigned int				Display_reduced_power;
extern unsigned int				Display_pwm_output;

extern unsigned char				DmxXLR_Data;
extern unsigned int					DMX_XLR_Value;
extern unsigned int					DMX_CRMX_Value;

// FLASH - CALIBRATION DATA
//extern const int FLASH_Calibration_Data[CALIBRATION_DATA_ARR_SIZE];

#endif /* DC4_DWL_GLOBALS_H_ */

#endif
