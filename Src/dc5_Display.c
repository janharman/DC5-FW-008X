/*
 * dc4_Display.c
 *
 *  Created on: 12. 2. 2019
 *      Author: J�n Harman
 */

#include <string.h>
#include <stdio.h>
#include "stm32h5xx.h"
#include "dc5_OLED_286446p.h"
#include "dc5_Globals.h"
#include "dc5_DisplayConst.h"
#include "dc5_RdmDef.h"

/* GLOBAL VARIABLES */
unsigned int DispTimeoutCounter;			// display is changed after Timeout elapses

/* Local Variables */

unsigned int DispTimeoutCounter;
unsigned int DispTimeoutScreen;
unsigned int Displayed_Screen_Number;
unsigned int CircularCounter;
unsigned int dimmer_copy_actual;
unsigned int prev_DMX;
int DispRefreshValue[DISP_REFRESH_ITEM_NR];	// hodnoty ktere jsou refreshovany = jiz byly zapsany na display

/* Local Functions */

void RefreshMenuItems(const TDisplayItemStruct * it)
{
	int refval = *(int*)(*it).ItemPointer;
	int itemnr = it->x;
	const TDisplayItemStruct * fixItem = &DisplayFixedBackgroundItems[it->y+itemnr];
	unsigned char len;
	char b[32];
	char * c;

	while (itemnr--)
	{
			fixItem--;
//			if (fixItem->pData)
//					if (!(*(int*)fixItem->pData)) FontBrightness = 0x08;
			len = fixItem->w;
			if (refval == itemnr) len |= IT_INVERSE;
			switch (fixItem->ItemType)
			{
			case DIT_MENU_ITEM_B:
					Show_Bold_String(fixItem->ItemPointer, fixItem->y, fixItem->x, len);
					break;
			case DIT_MENU_ITEM_N:
					Show_Normal_String(fixItem->ItemPointer, fixItem->y, fixItem->x, len);
					break;
			case DIT_MENU_ITEM_D:
					strcpy(b, fixItem->ItemPointer);
					c = &b[fixItem->h>>4];
					sprintf(c, "%03d", UnitSettings.DmxAddress+itemnr);
					c[3] = ' ';
					Show_Normal_String(b, fixItem->y, fixItem->x, len);
					break;
			}
	}
}

void Draw_ManualMode_RGBWI_Vertical_Lines(const TDisplayItemStruct * it)
{
	#define CWS 10
	int i;
	char p;
	unsigned char x = it->x;
	unsigned int v = *(unsigned int*)it->ItemPointer;
	const char rgbwi[7][8] = {"RED  ", "GREEN", "BLUE ", "WHITE", "INTST", "CHROM", "STROB"};
	int mx = 2;
	unsigned int chan = v;
#ifdef COMPILATION_FOR__DWL
	// Manual muze mit i strobo, ale worklight strobo nema.
	if ((Actual_Screen_Number == DISP_NR_MANUAL_LEVELS) && (UnitSettings.StroboEnabled)) mx = 3;
	v += 4;
#endif
#ifdef COMPILATION_FOR__DSL
	v += 4;
	if (UnitSettings.StroboEnabled) mx = 3;
#endif
#ifdef COMPILATION_FOR__DLL
	mx = 5;
#endif

	for (i=0;i<mx;i++)
	{
		if (i==chan)
		{
			p = 0xff;
			Vertical_Line(p, it->y, 5, x);
			Vertical_Line(p, it->y, 5, x+CWS);
			p = 0x7f;
			Vertical_Line(p, 6, 6, x);
			Vertical_Line(p, 6, 6, x+CWS);
		}
		else
		{
			p = 0x55;
			Vertical_Line(p, it->y, 6, x);
			Vertical_Line(p, it->y, 6, x+CWS);
		}
		x += it->w;
	}
	Show_Normal_String(rgbwi[v], 3, 0, 5);
}

void Draw_ManualMode_Channel_Value(const TDisplayItemStruct * it)
{
	int refval = *(int*)it->ItemPointer;

	Write_SmallNumber_To_Pos(refval, (*it).y, (*it).x, (*it).w);
	Draw_VerticalBar(refval, it->x+2);
}

