/*
 * dc5_LightCtrl.c
 *
 *  Created on: 17. 4. 2025
 *      Author: Jan Harman
 */

// Folder DSL je vylouceny z kompilace pro ostatni kompilace pomoci
// Project -> Properties -> C/C++ General -> Paths and Symbols -> Source Location -> DC5F007X.Src -> Filter(DSL/*)

#include <math.h>
#include <string.h>
#include "stm32h5xx.h"
#include "dc5_Globals.h"
#include "dc5_DisplayConst.h"
#include "dc5_DSL_IntensityCal.h"

/* Local Variables and macros */
float 				DimmerChr35[4];
float				DimmerDif60[4];
float 				DimmerIntst[4] = {0};	// Temperature correction by CCT calibration
float 				DimmerTemp[4] = {0};	// Temperature correction by CCT calibration
float 				DimmerPwm[4] = {0};
float 				DimmerOut[4];
int 				DimOut20k[4];			// Output for TIM.CCR
unsigned int 		SrcVal[4];
unsigned int 		bar_width;
unsigned int 		start_delay;
unsigned int 		worklight_activated;
unsigned int 		slow_linear_smooth_needed;
float 				slow_linear_smooth_addition;
float 				finest_temp_diff_25 = 0;
unsigned int		temp_power_down_delay = 0;
int					temp_power_down_ctc = 0;
float				PowerDownWats;
unsigned int		LastCalculationForCCT;
unsigned int		rdm_identifying_ctc;
unsigned int		OutputAt20kHz;

#define START_LEVEL_SLOW_LINEAR_ADD		0.00001
volatile uint32_t * const PWMCCR[4] = {
		&TIM3->CCR4,
		&TIM3->CCR3,
		&TIM3->CCR2,
		&TIM3->CCR1
};


const float RGBW_maximum_power[NUM_OF_DIMMERS] = {170.0, 175.0, 22.0, 35.0};
const int RGBW_minimum_visible_light[NUM_OF_DIMMERS] = {103, 100, 89, 91};
//const float MinimumFor_GR[NUM_OF_DIMMERS] = {0.0, 0.0, 0.0, 0.0};
#define TOTAL_MAX_SHARED_POWER		200.0
#define CH_COOL		0
#define CH_WARM		1
#define CH_GREEN	2
#define CH_RED		3
int					Strobo_ReloadVal;
int					Strobo_Enabled;
int					Strobo_PeriodCtc;
int					Strobo_LastVal;
int					Strobo_ActiveCtc;

/* ----------------------------------------------
 * SPEED CONTROL
 *
 * Rizeni rychlosti metodou rovnomereneho zrychleni a zpomaleni.
 *
 ************************************************/

