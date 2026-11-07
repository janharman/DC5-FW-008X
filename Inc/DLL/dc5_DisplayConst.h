/*
 * dc4_DisplayConst.h
 *
 *  Created on: 23. 10. 2014
 *      Author: Jan
 */

#ifdef COMPILATION_FOR__DLL

#ifndef DC4_DISPLAYCONST_H_
#define DC4_DISPLAYCONST_H_

//#define USE_BYTES_FOR_ITEMS

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  Fixed Texts
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

typedef struct
{
	int ItemType;
	void const * ItemPointer;
#ifdef USE_BYTES_FOR_ITEMS
	unsigned char x;
	unsigned char y;
	unsigned char w;
	unsigned char h;
#else
	int x;
	int y;
	int w;
	int h;
#endif
}
	TDisplayItemStruct;

// Display & Button types

#define BTN_ESCAPE_MASK					0x0000f000
#define BTN_ESC_CHANGE_DISPLAY			0x00001000
#define BTN_DOWN_MASK					0x00000f00
#define BTN_DN_CHANGE_DISPLAY			0x00000100
#define BTN_DN_CHANGE_VARIABLE			0x00000200
#define BTN_DN_CHANGE_WORKLIGHT_LVL		0x00000300
#define BTN_DN_CHANGE_MANUAL_CH			0x00000400
#define BTN_DN_UNLINK_WIFI_MODULE		0x00000500
#define BTN_UP_MASK						0x000000f0
#define BTN_UP_CHANGE_DISPLAY			0x00000010
#define BTN_UP_CHANGE_VARIABLE			0x00000020
#define BTN_UP_CHANGE_WORKLIGHT_LVL		0x00000030
#define BTN_UP_CHANGE_MANUAL_CH			0x00000040
#define BTN_ENTER_MASK					0x0000000f
#define BTN_ENT_CHANGE_DISPLAY			0x00000001
#define BTN_ENT_SAVE_AND_DISPLAY		0x00000002
#define BTN_ENT_CHANGE_DYNAMIC_DISP		0x00000003
#define BTN_ENT_SAVE_WORKLIGHT_LVL		0x00000004
#define BTN_ENT_SAVE_MANUAL_VAL			0x00000005
#define BTN_ENT_MENU_REFERENCE_ADR		0x00000006		// Pointer to TButtonEnterAction ->> action is the TButtonEnterAction+MenuItemIndex
#define BTN_ENT_SAVE_CALIBRATION_DATA	0x00000007		// Pointer to TButtonEnterAction ->> action is the TButtonEnterAction+MenuItemIndex
#define BTN_UP_DN_REVERSE_FUNC			0x00010000		// Prohozene tlacitka UP a DN
//#define DTP_DISPLAY_TYPE_MASK			0xf0000000
#define DTP_NO_CLEAR_BKGD				0x10000000		// without clearing background
#define DTP_ALWAYS_STORE_VAR_TO_FLASH	0x20000000		// Editovatelnu promennou vzdy po zmene ulozi zpatky
#define DTP_ALWAYS_STORE_VAR_TO_RAM		0x40000000		// Editovatelnu promennou vzdy po zmene ulozi zpatky

// spodni byte se nuluje (jsou tam vlozena dalsi data, treba cislo bitu)
#define BEA_ON_OFF_VARIABLE				0x00000000
#define BEA_DISPLAY_SCREEN				0x01000000
#define BEA_INC_ITEM_OR_ROLL			0x02000000		// LSB = max number
#define BEA_DISPLAY_SCR_ON_COND			0x03000000
#define BEA_ON_OFF_VARIABLE_OFF_OTH		0x04000000		// off variable [on index] if main variable is off
#define BEA_INC_ITEM_OR_ROLL_SVC		0x05000000		// LSB = max number. If not in service, max number is -1

typedef struct
{
	unsigned int BtnActionType;
	unsigned int * VarRef;
}
	TButtonEnterAction;

typedef struct
{
	int ItemIndex;
	int NumOfItems;
}
	TDisplayItemPointers;

typedef struct
{
	int DispTimeout;
	unsigned int * EditableVar;
	int Type;
	int Escape;
	int Down;
	int Up;
	int Enter;
	int IncVal;
}
	TDisplayButtonsFnc;

