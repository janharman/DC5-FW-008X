/*
 * a2ButtonFunctions.c
 *
 *  Created on: 12. 12. 2014
 *      Author: Jan
 */

#include "string.h"
#include "dc5_Globals.h"
#include "dc5_DisplayConst.h"
#include "Buttons.h"
#include "dc5_Display.h"
#include "dc5_Flash.h"

void IncDecEditableVariable(int plus, const TDisplayButtonsFnc * dbf)
{
	int val = EditableItemValue;

	if (dbf->Type & BTN_UP_DN_REVERSE_FUNC) plus = !plus;
	if (plus)
	{
			if (EditableItemValue < dbf->Up)
			{
				EditableItemValue++;
				if (EditableItemValue == dbf->Up) RestoreAutorepeatDelay();
			}
			else
				 EditableItemValue = dbf->Down;
	}
	else // minus
	{
			if (val > dbf->Down)
			{
				EditableItemValue--;
				if (EditableItemValue == dbf->Down) RestoreAutorepeatDelay();
			}
			else
				EditableItemValue = dbf->Up;
	}
	if (dbf->Type & DTP_ALWAYS_STORE_VAR_TO_FLASH)	// Always store
	{
			*dbf->EditableVar = EditableItemValue;
			SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, dbf->EditableVar);
	}
	if (dbf->Type & DTP_ALWAYS_STORE_VAR_TO_RAM)	// Always store variable -> generaly for menu indexes
			*dbf->EditableVar = EditableItemValue;
}

void Store_Editable_Value_Back_To_Variable(unsigned int * var)
{
	if (EditableItemValue != *var)
	{
		*var = EditableItemValue;
		SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, var);
	}
}

void Decode_MenuEnterAction(unsigned int ent_act_idx)
{
	const TButtonEnterAction  * bea = &ButtonEnterAction[ent_act_idx];
	int cnt;

	switch ((bea->BtnActionType & 0x0f000000))
	{
	case BEA_ON_OFF_VARIABLE:
			*bea->VarRef = !*bea->VarRef;
			break;
	case BEA_DISPLAY_SCREEN:
			Actual_Screen_Number = (unsigned int)bea->VarRef;
			break;
	case BEA_INC_ITEM_OR_ROLL:	// toto je tady jen pro CCT, takze to primo pouzivam
			(*bea->VarRef)++;
			if (*bea->VarRef >= (bea->BtnActionType & 0xFF)) *bea->VarRef = 0;
			break;
	case BEA_DISPLAY_SCR_ON_COND:
			if (*bea->VarRef)
				Actual_Screen_Number = bea->BtnActionType & 0xFF;
			break;
	case BEA_ON_OFF_VARIABLE_OFF_OTH:
			*bea->VarRef = !*bea->VarRef;
			if (!*bea->VarRef)				// if variable is going to OFF -> OFF the second variable too
			{
				bea = &ButtonEnterAction[ent_act_idx+ (bea->BtnActionType & 0xFF)];
				*bea->VarRef = 0;
			}
			break;
	case BEA_INC_ITEM_OR_ROLL_SVC:	// if not in service, nuber is -1
			(*bea->VarRef)++;
			cnt = bea->BtnActionType & 0xFF;
			if (!ServiceModeActive) cnt--;
			if (*bea->VarRef >= cnt) *bea->VarRef = 0;
			break;
	}
	SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, bea->VarRef);
}