#define						USE_LINEAR_DMX_INTENSITY
int							PwmIntOut[4] = {0};
float						PwmIntOut20k[4] = {0};
#define 					PWM_MINIMUM_VISIBLE_LIGHT		120
#define						DMX_INTENSITY_MINIMUM			25
#define						DMX_INTENSITY_MAX				(255.0 + DMX_INTENSITY_MINIMUM)
#define						DMX_INTENSITY_SQUARE_MAX		(DMX_INTENSITY_MAX * DMX_INTENSITY_MAX)
float						MainIntensity;
typedef struct
{
	int U;
	int D;
} sFadeC;
const sFadeC FadeConstLvl[FADE_TIME_LEVELS] = {
		{4,		2},		// FASTEST
		{8,		4},
		{16,	8},
		{32,	16},
		{64,	32},
		{128,	64},		// slowest
};
#define						RED_CHANNEL_AT_LOW_FREQUENCY
// Red a Green jsou na stejnych Timerech, ale na low frequency 500Hz
const sFadeC FadeConstLvl20k[FADE_TIME_LEVELS][4] = {
		{{8, 8}, {8, 8}, {5, 1}, {5, 1}},
		{{16, 16}, {16, 16}, {26, 8}, {26, 8}},
		{{32, 32}, {32, 32}, {55, 16}, {55, 16}},
		{{64, 64}, {64, 64}, {80, 32}, {80, 32}},
		{{100, 100}, {100, 100}, {600, 26}, {600, 26}},
		{{180, 180}, {180, 180}, {620, 50}, {620, 50}}
};
#ifdef	RED_CHANNEL_AT_LOW_FREQUENCY
#define NUMBER_OF_50us_FRAMES_FOR_LOW_FREQ_RED_CTRL			50
const int RGBW_minimum_visible_light_20k[NUM_OF_DIMMERS] = {165, 165, 0, 40};
const int MaximumPeriodValue20kHz[4] = {
		PWM_MAXIMUM_PERIOD_VALUE_20kHz,
		PWM_MAXIMUM_PERIOD_VALUE_20kHz,
		PWM_MAXIMUM_PERIOD_VALUE_20kHz * NUMBER_OF_50us_FRAMES_FOR_LOW_FREQ_RED_CTRL,
		PWM_MAXIMUM_PERIOD_VALUE_20kHz * NUMBER_OF_50us_FRAMES_FOR_LOW_FREQ_RED_CTRL		// RED je na 500 Hz
};
#else
const int RGBW_minimum_visible_light_20k[NUM_OF_DIMMERS] = {155, 155, 105, 108};
const int MaximumPeriodValue20kHz[4] = {
		PWM_MAXIMUM_PERIOD_VALUE_20kHz,
		PWM_MAXIMUM_PERIOD_VALUE_20kHz,
		PWM_MAXIMUM_PERIOD_VALUE_20kHz,
		PWM_MAXIMUM_PERIOD_VALUE_20kHz
};
#endif

unsigned int				RedOutPhaseAt500Hz;
int							RedOutValueFragment;
unsigned int				GrnOutPhaseAt500Hz;
int							GrnOutValueFragment;

void TIM3_IRQHandler(void)
{
	TIM3->SR = 0;

	volatile uint32_t * const * ccr = PWMCCR;
	static int delay = 1;
	if (!OutputAt20kHz)
	{
			const int * minimum = RGBW_minimum_visible_light;
			float * out = DimmerOut;
			int * poi = PwmIntOut;
			unsigned int x, y;
			int dif;
			// Output is at 1 kHz
			if (Strobo_Enabled)
			{
				if (!Strobo_PeriodCtc--)
				{
					Strobo_PeriodCtc = Strobo_ReloadVal;
					Strobo_ActiveCtc = 11;
				}
				if (Strobo_ActiveCtc)
				{
					Strobo_ActiveCtc--;
					for (int i=0; i<4; i++)
					{
						x = *out * (PWM_Total_Period - *minimum);
						if (*out) x += *minimum;
						**ccr = x;
						ccr++;
						out++;
						minimum++;
					}
					return;
				}

				for (int i=0; i<4; i++)
				{
					**ccr = 0;
					ccr++;
				}
				return;
			}

			if (delay--) return;
			delay = 3;
			const sFadeC * fadet = &FadeConstLvl[UnitSettings.FadeTimeLvl];
			for (int i=0; i<4; i++)
			{
				x = *out * (PWM_Total_Period - *minimum);
				if (*out) x += *minimum;

				y = x << 8;
				dif = y - *poi;

				if (dif > 0)		// pridavani
				{
					*poi += dif / fadet->U;
				}
				else				// ubirani
				{
					*poi += dif / fadet->D;
				}
				**ccr = *poi >> 8;
				poi++;
				ccr++;
				out++;
				minimum++;
			}
	}
	else // UnitSettings.Output20kHz
	{
//			int max_ch = 4;
//#ifdef RED_CHANNEL_AT_LOW_FREQUENCY
//			max_ch = 2;					// jen C a W
//#endif
			int * o20k = DimOut20k;
			**ccr++ = *o20k++;
			**ccr++ = *o20k++;

#ifdef RED_CHANNEL_AT_LOW_FREQUENCY
			// special process for RED (from version F4012)
			int out;
			if (!RedOutPhaseAt500Hz)
			{
				RedOutValueFragment = *o20k; 	// musi se nasobit uz predtim
				RedOutPhaseAt500Hz = NUMBER_OF_50us_FRAMES_FOR_LOW_FREQ_RED_CTRL;
			}
			if (RedOutValueFragment >= PWM_MAXIMUM_PERIOD_VALUE_20kHz) out = PWM_MAXIMUM_PERIOD_VALUE_20kHz;
			else if (RedOutValueFragment > 0) out = RedOutValueFragment;
			else out = 0;
			**ccr = out;
			RedOutValueFragment -= PWM_MAXIMUM_PERIOD_VALUE_20kHz;
			RedOutPhaseAt500Hz--;
			o20k++;
			ccr++;

			// Green
			if (!GrnOutPhaseAt500Hz)
			{
				GrnOutValueFragment = *o20k; 	// musi se nasobit uz predtim
				GrnOutPhaseAt500Hz = NUMBER_OF_50us_FRAMES_FOR_LOW_FREQ_RED_CTRL;
			}
			if (GrnOutValueFragment >= PWM_MAXIMUM_PERIOD_VALUE_20kHz) out = PWM_MAXIMUM_PERIOD_VALUE_20kHz;
			else if (GrnOutValueFragment > 0) out = GrnOutValueFragment;
			else out = 0;
			**ccr = out;
			GrnOutValueFragment -= PWM_MAXIMUM_PERIOD_VALUE_20kHz;
			GrnOutPhaseAt500Hz--;
#endif
	}
}

