/*
 * gbDisplayConst.c
 *
 *  Created on: 23. 10. 2014
 *      Author: Jan
 */

#ifdef COMPILATION_FOR__DLL
#include <dc5_Globals.h>
#include "dc5_RdmDef.h"
#include "dc5_Boot_Glob.h"
#include <dc5_DLL_Globals.h>
#include <dc5_DisplayConst.h>

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  FIXED DISPLAY ITEMS
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

/*
 * Popis jednotlivych typu a obsah poli:
 *
 * DIT_SM_CHAR
 * 			w: dimmed text; 0=no dimm
 * FDIT_STRING
 * 			Source: pointer to zero terminated string
 * 			x: column (0..63) adressed only even column 0, 2, 4, 6, ..., 124, 126
 * 			y: row (0..63)
 * 			w: 0=normal text; 1=inverted text
 *
 * DIT_1PX_FRAME
 * 			Source: (pretypovano na cislo, protoze neni naco ukazovat)
 * 			Source[3]: nu
 * 			Source[2]: nu
 * 			Source[1]: nu
 * 			Source[0].[7..5]: nu
 * 			Source[0].[4]: 1 = rounded; 0 = normal rectangle
 * 			Source[0].[3..0]: brightness (0x0..0xf) where 0 is darkness, 0x0f is the highest brightness
 *
 * DIT_P_SM_CHAR
 * 			Pointer to small char text - used for texts changed before entering display
 *
 * DIT_INVERSE_MENU
 * 			x = Number of items
 * 			y = The first fixed item index
 */

#ifdef CALIBR_ABS_NUM
#define DITCAL_NUMBER			DIT_SMALL_NUMBER
#endif
#ifdef CALIBR_PERCENT
#define DITCAL_NUMBER			DIT_SM_NUMBER_DT32
#endif

