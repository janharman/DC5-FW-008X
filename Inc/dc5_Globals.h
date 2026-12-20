/*
 * dc5_Globals.h
 *
 *  Created on: Apr 13, 2025
 *      Author: harma
 */

#ifndef INC_DC5_GLOBALS_H_
#define INC_DC5_GLOBALS_H_

#define FIRMWARE_VERSION_HEX			0x5023
#define FIRMWARE_VERSION				"5023"
#define APPLICATION_FW_VERSION			"F"FIRMWARE_VERSION
#define FIRMWARE_DATE					0x00260602
#define FIRMWARE_DATE_TXT				"260602"
										// SERIAL NUMBER IS IN dc5_RdmDef.h

#define HARDWARE_ID_DC5					0x0DC50000

//#define HARDWARE_VERSION_DC5_H00A
//#define HARDWARE_VERSION_DC5_H01A				// OLED Display SSD1306
//#define HARDWARE_VERSION_DC5_H01B				// OLED Display SH1106
//#define HARDWARE_VERSION_DC5_H01C				// OLED Display SSD1306 s predelanym HW pin BS0 na GND
//#define HARDWARE_VERSION_DC5_H02A				// OLED Display SSD1306
#define HARDWARE_VERSION_DC7_H00A			// DC7

#ifdef  HARDWARE_VERSION_DC7_H00A
#define DISPLAY_CTRL_4WIRE_SPI
#define DC5_HW_VERSION					"H700A"
#define DC5_HW_VERSION_HEX				0x700A
#define DISPLAY_CONTROLLER_SSD1306
#define HARDWARE_TYPE__DC7
#endif
#ifdef  HARDWARE_VERSION_DC5_H02A
#define DISPLAY_CTRL_4WIRE_SPI
#define DC5_HW_VERSION					"H502A"
#define DC5_HW_VERSION_HEX				0x502A
#define DISPLAY_CONTROLLER_SSD1306
#define HARDWARE_TYPE__DC5
#endif
#ifdef  HARDWARE_VERSION_DC5_H01C
#define DISPLAY_CTRL_4WIRE_SPI
#define DC5_HW_VERSION					"H501C"
#define DC5_HW_VERSION_HEX				0x501C
#define DISPLAY_CONTROLLER_SSD1306
#define HARDWARE_TYPE__DC5
#endif
#ifdef  HARDWARE_VERSION_DC5_H01B
#define DISPLAY_CTRL_4WIRE_SPI
#define DC5_HW_VERSION					"H501B"
#define DC5_HW_VERSION_HEX				0x501B
#define DISPLAY_CONTROLLER_SH1106
#define HARDWARE_TYPE__DC5
#endif
#ifdef  HARDWARE_VERSION_DC5_H01A
#define DISPLAY_CTRL_3WIRE_SPI
#define DC5_HW_VERSION					"H501A"
#define DC5_HW_VERSION_HEX				0x501A
#define DISPLAY_CONTROLLER_SSD1306
#define HARDWARE_TYPE__DC5
#endif
#ifdef  HARDWARE_VERSION_DC5_H00A
#define DISPLAY_CTRL_3WIRE_SPI
#define DC5_HW_VERSION					"H500A"
#define DC5_HW_VERSION_HEX				0x500A
#define DISPLAY_CONTROLLER_SSD1306
#define HARDWARE_TYPE__DC5
#endif

// ************ Common defines for all compilations *************
#define FAN_MENU_IS_INCLUDED
#ifdef FAN_MENU_IS_INCLUDED
#define MANUF_SPEC_PID_FAN_MENU			1
#define SVC_ADVANCED_NUM_OF_ITEMS		6
#define SVC_ADVANCED_MENU_ITEMS_CNT		3
#define SVC_DATA_NUM_OF_ITEMS			14
#define SVC_DATA_NUM_OF_REFRESH			12
#else
#define MANUF_SPEC_PID_FAN_MENU			0
#define SVC_ADVANCED_NUM_OF_ITEMS		5
#define SVC_ADVANCED_MENU_ITEMS_CNT		2
#define SVC_DATA_NUM_OF_ITEMS			13
#define SVC_DATA_NUM_OF_REFRESH			10
#endif
// --------------------------------------------------------------

#ifdef COMPILATION_FOR__SPL
#include "dc5_SPL_Globals.h"
#endif
#ifdef COMPILATION_FOR__DWL
#include "dc5_DWL_Globals.h"
#endif
#ifdef COMPILATION_FOR__DSL
#include "dc5_DSL_Globals.h"
#endif
#ifdef COMPILATION_FOR__DLL
#include "dc5_DLL_Globals.h"
#endif