void Process_OutputFor20kHz(void)
{
	float * out = DimmerOut;
	int * o20k = DimOut20k;
	float * poi = PwmIntOut20k;
	const int * minimum = RGBW_minimum_visible_light_20k;
	float x;
	float dif;
	const sFadeC * fadeconst = FadeConstLvl20k[UnitSettings.FadeTimeLvl];
	const int * maxp = MaximumPeriodValue20kHz;
	for (int i=0; i<4; i++)
	{
		x = 0.0;
		if (*out > 0)
		{
			x = *out * (*maxp - *minimum);
//			x += *minimum;
		}
		dif = x - *poi;
		if (dif > 0)		// pridavani
		{
			*poi += dif / fadeconst->U;
		}
		else				// ubirani
		{
			*poi += dif / fadeconst->D;
		}
		fadeconst++;
		if (*poi > 0.1)	*o20k = *poi + *minimum;
		else *o20k = *poi;
		o20k++;
		out++;
		poi++;
		maxp++;
		minimum++;
	}
}

void _process_strobo(void)
{
	if (UnitSettings.StroboEnabled && IC_htp_value[2])
	{
			Strobo_Enabled = 1;
			Strobo_ReloadVal = 520 - (IC_htp_value[2] * 2);
	}
	else
	{
			Strobo_Enabled = 0;
	}
}