const TDisplayItemStruct DisplayFixedBackgroundItems[DISP_IDX_BKGD_LAST_EMPTY_POS] = {
//--------------------------------------------------------------------------------------------
// 00 Logo Screen									x		y		w 		h
//--------------------------------------------------------------------------------------------
	{FDIT_LOGO,			0,							55,		0,		73,		8		},
	{FDIT_SM_CHAR,		"LOADING\x02",				0,		3,		8,	 	0		},
	{FDIT_SM_CHAR,		"Version:",					0,	 	4,	 	8, 		0		},
	{FDIT_SM_CHAR,		APPLICATION_FW_VERSION,		0,	 	5,		5, 		0		},
	{FDIT_SM_CHAR,		DC5_HW_VERSION,				0,		6,		5,		0		},
	{FDIT_SM_CHAR,		CONFIGURATION_STRING,		0,		7,		5,		0		},
//--------------------------------------------------------------------------------------------
// 01 Main Screen									x		y		w 		h
//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
// 02 DMX Address Changing							pData	x		y		w 		h
//--------------------------------------------------------------------------------------------
	{FDIT_SM_CHAR,		"ADJUST DMX-512 ADDRES",	1,		7,		21,		0		},
//--------------------------------------------------------------------------------------------
// 03 MAIN MENU										x		y		w 		h
//--------------------------------------------------------------------------------------------
	{DIT_MENU_ITEM_B,	"Fixture Mode",				0,		0,		12,		0		},
	{DIT_MENU_ITEM_B,	"Input Ctrl  ",				0,		2,		12,		0		},
	{DIT_MENU_ITEM_B,	"Manual Ctrl ",				0,		4,		12,		0		},
	{DIT_MENU_ITEM_B,	"Service Menu",				0,		6,		12,		0		},
//--------------------------------------------------------------------------------------------
// 04 FIXTURE MODE									x		y		w 		h
//--------------------------------------------------------------------------------------------
	{DIT_MENU_ITEM_N,	"Worklight Ena",			0,		2,		13,		0		},
	{DIT_MENU_ITEM_N,	"\x60Workligt Lvl",			0,		4,		13,		0		},
	{DIT_MENU_ITEM_N,	"CCT  ",					0,		6,		5,		0		},
	{FDIT_BOLD_STRING,	"Fixture Mode",				4,		0,		12,		0		},
	{FDIT_ICON_16_X_16,	0,							112,	4,		ICON_BTN_ENTER, 0		},
//--------------------------------------------------------------------------------------------
// 05 INPUT CONTROL									x		y		w 		h
//--------------------------------------------------------------------------------------------
	{DIT_MENU_ITEM_N,	"CRMX WiFi En ",			0,		2,		13,		0		},
	{DIT_MENU_ITEM_N,	"Hold Last DMX",			0,		4,		13,		0		},
	{DIT_MENU_ITEM_N,	"WiFi ^ XLR   ",			0,		6,		13,		0		},
	{FDIT_BOLD_STRING,	"-Input CTRL-",				4,		0,		12,		0		},
//--------------------------------------------------------------------------------------------
// 06 MANUAL MODE MENU								x		y		w 		h
//--------------------------------------------------------------------------------------------
	{DIT_MENU_ITEM_N,	"Manual Ctrl",				0,		2,		11,		0		},
	{DIT_MENU_ITEM_N,	"\x60Man. Level",			0,		4,		11,		0		},
	{FDIT_ICON_16_X_16,	0,							112,	4,		ICON_BTN_ENTER, 0		},
	{FDIT_BOLD_STRING,	"-MANUAL MOD-",				4,		0,		12,		0		},
//--------------------------------------------------------------------------------------------
// 07 SERVICE MENU									x		y		w 		h
//--------------------------------------------------------------------------------------------
	{DIT_MENU_ITEM_B,	"ADVANCED    ",				0,		0,		12,		0		},
	{DIT_MENU_ITEM_B,	"WiFi CRMX   ",				0,		2,		12,		0		},
	{DIT_MENU_ITEM_B,	"Service Data",				0,		4,		12,		0		},
	{DIT_MENU_ITEM_B,	"About...    ",				0,		6,		12,		0		},
//--------------------------------------------------------------------------------------------
// 08 WORKLIGHT LEVELS								x		y		w 		h
//--------------------------------------------------------------------------------------------
	{FDIT_SM_CHAR,		"WORKL.",					0,		0,		6,		0		},
	{FDIT_SM_CHAR,		"VALUES",					0,		1,		6,		0		},
//--------------------------------------------------------------------------------------------
// 09 MANUAL MODE LEVELS							x		y		w 		h
//--------------------------------------------------------------------------------------------
	{FDIT_SM_CHAR,		"MANUAL",					0,		0,		6,		0		},
	{FDIT_SM_CHAR,		"VALUES",					0,		1,		6,		0		},
//--------------------------------------------------------------------------------------------
// 10 SERVICE - ADVANCED SETUP						x		y		w 		h
//--------------------------------------------------------------------------------------------
	{DIT_MENU_ITEM_N,	"CTRL Mode",				0,		2,		9,		0		},
	{DIT_MENU_ITEM_N,	"Output 20 kHz",			0,		4,		13,		0		},
#ifdef FAN_MENU_IS_INCLUDED
	{DIT_MENU_ITEM_N,	"Fan Mod",					0,		6,		7,		0		},
#endif
	{FDIT_SM_CHAR,		"-- ADVANCED SETUP  --",	0,		0,		21,		0		},
	{FDIT_SM_CHAR,		"---------------------",	0,		1,		21,		0		},
//--------------------------------------------------------------------------------------------
// 11 SERVICE - WIFI CRMX							x		y		w 		h
//--------------------------------------------------------------------------------------------
	{FDIT_STRING,		"CRMX WiFi status",			0,		0,		16+IT_INVERSE,		0		},
	{FDIT_STRING,		"Ena",						0,		2,		3,		0		},
	{FDIT_STRING,		"Mod",						0,		4,		3,		0		},
	{FDIT_STRING,		"Lnk",						0,		6,		3,		0		},
	{FDIT_STRING,		"Sig",						64,		2,		3,		0		},
	{FDIT_STRING,		"DMX",						64,		4,		3,		0		},
	{FDIT_STRING,		"More^",					64,		6,		5,		0		},
	{FDIT_ICON_16_X_16,	0,							112,	6,		ICON_BTN_ENTER, 0		},
//--------------------------------------------------------------------------------------------
//  12	SERVICE DATA								x		y		w 		h
//--------------------------------------------------------------------------------------------
	{FDIT_VERT_LINE,	0,							0,		0,		0xFF,	0		},
	{FDIT_SM_CHAR,		"Advanced Service Info",	1,		0,		21+IT_INVERSE,		0		},
	{FDIT_SM_CHAR,		"Q",						0,		2,		1,		0		},
	{FDIT_SM_CHAR,		"T",						0,		3,		1,		0		},
	{FDIT_SM_CHAR,		"P",						0,		4,		1,		0		},
	{FDIT_SM_CHAR,		"TmpC",						0,		5,		4,		0		},
	{FDIT_SM_CHAR,		"TmpE",						0,		6,		4,		0		},
	{FDIT_SM_CHAR,		"RefV",						68,		5,		4,		0		},
	{FDIT_SM_CHAR,		"Td35",						68,		6,		4,		0		},
	{FDIT_SM_CHAR,		"Pwr",						0,		7,		3,		0		},
	{FDIT_SM_CHAR,		FIRMWARE_DATE_TXT,			92,		7,		6,		0		},
//--------------------------------------------------------------------------------------------
// 13	ABOUT										x		y		w 		h
//--------------------------------------------------------------------------------------------
	{FDIT_STRING,		"                ",			0,		0,		16+IT_INVERSE,	0},
	{FDIT_STRING,		"ABOUT",					44,		0,		5+IT_INVERSE,	0},	// two rows due to center
	{FDIT_SM_CHAR,		"1/2",						110,	0,		3+IT_INVERSE,	0		},
	{FDIT_SM_CHAR,		"HW:",						0,		3,		3,		0		},
	{FDIT_STRING,		DC5_HW_VERSION,				18,		2,		5,		0		},
	{FDIT_SM_CHAR,		"FW:",						70,		3,		3,		0		},
	{FDIT_STRING,		APPLICATION_FW_VERSION,		88,		2,		5,		0		},
	{FDIT_SM_CHAR,		"CF:",						0,		5,		3,		0		},
	{FDIT_STRING,		CONFIGURATION_STRING,		18,		4,		5,		0		},
	{FDIT_SM_CHAR,		"SN:",						70,		5,		3,		0		},
	{FDIT_SM_CHAR,		"ID:",						0,		7,		3,		0		},
	{FDIT_SM_CHAR,		"DT:",						70,		7,		3,		0		},
	{FDIT_STRING,		&FIRMWARE_DATE_TXT[1], 		88,		6,		5,		0		},
//--------------------------------------------------------------------------------------------
// 14	ABOUT 2										x		y		w 		h
//--------------------------------------------------------------------------------------------
	{FDIT_STRING,		"                ",			0,		0,		16+IT_INVERSE,	0},
	{FDIT_STRING,		"ABOUT",					44,		0,		5+IT_INVERSE,	0},	// two rows due to center
	{FDIT_SM_CHAR,		"2/2",						110,	0,		3+IT_INVERSE,	0		},
	{FDIT_SM_CHAR,		"RDM:",						0,		3,		4,		0		},
	{FDIT_SM_CHAR,		"FW DATE:",					32,		5,		8,		0		},
	{FDIT_STRING,		FIRMWARE_DATE_TXT,			80,		4,		6,		0		},
	{FDIT_SM_CHAR,		"BL:",						0,		7,		3,		0		},
	{FDIT_NUM_HEX,		&BootLdrVer.Version, 		18,		6,		5,		0		},
	{FDIT_SM_CHAR,		"BD:",						62,		7,		3,		0		},
	{FDIT_NUM_HEX,		&BootLdrVer.Date, 			80,		6,		6,		0		},
//--------------------------------------------------------------------------------------------
// 15 SERVICE - WIFI MORE							x		y		w 		h
//--------------------------------------------------------------------------------------------
	{FDIT_STRING,		"CRMX WiFi module",			0,		0,		16+IT_INVERSE,		0		},
	{FDIT_SM_CHAR,		"Driver:",					0,		2,		7,		0		},
	{FDIT_SM_CHAR,		"Hardware:",				0,		3,		9,		0		},
	{FDIT_SM_CHAR,		"Link Quality:    %",		0,		4,		18,		0		},
	{FDIT_SM_CHAR,		"---------------------",	0,		5,		21,		0		},
//--------------------------------------------------------------------------------------------
// 	16	CCT CALIBRATION BY PC						x		y		w 		h
//--------------------------------------------------------------------------------------------
	{FDIT_STRING,		"--CCT ADJUST--",			8,		0,		14,		0		},
	{FDIT_SM_CHAR,		"R:",						0,		5,		2,		0		},
	{FDIT_SM_CHAR,		"G:",						0,		7,		2,		0		},
	{FDIT_SM_CHAR,		"B:",						70,		5,		2,		0		},
	{FDIT_SM_CHAR,		"W:",						70,		7,		2,		0		},
//--------------------------------------------------------------------------------------------
//  17	SERVICE DATA - 7 CHANNEL MODE				x		y		w 		h
//--------------------------------------------------------------------------------------------
	{FDIT_VERT_LINE,	0,							0,		0,		0xFF,	0		},
	{FDIT_SM_CHAR,		"7 Channel Service Inf",	1,		0,		21+IT_INVERSE,		0		},
	{FDIT_SM_CHAR,		"R",						0,		2,		1,		0		},
	{FDIT_SM_CHAR,		"G",						0,		3,		1,		0		},
	{FDIT_SM_CHAR,		"B",						0,		4,		1,		0		},
	{FDIT_SM_CHAR,		"A",						0,		5,		4,		0		},
	{FDIT_SM_CHAR,		"D",						0,		6,		4,		0		},
	{FDIT_SM_CHAR,		"Y",						0,		7,		3,		0		},
};

