/*
 * dc4_Functions.c
 *
 *  Created on: 14. 2. 2019
 *      Author: J�n Harman
 */

#include "stm32h5xx.h"
#include "dc5_Globals.h"
#include "dc5_UART_XLR.h"
#include "dc5_ProcessData.h"

#define FAN_TIM_ARR_VALUE			1190
#define FAN_MINIMUM_SPEED			FAN_TIM_ARR_VALUE * 0.3
#define FAN_STARTING_SPEED			FAN_TIM_ARR_VALUE * 0.5
#define FAN_REGULATION_RANGE		(FAN_TIM_ARR_VALUE - FAN_MINIMUM_SPEED)
// Fan speed is in range 0..100
#define FAN_SPEED_CTRL_REG			TIM1->CCR3
#define FAN_START_COOLING_TEMP		550
#define FAN_STOP_COOLING_TEMP		500
#define FAN_FULL_SPEED_COOLING_TEMP	750
#define FAN_REGULATION_RANGE_TEMP	(FAN_FULL_SPEED_COOLING_TEMP-FAN_START_COOLING_TEMP)

int FanOutPwmValue;
float floatFanOutPwmValue;

void General_Timed_Function(void)
{
	// --------------------------------------------- FAN ctrl ------------------------------------------
#ifdef FAN_MENU_IS_INCLUDED
	switch (UnitSettings.FanMode)
	{
	case 1:	// Minimum - always
		FanOutPwmValue = FAN_MINIMUM_SPEED;
		break;
	case 2:	// Minimum
		if (CpuTemperature > FAN_START_COOLING_TEMP)
		{
			FanOutPwmValue = FAN_MINIMUM_SPEED;
		}
		else
		if (CpuTemperature < FAN_STOP_COOLING_TEMP)
		{
			FanOutPwmValue = 0;
		}
		break;
	case 3:
		// CHECK TEMPERATURE
		if (CpuTemperature > FAN_FULL_SPEED_COOLING_TEMP)
		{
			FanOutPwmValue = FAN_TIM_ARR_VALUE+1;
		}
		else
		if (CpuTemperature > FAN_START_COOLING_TEMP)
		{
			int diff = CpuTemperature - FAN_START_COOLING_TEMP;
			float t = diff * FAN_REGULATION_RANGE / FAN_REGULATION_RANGE_TEMP;
			FanOutPwmValue = t + FAN_MINIMUM_SPEED;
		}
		else
		if (CpuTemperature < FAN_STOP_COOLING_TEMP)
		{
			// Turn Off FAN
			FanOutPwmValue = 0;
		}
		break;
	default: // case 0:
		// Turn Off FAN
		FanOutPwmValue = 0;
	}
	if (FanOutPwmValue)
	{
		if (!floatFanOutPwmValue)
		{
			floatFanOutPwmValue = FAN_STARTING_SPEED;
			Display_fan_tacho = 100;
		}
		else
		{
			float d = FanOutPwmValue - floatFanOutPwmValue;
			floatFanOutPwmValue += d/32;
		}
	}
	else
	{
		floatFanOutPwmValue = 0;
	}
	int fanout = (int)floatFanOutPwmValue;
	FAN_SPEED_CTRL_REG = fanout;
	if (fanout) FAN_OUTPUT_POWER_ON; else FAN_OUTPUT_POWER_OFF;
	Display_fan_output = (floatFanOutPwmValue*100)/FAN_TIM_ARR_VALUE;
#else
	FAN_SPEED_CTRL_REG = 0;
	Display_fan_output = 0;
	FAN_OUTPUT_POWER_OFF;
#endif
}

void Fan_CheckRotaion(void)
{
	static int fanRotationB = 0;
	if (fanRotationB)
	{
		if (FAN_ROTATION_IN)
		{
			fanRotationB = 0;
			Display_fan_tacho = 100;
			return;
		}
	}
	else
	{
		if (!FAN_ROTATION_IN)
		{
			fanRotationB = 1;
			Display_fan_tacho = 100;
			return;
		}
	}
	if (Display_fan_tacho) Display_fan_tacho--;
}

/* TIM1 CH3 as PWM generator for FAN
 *
 * - output on PA1 (pin 11)
 * - input frequency for timer is 25MHz
 * - output frequency is 21kHz with ARR = 1190
 * - positive pulses as active
 * - full speed = high
 * - stop = low
 */
void Fan_Initialization(void)
{
	// TIM1
	RCC->APB2ENR |= RCC_APB2ENR_TIM1EN;  	// enable clock
	TIM1->PSC = 9;							// PRESCALER = 2 --> 250MHz/10 = 25MHz
	TIM1->ARR = FAN_TIM_ARR_VALUE;			//
	TIM1->CCMR2 = 0x0060;					// CH3 as PWM output
	TIM1->CCER = TIM_CCER_CC3E;// | TIM_CCER_CC2NP;
	FAN_SPEED_CTRL_REG = 0;
	FanOutPwmValue = floatFanOutPwmValue = 0;
	TIM1->BDTR = TIM_BDTR_MOE;
	TIM1->CR1 = TIM_CR1_CEN; // + TIM_CR1_ARPE;
	TIM1->CCR3 = 0;
}