void Process_PowerSharingCalc(void)
{
	float * ind = DimmerIntst;
	float intst[NUM_OF_DIMMERS];
	float * it = intst;
	float * oud = DimmerOut;
	const float * maxPw = RGBW_maximum_power;
	int * dispout = DispChannelOutput;		// display service data
	unsigned int * out_pc = CWGR_Output_PWM_for_PC;
	unsigned int dmx_Intensity = IC_htp_value[0];
	if (dmx_Intensity == 0)
	{
		for (int i=0;i<NUM_OF_DIMMERS;i++)
		{
			*dispout++ = 0;
			*oud++ = 0;
			*out_pc++ = 0;
		}
		TotalPowerBeforeSharingX10 = 0;	// only for display in Service Data
		TotalPowerBeforeSharing = 0;	// only for display in Calibration screen
		MainIntensity = 0;
		return;
	}

	// Intensity is > 0
#ifdef USE_LINEAR_DMX_INTENSITY
	float intensity = (float)dmx_Intensity / 255.0;
#else
	dmx_Intensity += DMX_INTENSITY_MINIMUM;
	float intensity = (float)(dmx_Intensity * dmx_Intensity) / DMX_INTENSITY_SQUARE_MAX;
#endif
	MainIntensity = intensity;	// Intensity Calibration Calculations
	float totalPw = 0;
	for (int i=0;i<NUM_OF_DIMMERS;i++)
	{
		*it = *ind++ * intensity / 1000000.0;
		*dispout++ = *it * 10000;
		totalPw += *it++ * *maxPw++;
	}

	float recT = 1;
	float maxSharedPower = TOTAL_MAX_SHARED_POWER - PowerDownWats;
	MaxPowerAchieved = totalPw > maxSharedPower;
	if (MaxPowerAchieved)	// Power Sharing Must be aplied
		recT = maxSharedPower / totalPw;

	it = intst;
	for (int i=0;i<NUM_OF_DIMMERS;i++)
	{
		*oud = *it++ * recT;
		*out_pc++ = *oud * 1000000;
		oud++;
	}

	TotalPowerBeforeSharingX10 = totalPw * 10;	// only for display in Service Data
	TotalPowerBeforeSharing = totalPw;	// only for display in Calibration screen
}

void Process_TemperatureCorrection(void)
{
	int i;
	float * chr35 = DimmerChr35;
	float * dif60 = DimmerDif60;
	float * temp = DimmerTemp;	// output after temperature correction
	float tD25 = (ExternalTemperature - 350) - finest_temp_diff_25;
	int * disp = DisplayAfterCalibr;
	finest_temp_diff_25 += tD25 / 100;
	DisplayTempDiff35 = finest_temp_diff_25 * 100;

	// ---- PSI (total correction) ----
	for (i=0; i<NUM_OF_DIMMERS; i++)
	{
		*temp = *chr35++ + *dif60++ * finest_temp_diff_25;
		*disp++ = *temp / 100.0;
		temp++;
	}
}

void Process_IntensityCalculations(void)
{
	float * dtmp = DimmerTemp;	// input values
	float * dint = DimmerIntst;	// output values
	float intst = MainIntensity * 10;
	int * dispout = DispChaIntstProc;		// display service data
	if (intst >= 10)
	{
		for (int i=0; i<NUM_OF_DIMMERS; i++)
		{
			*dint = *dtmp++;
			*dispout++ = *dint++ /100;
		}
		return;
	}

	// Intensity < 1.0
	double blind;
	float fint = 1 - modf(intst, &blind);
	int idx = 9-blind;

	const float * lowCal35;
	const float * highCal35;
	const float * lowCal60;
	const float * highCal60;
	float cct;
	if (LastCalculationForCCT < 128)	// 3200..4400
	{
		lowCal35 = &FLASH_Calibration_Level_Data[CALLVL_TEMP_LOW][CALLVL_CCT_3200K][CALLVL_COLOR_CW][idx];
		highCal35 = &FLASH_Calibration_Level_Data[CALLVL_TEMP_LOW][CALLVL_CCT_4400K][CALLVL_COLOR_CW][idx];
		lowCal60 = &FLASH_Calibration_Level_Data[CALLVL_DIF_HIGH][CALLVL_CCT_3200K][CALLVL_COLOR_CW][idx];
		highCal60 = &FLASH_Calibration_Level_Data[CALLVL_DIF_HIGH][CALLVL_CCT_4400K][CALLVL_COLOR_CW][idx];
		cct = LastCalculationForCCT / 128.0;
	}
	else								// 4400..5600
	{
		lowCal35 = &FLASH_Calibration_Level_Data[CALLVL_TEMP_LOW][CALLVL_CCT_4400K][CALLVL_COLOR_CW][idx];
		highCal35 = &FLASH_Calibration_Level_Data[CALLVL_TEMP_LOW][CALLVL_CCT_5600K][CALLVL_COLOR_CW][idx];
		lowCal60 = &FLASH_Calibration_Level_Data[CALLVL_DIF_HIGH][CALLVL_CCT_4400K][CALLVL_COLOR_CW][idx];
		highCal60 = &FLASH_Calibration_Level_Data[CALLVL_DIF_HIGH][CALLVL_CCT_5600K][CALLVL_COLOR_CW][idx];
		cct = (LastCalculationForCCT - 128.0) / 128.0;
	}

	for (int i=0; i<NUM_OF_DIMMERS; i++)
	{
		float lc35 = *lowCal35 + ((lowCal35[1] - *lowCal35) * fint);
		float hc35 = *highCal35 + ((highCal35[1] - *highCal35) * fint);
		float mult35 = lc35 + (hc35 - lc35) * cct;

		float lc60 = *lowCal60 + ((lowCal60[1] - *lowCal60) * fint);
		float hc60 = *highCal60 + ((highCal60[1] - *highCal60) * fint);
		float dif60 = lc60 + (hc60 - lc60) * cct;

		float mult = mult35 + dif60 * finest_temp_diff_25 * 0.004;	// same as /250
		if (mult < 0) mult = 0;
		*dint = *dtmp++ * mult;
		*dispout++ = *dint++ / 100;
		lowCal35 += 11;
		highCal35 += 11;
		lowCal60 += 11;
		highCal60 += 11;
	}
}