void Show_DisplayItem_OnScreen(const TDisplayItemStruct * it)
{
	char c[4];
	int refval = 0;
	unsigned char w;
	const unsigned char * pc;

	if ((*it).ItemPointer) refval = *(int*)(*it).ItemPointer;

	switch ((*it).ItemType)
	{
// ******************** REFRESHING DISPLAY ITEMS *****************************************************
	case DIT_NORMAL_NUMBER:
		Write_Number_To_Pos(refval, (*it).y, (*it).x, (*it).w);
		break;
	case DIT_SMALL_NUMBER:
		Write_SmallNumber_To_Pos(refval, (*it).y, (*it).x, (*it).w);
		break;
	case DIT_INVERSE_MENU:
		RefreshMenuItems(it);
		break;
	case DIT_MENU_ITEM_B:
	case DIT_MENU_ITEM_N:
		// polozka menu se nekresli - zpracovava se to v DIT_INVERSE_MENU
		break;
	case DIT_ICON_16_X_16:
		Draw_Icon_16x16(refval, it->y, it->x);
		break;
	case DIT_DIM_NUM_1234A:
		if (refval < 4)
		{
			c[0] = ' ';
			c[1] = '1'+refval;
			c[2] = ' ';
		}
		else
		{
			c[0] = 'A';
			c[1] = 'l';
			c[2] = 'l';
		}
		if (it->h) w = 0x83; else w = 3;
		Show_Bold_String(c, it->y, it->x, w);
		break;
	case DIT_SM_NUMBER_DT32:
		Show_SmallNumber_32(refval, it->y, it->x);
		break;
	case DIT_NORM_MASK_NUMBER:
		Write_Number_To_Pos(refval&it->h, (*it).y, (*it).x, (*it).w);
		break;
	case DIT_HORIZONTAL_BAR:
		w = IN_OUT_SIGNAL_BAR_WIDTH;
		Draw_Horizontal_Bar(refval, it->y, it->x, w);
		break;
	case DIT_ICON_16_X_16_I:
		refval = (refval)?it->h:it->w;
		Draw_Icon_16x16(refval, it->y, it->x);
		break;
	case DIT_MANUAL_RGBWI:
		Draw_ManualMode_RGBWI_Vertical_Lines(it);
		break;
	case DIT_MANUAL_CH_VAL:
		Draw_ManualMode_Channel_Value(it);
		break;
	case DIT_BOLD_NUMBER:
		Write_Bold_Number_To_Pos(refval+it->h, (*it).y, (*it).x, (*it).w);
		break;
	case DIT_WORKLIGHT_LEVEL:
		Show_Bold_String(WorklightLevelTxt[refval], it->y, it->x, it->w);
		break;
	case DIT_P_SM_CHAR:
		Show_Small_String(*(char**)(*it).ItemPointer, (*it).y, (*it).x, (*it).w);
		break;
#ifdef COMPILATION_FOR__DLL
	case DIT_CCT:
		Show_Bold_String(UnitCCTTxt[refval], it->y, it->x, it->w);
		break;
#endif
	case DIT_FAN_MODE:
		Show_Bold_String(FanMode[refval], it->y, it->x, it->w);
		break;
	case DIT_CHAR_IF_VAR:
		c[1] = 0;
		if (refval) c[0] = (*it).h; else c[0] = ' ';
		Show_Small_String(c, (*it).y, (*it).x, 1);
		break;
	case DIT_CHROMACITY_BAR:
		Draw_Chromacity_Bar(refval, it->y, it->x, it->w, it->h);
		break;
	case DIT_MENU_ITEM_D:
		break;
	case DIT_CTRL_MODE:
		Show_Bold_String(CtrlMode[refval], it->y, it->x, it->w);
		break;
// ******************** FIXED DISPLAY ITEMS *****************************************************
	case FDIT_MISSEDED:
		break;
	case FDIT_LOGO:
		Show_Pattern(0, (*it).y, (*it).h, (*it).x, (*it).w);
		break;
	case FDIT_SM_CHAR:
		Show_Small_String((void*)(*it).ItemPointer, (*it).y, (*it).x, (*it).w);
		break;
	case FDIT_XXL_NUM:
		Show_XXL_Number(*(int*)(*it).ItemPointer, (*it).y, (*it).x);
		break;
	case FDIT_STRING:
		Show_Normal_String((void*)(*it).ItemPointer, (*it).y, (*it).x, (*it).w);
		break;
	case FDIT_VERT_LINE:
		Vertical_Line((*it).w, (*it).y, (*it).h, (*it).x);
		break;
	case FDIT_ICON_16_X_16:
		refval = it->w;
		if ((*it).ItemPointer)
			if (!*(int*)it->ItemPointer) refval = ICON_CLEAR;
		Draw_Icon_16x16(refval, it->y, it->x);
		break;
	case FDIT_FRAME:
//		Draw_Frame(0, (*it).y, it->x, it->w, it->h);
		break;
	case FDIT_CLEAR_AREA:
//		Clear_Area(0, it->y, it->x, it->w, it->h);
		break;
	case FDIT_BOLD_STRING:
		Show_Bold_String((void*)(*it).ItemPointer, it->y, it->x, it->w);
		break;
	case FDIT_NUM_IP_ADDRESS:
		Show_Number_As_IP_Addr(refval, it->x, it->y);
		break;
	case FDIT_NUM_HEX:
		pc = it->ItemPointer;
		Show_HEX_Number(pc, it->x, it->y, it->w);
		break;
	case FDIT_RDM_UID:
		c[0] = '.';
		Show_Normal_String(c, it->y, it->x+30, 1);
		Show_Normal_String(c, it->y, it->x+66, 1);
		refval = THIS_DEVICE_MANUFACTURER_UID;
		Show_HEX_Number((unsigned char*)&refval, it->x, it->y, 4);
		*(unsigned int *)&c = RDM_DEVICE_MODEL_ID;
		Show_HEX_Number((const unsigned char *)c, it->x+36, it->y, 4);
		pc = it->ItemPointer;
		Show_HEX_Number(&pc[0], it->x+72, it->y, 4);
		break;
	}
}

