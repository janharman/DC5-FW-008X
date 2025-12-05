/*
 * dc4_ProcessData.c
 *
 *  Created on: 14. 2. 2019
 *      Author: J�n Harman
 */

#include "dc5_Globals.h"
#include "dc5_UART_XLR.h"
#include "dc5_UART_CRMX.h"
#include "dc5_ProcessData.h"
#include "dc5_Flash.h"

/* LOCAL VARIABLES */
unsigned int		dmx_xlr_present_ctc;
unsigned int		dmx_crmx_present_ctc;
unsigned int		dmx_src[2];
unsigned int 		last_ctrl = 0;
unsigned int		last_ctrl_ctc = 0;
#define CTRL_LAST_TIME	(5*8)

#ifdef COMPILATION_FOR__DLL
void _6th_channel_ctrl(void)
{
	if (!(DMX_Is_Present & DMX_PR_ANY)) return;
	if (RGBWI_htp_value[5] < 26) return;
	unsigned int ctrl = (float)RGBWI_htp_value[5] / 25.5;
	int saving = 0;
	switch (ctrl)
	{
	case 1: if (UnitSettings.CCT != 0)
				saving = 1;
			break;
	case 2: if (UnitSettings.CCT != 1)
				saving = 1;
			break;
	case 3: if (UnitSettings.CCT != 2)
				saving = 1;
			break;
	case 5: if (UnitSettings.WifiEna != 1)
				saving = 1;
			break;
	case 6: if (UnitSettings.WifiEna != 0)
				saving = 1;
			break;
	}
	if (saving)
	{
		if (last_ctrl == ctrl)
		{
			last_ctrl_ctc++;
			if (last_ctrl_ctc == CTRL_LAST_TIME)
			{
				switch (ctrl)
				{
				case 1: UnitSettings.CCT = 0;
						break;
				case 2: UnitSettings.CCT = 1;
						break;
				case 3: UnitSettings.CCT = 2;
						break;
				case 5: UnitSettings.WifiEna = 1;
						break;
				case 6: UnitSettings.WifiEna = 0;
						break;
				}
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			}
			return;
		}
		last_ctrl = ctrl;
		last_ctrl_ctc = 0;
		return;
	}
	last_ctrl = last_ctrl_ctc = 0;
}
#endif

/* from main loop
 * 8x per second = 125 ms period */

void TimedProcessData(void)
{
	// XLR
	if (dmx_xlr_present_ctc)
		dmx_xlr_present_ctc--;
	else
		DMX_Is_Present &= ~DMX_PR_XLR;

	// CRMX
	if (dmx_crmx_present_ctc)
		dmx_crmx_present_ctc--;
	else
		DMX_Is_Present &= ~DMX_PR_CRMX;

#ifdef COMPILATION_FOR__DLL
	if (UnitSettings.CtrlChEnabled) _6th_channel_ctrl();
#endif
}

void Process_DMX_XLR_Data_Fnc(void)
{
#ifdef COMPILATION_FOR__DSL
	for (int i=0; i<MAX_USED_DMX_CHANNELS; i++)
		DMX_XLR_Value[i] = DmxXLR_Data[i];
#endif
#ifdef COMPILATION_FOR__DWL
	DMX_XLR_Value = DmxXLR_Data;
#endif
#ifdef COMPILATION_FOR__DLL
	for (int i=0; i<MAX_USED_DMX_CHANNELS; i++)
		DMX_XLR_Value[i] = DmxXLR_Data[i];
#endif
#ifdef COMPILATION_FOR__SPL
	for (int i=0; i<MAX_USED_DMX_CHANNELS; i++)
		DMX_XLR_Value[i] = DmxXLR_Data[i];
#endif
	DMX_Is_Present |= (DMX_PR_XLR | DMX_PR_FROM_STRT);
	Process_DMX_XLR_Data = 0;
	dmx_xlr_present_ctc = 22;
}

void Process_DMX_CRMX_Data_Fnc(void)
{
	int * crmx = &DmxCRMX_Buffer[UnitSettings.DmxAddress];
#ifdef COMPILATION_FOR__DSL
	for (int i=0; i<MAX_USED_DMX_CHANNELS; i++)
		DMX_CRMX_Value[i] = *crmx++;
#endif
#ifdef COMPILATION_FOR__DWL
	DMX_CRMX_Value = *crmx;
#endif
#ifdef COMPILATION_FOR__DLL
	for (int i=0; i<MAX_USED_DMX_CHANNELS; i++)
		DMX_CRMX_Value[i] = *crmx++;
#endif
#ifdef COMPILATION_FOR__SPL
	for (int i=0; i<MAX_USED_DMX_CHANNELS; i++)
		DMX_CRMX_Value[i] = *crmx++;
#endif
	DMX_Is_Present |= (DMX_PR_CRMX | DMX_PR_FROM_STRT);
	Process_DMX_CRMX_Data = 0;
	dmx_crmx_present_ctc = 22;
}
