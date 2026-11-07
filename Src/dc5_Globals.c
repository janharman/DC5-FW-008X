/*
 * dc5_Globals.c
 *
 *  Created on: Apr 13, 2025
 *      Author: harma
 */

#include "dc5_Globals.h"

unsigned int		PWM_Total_Period;	// Maximum PWM period is variable according to control type
unsigned int		CircularCounter100us;
unsigned int		SavingToFlashActive;

// MENU and DISPLAY
unsigned int		MainMenuItemIndex;
unsigned int		FixtureModeMenuItemIndex;
unsigned int		InputControlItemIndex;
unsigned int		ManModMenuItemIndex;
unsigned int		WorklightLvlsItemIndex;
unsigned int		ManualLevelItemIndex;
unsigned int		CCTMenuItemIndex;

unsigned int		ServiceMenuItemIndex;
unsigned int		AdvancedMenuItemIndex;
unsigned int		DimmersSetupItemIndex;
unsigned int		UnitModeTypeItemIndex;
unsigned int		Actual_Screen_Number;
unsigned int		EditableItemValue;		// Editable Value. The value is fetched at display enter.
unsigned int		MainScreenIcon[4];
unsigned int		Worklight_Active;
unsigned int		InputOutputVal[4];
unsigned int		ServiceModeActive;
unsigned int		DmxChangedForCalibration;
const char			WorklightLevelTxt[NUMBER_OF_WORKLIGHT_LEVELS][4]={
		" 10",
		" 20",
		" 30",
		" 40",
		" 50",
		" 60",
		" 70",
		" 80",
		" 90",
		"100"
};
const unsigned int	WorklightLevel[NUMBER_OF_WORKLIGHT_LEVELS]={
		26, 51, 77, 102, 128, 153, 179, 204, 230, 255
};
char *				Crmx_Text_1;
char *				Crmx_Text_2;


// DMX
unsigned int				DMX_to_XLR_Active;
unsigned char				DMX_XLR_RecBuffer[REC_DMX_BUFFER_SIZE+3];
unsigned int				DimmerNormalDisp[4];
unsigned int				DMX_Is_Present;
//int							DebugDataOnDisplay = 9999;

unsigned int				Display_fan_output;
unsigned int				Display_fan_tacho;

// ANALOGUE AND MIS
int							CpuTemperature;
int							ExternalTemperature;
unsigned int				CpuVdd;
int							TotalPowerBeforeSharingX10;				// power if no sharing is done - only for display
int							TotalPowerBeforeSharing;				// power before sharing is done
int							OutputPowerAfterSharing;				// power after sharing
unsigned int				WritingToFlashOK;
unsigned int				WritingToFlashError;

// WIFI CRMX
TWifiCrmx					Wifi;

// Fan + Ctrl
const char					FanMode[NUM_OF_FAN_MODES][8] = {"  Off", "MinFx", "  Min", " Auto"};
const char					CtrlMode[NUM_OF_CTRL_MODES][8] = {"  5Ch", "  6Ch", "7cSvc"};

// DEBUG
int 						GlobalDebug[8];

TUnitSettings				UnitSettings;

/**********************************************************************************************
 *
 * 										RDM support
 *
 **********************************************************************************************/

int								DmxRS485_RDM_DataToProcess;
int 							DmxRS485_RDM_DiscoveryResponse;	// Number of bytes to send as discovery response
unsigned int					GlobRdmPresentKillCnt_Xlr;		// Delay for inactive RDM present sign
unsigned int					NumberOfStarts;

unsigned int					WorkHours10min;
unsigned int					RDM_Identifiing_Device;		// If set, device is indentifiing until clearing flag by RDM message

__attribute__((section(".flash_Unit")))
const TUnitSettings				FLASH_UnitSettings =
{
	7,								// Dimmer Patch
	0,								// Worklight Enabled
#ifndef COMPILATION_FOR__SPL
	{2, 0, 0, 0, 0},				// Worklight Level [6]
#else
	{0, 0, 0, 0},						// Channel Always ON[4]
	{0, 0},							// Reserved [2]
#endif
	0,								// WifiEna
	0,								// Hold Last
	0,								// WifiToXLR
	0,								// ManualMode
	{0, 0, 0, 0, 0, 0},				// ManualModLvl [6]
	0,								// Off Display
	0,								// Strobo Enabled
	2,								// Fan Mode
	0,								// CTRL Channel Enabled
	0,								// CCT
	4,								// FadeTimeLvl
	100,							// Minimum Calibration	(DWL CALIBRATION_MINIMUM_VALUE)
	1,								// Output20kHz
};

// FLASH_PAGE --> FLASH_WHRS
__attribute__((section(".flash_Whrs")))	// may be sometime in future
const unsigned int 				FLASH_WorkHours10min;

// FLASH - UPDATE HISTORY
__attribute__((section(".flash_History")))	// may be sometime in future
const unsigned int				FLASH_Update_History[16] = {FIRMWARE_DATE, FIRMWARE_VERSION_HEX};

// FLASH Write Buffer - common for normal FW and bootloader
__attribute__((section(".ram_flash_write_buf")))
unsigned int					FlashWrBuf[0x2000>>2];	// 8 kB / 4 = 2 kB of int


/* END */