#ifdef DEVICE_CAN_BE_CALIBRATED
void DispServiceDataSwitch(void)
{
	SvcDataTxt = &SvcDataText[DispChannelValType];
	switch (DispChannelValType)
	{
	case 0: for (int i=0; i<4; i++) DispChannelValue[i] = DMX_XLR_Value[i];
			break;
	case 1: for (int i=0; i<4; i++) DispChannelValue[i] = DMX_CRMX_Value[i];
			break;
#ifdef COMPILATION_FOR__DSL
	case 2: for (int i=0; i<4; i++) DispChannelValue[i] = IC_htp_value[i];
			break;
#endif
#ifdef COMPILATION_FOR__DLL
	case 2: for (int i=0; i<4; i++) DispChannelValue[i] = RGBWI_htp_value[i];
			break;
	case 3: for (int i=0; i<4; i++) DispChannelValue[i] = DimmerNormalDisp[i];
			break;
#endif
	}
}
#endif

//---------------------------------------------------------------------
// Backgroud for the selected screen
//---------------------------------------------------------------------
void Display_Screen_Background(int bkgd)
{
	const TDisplayButtonsFnc * dbf = &DisplayButtonsFunc[bkgd];
	const TDisplayItemStruct *item = &DisplayFixedBackgroundItems[DisplayFixedItemsPtr[bkgd].ItemIndex];
	int items_num = DisplayFixedItemsPtr[bkgd].NumOfItems;
	int disp_type = dbf->Type;

	if (bkgd != DISP_NR_MAIN_SCREEN)
	{
			// Timeout pro dany display. Po vyprseni casu (ulozeno v hornich 3 bytech),
			// se prepne na hodnotu ulozenou ve spodnim byte.
			DispTimeoutCounter = dbf->DispTimeout;
			DispTimeoutScreen = dbf->Escape;
	}
	else
	{
			if (DMX_Is_Present & DMX_PR_ANY) DispTimeoutCounter = dbf->DispTimeout;
			else DispTimeoutCounter = dbf->DispTimeout * 4;
			DispTimeoutScreen = DISP_NR_BLACK_OUT;
	}

	if ((Displayed_Screen_Number >= 0) && (DisplayButtonsFunc[Displayed_Screen_Number].Type & DTP_NO_CLEAR_BKGD))
	{
		// Jen prvni polozku - jde o pop-up screen, takze vymazat jen pozadi pop-up screen.
		Show_DisplayItem_OnScreen(&DisplayFixedBackgroundItems[DisplayFixedItemsPtr[Displayed_Screen_Number].ItemIndex]);
	}
	else
	if (!(disp_type & DTP_NO_CLEAR_BKGD))
			Clear_Screen(0);
	// vykresleni obrazovky pozadi, dle parametru
	// vykreslovani probiha od zacatku, tak jak je to nadefinovane
	while (items_num--)
	{
		Show_DisplayItem_OnScreen(item);
		item++;
	}

	// Process Editable Variable
	if (dbf->EditableVar)
	{
			EditableItemValue = *dbf->EditableVar;
	};
}

