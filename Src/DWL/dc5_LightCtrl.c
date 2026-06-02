/*
 * dc4_LightCtrl.c
 *
 *  Created on: 16. 2. 2019
 *      Author: J�n Harman
 */

#ifdef COMPILATION_FOR__DWL
/* Includes */
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "stm32h5xx.h"
#include "dc5_Globals.h"
#include "dc5_DisplayConst.h"

/* Local Variables and macros */
unsigned int SrcVal[4];
unsigned int start_delay;
unsigned int worklight_activated;
unsigned int rdm_identifying_ctc;

float				Ccr = 0;

float 				NormInpFiltered;
float 				NormalSquared;
float 				NormalInOffset;
float				NormalOutput;
float				OutputAfterPowerReduction;			// reduction by temperature

void TIM3_IRQHandler(void)
{
	TIM3->SR = 0;
	if (SavingToFlashActive) return;

	float out = OutputAfterPowerReduction;

	if (out > 1) out = 1;
	else if (out < 0) out = 0;
	Ccr = out * PWM_MAXIMUM_PERIOD_VALUE;
	TIM3->CCR4 = (unsigned int)Ccr;
	Display_pwm_output = TIM3->CCR4;
}

void DisplayBarChartOnMainScreen(void)
{
	// Bar Graf - horni linka
	SrcVal[0] = (unsigned int)(Dimmer_htp_value*IN_OUT_SIGNAL_BAR_WIDTH/255) << 16;
	InputOutputVal[0] = SrcVal[0] + NormalSquared*IN_OUT_SIGNAL_BAR_WIDTH;
}

/* ---------------------------------------------------------------------
 * + Normalize and Filter input value
 * + Add Minimum if needed
 */

typedef struct
{
	float A;
	float B;
} sFadeT;
const sFadeT FadeConst[6] = {
		{1.0,	1.0},		// FASTEST
		{0.4,	0.5},
		{0.2,	0.2},
		{0.1,	0.1},
		{0.05,	0.06},
		{0.02,	0.06},		// slowest
};

void Process_Filter_Input(void)
{
	// Normalize Input
	// ----------------------------------------------------------------------------
	float dim = (float)Dimmer_htp_value / 255.0;
	Display_normalized_linear = dim * 10000.0;

	// Filter Normalized input value
	// ----------------------------------------------------------------------------
	float dif = dim - NormInpFiltered;
	const sFadeT * ft = &FadeConst[UnitSettings.FadeTimeLvl];
	if (dif > 0.01)
		NormInpFiltered += dif * ft->A;
	else
	if (dif < -0.01)
		NormInpFiltered += dif * ft->A;
	else
		NormInpFiltered = dim;

	// Square Input
	// ----------------------------------------------------------------------------
	NormalSquared = NormInpFiltered * NormInpFiltered;
	Display_normalized_squared = NormalSquared * 10000;

	// Add minimum if needed
	// ----------------------------------------------------------------------------
	const float minCal = (float)UnitSettings.MinimumCalibration / (float)PWM_MAXIMUM_PERIOD_VALUE;
	const float minMin = (float)PWM_MINIMUM_VISIBLE_LIGHT / (float)PWM_MAXIMUM_PERIOD_VALUE;

	if (NormalSquared > 0)
	{
		NormalInOffset = NormalSquared + minCal + minMin;
	}
	else
	{
		if (NormalOutput > 0)
		{
			NormalInOffset = minMin;
		}
		if (NormalOutput == NormalInOffset)
		{
			NormalOutput = 0;
			NormalInOffset = 0;
		}
	}

	// Exponential Smooth
	// ----------------------------------------------------------------------------
	dif = NormalInOffset - NormalOutput;
	NormalOutput += dif * ft->B;				// 0.06
	dif = fabs(dif);
	if (dif < 0.00001) NormalOutput = NormalInOffset;
	Display_normalized_offset = NormalOutput * 10000;
}

void Process_All_Sources(void)
{
	unsigned int ui;
	unsigned int htp = 0;

	if (RDM_Identifiing_Device)
	{
		rdm_identifying_ctc--;
		if (rdm_identifying_ctc > 350) rdm_identifying_ctc = 350;
		Dimmer_htp_value = (rdm_identifying_ctc > 255)? 255: rdm_identifying_ctc;
		return;
	}
	else rdm_identifying_ctc = 0;

	Worklight_Active = UnitSettings.WorklightEn;
	if (start_delay) start_delay--;

	if (UnitSettings.ManualMode)
	{
		Dimmer_htp_value = (float)UnitSettings.ManualModLvl[0] * 2.55;
		return;
	}

	// XLR + CRMX DMX
	// HTP PROCESS
	if (DMX_Is_Present & DMX_PR_XLR)
	{
		htp = DMX_XLR_Value;
	}
	if (DMX_Is_Present & DMX_PR_CRMX)
	{
		ui = DMX_CRMX_Value;
		if (htp < ui) htp = ui;
	}

	if (DMX_Is_Present & DMX_PR_ANY)
	{
		worklight_activated = 0;
		Dimmer_htp_value = htp;
		return;
	}

	// DMX is not present, but was presented and Hold Last is ON
	// Old RGBWI_htp_value is valid

	if ((UnitSettings.HoldLast) && (DMX_Is_Present & DMX_PR_FROM_STRT))
	{
		worklight_activated = 0;
		return;
	}

	// Worklight

	if (Worklight_Active && !start_delay)
	{
		if (!worklight_activated)
		{
			worklight_activated = 1;
		}
		Worklight_Active = 3;
		Dimmer_htp_value = WorklightLevel[UnitSettings.WorklightLvl[0]];
		return;
	}

	Dimmer_htp_value = 0;	// To set Intensity to 0
}

unsigned int		temp_power_down_delay = 0;
#define				POWER_DOWN_TEMPERATURE_START		700
#define				POWER_DOWN_TEMPERATURE_COEFICIENT	0.003		// percent per 0.1 deg
float				TempDiff_forPD = 0;
float				TempMaxAllowedPower = 1;

void Process_TemperaturePowerDown(void)
{
	if (temp_power_down_delay) {temp_power_down_delay--; return;}
	temp_power_down_delay = 4;
	int tempDif = (CpuTemperature - POWER_DOWN_TEMPERATURE_START) - TempDiff_forPD;
	TempDiff_forPD += (float)tempDif/32.0;
	if (TempDiff_forPD < 0) TempDiff_forPD = 0;
	TempMaxAllowedPower = 1 - (TempDiff_forPD * POWER_DOWN_TEMPERATURE_COEFICIENT);		// Reduced power in percent
}

void Process_Output(void)
{
	OutputAfterPowerReduction = (NormalOutput > TempMaxAllowedPower)? TempMaxAllowedPower: NormalOutput;
	Display_reduced_power = OutputAfterPowerReduction * 10000;
}

/* 120Hz -->  8.33ms */

void Light_Control(void)
{
	Process_All_Sources();									// various --> Dimmer_htp_value
	Process_Filter_Input();
	DisplayBarChartOnMainScreen();
	Process_TemperaturePowerDown();
	Process_Output();
}

void Light_Control_Initialization(void)
{
	start_delay = 50;
	worklight_activated = 0;
	rdm_identifying_ctc = 0;
	TIM3->CCR1 = 5000;
	TIM3->CCR2 = 5000;
	TIM3->CCR3 = 5000;
	TIM3->CCR4 = 5000;
	TIM3->DIER = TIM_DIER_UIE;
	NVIC->ISER[1] |= (1<<(TIM3_IRQn-32));				// Enable INTERRUPT in NVIC
}

#endif