/**************************************************************************************************
* USED RESOURCES
* --------------
* TIM1		- PWM for Fan
* TIM2		- PWM for 5th output (LightCtrl)
* TIM3		- PWM for 4 outputs (LightCtrl)
* TIM6		- DMX OUTPUT BY UART1 Timed actions (UART_XLR)
* SPI2		- MODULE communication (Wifi_Crmx)
* SPI3		- DISPLAY communication (OLED_286446p)
* UART1		- DMX XLR input/output data (UART_XLR)
* UART2		- CRMX DMX data input (UART_Crmx)
***************************************************************************************************/

#define DEBUG_CRMX_VALUES_AS_PWM_SPEED

#define CORE_FREQUENCY_HZ				250000000		// 250 MHz
#define SYSTICK_TIMER_FREQUENCY_HZ		2000			// 500 us loop
#define TASK_HANDLE_FREQUENCY(hz)		(SYSTICK_TIMER_FREQUENCY_HZ/hz)

#ifdef HARDWARE_TYPE__DC7
#define LED_DMX_ON					(GPIOH->BSRR = GPIO_BSRR_BR1)
#define LED_DMX_OFF					(GPIOH->BSRR = GPIO_BSRR_BS1)
#define LED_DMX_TGL					(GPIOH->ODR ^= GPIO_ODR_1)
#else
#define LED_DMX_ON					(GPIOA->BSRR = GPIO_BSRR_BR2)
#define LED_DMX_OFF					(GPIOA->BSRR = GPIO_BSRR_BS2)
#define LED_DMX_TGL					(GPIOA->ODR ^= GPIO_ODR_6)
#endif
#define DMX_XLR_DIRECTION_TX		(GPIOA->ODR & GPIO_ODR_OD8)
#define DMX_XLR_DIR_RECEIVE			(GPIOA->BSRR = GPIO_BSRR_BR8)
#define DMX_XLR_DIR_TRANSMIT		(GPIOA->BSRR = GPIO_BSRR_BS8)
#define DMX_XLR_TRANSMIT_TX_LINE_1	(GPIOA->BSRR = GPIO_BSRR_BS9)
#define DMX_XLR_TRANSMIT_TX_LINE_0	(GPIOA->BSRR = GPIO_BSRR_BR9)
#define OLED_CS_0					GPIOB->BSRR = GPIO_BSRR_BR8
#define OLED_CS_1					GPIOB->BSRR = GPIO_BSRR_BS8
#define OLED_RES_0					GPIOC->BSRR = GPIO_BSRR_BR15
#define OLED_RES_1					GPIOC->BSRR = GPIO_BSRR_BS15
#define OLED_DC_0					GPIOC->BSRR = GPIO_BSRR_BR14
#define OLED_DC_1					GPIOC->BSRR = GPIO_BSRR_BS14
#define FAN_ROTATION_IN				(GPIOA->IDR & GPIO_IDR_ID0)
#define FAN_OUTPUT_POWER_ON			GPIOA->BSRR = GPIO_BSRR_BS4
#define FAN_OUTPUT_POWER_OFF		GPIOA->BSRR = GPIO_BSRR_BR4
// Debug LEDs
#define LED_DEBUG_D6_ON				(GPIOH->BSRR = GPIO_BSRR_BR0)
#define LED_DEBUG_D6_OFF			(GPIOH->BSRR = GPIO_BSRR_BS0)
#define LED_DEBUG_D6_TGL			(GPIOH->ODR ^= GPIO_ODR_OD0)
#ifndef HARDWARE_TYPE__DC7
#define LED_DEBUG_D7_ON				(GPIOH->BSRR = GPIO_BSRR_BR12)
#define LED_DEBUG_D7_OFF			(GPIOH->BSRR = GPIO_BSRR_BS12)
#define LED_DEBUG_D7_TGL			(GPIOH->ODR ^= GPIO_ODR_OD1)
#endif
#ifdef HARDWARE_TYPE__DC7
// Duty scale 1000000 = TIM3 4kHz dither resolution (62500 integer counts x 16 dither sub-steps, ~20bit)
// TIM2 (32bit) runs native at 500 Hz: 500000 counts -> CCR = duty/2
#define PWM_MAXIMUM_PERIOD_VALUE		1000000
#define PWM_TIM2_PERIOD_COUNTS			500000			// TIM2: 250MHz/500000 = 500 Hz (native, no dithering)
#define PWM_TIM3_ARR_DITHER_4kHz		((62500 - 1) << 4)	// TIM3: 250MHz/62500 = 4 kHz, dither format
// 20kHz mode: both timers with hardware dithering: 12500 integer counts x 16 = 200000 effective levels
#define PWM_MAXIMUM_PERIOD_VALUE_20kHz	200000
#define PWM_ARR_DITHER_20kHz			((12500 - 1) << 4)	// 250MHz/12500 = 20 kHz, dither format
#else
#define PWM_MAXIMUM_PERIOD_VALUE		62500			// TIM3: 250MHz/2/62500 = 2 kHz (DC5)
#define PWM_MAXIMUM_PERIOD_VALUE_20kHz	12500			// 250MHz/12500 = 20 kHz
#endif
#define REC_DMX_BUFFER_SIZE	513
#define MAX_SETUPABLE_DMX_ADDRESS		511