void _on_Screen_Enter(void)
{
	if (Actual_Screen_Number == DISP_NR_MAIN_SCREEN)
	{
		if (Displayed_Screen_Number == DISP_NR_LOGO)
		{
			if (!ServiceModeActive)
			{
				if (UnitSettings.CtrlMode >= CTRL_MODE__7CH_SVC)
					UnitSettings.CtrlMode = CTRL_MODE__5CH;
			}
		}
	}
}

/* Global Functions */

// Refreshing all display content according to display content variables

/* ****************************************************************************************************
 * DISPLAY ON/OFF according to DMX presentation
 *
 * -------------------------------------------------------------------------------
 * DMX             DISP present status        DISP action           LED
 * -------------------------------------------------------------------------------
 *  OK       			ON              	   off timer		    ON
 *  OK       			ON --> OFF      	     OFF				OFF
 *  OK --> none	 		OFF						  ON			    OFF
 *  none				ON					   off timer	        OFF
 *  none				ON --> OFF				 OFF			   Blink
 *  none --> OK			OFF --> ON				 ON				    OFF
 * ****************************************************************************************************/

void Refresh_Display_Content(void)
{
	int items_num;
	int item_index;
	int i;
	int item_val;
	TDisplayItemStruct const * item;
	int * pDrv;
	int skipped;

	if (Actual_Screen_Number == DISP_NR_BLACK_OUT)
	{
		if (!prev_DMX && (DMX_Is_Present & DMX_PR_ANY))
		{
			prev_DMX = 1;
			Actual_Screen_Number = DISP_NR_MAIN_SCREEN;
		}
		else
		if (prev_DMX && !(DMX_Is_Present & DMX_PR_ANY))
		{
			prev_DMX = 0;
			Actual_Screen_Number = DISP_NR_MAIN_SCREEN;
		}
		else
		if (RDM_Identifiing_Device)
			Actual_Screen_Number = DISP_NR_MAIN_SCREEN;

		return;
	}
	else
	if (Actual_Screen_Number == DISP_NR_MAIN_SCREEN)
	{
		if (prev_DMX && !(DMX_Is_Present & DMX_PR_ANY))
		{
			prev_DMX = 0;
			DispTimeoutCounter = DisplayButtonsFunc[DISP_NR_MAIN_SCREEN].DispTimeout * 4;
		}
		else
		if (!prev_DMX && (DMX_Is_Present & DMX_PR_ANY))
		{
			prev_DMX = 1;
			DispTimeoutCounter = DisplayButtonsFunc[DISP_NR_MAIN_SCREEN].DispTimeout;
		}
	}

	items_num = DisplayRefreshItemsPtr[Actual_Screen_Number].NumOfItems;
	item_index = DisplayRefreshItemsPtr[Actual_Screen_Number].ItemIndex;

	if (Displayed_Screen_Number != Actual_Screen_Number)
	{
			_on_Screen_Enter();
			if (Displayed_Screen_Number == DISP_NR_BLACK_OUT) OLED_Init_E();
			Display_Screen_Background(Actual_Screen_Number);
			Displayed_Screen_Number = Actual_Screen_Number;
			// Je potreba znicit vsechny hodnoty v zrcadle, aby nastalo refreshovani pri zmene displeje
			for (i=item_index;i<item_index+items_num;i++)
					DispRefreshValue[i] = 0x7fffffff;
	}

	// Refreshing dynamic items
	item = &DisplayRefreshItems[item_index];
	while (items_num>0)
	{
		skipped = 0;
		items_num--;
		item_val = *(int*)(*item).ItemPointer;
		if ((item->ItemType == DIT_SKIP_ITEMS_IF_ZERO) && !item_val) skipped = item->x;
		if ((item->ItemType == DIT_SKIP_ITEMS_IF_ONE) && (item_val==1)) skipped = item->x;
		if (skipped)
		{
			items_num -= item->x;
			item_index += item->x;
			item += item->x;
		}
		else
		{
			// pokud je hodnota ukazatele jina nez item->x, tak konec prochazeni dalsich polozek
			pDrv = &DispRefreshValue[item_index];
			if (*pDrv != item_val) // pokud je hodnota v zrcadle jina nez promenna, tak refreshnout
			{
					*pDrv = item_val;
					Show_DisplayItem_OnScreen(item);
			}
		}
		item_index++;
		item++;
	}

	// Timeout processing
	if (DispTimeoutCounter)
			if (!--DispTimeoutCounter)
			{
				Actual_Screen_Number = DispTimeoutScreen;
				if (DispTimeoutScreen == DISP_NR_BLACK_OUT)
				{
					Displayed_Screen_Number = Actual_Screen_Number;
					TurnDisplayOff();
				}
			}

#ifdef DEVICE_CAN_BE_CALIBRATED
	if (Displayed_Screen_Number == DISP_NR_SERVICE_DATA) DispServiceDataSwitch();
#endif
}