void Evaluate_Buttons_Actions(void)
{
#if defined(COMPILATION_FOR__DSL) || defined(COMPILATION_FOR__DLL) || defined(COMPILATION_FOR__DWL)
	unsigned int bck = EditableItemValue;
#endif
	const TDisplayButtonsFnc * dbf = &DisplayButtonsFunc[Actual_Screen_Number];

	if (BUTTON_ANY_PRESSED)
	{
		if (Actual_Screen_Number == DISP_NR_BLACK_OUT)
		{
			Actual_Screen_Number = DISP_NR_MAIN_SCREEN;
			return;
		}
		if (Actual_Screen_Number > DISP_NR_LOGO)
			DispTimeoutCounter = dbf->DispTimeout;
	}

	if (BUTTON_ESCAPE_PRESSED)
	{
		switch (dbf->Type & BTN_ESCAPE_MASK)
		{
		case BTN_ESC_CHANGE_DISPLAY:				// 0 = change display
				Actual_Screen_Number = dbf->Escape;
				break;
		}
	}

	if (BUTTON_DOWN_PRESSED)
	{
		// Display Button functions

		switch (dbf->Type & BTN_DOWN_MASK)
		{
		case BTN_DN_CHANGE_DISPLAY:				// 0 = change display
				Actual_Screen_Number = dbf->Down;
				break;
		case BTN_DN_CHANGE_VARIABLE:
				IncDecEditableVariable(0, dbf);
				break;
#ifdef COMPILATION_FOR__DWL
		case BTN_DN_CHANGE_WORKLIGHT_LVL:
				EditableItemValue = UnitSettings.WorklightLvl[0];
				IncDecEditableVariable(0, dbf);
				UnitSettings.WorklightLvl[0] = EditableItemValue;
				EditableItemValue = bck;
				break;
		case BTN_DN_CHANGE_MANUAL_CH:
				EditableItemValue = UnitSettings.ManualModLvl[0];
				IncDecEditableVariable(0, dbf);
				UnitSettings.ManualModLvl[0] = EditableItemValue;
				EditableItemValue = bck;
				break;
#endif

#if defined(COMPILATION_FOR__DSL) || defined(COMPILATION_FOR__DLL)
		case BTN_DN_CHANGE_WORKLIGHT_LVL:
				EditableItemValue = UnitSettings.WorklightLvl[WorklightLvlsItemIndex];
				IncDecEditableVariable(0, dbf);
				UnitSettings.WorklightLvl[WorklightLvlsItemIndex] = EditableItemValue;
				EditableItemValue = bck;
				break;
		case BTN_DN_CHANGE_MANUAL_CH:
				EditableItemValue = UnitSettings.ManualModLvl[ManualLevelItemIndex];
				IncDecEditableVariable(0, dbf);
				UnitSettings.ManualModLvl[ManualLevelItemIndex] = EditableItemValue;
				EditableItemValue = bck;
				break;
#endif

#ifdef COMPILATION_FOR__DLLz
		case BTN_DN_CHANGE_WORKLIGHT_LVL:
				EditableItemValue = UnitSettings.WorklightLvl[WorklightLvlsItemIndex];
				IncDecEditableVariable(0, dbf);
				UnitSettings.WorklightLvl[WorklightLvlsItemIndex] = EditableItemValue;
				EditableItemValue = bck;
				break;
		case BTN_DN_CHANGE_MANUAL_CH:
				EditableItemValue = UnitSettings.ManualModLvl[ManualLevelItemIndex];
				IncDecEditableVariable(0, dbf);
				UnitSettings.ManualModLvl[ManualLevelItemIndex] = EditableItemValue;
				EditableItemValue = bck;
				break;
#endif
		case BTN_DN_UNLINK_WIFI_MODULE:
				Wifi.UnlinkByUser = 1;
				break;
		}
	}

	if (BUTTON_UP_PRESSED)
	{
		switch (dbf->Type & BTN_UP_MASK)
		{
		case BTN_UP_CHANGE_DISPLAY:				// 0 = change display
				Actual_Screen_Number = dbf->Up;
				break;
		case BTN_UP_CHANGE_VARIABLE:
				IncDecEditableVariable(1, dbf);
				break;
#ifdef COMPILATION_FOR__DWL
		case BTN_UP_CHANGE_WORKLIGHT_LVL:
				EditableItemValue = UnitSettings.WorklightLvl[0];
				IncDecEditableVariable(1, dbf);
				UnitSettings.WorklightLvl[0] = EditableItemValue;
				EditableItemValue = bck;
				break;
		case BTN_UP_CHANGE_MANUAL_CH:
				EditableItemValue = UnitSettings.ManualModLvl[0];
				IncDecEditableVariable(1, dbf);
				UnitSettings.ManualModLvl[0] = EditableItemValue;
				EditableItemValue = bck;
				break;
#endif
#if defined(COMPILATION_FOR__DSL) || defined(COMPILATION_FOR__DLL)
		case BTN_UP_CHANGE_WORKLIGHT_LVL:
				EditableItemValue = UnitSettings.WorklightLvl[WorklightLvlsItemIndex];
				IncDecEditableVariable(1, dbf);
				UnitSettings.WorklightLvl[WorklightLvlsItemIndex] = EditableItemValue;
				EditableItemValue = bck;
				break;
		case BTN_UP_CHANGE_MANUAL_CH:
				EditableItemValue = UnitSettings.ManualModLvl[ManualLevelItemIndex];
				IncDecEditableVariable(1, dbf);
				UnitSettings.ManualModLvl[ManualLevelItemIndex] = EditableItemValue;
				EditableItemValue = bck;
				break;
#endif
		}
	}

	if (BUTTON_ENTER_PRESSED)
	{
		int x;
		switch (dbf->Type & BTN_ENTER_MASK)
		{
		case BTN_ENT_CHANGE_DISPLAY:				// 0 = change display
				Actual_Screen_Number = dbf->Enter;
				break;
		case BTN_ENT_SAVE_AND_DISPLAY:
				Store_Editable_Value_Back_To_Variable(dbf->EditableVar);
				Actual_Screen_Number = dbf->Enter;
				break;
		case BTN_ENT_CHANGE_DYNAMIC_DISP:
				Actual_Screen_Number = (dbf->Enter >> (*dbf->EditableVar * 6)) & 0x3F;
				break;
#ifdef COMPILATION_FOR__DWL
		case BTN_ENT_SAVE_WORKLIGHT_LVL:
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, &UnitSettings.WorklightLvl[0]);
				EditableItemValue++;
				if (EditableItemValue >= 5) EditableItemValue = 0;
				WorklightLvlsItemIndex = EditableItemValue;
				break;
#endif
#if defined(COMPILATION_FOR__DSL) || defined(COMPILATION_FOR__DLL)
		case BTN_ENT_SAVE_WORKLIGHT_LVL:
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, UnitSettings.WorklightLvl);
				EditableItemValue++;
				if (EditableItemValue >= WORKLIGHT_LEVEL_CHANNELLS) EditableItemValue = 0;
				WorklightLvlsItemIndex = EditableItemValue;
				break;
#endif
		case BTN_ENT_SAVE_MANUAL_VAL:
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
				EditableItemValue++;
#ifdef COMPILATION_FOR__DWL
				x = 2;			// jen formalita - nepouziva se u DWL
#endif
#ifdef COMPILATION_FOR__DSL
				x = (UnitSettings.StroboEnabled)?3: 2;
#endif
#ifdef COMPILATION_FOR__DLL
				x = 5;
#endif
#ifdef COMPILATION_FOR__SPL
				x = 2;
#endif
				if (EditableItemValue >= x) EditableItemValue = 0;
				ManualLevelItemIndex = EditableItemValue;
				break;
		case BTN_ENT_MENU_REFERENCE_ADR:
				Store_Editable_Value_Back_To_Variable(dbf->EditableVar);
				Decode_MenuEnterAction(dbf->Enter+EditableItemValue);
				break;
		case BTN_ENT_SAVE_CALIBRATION_DATA:
				break;
		}
	}

	if ((Buttons_Down == (BUTTON_ESCAPE | BUTTON_UP)) && (Actual_Screen_Number == DISP_NR_LOGO))
		ServiceModeActive = 1;
//	#ifdef DEBUG_MODE
//	ServiceModeActive = 1;
//	#endif
}