/* INTENSITY and CHROMACITY recalculated to CWGR
 *
 * Calculation is based on Calibration Values
 * Differences are only fetched from FLASH and recalculated by CCT
 */

void Process_Calculating_Chromacity_for_35deg(void)
{
	unsigned int chromacity = IC_htp_value[1];
	if (LastCalculationForCCT == chromacity) return;

	LastCalculationForCCT = chromacity;
	const int * caiL;
	const int * caiH;
	int chrm;
	float * chr35 = DimmerChr35;
	float * dif60 = DimmerDif60;
	float between;
	unsigned int * normdisp = DimmerNormalDisp;		// display service data
	float div;

	if (chromacity < 128)	// 3200..4400
	{
		caiL = &FLASH_Calibration_Data[0];
		caiH = &FLASH_Calibration_Data[8];
		chrm = chromacity;
		div = 128.0;
	}
	else
	{
		caiL = &FLASH_Calibration_Data[8];
		caiH = &FLASH_Calibration_Data[16];
		chrm = chromacity - 128;
		div = 127.0;
	}

	// Calculation in absolute numbers [0..1000000]
	for (int i=0;i<NUM_OF_DIMMERS;i++)
	{
		// values at 35 deg
		between = ((*caiH - *caiL) * chrm) / div;
		*chr35 = between + *caiL;
		*normdisp++ = *chr35 / 100;
		chr35++;
		caiL++;
		caiH++;
		// difference for 60 deg
		between = ((*caiH - *caiL) * chrm) / div;
		*dif60++ = (between + *caiL) / 250;						// difference for 0.1 deg
		caiL++;
		caiH++;
	}
}

void Process_Normalize_For_Calibration(void)
{
	for (int i=0;i<NUM_OF_DIMMERS;i++)
	{
		DimmerIntst[i] = (float)RDM_Calibration_Data_4CH[i];
	}
	IC_htp_value[0] = 255;	// at calibration it must be full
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
			htp_value[i] = (float)UnitSettings.ManualModLvl[i] * 2.55;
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

#ifdef GET_EXTERNAL_TEMPERATURE_FROM_DMX_4
	if (DMX_Is_Present & DMX_PR_XLR)
		ExternalTemperature = 100 + DMX_XLR_Value[3]*3;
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

	for (i=0; i<MAX_USED_DMX_CHANNELS; i++) htp_value[i] = 0;	// Clear all channels event in calibration (5ch)
}

#define				POWER_DOWN_TEMPERATURE_START		700
#define				POWER_DOWN_TEMPERATURE_COEFICIENT	0.5
float				TempDiff_forPD = 0;