void IconManager(void)
{
	int i;

	for (i=0;i<4;i++)
		MainScreenIcon[i] = ICON_EMPTY;
	CircularCounter++;

	// 1. top -> Worklight
	if (UnitSettings.HoldLast)
	{
		MainScreenIcon[0] = ICON_HOLD_LAST;
		if ((DMX_Is_Present & DMX_PR_ANY) && (CircularCounter & 1))
				MainScreenIcon[0] = ICON_HOLD_LASTN;
	}

	// 2. XLR
	int xlr = DMX_Is_Present & DMX_PR_XLR;
	if (UnitSettings.WifiToXLR && UnitSettings.WifiEna)
	{
		if (DMX_to_XLR_Active)
			MainScreenIcon[1] = ICON_WIFI_XLR;
		else
		if (!xlr)
			MainScreenIcon[1] = ICON_WIFI_XLR_NA;
		else
			MainScreenIcon[1] = (CircularCounter & 1)?ICON_WIFI_XLR_NA: ICON_XLR_SG;
	}
	else
	if (xlr)
		MainScreenIcon[1] = ICON_XLR_SG;
	else
	if (DMX_Is_Present & DMX_PR_CRMX)
	{}
	else
	if ((DMX_Is_Present & DMX_PR_FROM_STRT) && (UnitSettings.HoldLast))
		MainScreenIcon[1] = (CircularCounter & 1)?ICON_XLR_SG:ICON_XLR_SN;

	// 3. Manual Mode
	if (UnitSettings.ManualMode)
		MainScreenIcon[2] = (CircularCounter & 1)?ICON_MANUAL:ICON_MANUALN;
	else
	if (UnitSettings.WifiEna)
	{
		if (Wifi.DMX_oka)
			MainScreenIcon[2] = (CircularCounter & 1)?ICON_WIFI_DMX:ICON_WIFI_LINK;
		else
		if (Wifi.RadioSignal)
			MainScreenIcon[2] = ICON_WIFI_LINK;
		else
		if (Wifi.Present)
			MainScreenIcon[2] = ICON_WIFI_MOD;
		else
			MainScreenIcon[2] = ICON_WIFI_ON;
	}

	// 4. bottom -> Potentiometers enabled
	if (ServiceModeActive)
	{
		MainScreenIcon[3] = (CircularCounter & 1)?ICON_SERVICE:ICON_SERVICEN;
	}

	if (Wifi.Present)
	{
		if (Wifi.Linked)
		{
			Crmx_Text_1 = " CRMX MODULE LINKED  ";
			Crmx_Text_2 = " FOR UNLINK PRESS \x0B  ";
		}
		else
		{
			Crmx_Text_1 = " CRMX MODULE UNLINKED";
			Crmx_Text_2 = " LINK BY TRANSMITTER ";
		}
	}
	else
	{
		Crmx_Text_1 = "   CRMX MODULE NOT   ";
		Crmx_Text_2 = "       PRESENT       ";
	}

	// LED DMX
#ifdef LED_DMX__NORMAL_FUNCTION
	if (DMX_Is_Present & DMX_PR_ANY) LED_DMX_ON;
	else LED_DMX_OFF;
#endif
#ifdef LED_DMX__FLASH_IF_DISPLAY_OFF
	if (DMX_Is_Present & DMX_PR_ANY)
	{
		if (Actual_Screen_Number != DISP_NR_BLACK_OUT) LED_DMX_ON; else LED_DMX_OFF;
	}
	else // DMX is not present
	{
		if (Actual_Screen_Number != DISP_NR_BLACK_OUT) LED_DMX_OFF;
		else
		if (CircularCounter & 1) LED_DMX_ON; else LED_DMX_OFF;
	}
#endif

}

void resetDisplay(void)
{
	GoToReset();
}

void initDisplay(void)
{
	OLED_Init_E();
	Actual_Screen_Number = DISP_NR_LOGO;
	Displayed_Screen_Number = DISP_NR_BLACK_OUT;
	DispTimeoutCounter = 0;			// no timeout is performed
	CircularCounter = 0;
	dimmer_copy_actual = 100;
#ifdef DEVICE_CAN_BE_CALIBRATED
	DispChannelValType = 0;
	DispServiceDataSwitch();
#endif
}