extern unsigned int		PWM_Total_Period;	// Maximum PWM period is variable according to control type
extern unsigned int		CircularCounter100us;
extern unsigned int		SavingToFlashActive;

// MENU and DISPLAY
#define ICON_EMPTY			0
#define ICON_XLR_SG			1
#define ICON_XLR_SN			2
#define ICON_MANUAL			3
#define ICON_MANUALN		4
#define ICON_SHOWER			5
#define ICON_SHOWERN		6
#define ICON_SERVICE		7
#define ICON_SERVICEN		8
#define ICON_CLR_BOX		9
#define ICON_CHK_BOX		10
#define ICON_BTN_ENTER		11
#define ICON_POTENTIOM		12
#define ICON_POTENTIOM2		13
#define ICON_WIFI_ON		14
#define ICON_WIFI_MOD		15
#define ICON_WIFI_LINK		16
#define ICON_WIFI_DMX		17
#define ICON_WIFI_XLR_NA	18
#define ICON_WIFI_XLR		19
#define ICON_BTN_UP			20
#define ICON_HOLD_LAST		21
#define ICON_HOLD_LASTN		22
#define ICON_CLEAR			23

extern unsigned int		MainMenuItemIndex;
extern unsigned int		FixtureModeMenuItemIndex;
extern unsigned int		InputControlItemIndex;
extern unsigned int		ManModMenuItemIndex;
extern unsigned int		WorklightLvlsItemIndex;
extern unsigned int		ManualLevelItemIndex;
extern unsigned int		CCTMenuItemIndex;

extern unsigned int		ServiceMenuItemIndex;
extern unsigned int		AdvancedMenuItemIndex;
extern unsigned int		DimmersSetupItemIndex;
extern unsigned int		UnitModeTypeItemIndex;
extern unsigned int		Actual_Screen_Number;
extern unsigned int		EditableItemValue;		// Editable Value. The value is fetched at display enter.
extern unsigned int		MainScreenIcon[4];
extern unsigned int		Worklight_Active;
extern unsigned int		InputOutputVal[4];
extern unsigned int		ServiceModeActive;
extern unsigned int		DmxChangedForCalibration;

#define NUMBER_OF_WORKLIGHT_LEVELS		10
extern const char				WorklightLevelTxt[NUMBER_OF_WORKLIGHT_LEVELS][4];
extern const unsigned int		WorklightLevel[NUMBER_OF_WORKLIGHT_LEVELS];
extern char *					Crmx_Text_1;
extern char *					Crmx_Text_2;

// DMX
extern unsigned int				DMX_to_XLR_Active;
extern unsigned char			DMX_XLR_RecBuffer[REC_DMX_BUFFER_SIZE+3];
extern unsigned int				DimmerNormalDisp[4];
extern unsigned int				DMX_Is_Present;
#define DMX_PR_XLR				1
#define DMX_PR_CRMX				2
#define DMX_PR_FROM_STRT 		0x80
#define DMX_PR_ANY				(DMX_PR_XLR | DMX_PR_CRMX)
//extern int						DebugDataOnDisplay;

extern unsigned int				Display_fan_output;
extern unsigned int				Display_fan_tacho;

// ANALOGUE AND MIS
extern int							CpuTemperature;
extern int							ExternalTemperature;
extern unsigned int					CpuVdd;
extern int							TotalPowerBeforeSharingX10;				// power if no sharing is done - only for display
extern int							TotalPowerBeforeSharing;				// power before sharing is done
extern int							OutputPowerAfterSharing;				// power after sharing
extern unsigned int					WritingToFlashOK;
extern unsigned int					WritingToFlashError;