#define DIT_NORMAL_NUMBER		0
#define DIT_SMALL_NUMBER		1
#define DIT_INVERSE_MENU		2
#define DIT_MENU_ITEM_B			3		// nekresli se pri fixed, ale az pri refresh BOLD MENU ITEM
#define DIT_MENU_ITEM_N			4		// nekresli se pri fixed, ale az pri refresh NORMAL MENU ITEM
#define DIT_ICON_16_X_16		5
#define DIT_DIM_NUM_1234A		6
#define DIT_SM_NUMBER_DT32		8
#define DIT_NORM_MASK_NUMBER	9
#define DIT_HORIZONTAL_BAR		10
#define DIT_ICON_16_X_16_I		11
#define DIT_MANUAL_RGBWI		15
#define DIT_MANUAL_CH_VAL		16
#define DIT_BOLD_NUMBER			17
#define DIT_WORKLIGHT_LEVEL		18
#define DIT_P_SM_CHAR			19
#define DIT_CCT					20
#define DIT_FAN_MODE			21
#define DIT_CHAR_IF_VAR			22
#define DIT_CHROMACITY_BAR		23
#define DIT_MENU_ITEM_D			24
#define DIT_CTRL_MODE			25

#define DIT_SKIP_ITEMS_IF_ZERO	50
#define DIT_SKIP_ITEMS_IF_ONE	51

#define FDIT_REST_ON_COND		98
#define FDIT_MISSEDED			99
#define FDIT_LOGO				100
#define FDIT_SM_CHAR			101
#define FDIT_XXL_NUM			102
#define FDIT_STRING				103
#define FDIT_VERT_LINE			104
#define FDIT_ICON_16_X_16		105
#define FDIT_FRAME				106
#define FDIT_CLEAR_AREA			107
#define FDIT_BOLD_STRING		108
#define FDIT_MANUAL_MOD_1CH		109
#define FDIT_NUM_IP_ADDRESS		110
#define FDIT_NUM_HEX			111
#define FDIT_RDM_UID			112

// Doplnky k polozkam
#define IT_INVERSE				0x80
#define IT_ZEROSUP				0x40

// Prace s cislem jako takovym (deleni, shift, mask, modulo...)
#define DNW_DIV					0x80000000			// DIVISION
#define DNW_MOD					0x40000000			// MODULO
#define DNW_MSK					0x20000000			// MASK BITS
#define DNW_SHR					0x10000000			// SHIFT RIGHT
#define DNW_SR4M				0x08000000			// SHIFT RIGHT 4 BIT + MASK 0x0000000F
#define DNW_ADD					0x04000000			// ADD NUMBER IN MASK 0x00FFFFFF
#define DNW_SRXM				0x02000000			// SHIFT RIGHT + MASK 0x000000FF

#ifdef FAN_MENU_IS_INCLUDED
#define __SVC_ADVANCED_MENU_ITEMS_CNT			4
#define __SVC_ADVANCED_MENU_ITEM_MAX			1
#define __SVC_ADVANCED_MENU_ITEMS				2
#define __SVC_ADVANCED_MENU_REF_ITEMS			5
#else
#define __SVC_ADVANCED_MENU_ITEMS_CNT			3
#define __SVC_ADVANCED_MENU_ITEM_MAX			0
#define __SVC_ADVANCED_MENU_ITEMS				1
#define __SVC_ADVANCED_MENU_REF_ITEMS			2
#endif

//-------------------------------------------------------------------------------------------------
// Fixed screens indexes
//-------------------------------------------------------------------------------------------------