void Process_TemperaturePowerDown(void)
{
	if (temp_power_down_delay) {temp_power_down_delay--; return;}
	temp_power_down_delay = 4;
	int tempDif = (ExternalTemperature - POWER_DOWN_TEMPERATURE_START) - TempDiff_forPD;
	TempDiff_forPD += (float)tempDif/32.0;
	if (TempDiff_forPD < 0) TempDiff_forPD = 0;
	PowerDownWats = TempDiff_forPD * POWER_DOWN_TEMPERATURE_COEFICIENT;
	DispPowerCorrection = -PowerDownWats;
}

void SetupTimerForPwm(void)
{
	OutputAt20kHz = UnitSettings.Output20kHz;
	TIM3->CR1 = 0;
	TIM3->CCR1 = 0;			// strida chan1
	TIM3->CCR2 = 0;			// strida chan2
	TIM3->CCR3 = 0;			// strida chan3
	TIM3->CCR4 = 0;			// strida chan4
	TIM3->CNT = 0;
	float * out = DimmerOut;
	int * o20k = DimOut20k;
	int * poi = PwmIntOut;
	float * poi2 = PwmIntOut20k;
	for (int i=0; i<4; i++)
	{
		*out++ = 0;
		*o20k++ = 0;
		*poi++ = 0;
		*poi2++ = 0;
	}
	if (OutputAt20kHz)
	{
		PWM_Total_Period = PWM_MAXIMUM_PERIOD_VALUE_20kHz;
		TIM3->PSC = 0;		 	// Set prescaler to PWM frequency 20 kHz
	}
	else
	{
		PWM_Total_Period = PWM_MAXIMUM_PERIOD_VALUE;
		TIM3->PSC = 1;		 	// Set prescaler to PWM frequency 500 Hz
	}
	TIM3->ARR = PWM_Total_Period;			// perioda
	TIM3->CR1 = TIM_CR1_CEN + TIM_CR1_ARPE;			// start timer
}

/* >10 ms */

void Light_Control(void)
{
	if (!CALIBRATION_PROCESS)	// To je stale (jen zvazuji, ze by tady byl jeste jeden mode CWGRI, ale ztim nic)
	{
			if (OutputAt20kHz != UnitSettings.Output20kHz) SetupTimerForPwm();
			Process_All_Sources(IC_htp_value, DMX_CHANNELS__FOR_ICS);	// dmx --> HTP
			Process_Calculating_Chromacity_for_35deg();		// HTP --> DimmerPwm			:: N = normal display
			Process_TemperatureCorrection();				// DimmerPwm --> DimmerTemp		:: T = temperature correction
			Process_IntensityCalculations();				// DimmerTemp --> DimmerIntst	::
			Process_TemperaturePowerDown();
			Process_PowerSharingCalc();						// DimmerIntst --> DimmerOut	:: P = Power Sharing
			_process_strobo();
	}
	else	// pro toto rizeni [CWGRI] cerpat z programu pro SRL
	{
			Strobo_Enabled = 0;		// for sure, it is not remained on
			PowerDownWats = 0;
			Process_Normalize_For_Calibration();	// CWGR(RDM) --> DimmerTmp
			Process_PowerSharingCalc();				// DimmerTmp --> DimmerOut	:: P = Power Sharing
			LastCalculationForCCT = 10;		// for force calculation in normal mode
	}
	if (OutputAt20kHz) Process_OutputFor20kHz();
}

void Light_Control_Initialization(void)
{
	start_delay = 50;
	worklight_activated = 0;
	slow_linear_smooth_addition = START_LEVEL_SLOW_LINEAR_ADD;
	Strobo_LastVal = -1;
	PowerDownWats = 0;
	LastCalculationForCCT = -1;
	if (UnitSettings.FadeTimeLvl >= FADE_TIME_LEVELS) UnitSettings.FadeTimeLvl = 4;
	SetupTimerForPwm();
	for (int i=0; i<4; i++)
		PwmIntOut20k[i] = 0;
	RedOutPhaseAt500Hz = 0;
	MainIntensity = 0;
}