// WIFI CRMX
typedef struct
{
	int				Enabled;
	int				Present;
	int				Linked;
	int				RadioSignal;
	int				DMX_oka;
	int				UnlinkByUser;
	int				DriverVersion;
	int				HardwareVersion;
	int				LinkQuality;
}
	TWifiCrmx;
extern TWifiCrmx		Wifi;

// DEBUG
extern int 				GlobalDebug[8];

typedef struct
{											//  DWL	DSL	DLL	SPL
	unsigned int	DmxAddress;				//	1	1	1
	unsigned int	WorklightEn;			// 	1	1	1
#ifndef COMPILATION_FOR__SPL
	unsigned int	WorklightLvl[6];		// 	1	2+1	5
#else
	unsigned int	ChannelAlwOn[4];		// 	1	2+1	5
	unsigned int	Reserved[2];
#endif
	unsigned int	WifiEna;				// 	1	1	1
	unsigned int	HoldLast;				// 	1	1	1
	unsigned int	WifiToXLR;				// 	1	1	1
	unsigned int	ManualMode;				// 	1	1	1
	unsigned int	ManualModLvl[6];		// 	1	1	1
	unsigned int	OffDisplay;				// 	1	1	1
	unsigned int	StroboEnabled;			// 	1	1	1
	unsigned int	FanMode;				// 	1	1	1
	unsigned int	CtrlMode;				// 	-	-	1
	unsigned int	CCT;					// 	-	-	1
	unsigned int	FadeTimeLvl;			// 	1	-	-
	unsigned int	MinimumCalibration;		//	1	-	-
	unsigned int	Output20kHz;			//	-	1	-	// DSL + DLL (DC7)
}	TUnitSettings;

// FLASH STRUCTURES
extern TUnitSettings				UnitSettings;
extern const TUnitSettings			FLASH_UnitSettings;

#define UNIT_LOGO_TSD				0
#define UNIT_LOGO_ALP				1
#define UNIT_MODE_1CH				0
#define UNIT_MODE_4CH				1
#define UNIT_MODE_IS__1_CH			(!UnitSettings.UnitMode)
#define UNIT_MODE_IS__4_CH			(UnitSettings.UnitMode)

/**********************************************************************************************
 *
 * 										RDM support
 *
 **********************************************************************************************/

#define GLOB_DMX_PRESENT_RDM			4
#define WRITE_TO_FLASH__UNIT_SETTINGS		0x08010000
#define WRITE_TO_FLASH__CALIBRATION_DATA	0x08012000
#define WRITE_TO_FLASH__PRECISION_CALIBR	0x08014000
#define WRITE_TO_FLASH__RDM_SETTINGS		0x08016000
#define WRITE_TO_FLASH__UPDATE_HISTORY		0x08017000
#define WRITE_TO_FLASH__WHRS_SETTINGS		0x08017800

extern int							DmxRS485_RDM_DataToProcess;
extern int 							DmxRS485_RDM_DiscoveryResponse;	// Number of bytes to send as discovery response
extern unsigned int					GlobRdmPresentKillCnt_Xlr;		// Delay for inactive RDM present sign
extern unsigned int					NumberOfStarts;
extern unsigned int					WorkHours10min;
extern unsigned int					RDM_Identifiing_Device;		// If set, device is indentifiing until clearing flag by RDM message

// Fan, Fade Time
#define FADE_TIME_LEVELS			6
#define NUM_OF_FAN_MODES			4
extern const char					FanMode[NUM_OF_FAN_MODES][8];
#define CTRL_MODE__5CH				0
#define CTRL_MODE__6CH				1
#define CTRL_MODE__7CH_SVC			2
#define NUM_OF_CTRL_MODES			3
extern const char					CtrlMode[NUM_OF_CTRL_MODES][8];	// Only DLL

// FLASH_PAGE --> FLASH_WHRS
extern const unsigned int			FLASH_WorkHours10min;

/*---------------------------------------------------------------------------------------------
 *	 								end of RDM support
 ---------------------------------------------------------------------------------------------*/

// FLASH - UPDATE HISTORY
extern const unsigned int			FLASH_Update_History[16];

// FLASH Write Buffer - common for normal FW and bootloader
extern unsigned int					FlashWrBuf[0x2000>>2];



#endif /* INC_DC5_GLOBALS_H_ */