const TDisplayItemPointers DisplayFixedItemsPtr[DISP_MAX_SCREEN_NR+1] = {
	{DISP_IDX_BKGD_00_LOGO,				DISP_LEN_BKGD_00_LOGO},
	{DISP_IDX_BKGD_01_MAIN_SCREEN,		DISP_LEN_BKGD_01_MAIN_SCREEN},
	{DISP_IDX_BKGD_02_ADJUST_DMX,		DISP_LEN_BKGD_02_ADJUST_DMX},
	{DISP_IDX_BKGD_03_MAIN_MENU,		DISP_LEN_BKGD_03_MAIN_MENU},
	{DISP_IDX_BKGD_04_FIXTURE_MODE,		DISP_LEN_BKGD_04_FIXTURE_MODE},
	{DISP_IDX_BKGD_05_INPUT_CONTROL,	DISP_LEN_BKGD_05_INPUT_CONTROL},
	{DISP_IDX_BKGD_06_MANUAL_MENU,		DISP_LEN_BKGD_06_MANUAL_MENU},
	{DISP_IDX_BKGD_07_SERVICE_MENU,		DISP_LEN_BKGD_07_SERVICE_MENU},
	{DISP_IDX_BKGD_08_WORKLIGHT_LVL,	DISP_LEN_BKGD_08_WORKLIGHT_LVL},
	{DISP_IDX_BKGD_09_MANUAL_LEVELS,	DISP_LEN_BKGD_09_MANUAL_LEVELS},
	{DISP_IDX_BKGD_10_SVC_ADVANCED_SET,	DISP_LEN_BKGD_10_SVC_ADVANCED_SET},
	{DISP_IDX_BKGD_11_WIFI_CRMX,		DISP_LEN_BKGD_11_WIFI_CRMX},
	{DISP_IDX_BKGD_12_SERVICE_DATA,		DISP_LEN_BKGD_12_SERVICE_DATA},
	{DISP_IDX_BKGD_13_ABOUT,			DISP_LEN_BKGD_13_ABOUT},
	{DISP_IDX_BKGD_14_ABOUT2,			DISP_LEN_BKGD_14_ABOUT2},
	{DISP_IDX_BKGD_15_WIFI_CRMX_MORE,	DISP_LEN_BKGD_15_WIFI_CRMX_MORE},
	{DISP_IDX_BKGD_16_CCT_CALIBRATION,	DISP_LEN_BKGD_16_CCT_CALIBRATION},
	{DISP_IDX_BKGD_17_SERVICE_DATA_7CH,	DISP_LEN_BKGD_17_SERVICE_DATA_7CH},
};

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  REFRESHED DISPLAY ITEMS
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