#define DISP_IDX_BKGD_00_LOGO				0
#define DISP_LEN_BKGD_00_LOGO				6
#define DISP_IDX_BKGD_01_MAIN_SCREEN		DISP_IDX_BKGD_00_LOGO+DISP_LEN_BKGD_00_LOGO
#define DISP_LEN_BKGD_01_MAIN_SCREEN		0
#define DISP_IDX_BKGD_02_ADJUST_DMX			DISP_IDX_BKGD_01_MAIN_SCREEN+DISP_LEN_BKGD_01_MAIN_SCREEN
#define DISP_LEN_BKGD_02_ADJUST_DMX			1
#define DISP_IDX_BKGD_03_MAIN_MENU			DISP_IDX_BKGD_02_ADJUST_DMX+DISP_LEN_BKGD_02_ADJUST_DMX
#define DISP_LEN_BKGD_03_MAIN_MENU			4
#define DISP_IDX_BKGD_04_FIXTURE_MODE		DISP_IDX_BKGD_03_MAIN_MENU+DISP_LEN_BKGD_03_MAIN_MENU
#define DISP_LEN_BKGD_04_FIXTURE_MODE		5
#define DISP_IDX_BKGD_05_INPUT_CONTROL		DISP_IDX_BKGD_04_FIXTURE_MODE+DISP_LEN_BKGD_04_FIXTURE_MODE
#define DISP_LEN_BKGD_05_INPUT_CONTROL		4
#define DISP_IDX_BKGD_06_MANUAL_MENU		DISP_IDX_BKGD_05_INPUT_CONTROL+DISP_LEN_BKGD_05_INPUT_CONTROL
#define DISP_LEN_BKGD_06_MANUAL_MENU		4
#define DISP_IDX_BKGD_07_SERVICE_MENU		DISP_IDX_BKGD_06_MANUAL_MENU+DISP_LEN_BKGD_06_MANUAL_MENU
#define DISP_LEN_BKGD_07_SERVICE_MENU		4
#define DISP_IDX_BKGD_08_WORKLIGHT_LVL		DISP_IDX_BKGD_07_SERVICE_MENU+DISP_LEN_BKGD_07_SERVICE_MENU
#define DISP_LEN_BKGD_08_WORKLIGHT_LVL		2
#define DISP_IDX_BKGD_09_MANUAL_LEVELS		DISP_IDX_BKGD_08_WORKLIGHT_LVL+DISP_LEN_BKGD_08_WORKLIGHT_LVL
#define DISP_LEN_BKGD_09_MANUAL_LEVELS		2
#define DISP_IDX_BKGD_10_SVC_ADVANCED_SET	DISP_IDX_BKGD_09_MANUAL_LEVELS+DISP_LEN_BKGD_09_MANUAL_LEVELS
#define DISP_LEN_BKGD_10_SVC_ADVANCED_SET	__SVC_ADVANCED_MENU_ITEMS_CNT
#define DISP_IDX_BKGD_11_WIFI_CRMX			DISP_IDX_BKGD_10_SVC_ADVANCED_SET+DISP_LEN_BKGD_10_SVC_ADVANCED_SET
#define DISP_LEN_BKGD_11_WIFI_CRMX			8
#define DISP_IDX_BKGD_12_SERVICE_DATA		DISP_IDX_BKGD_11_WIFI_CRMX+DISP_LEN_BKGD_11_WIFI_CRMX
#define DISP_LEN_BKGD_12_SERVICE_DATA		11
#define DISP_IDX_BKGD_13_ABOUT				DISP_IDX_BKGD_12_SERVICE_DATA+DISP_LEN_BKGD_12_SERVICE_DATA
#define DISP_LEN_BKGD_13_ABOUT				13
#define DISP_IDX_BKGD_14_ABOUT2				DISP_IDX_BKGD_13_ABOUT+DISP_LEN_BKGD_13_ABOUT
#define DISP_LEN_BKGD_14_ABOUT2				10
#define DISP_IDX_BKGD_15_WIFI_CRMX_MORE		DISP_IDX_BKGD_14_ABOUT2+DISP_LEN_BKGD_14_ABOUT2
#define DISP_LEN_BKGD_15_WIFI_CRMX_MORE		5
#define DISP_IDX_BKGD_16_CCT_CALIBRATION	DISP_IDX_BKGD_15_WIFI_CRMX_MORE+DISP_LEN_BKGD_15_WIFI_CRMX_MORE
#define DISP_LEN_BKGD_16_CCT_CALIBRATION	5
#define DISP_IDX_BKGD_17_SERVICE_DATA_7CH	DISP_IDX_BKGD_16_CCT_CALIBRATION+DISP_LEN_BKGD_16_CCT_CALIBRATION
#define DISP_LEN_BKGD_17_SERVICE_DATA_7CH	8

#define DISP_IDX_BKGD_LAST_EMPTY_POS		DISP_IDX_BKGD_17_SERVICE_DATA_7CH + DISP_LEN_BKGD_17_SERVICE_DATA_7CH

