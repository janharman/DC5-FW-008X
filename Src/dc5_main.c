/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32h5xx.h"
#include "dc5_Globals.h"
#include "dc5_TaskMgr.h"
#include "dc5_Initialization.h"
#include "dc5_Display.h"
#include "Buttons.h"
#include "dc5_ButtonFunctions.h"
#include "dc5_UART_XLR.h"
#include "dc5_ProcessData.h"
#include "dc5_Functions.h"
#include "dc5_Flash.h"
#include "dc5_LightCtrl.h"
#include "dc5_Wifi_Crmx.h"
#include "dc5_UART_Crmx.h"
#include "dc5_Adc.h"
#include "dc5_Rdm.h"

int Interval_SysTick_Elapsed;

//*****************************************************************************
// interrupts handler
//*****************************************************************************
//
// 500us interval

void SysTick_Handler(void)
{
	Interval_SysTick_Elapsed = 1;
	CircularCounter100us++;
}

void SysTickIntervalHandle(void)
{
    Interval_SysTick_Elapsed = 0;
    Task_DecrementCounters();
    ADC_Job();
    Fan_CheckRotaion();
}

void I_Am_Alive(void)
{
	LED_DEBUG_D6_TGL;
}

void ButtonsHandle(void)
{
	Scan_Buttons();
	Evaluate_Buttons_Actions();
}

int main(void)
{
	initClock();
	resetDisplay();
	LED_DEBUG_D6_OFF;
	Task_EmptyAllTasks();
	initPins();
	initSPI3();							// for display
	initSysTick();
	LED_DEBUG_D6_ON;
	initVariables();
	initDisplay();
	initPwmTimer();
	initializationUartXLR();
	initAdc();
	Light_Control_Initialization();
	LED_DEBUG_D6_OFF;
	init_Wifi_CRMX();
	Initialization_RDM();
	Fan_Initialization();
	LED_DEBUG_D6_ON;

	/* TASK INITIALIZATION */
	Task_Create_New(TASK_HANDLE_FREQUENCY(1),		TSK_TYPE_CYCLIC_TASK,		I_Am_Alive);
	Task_Create_New(TASK_HANDLE_FREQUENCY(75),		TSK_TYPE_CYCLIC_TASK,		Refresh_Display_Content);
	Task_Create_New(TASK_HANDLE_FREQUENCY(90),		TSK_TYPE_CYCLIC_TASK,		ButtonsHandle);
	Task_Create_New(TASK_HANDLE_FREQUENCY(11),		TSK_TYPE_CYCLIC_TASK,		General_Timed_Function);
	Task_Create_New(TASK_HANDLE_FREQUENCY(8),		TSK_TYPE_CYCLIC_TASK,		TimedProcessData);
	Task_Create_New(TASK_HANDLE_FREQUENCY(LIGHT_CTRL_FREQUENCY), TSK_TYPE_CYCLIC_TASK, Light_Control);
	Task_Create_New(TASK_HANDLE_FREQUENCY(2),		TSK_TYPE_CYCLIC_TASK,		IconManager);
	Task_Create_New(TASK_HANDLE_FREQUENCY(25),		TSK_TYPE_CYCLIC_TASK,		SaveToFlash_Thread);
	Task_Create_New(TASK_HANDLE_FREQUENCY(11),		TSK_TYPE_CYCLIC_TASK,		Wifi_CRMX_Thread);
	Task_Create_New(TASK_HANDLE_FREQUENCY(21),		TSK_TYPE_CYCLIC_TASK,		UART_to_XLR_Manager);

	while (1)
	{
		if (Process_DMX_XLR_Data) Process_DMX_XLR_Data_Fnc();
		if (Process_DMX_CRMX_Data) Process_DMX_CRMX_Data_Fnc();
		if (DmxRS485_RDM_DataToProcess) Process_DMX_RS485_RDM_Data_Packet();
		if (DmxRS485_RDM_DiscoveryResponse) Process_RDM_RS485_Discovery_Response();
		Task_CheckTasksToExe();
		if (Interval_SysTick_Elapsed) SysTickIntervalHandle();
		GlobalDebug[0] = Buttons_Down;
	}
}