const TDisplayItemStruct DisplayRefreshItems[DISP_REFRESH_ITEM_NR] =
{
//-----------------------------------------------------------------------------------------------------------
//	00	LOGO SCREEN				* Origin					x		y		w		h
//-----------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------
//	01	MAIN SCREEN				* Origin					x		y		w		h
//-----------------------------------------------------------------------------------------------------------
	{DIT_ICON_16_X_16,		&MainScreenIcon[0],				0,		0,		0,		0		},
	{DIT_ICON_16_X_16,		&MainScreenIcon[1],				0,		2,		0,		0		},
	{DIT_ICON_16_X_16,		&MainScreenIcon[2],				0,		4,		0,		0		},
	{DIT_ICON_16_X_16,		&MainScreenIcon[3],				0,		6,		0,		0		},
	{DIT_HORIZONTAL_BAR,	&InputOutputVal[0],				19,		7,		25,		0		},
	{DIT_HORIZONTAL_BAR,	&InputOutputVal[1],				47,		7,		25,		0		},
	{DIT_HORIZONTAL_BAR,	&InputOutputVal[2],				75,		7,		25,		0		},
	{DIT_HORIZONTAL_BAR,	&InputOutputVal[3],				103,	7,		25,		0		},
	{FDIT_XXL_NUM,			&UnitSettings.DmxAddress,		24,		0,		0,		0		},
//-----------------------------------------------------------------------------------------------------------
//	02	ADJUST DMX ADDRESS		* Origin					x		y		w		h
//-----------------------------------------------------------------------------------------------------------
	{FDIT_XXL_NUM,			&EditableItemValue,				24,		0,		0,		0		},
//-----------------------------------------------------------------------------------------------------------
//	03	MAIN MENU				* Origin					x		y		w		h
//-----------------------------------------------------------------------------------------------------------
	{DIT_INVERSE_MENU,		&EditableItemValue,				4,	DISP_IDX_BKGD_03_MAIN_MENU,	0,		0		},
//-----------------------------------------------------------------------------------------------------------
//	04 	FIXTURE MODE			* Origin					x		y		w		h
//-----------------------------------------------------------------------------------------------------------
	{DIT_INVERSE_MENU,		&EditableItemValue,				3,	DISP_IDX_BKGD_04_FIXTURE_MODE,	0,		0		},
	{DIT_ICON_16_X_16_I,	&UnitSettings.WorklightEn,		112,	2,		ICON_CLR_BOX,		ICON_CHK_BOX	},
	{DIT_CCT,				&UnitSettings.CCT,				78,		6,		5,		0		},
//-----------------------------------------------------------------------------------------------------------
//	05	INPUT CONTROL			* Origin					x		y		w		h
//-----------------------------------------------------------------------------------------------------------
	{DIT_INVERSE_MENU,		&EditableItemValue,				3,	DISP_IDX_BKGD_05_INPUT_CONTROL,	0,		0		},
	{DIT_ICON_16_X_16_I,	&UnitSettings.WifiEna,			112,	2,		ICON_CLR_BOX,		ICON_CHK_BOX	},
	{DIT_ICON_16_X_16_I,	&UnitSettings.HoldLast,			112,	4,		ICON_CLR_BOX,		ICON_CHK_BOX	},
	{DIT_ICON_16_X_16_I,	&UnitSettings.WifiToXLR,		112,	6,		ICON_CLR_BOX,		ICON_CHK_BOX	},
//-----------------------------------------------------------------------------------------------------------
//	06	MANUAL MODE MENU		* Origin					x		y		w		h
//-----------------------------------------------------------------------------------------------------------
	{DIT_INVERSE_MENU,		&EditableItemValue,				3,	DISP_IDX_BKGD_06_MANUAL_MENU,	0,		0		},
	{DIT_ICON_16_X_16_I,	&UnitSettings.ManualMode,		112,	2,		ICON_CLR_BOX,		ICON_CHK_BOX	},
//-----------------------------------------------------------------------------------------------------------
//	07	SERVICE MENU			* Origin					x		y		w		h
//-----------------------------------------------------------------------------------------------------------
	{DIT_INVERSE_MENU,		&EditableItemValue,				4,	DISP_IDX_BKGD_07_SERVICE_MENU,	0,		0		},
//-----------------------------------------------------------------------------------------------------------
//	08	WORKLIGHT LEVELS		* Origin					x		y		w		h
//-----------------------------------------------------------------------------------------------------------
	{DIT_MANUAL_CH_VAL,		&UnitSettings.WorklightLvl[0],	44,		7,		2,		0		},
	{DIT_MANUAL_CH_VAL,		&UnitSettings.WorklightLvl[1],	62,		7,		2,		0		},
	{DIT_MANUAL_CH_VAL,		&UnitSettings.WorklightLvl[2],	80,		7,		2,		0		},
	{DIT_MANUAL_CH_VAL,		&UnitSettings.WorklightLvl[3],	98,		7,		2,		0		},
	{DIT_MANUAL_CH_VAL,		&UnitSettings.WorklightLvl[4],	116,	7,		2,		0		},
	{DIT_MANUAL_RGBWI,		&WorklightLvlsItemIndex,		44,		0,		18,		7		},
//-----------------------------------------------------------------------------------------------------------
//	09	MANUAL MODE LEVELS				* Origin			x		y		w		h
//-----------------------------------------------------------------------------------------------------------
	{DIT_MANUAL_CH_VAL,		&UnitSettings.ManualModLvl[0],	44,		7,		2,		0		},
	{DIT_MANUAL_CH_VAL,		&UnitSettings.ManualModLvl[1],	62,		7,		2,		0		},
	{DIT_MANUAL_CH_VAL,		&UnitSettings.ManualModLvl[2],	80,		7,		2,		0		},
	{DIT_MANUAL_CH_VAL,		&UnitSettings.ManualModLvl[3],	98,		7,		2,		0		},
	{DIT_MANUAL_CH_VAL,		&UnitSettings.ManualModLvl[4],	116,	7,		2,		0		},
	{DIT_MANUAL_RGBWI,		&ManualLevelItemIndex,			44,		0,		18,		7		},
//-----------------------------------------------------------------------------------------------------------
//	10	ADVANCED SETUP										x		y		w		h
//-----------------------------------------------------------------------------------------------------------
	{DIT_INVERSE_MENU,		&EditableItemValue,				__SVC_ADVANCED_MENU_ITEMS,	DISP_IDX_BKGD_10_SVC_ADVANCED_SET,	0,		0		},
	{DIT_CTRL_MODE,			&UnitSettings.CtrlMode,			78,		2,		5,		2		},
	{DIT_ICON_16_X_16_I,	&UnitSettings.Output20kHz,		112,	4,		ICON_CLR_BOX,		ICON_CHK_BOX		},
#ifdef FAN_MENU_IS_INCLUDED
	{DIT_FAN_MODE,			&UnitSettings.FanMode,			78,		6,		5,		2		},
	{DIT_SMALL_NUMBER,		&Display_fan_output,			60,		7,		3,		0		},
	{DIT_CHAR_IF_VAR,		&Display_fan_tacho,				72,		6,		1,		96		},
#endif
//-----------------------------------------------------------------------------------------------------------
//	11	SERVICE - CRMX WIFI									x		y		w		h
//-----------------------------------------------------------------------------------------------------------
	{DIT_ICON_16_X_16_I,	&Wifi.Enabled,					30,		2,		ICON_CLR_BOX,		ICON_CHK_BOX	},
	{DIT_ICON_16_X_16_I,	&Wifi.Present,					30,		4,		ICON_CLR_BOX,		ICON_CHK_BOX	},
	{DIT_ICON_16_X_16_I,	&Wifi.Linked,					30,		6,		ICON_CLR_BOX,		ICON_CHK_BOX	},
	{DIT_ICON_16_X_16_I,	&Wifi.RadioSignal,				94,		2,		ICON_CLR_BOX,		ICON_CHK_BOX	},
	{DIT_ICON_16_X_16_I,	&Wifi.DMX_oka,					94,		4,		ICON_CLR_BOX,		ICON_CHK_BOX	},
//-----------------------------------------------------------------------------------------------------------
//	12	SERVICE DATA			* Origin					x		y		w		h
//-----------------------------------------------------------------------------------------------------------
	{DIT_P_SM_CHAR,			&SvcDataTxt,					0,		1,		1,		0		},
	{DIT_SMALL_NUMBER,		&DispChannelValue[0],			8,		1,		5,		0		},
	{DIT_SMALL_NUMBER,		&DispChannelValue[1],			38,		1,		5,		0		},
	{DIT_SMALL_NUMBER,		&DispChannelValue[2],			68,		1,		5,		0		},
	{DIT_SMALL_NUMBER,		&DispChannelValue[3],			98,		1,		5,		0		},
	{DIT_SMALL_NUMBER,		&Disp_RGBW_Normal_Sq[0],		8,		2,		5,		0		},
	{DIT_SMALL_NUMBER,		&Disp_RGBW_Normal_Sq[1],		38,		2,		5,		0		},
	{DIT_SMALL_NUMBER,		&Disp_RGBW_Normal_Sq[2],		68,		2,		5,		0		},
	{DIT_SMALL_NUMBER,		&Disp_RGBW_Normal_Sq[3],		98,		2,		5,		0		},
	{DIT_SMALL_NUMBER,		&Disp_RGBW_color_booster[0],	8,		3,		5,		0		},
	{DIT_SMALL_NUMBER,		&Disp_RGBW_color_booster[1],	38,		3,		5,		0		},
	{DIT_SMALL_NUMBER,		&Disp_RGBW_color_booster[2],	68,		3,		5,		0		},
	{DIT_SMALL_NUMBER,		&Disp_RGBW_color_booster[3],	98,		3,		5,		0		},
	{DIT_SMALL_NUMBER,		&DispChannelOutput[0],			8,		4,		5,		0		},
	{DIT_SMALL_NUMBER,		&DispChannelOutput[1],			38,		4,		5,		0		},
	{DIT_SMALL_NUMBER,		&DispChannelOutput[2],			68,		4,		5,		0		},
	{DIT_SMALL_NUMBER,		&DispChannelOutput[3],			98,		4,		5,		0		},
	{DIT_SMALL_NUMBER,		&CpuTemperature,				30,		5,		4,		0		},
	{DIT_SMALL_NUMBER,		&CpuTemperature/*ExternalTempereture*/,			30,		6,		4,		0		},
	{DIT_SMALL_NUMBER,		&CpuVdd,						104,	5,		4,		0		},
	{DIT_SMALL_NUMBER,		&DisplayTempDiff25,				92,		6,		6,		0		},
	{DIT_SMALL_NUMBER,		&TotalPowerBeforeSharingX10,	30,		7,		4,		0		},
	{DIT_SMALL_NUMBER,		&DispPowerCorrection,			60,		7,		4,		0		},
//-----------------------------------------------------------------------------------------------------------
//	13	ABOUT					* Origin					x		y		w		h
//-----------------------------------------------------------------------------------------------------------
	{DIT_NORM_MASK_NUMBER,	&RdmSetup.DeviceSerialNr, 		88,		4,		5+IT_ZEROSUP,	0xFFFF	}, // h masks number
	{FDIT_NUM_HEX,			&RdmSetup.DeviceSerialNr, 		18,		6,		5,		0		},
//-----------------------------------------------------------------------------------------------------------
//	14	ABOUT 2					* Origin					x		y		w		h
//-----------------------------------------------------------------------------------------------------------
	{FDIT_RDM_UID,			&RdmSetup.DeviceSerialNr, 		24,		2,		0,		0		},	// w = number of characters, h=dot after h numbers
//-----------------------------------------------------------------------------------------------------------
//	15	SERVICE - CRMX MORE									x		y		w		h
//-----------------------------------------------------------------------------------------------------------
	{FDIT_NUM_IP_ADDRESS,	&Wifi.DriverVersion,			60,		2,		0,		0		},
	{FDIT_NUM_IP_ADDRESS,	&Wifi.HardwareVersion,			60,		3,		0,		0		},
	{DIT_SMALL_NUMBER,		&Wifi.LinkQuality,				84,		4,		3,		0		},
	{DIT_P_SM_CHAR,			&Crmx_Text_1,					0,		6,		21,		0		},
	{DIT_P_SM_CHAR,			&Crmx_Text_2,					0,		7,		21,		0		},
//-----------------------------------------------------------------------------------------------------------
//	16	CCT CALIBRATION BY PC	* Origin					x		y		w		h
//-----------------------------------------------------------------------------------------------------------
	{DIT_NORMAL_NUMBER,		&DispChannelOutput[0],			12,		4,		5,		0		},
	{DIT_NORMAL_NUMBER,		&DispChannelOutput[1],			12,		6,		5,		0		},
	{DIT_NORMAL_NUMBER,		&DispChannelOutput[2],			82,		4,		5,		0		},
	{DIT_NORMAL_NUMBER,		&DispChannelOutput[3],			82,		6,		5,		0		},
//-----------------------------------------------------------------------------------------------------------
//	17	SERVICE DATA - 7 Ch Mode	* Origin				x		y		w		h
//-----------------------------------------------------------------------------------------------------------
//	{DIT_P_SM_CHAR,			&SvcDataTxt,					0,		1,		1,		0		},
	{DIT_SMALL_NUMBER,		&RGBWI_htp_value[0],			8,		2,		3,		0		},
	{DIT_SMALL_NUMBER,		&RGBWI_htp_value[1],			8,		3,		3,		0		},
	{DIT_SMALL_NUMBER,		&RGBWI_htp_value[2],			8,		4,		3,		0		},
	{DIT_SMALL_NUMBER,		&RGBWI_htp_value[3],			8,		5,		3,		0		},
	{DIT_SMALL_NUMBER,		&RGBWI_htp_value[4],			8,		6,		3,		0		},
	{DIT_SMALL_NUMBER,		&RGBWI_htp_value[5],			8,		7,		3,		0		},
//	{DIT_SMALL_NUMBER,		&Disp_RGBW_Normal_Sq[0],		8,		2,		5,		0		},
//	{DIT_SMALL_NUMBER,		&Disp_RGBW_Normal_Sq[1],		38,		2,		5,		0		},
//	{DIT_SMALL_NUMBER,		&Disp_RGBW_Normal_Sq[2],		68,		2,		5,		0		},
//	{DIT_SMALL_NUMBER,		&Disp_RGBW_Normal_Sq[3],		98,		2,		5,		0		},
	//{DIT_SMALL_NUMBER,		&Disp_RGBW_color_booster[0],	8,		3,		5,		0		},
	//{DIT_SMALL_NUMBER,		&Disp_RGBW_color_booster[1],	38,		3,		5,		0		},
	//{DIT_SMALL_NUMBER,		&Disp_RGBW_color_booster[2],	68,		3,		5,		0		},
	//{DIT_SMALL_NUMBER,		&Disp_RGBW_color_booster[3],	98,		3,		5,		0		},
//	{DIT_SMALL_NUMBER,		&DispChannelOutput[0],			8,		4,		5,		0		},
//	{DIT_SMALL_NUMBER,		&DispChannelOutput[1],			38,		4,		5,		0		},
//	{DIT_SMALL_NUMBER,		&DispChannelOutput[2],			68,		4,		5,		0		},
//	{DIT_SMALL_NUMBER,		&DispChannelOutput[3],			98,		4,		5,		0		},
//	{DIT_SMALL_NUMBER,		&CpuTemperature,				30,		5,		4,		0		},
//	{DIT_SMALL_NUMBER,		&CpuTemperature/*ExternalTempereture*/,			30,		6,		4,		0		},
//	{DIT_SMALL_NUMBER,		&CpuVdd,						104,	5,		4,		0		},
//	{DIT_SMALL_NUMBER,		&DisplayTempDiff25,				92,		6,		6,		0		},
//	{DIT_SMALL_NUMBER,		&TotalPowerBeforeSharingX10,	30,		7,		4,		0		},
//	{DIT_SMALL_NUMBER,		&DispPowerCorrection,			60,		7,		4,		0		},
};