//-------------------------------------------------------------------------------------------------
// Refreshable screens indexes
//-------------------------------------------------------------------------------------------------
#define REF_SCR_00_IDX			0
#define REF_SCR_00_LEN			0
#define REF_SCR_01_IDX			REF_SCR_00_IDX + REF_SCR_00_LEN		// Main Screen
#define REF_SCR_01_LEN			9
#define REF_SCR_02_IDX			REF_SCR_01_IDX + REF_SCR_01_LEN
#define REF_SCR_02_LEN			1
#define REF_SCR_03_IDX			REF_SCR_02_IDX + REF_SCR_02_LEN
#define REF_SCR_03_LEN			1
#define REF_SCR_04_IDX			REF_SCR_03_IDX + REF_SCR_03_LEN
#define REF_SCR_04_LEN			3
#define REF_SCR_05_IDX			REF_SCR_04_IDX + REF_SCR_04_LEN
#define REF_SCR_05_LEN			4
#define REF_SCR_06_IDX			REF_SCR_05_IDX + REF_SCR_05_LEN
#define REF_SCR_06_LEN			2
#define REF_SCR_07_IDX			REF_SCR_06_IDX + REF_SCR_06_LEN
#define REF_SCR_07_LEN			1
#define REF_SCR_08_IDX			REF_SCR_07_IDX + REF_SCR_07_LEN
#define REF_SCR_08_LEN			6
#define REF_SCR_09_IDX			REF_SCR_08_IDX + REF_SCR_08_LEN
#define REF_SCR_09_LEN			6
#define REF_SCR_10_IDX			REF_SCR_09_IDX + REF_SCR_09_LEN
#define REF_SCR_10_LEN			__SVC_ADVANCED_MENU_REF_ITEMS
#define REF_SCR_11_IDX			REF_SCR_10_IDX + REF_SCR_10_LEN
#define REF_SCR_11_LEN			5
#define REF_SCR_12_IDX			REF_SCR_11_IDX + REF_SCR_11_LEN
#define REF_SCR_12_LEN			23
#define REF_SCR_13_IDX			REF_SCR_12_IDX + REF_SCR_12_LEN
#define REF_SCR_13_LEN			2
#define REF_SCR_14_IDX			REF_SCR_13_IDX + REF_SCR_13_LEN
#define REF_SCR_14_LEN			1
#define REF_SCR_15_IDX			REF_SCR_14_IDX + REF_SCR_14_LEN
#define REF_SCR_15_LEN			5
#define REF_SCR_16_IDX			REF_SCR_15_IDX + REF_SCR_15_LEN
#define REF_SCR_16_LEN			4
#define REF_SCR_17_IDX			REF_SCR_16_IDX + REF_SCR_16_LEN
#define REF_SCR_17_LEN			4

#define DISP_MAX_SCREEN_NR					17
#define DISP_REFRESH_ITEM_NR				REF_SCR_17_IDX+REF_SCR_17_LEN

// Display indexes
#define DISP_NR_BLACK_OUT					0xFFFFFFFF
#define	DISP_NR_LOGO						0
#define DISP_NR_MAIN_SCREEN					1
#define DISP_NR_ADJ_DMX_ADR					2
#define DISP_NR_MAIN_MENU					3
#define DISP_NR_FIXTURE_MODE				4
#define DISP_NR_INPUT_CONTROL				5
#define DISP_NR_MANUAL_MOD_MENU				6
#define DISP_NR_SERVICE_MENU				7
#define DISP_NR_WORKLIGHT_LVLS				8
#define DISP_NR_MANUAL_LEVELS				9
#define DISP_NR_SVC_ADVANCED_SETUP			10
#define DISP_NR_SVC_WIFI_CRMX				11
#define DISP_NR_SERVICE_DATA				12
#define DISP_NR_ABOUT						13
#define DISP_NR_ABOUT2						14
#define DISP_NR_SVC_WIFI_MORE				15
#define DISP_NR_CCT_CALIBRATION				16
#define DISP_NR_SERVICE_DATA_7CH			17
#define NUM_OF_BUTTON_ENTER_ACTIONS			14

extern const TDisplayItemStruct		DisplayFixedBackgroundItems[DISP_IDX_BKGD_LAST_EMPTY_POS];
extern const TDisplayItemPointers	DisplayFixedItemsPtr[DISP_MAX_SCREEN_NR+1];
extern const TDisplayItemStruct		DisplayRefreshItems[DISP_REFRESH_ITEM_NR];
extern const TDisplayItemPointers	DisplayRefreshItemsPtr[DISP_MAX_SCREEN_NR+1];
extern const TButtonEnterAction 	ButtonEnterAction[NUM_OF_BUTTON_ENTER_ACTIONS];
extern const TDisplayButtonsFnc		DisplayButtonsFunc[DISP_MAX_SCREEN_NR+1];

// Textove konstanty
extern const char TextSp_5[];
extern const char TextSm_WiFi[];

#endif /* DC4_DISPLAYCONST_H_ */

#endif
