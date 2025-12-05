/*
 * dc5_LightCtrl.c
 *
 *  Created on: 17. 4. 2025
 *      Author: Jan Harman
 */

#include <math.h>
#include <string.h>
#include "stm32h5xx.h"
#include "dc5_Globals.h"
#include "dc5_DisplayConst.h"

/* Local Variables and macros */
unsigned int		rdm_identifying_ctc;
unsigned int 		start_delay;
unsigned int 		worklight_activated;
unsigned int 		slow_linear_smooth_needed;

volatile uint32_t * const PWMCCR[4] = {
		&TIM3->CCR4,
		&TIM3->CCR3,
		&TIM3->CCR2,
		&TIM3->CCR1
};

void TIM3_IRQHandler(void)
{
	TIM3->SR = 0;
}

void Process_Switch_Levels(unsigned int * src, unsigned int * dest)
{
	volatile uint32_t * const * ccr = PWMCCR;
	unsigned int * bar = BAR_value;
	for (int i=0; i<NUM_OF_DIMMERS; i++)
	{
		if ((*src >= 128) || (UnitSettings.ChannelAlwOn[i]))
		{
			*dest++ = 100;
			*bar++ = *src + 0x10000;
			**ccr++ = 100;
		}
		else
		{
			*dest++ = 0;
			*bar++ = *src;
			**ccr++ = PWM_MAXIMUM_PERIOD_VALUE-1000;
		}
		src++;
	}
}

void Process_All_Sources(unsigned int * htp_value, unsigned int num_of_channels)
{
	int i;
	unsigned int ui;
	unsigned int htp[5] = {0};

	if (RDM_Identifiing_Device)
	{
		rdm_identifying_ctc--;
		if (rdm_identifying_ctc > 400) rdm_identifying_ctc = 400;
		if (rdm_identifying_ctc > 300)
			*htp_value = 0;
		else
			*htp_value = (rdm_identifying_ctc > 255)? 255: rdm_identifying_ctc;
		return;
	}
	else rdm_identifying_ctc = 0;

	Worklight_Active = UnitSettings.WorklightEn;
	if (start_delay) start_delay--;
	slow_linear_smooth_needed = 0;


	if (UnitSettings.ManualMode)
	{
		slow_linear_smooth_needed = 1;
		for (i=0;i<num_of_channels;i++)
			htp_value[i] = (float)UnitSettings.ManualModLvl[i] * 255;
		return;
	}

	// XLR + CRMX DMX
	// HTP PROCESS
	if (DMX_Is_Present & DMX_PR_XLR)
	{
		for (i=0;i<num_of_channels;i++)
			htp[i] = DMX_XLR_Value[i];
	}
	if (DMX_Is_Present & DMX_PR_CRMX)
	{
		for (i=0;i<num_of_channels;i++)
		{
			ui = DMX_CRMX_Value[i];
			if (htp[i] < ui) htp[i] = ui;
		}
	}

#ifdef GET_EXTERNAL_TEMPERATURE_FROM_DMX_5
	if (DMX_Is_Present & DMX_PR_XLR)
		ExternalTemperature = 100 + DMX_XLR_Value[4]*3;
#endif

	if (DMX_Is_Present & DMX_PR_ANY)
	{
		worklight_activated = 0;
		for (i=0;i<num_of_channels;i++)
			htp_value[i] = htp[i];
		return;
	}

	// DMX is not present, but was presented and Hold Last is ON
	// Old RGBWI_htp_value is valid

	if ((UnitSettings.HoldLast) && (DMX_Is_Present & DMX_PR_FROM_STRT))
	{
		worklight_activated = 0;
		return;
	}

#ifdef WORKLIGHT_IS_PRESENT
	// Worklight

	if (Worklight_Active && !start_delay)
	{
		slow_linear_smooth_needed = 2;
		if (!worklight_activated)
		{
			worklight_activated = 1;
		}
		Worklight_Active = 3;
		for (i=0;i<2;i++)
			htp_value[i] = (float)UnitSettings.WorklightLvl[i] * 2.55;
		htp_value[2] = 0;
		return;
	}
#endif

	for (i=0; i<MAX_USED_DMX_CHANNELS; i++) htp_value[i] = 0;	// Clear all channels event in calibration (5ch)
}

/* >10 ms */

void Light_Control(void)
{
	Process_All_Sources(HTP_value, NUM_OF_DIMMERS);	// dmx --> HTP
	Process_Switch_Levels(HTP_value, OUT_value);
}

void Light_Control_Initialization(void)
{
	start_delay = 50;
	worklight_activated = 0;
	slow_linear_smooth_needed = 0;
}