const TDisplayItemPointers DisplayRefreshItemsPtr[DISP_MAX_SCREEN_NR+1] = {
		{REF_SCR_00_IDX,	REF_SCR_00_LEN},
		{REF_SCR_01_IDX,	REF_SCR_01_LEN},
		{REF_SCR_02_IDX,	REF_SCR_02_LEN},
		{REF_SCR_03_IDX,	REF_SCR_03_LEN},
		{REF_SCR_04_IDX,	REF_SCR_04_LEN},
		{REF_SCR_05_IDX,	REF_SCR_05_LEN},
		{REF_SCR_06_IDX,	REF_SCR_06_LEN},
		{REF_SCR_07_IDX,	REF_SCR_07_LEN},
		{REF_SCR_08_IDX,	REF_SCR_08_LEN},
		{REF_SCR_09_IDX,	REF_SCR_09_LEN},
		{REF_SCR_10_IDX,	REF_SCR_10_LEN},
		{REF_SCR_11_IDX,	REF_SCR_11_LEN},
		{REF_SCR_12_IDX,	REF_SCR_12_LEN},
		{REF_SCR_13_IDX,	REF_SCR_13_LEN},
		{REF_SCR_14_IDX,	REF_SCR_14_LEN},
		{REF_SCR_15_IDX,	REF_SCR_15_LEN},
		{REF_SCR_16_IDX,	REF_SCR_16_LEN},
		{REF_SCR_17_IDX,	REF_SCR_17_LEN},
};

// ---
// Akce pro tlacitko (vetsinou) Enter
// U polozky TDisplayButtonsFnc.Enter je uvedena adresa prvni polozky. Po stlaceni
// tlacitka se vykona akce udana polozkou na kterou to ukazuje + se pricita EditableItemValue,
// takze se vykonava akce dle aktivni polozky menu.
// ---
const TButtonEnterAction ButtonEnterAction[NUM_OF_BUTTON_ENTER_ACTIONS] =
{
// 00 FIXTURE MODE (04)
		{BEA_ON_OFF_VARIABLE,							&UnitSettings.WorklightEn},
		{BEA_DISPLAY_SCREEN,							(void*)DISP_NR_WORKLIGHT_LVLS},
		{BEA_INC_ITEM_OR_ROLL+NUMBER_OF_CCT_VALUES, 	&UnitSettings.CCT},
// 03 INPUT CONTROL (05)
		{BEA_ON_OFF_VARIABLE_OFF_OTH+2,					&UnitSettings.WifiEna},
		{BEA_ON_OFF_VARIABLE,							&UnitSettings.HoldLast},
		{BEA_ON_OFF_VARIABLE,							&UnitSettings.WifiToXLR},
// 06 MANUAL MODE MENU (06)
		{BEA_ON_OFF_VARIABLE,							&UnitSettings.ManualMode},
		{BEA_DISPLAY_SCREEN,							(void*)DISP_NR_MANUAL_LEVELS},
// 08 SERVICE ADVANCED SETUP (10)
		{BEA_INC_ITEM_OR_ROLL_SVC+NUM_OF_CTRL_MODES,	&UnitSettings.CtrlMode},		// If not in service, max num is -1
		{BEA_ON_OFF_VARIABLE,							&UnitSettings.Output20kHz},
		{BEA_INC_ITEM_OR_ROLL+NUM_OF_FAN_MODES,			&UnitSettings.FanMode},			// ignored if FAN menu is not included
};

#define BEA_IDX_04_FIXTURE_MODE					0
#define BEA_IDX_05_INPUT_CONTROL				3
#define BEA_IDX_06_MANUAL_MOD_MENU				6
#define BEA_IDX_15_SERVICE_ADV_SETUP			8

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  DISPLAY BUTTON FUNCTIONS DEFINES
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

#define TOT(t)		(t/12.5)
const TDisplayButtonsFnc		DisplayButtonsFunc[DISP_MAX_SCREEN_NR+1] =
{
	//-------------------------------------------------------------------------------------------------
	//			Timeout				EditVar		Type		Escape					Down					Up						Enter
	//-------------------------------------------------------------------------------------------------
	// 00 LOGO ----------------------------------------------------
	{
	/* Timeout  */	TOT(1500),
	/* Edit Var */	0,
	/* Type     */	0,
	/* Escape	*/	DISP_NR_MAIN_SCREEN,
	/* Down		*/	0,
	/* Up		*/	0,
	/* Enter	*/	0,
	},
	// 01 MAIN SCREEN ---------------------------------------------
	{
	/* Timeout  */	TOT(180000),	// 3 minut
	/* Edit Var */	0,
	/* Type     */	BTN_ESC_CHANGE_DISPLAY | BTN_DN_CHANGE_DISPLAY | BTN_UP_CHANGE_DISPLAY | BTN_ENT_CHANGE_DISPLAY,
	/* Escape	*/	DISP_NR_MAIN_MENU, //DISP_NR_MAIN_SCR_HELP,
	/* Down		*/	DISP_NR_ADJ_DMX_ADR,
	/* Up		*/	DISP_NR_ADJ_DMX_ADR,
	/* Enter	*/	DISP_NR_MAIN_MENU
	},
	// 02 ADJUST DMX ADDRESS
	{
	/* Timeout  */	TOT(10000),
	/* Edit Var */	&UnitSettings.DmxAddress,
	/* Type     */	BTN_ESC_CHANGE_DISPLAY | BTN_DN_CHANGE_VARIABLE | BTN_UP_CHANGE_VARIABLE | BTN_ENT_SAVE_AND_DISPLAY,
	/* Escape	*/	DISP_NR_MAIN_SCREEN,
	/* Down		*/	1,
	/* Up		*/	512-MAX_USED_DMX_CHANNELS+1,
	/* Enter	*/	DISP_NR_MAIN_SCREEN
	},
	// 03 MAIN MENU
	{
	/* Timeout  */	TOT(60000), // 1 minut
	/* Edit Var */	&MainMenuItemIndex,
	/* Type     */	BTN_ESC_CHANGE_DISPLAY | BTN_DN_CHANGE_VARIABLE | BTN_UP_CHANGE_VARIABLE | BTN_ENT_CHANGE_DYNAMIC_DISP | DTP_ALWAYS_STORE_VAR_TO_RAM | BTN_UP_DN_REVERSE_FUNC,
	/* Escape	*/	DISP_NR_MAIN_SCREEN,
	/* Down		*/	0,
	/* Up		*/	3,
	/* Enter	*/	(DISP_NR_FIXTURE_MODE<<0) | (DISP_NR_INPUT_CONTROL<<6) | (DISP_NR_MANUAL_MOD_MENU<<12) | (DISP_NR_SERVICE_MENU<<18)	// Vysledny display (Enter >> (MainMenuItemIndex*6) & 0x3F)
	},
	// 04 FIXTURE MODE
	{
	/* Timeout  */	TOT(60000), // 1 minut
	/* Edit Var */	&FixtureModeMenuItemIndex,
	/* Type     */	BTN_ESC_CHANGE_DISPLAY | BTN_DN_CHANGE_VARIABLE | BTN_UP_CHANGE_VARIABLE | BTN_ENT_MENU_REFERENCE_ADR | DTP_ALWAYS_STORE_VAR_TO_RAM | BTN_UP_DN_REVERSE_FUNC,
	/* Escape	*/	DISP_NR_MAIN_MENU,
	/* Down		*/	0,
	/* Up		*/	2,
	/* Enter	*/	BEA_IDX_04_FIXTURE_MODE
	},
	// 05	INPUT CONTROL
	{
	/* Timeout  */	TOT(60000), // 1 minut
	/* Edit Var */	&InputControlItemIndex,
	/* Type     */	BTN_ESC_CHANGE_DISPLAY | BTN_DN_CHANGE_VARIABLE | BTN_UP_CHANGE_VARIABLE | BTN_ENT_MENU_REFERENCE_ADR | BTN_UP_DN_REVERSE_FUNC,
	/* Escape	*/	DISP_NR_MAIN_MENU,
	/* Down		*/	0,
	/* Up		*/	2,
	/* Enter	*/	BEA_IDX_05_INPUT_CONTROL
	},
	// 06 MANUAL MOD MENU
	{
	/* Timeout  */	TOT(60000), // 1 minut
	/* Edit Var */	&ManModMenuItemIndex,
	/* Type     */	BTN_ESC_CHANGE_DISPLAY | BTN_DN_CHANGE_VARIABLE | BTN_UP_CHANGE_VARIABLE | BTN_ENT_MENU_REFERENCE_ADR | DTP_ALWAYS_STORE_VAR_TO_RAM | BTN_UP_DN_REVERSE_FUNC,
	/* Escape	*/	DISP_NR_MAIN_MENU,
	/* Down		*/	0,
	/* Up		*/	1,
	/* Enter	*/	BEA_IDX_06_MANUAL_MOD_MENU
	},
	// 07 SERVICE MENU
	{
	/* Timeout  */	TOT(60000), // 1 minut
	/* Edit Var */	&ServiceMenuItemIndex,
	/* Type     */	BTN_ESC_CHANGE_DISPLAY | BTN_DN_CHANGE_VARIABLE | BTN_UP_CHANGE_VARIABLE | BTN_ENT_CHANGE_DYNAMIC_DISP | DTP_ALWAYS_STORE_VAR_TO_RAM | BTN_UP_DN_REVERSE_FUNC,
	/* Escape	*/	DISP_NR_MAIN_MENU,
	/* Down		*/	0,
	/* Up		*/	3,
	/* Enter	*/	(DISP_NR_SVC_ADVANCED_SETUP<<0) | (DISP_NR_SVC_WIFI_CRMX<<6) | (DISP_NR_SERVICE_DATA<<12) | (DISP_NR_ABOUT<<18)
	},
	// 08 WORKLIGHT LEVEL
	{
	/* Timeout  */	TOT(60000), // 1 minut
	/* Edit Var */	&WorklightLvlsItemIndex,
	/* Type     */	BTN_ESC_CHANGE_DISPLAY | BTN_DN_CHANGE_WORKLIGHT_LVL | BTN_UP_CHANGE_WORKLIGHT_LVL | BTN_ENT_SAVE_WORKLIGHT_LVL,
	/* Escape	*/	DISP_NR_FIXTURE_MODE,
	/* Down		*/	0,
	/* Up		*/	100,
	/* Enter	*/	0
	},
	// 09 MANUAL LEVEL
	{
	/* Timeout  */	TOT(600000), // 10 minut
	/* Edit Var */	&ManualLevelItemIndex,
	/* Type     */	BTN_ESC_CHANGE_DISPLAY | BTN_DN_CHANGE_MANUAL_CH | BTN_UP_CHANGE_MANUAL_CH | BTN_ENT_SAVE_MANUAL_VAL,
	/* Escape	*/	DISP_NR_MANUAL_MOD_MENU,
	/* Down		*/	0,
	/* Up		*/	100,
	/* Enter	*/	0
	},
	// 10 SERVICE - ADVANCED SETUP
	{
	/* Timeout  */	TOT(60000), // 1 minut
	/* Edit Var */	&AdvancedMenuItemIndex,
	/* Type     */	BTN_ESC_CHANGE_DISPLAY | BTN_DN_CHANGE_VARIABLE | BTN_UP_CHANGE_VARIABLE | BTN_ENT_MENU_REFERENCE_ADR | DTP_ALWAYS_STORE_VAR_TO_RAM | BTN_UP_DN_REVERSE_FUNC,
	/* Escape	*/	DISP_NR_SERVICE_MENU,
	/* Down		*/	0,
	/* Up		*/	__SVC_ADVANCED_MENU_ITEM_MAX,
	/* Enter	*/	BEA_IDX_15_SERVICE_ADV_SETUP
	},
	// 11	SERVICE - WIFI CRMX
	{
	/* Timeout  */	TOT(60000), // 1 minut
	/* Edit Var */	0,
	/* Type     */	BTN_ESC_CHANGE_DISPLAY | BTN_DN_CHANGE_DISPLAY | BTN_UP_CHANGE_DISPLAY | BTN_ENT_CHANGE_DISPLAY,
	/* Escape	*/	DISP_NR_SERVICE_MENU,
	/* Down		*/	DISP_NR_SERVICE_MENU,
	/* Up		*/	DISP_NR_SERVICE_MENU,
	/* Enter	*/	DISP_NR_SVC_WIFI_MORE
	},
	// 12	SERVICE DATA
	{
	/* Timeout  */	TOT(600000), // 10 minut
	/* Edit Var */	&DispChannelValType,
	/* Type     */	BTN_ESC_CHANGE_DISPLAY | BTN_DN_CHANGE_VARIABLE | BTN_UP_CHANGE_VARIABLE | BTN_ENT_CHANGE_DISPLAY | DTP_ALWAYS_STORE_VAR_TO_RAM,
	/* Escape	*/	DISP_NR_SERVICE_MENU,
	/* Down		*/	0,
	/* Up		*/	3,
	/* Enter	*/	DISP_NR_SERVICE_DATA_7CH
	},
	// 13 ABOUT
	{
	/* Timeout  */	TOT(60000), // 1 minut
	/* Edit Var */	0,
	/* Type     */	BTN_ESC_CHANGE_DISPLAY | BTN_DN_CHANGE_DISPLAY | BTN_UP_CHANGE_DISPLAY | BTN_ENT_CHANGE_DISPLAY,
	/* Escape	*/	DISP_NR_SERVICE_MENU,
	/* Down		*/	DISP_NR_ABOUT2,
	/* Up		*/	DISP_NR_ABOUT2,
	/* Enter	*/	DISP_NR_ABOUT2
	},
	// 14 ABOUT 2
	{
	/* Timeout  */	TOT(60000), // 1 minut
	/* Edit Var */	0,
	/* Type     */	BTN_ESC_CHANGE_DISPLAY | BTN_DN_CHANGE_DISPLAY | BTN_UP_CHANGE_DISPLAY | BTN_ENT_CHANGE_DISPLAY,
	/* Escape	*/	DISP_NR_SERVICE_MENU,
	/* Down		*/	DISP_NR_ABOUT,
	/* Up		*/	DISP_NR_ABOUT,
	/* Enter	*/	DISP_NR_ABOUT
	},
	// 15	SERVICE - WIFI MORE
	{
	/* Timeout  */	TOT(60000), // 1 minut
	/* Edit Var */	0,
	/* Type     */	BTN_ESC_CHANGE_DISPLAY | BTN_DN_UNLINK_WIFI_MODULE | BTN_UP_CHANGE_DISPLAY | BTN_ENT_CHANGE_DISPLAY,
	/* Escape	*/	DISP_NR_SVC_WIFI_CRMX,
	/* Down		*/	0,
	/* Up		*/	DISP_NR_SVC_WIFI_CRMX,
	/* Enter	*/	DISP_NR_SVC_WIFI_CRMX
	},
	// 16 CCT CALIBRATION BY PC
	{
	/* Timeout  */	TOT(600000), // 10 minut
	/* Edit Var */	0,
	/* Type     */	BTN_ESC_CHANGE_DISPLAY | BTN_DN_CHANGE_DISPLAY | BTN_UP_CHANGE_DISPLAY | BTN_ENT_CHANGE_DISPLAY,
	/* Escape	*/	DISP_NR_MAIN_SCREEN,
	/* Down		*/	DISP_NR_CCT_CALIBRATION,
	/* Up		*/	DISP_NR_CCT_CALIBRATION,
	/* Enter	*/	DISP_NR_CCT_CALIBRATION
	},
	// 17	SERVICE DATA - 7 CHANNEL MODE
	{
	/* Timeout  */	TOT(600000), // 10 minut
	/* Edit Var */	&DispChannelValType,
	/* Type     */	BTN_ESC_CHANGE_DISPLAY | BTN_DN_CHANGE_VARIABLE | BTN_UP_CHANGE_VARIABLE | BTN_ENT_CHANGE_DISPLAY | DTP_ALWAYS_STORE_VAR_TO_RAM,
	/* Escape	*/	DISP_NR_SERVICE_MENU,
	/* Down		*/	0,
	/* Up		*/	3,
	/* Enter	*/	DISP_NR_SERVICE_DATA
	},
};

#endif
