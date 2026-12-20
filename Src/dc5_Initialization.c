/*
 * dc5_Initialization.c
 *
 *  Created on: 18. 9. 2018
 *      Author: J�n Harman
 */

#include <string.h>
#include "stm32h5xx.h"
#include "dc5_Globals.h"
#include "dc5_RdmDef.h"

void initClock()
{
	PWR->VOSCR = PWR_VOSCR_VOS;	// Voltage Scaling Control Register
	while(!READ_BIT(PWR->VOSSR, PWR_VOSSR_VOSRDY)) {}

	RCC->CR = RCC_CR_HSIDIV_0;
	RCC->HSICFGR = 0x40 << RCC_HSICFGR_HSITRIM_Pos;	// 0x40 is default value
	while (READ_BIT(RCC->CR, RCC_CR_HSIRDY) == 0U){}

	RCC->PLL1CFGR = RCC_PLL1CFGR_PLL1SRC_0 + (8 << RCC_PLL1CFGR_PLL1M_Pos);
	RCC->PLL1FRACR = 0;	// Fractional part of the N multiplicator
	// PLL must be disabled (PLL1ON = 0 and PLL1RDY = 0)
	RCC->PLL1DIVR = 124											// N
				  + (1 << RCC_PLL1DIVR_PLL1P_Pos)				// P
				  + (9 << RCC_PLL1DIVR_PLL1Q_Pos)				// Q	500M/10=50M
				  + (1 << RCC_PLL1DIVR_PLL1R_Pos)				// R
				  ;
	//RCC->PLL1CFGR |= RCC_PLL1CFGR_PLL1FRACEN_Msk;
	RCC->PLL1CFGR |= RCC_PLL1CFGR_PLL1RGE_0;
	RCC->PLL1CFGR |= RCC_PLL1CFGR_PLL1PEN | RCC_PLL1CFGR_PLL1QEN;
	RCC->CR |= RCC_CR_PLL1ON;
	while (READ_BIT(RCC->CR, RCC_CR_PLL1RDY) == 0U){}

	FLASH->ACR = 0x25;	// FLASH LATENCY  + WRHIGHFREQ
	RCC->CFGR1 = RCC_CFGR1_SW;
	RCC->CFGR2 = (0b100 << RCC_CFGR2_PPRE2_Pos);	// APB2 PRESCALER -> rcc_pclk2 = rcc_hclk1 / 2 = 125 MHz
}

#ifdef HARDWARE_TYPE__DC7
void initPins()
{
	// nastaveni pinu. interrupty si resi kazdy driver sam
	//
//-------------------------------------------------------------------------------------
// portA
//-------------------------------------------------------------------------------------
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
	GPIOA->MODER =
					//GPIO_MODER_MODE0_1 |	// Input Mode - FAN TACHO
					GPIO_MODER_MODE1_1 |	// Alternate Fnc - TIM2_CH2 = PWM_OUT_DIM2
					GPIO_MODER_MODE2_0 |	// Alternate Fnc - TIM1_CH4 = PWM_OUT_FAN
					GPIO_MODER_MODE3_1 |	// Alternate Fnc - TIM2_CH4 = PWM_OUT_DIM4
					GPIO_MODER_MODE4_0 |	// Output Mode - GPIO = Fan Power On/Off
					GPIO_MODER_MODE5 |		// Analog Mode - ADC1_IN19 - Temperature
					GPIO_MODER_MODE6_0 |	// Output Mode - GPIO - PWM_OUT_POS (serial data for POSitioning LEDs)
					GPIO_MODER_MODE7 |		// Analog mode - ADC1_INP7 - Power Supervisor
					GPIO_MODER_MODE8_0 |	// Output mode - 			= DMX DIR
					GPIO_MODER_MODE9_1 |	// Alternate Fnc - USART1_TX= DMX TXD
					GPIO_MODER_MODE10_1 |	// Alternate Fnc - USART1_RX= DMX RXD
					//GPIO_MODER_MODE11 |	// Input mode - BUTTON DN
					//GPIO_MODER_MODE12 |	// Input mode - BUTTON UP
					GPIO_MODER_MODE13_1 |	// Alternate Fnc - SWD IO
					GPIO_MODER_MODE14_1 |	// Alternate Fnc - SWD CLK
					GPIO_MODER_MODE15_1 |	// Alternate Fnc - USART2_RX = MODULE TXD
					0;
	GPIOA->OTYPER = 0;						// NO OPEN DRAIN
	GPIOA->OSPEEDR = 0;						// ALL LOW SPEED
	GPIOA->PUPDR = 	  (1 << 0) |			// pull-up FAN TACHO
					  (1 << 22) |			// pull-up Button DN
					  (1 << 24) |			// pull-up Button UP
					  0;
	GPIOA->AFR[0] 	= (1<<4) |				// PA1 = TIM2_CH2
					  (14<<8) |				// PA2 = TIM3_CH1
					  (1<<12) |				// PA3 = TIM2_CH4
					  0;
	GPIOA->AFR[1] 	= (7<<4) |				// PA9 = USART1_TX
					  (7<<8) |				// PA10 = USART1_RX
					  (0<<20) |				// PA13 = SWD_IO
					  (0<<24) |				// PA14 = SWD_CLK
					  (9<<28) |				// PA15 = USART2_RX
					  0;
//-------------------------------------------------------------------------------------
// portB
//-------------------------------------------------------------------------------------
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;

	GPIOB->MODER = 	GPIO_MODER_MODE0_1 |	// Alternate Fnc - TIM3_CH3 = PWM_OUT_DIM5
					GPIO_MODER_MODE1_1 |	// Alternate Fnc - TIM3_CH4 = PWM_OUT_DIM6
					GPIO_MODER_MODE2_1 |	// Alternate Fnc - TIM2_CH1 = PWM_OUT_DIM1
					//GPIO_MODER_MODE3 |	// Input mode - BUTTON ENT
					GPIO_MODER_MODE4_1 |	// Alternate Fnc - USART2_TX = MODULE RXD
					GPIO_MODER_MODE5_1 |	// Alternate Fnc - SPI3_MOSI = OLED_SDIN
					//GPIO_MODER_MODE6 |	// Input mode - MODULE IRQ
					GPIO_MODER_MODE7_1 |	// Alternate Fnc - SPI3_SCK = OLED_SCLK
					GPIO_MODER_MODE8_0 |	// Output mode - OLED_CS
					GPIO_MODER_MODE10_1 |	// Alternate Fnc - TIM2_CH3 = PWM_OUT_DIM3
					//GPIO_MODER_MODE12 |	// Input mode - BUTTON ESC
					GPIO_MODER_MODE13_1 |	// Alternate Fnc - SPI2_SCK = MODULE_SCK
					GPIO_MODER_MODE14_1 |	// Alternate Fnc - SPI2_MISO = MODULE_MISO
					GPIO_MODER_MODE15_1;	// Alternate Fnc - SPI2_MOSI = MODULE_MOSI

	GPIOB->OTYPER = 0;						// NO OPEN DRAIN
	GPIOB->OSPEEDR = 0;						// ALL LOW SPEED
	GPIOB->PUPDR =	GPIO_PUPDR_PUPD3_0 |	// PULL-UP = BUTTON_ENT
					GPIO_PUPDR_PUPD6_0 |	// PULL-UP = MODULE_IRQ
					GPIO_PUPDR_PUPD10_0 |	// PULL-UP = BUTTON_UP
					GPIO_PUPDR_PUPD12_0;	// PULL-UP = BUTTON_DN
	GPIOB->AFR[0] = (2<<0) |				// PB0 = TIM3_CH3
					(2<<4) |				// PB1 = TIM3_CH4
					(14<<8) |				// PB2 = TIM2_CH1
					(13<<16) |				// PB4 = USART2_TX
					(7<<20) |				// PB5 = SPI3_MOSI
					(6<<28) |				// PB7 = SPI3_SCK
					0;
	GPIOB->AFR[1] = (1<<8) |				// PB10 = TIM2_CH3
					(5<<20) |				// PB13 = SPI2_SCK
					(5<<24) |				// PB14 = SPI2_MISO
					(5<<28);				// PB15 = SPI2_MOSI
	GPIOB->ODR = 0xA0;
//-------------------------------------------------------------------------------------
// portC
//-------------------------------------------------------------------------------------
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;
	GPIOC->MODER = 	GPIO_MODER_MODE13_0 |		// Output mode - 			= MODULE_CS
					GPIO_MODER_MODE14_0 |		// Output mode -			= OLED_DC
					GPIO_MODER_MODE15_0;		// Output mode - 			= OLED_RES

	GPIOC->OTYPER = 0;						// NO OPEN DRAIN
	GPIOC->OSPEEDR = 0;						// ALL LOW SPEED
	GPIOC->PUPDR =	0;						// NO PULL-UP, NO PULL-DN
	GPIOC->AFR[0] = 0;						// NO ALTERNATE FUNCTION
	GPIOC->AFR[1] = 0;						// NO ALTERNATE FUNCTION

//-------------------------------------------------------------------------------------
// portH
//-------------------------------------------------------------------------------------
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOHEN;
	GPIOH->MODER = 	GPIO_MODER_MODE0_0 |	// Output mode - LED D6
					GPIO_MODER_MODE1_0 |	// Output mode - LED D5 - DMX (BLUE front panel)
					0;

	GPIOH->ODR = 3;	// turn off both LEDs
	GPIOH->OTYPER = 0;
	GPIOH->OSPEEDR = 0;
	GPIOH->PUPDR = 	0;
	GPIOH->AFR[0] = 0;
	GPIOH->AFR[1] = 0;
}
#endif

#ifndef HARDWARE_TYPE__DC7
void initPins()
{
	// nastaveni pinu. interrupty si resi kazdy driver sam
	//
//-------------------------------------------------------------------------------------
// portA
//-------------------------------------------------------------------------------------
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
	GPIOA->MODER =
					//GPIO_MODER_MODE0_1 |	// Input Mode - FAN TACHO
					GPIO_MODER_MODE1_1 |	// Alternate Fnc - TIM1_CH3 = PWM_OUT_FAN
					GPIO_MODER_MODE2_0 |	// Output Mode - LED DMX
					GPIO_MODER_MODE3 |		// Analog mode - ADC1_IN15 - Power Supervisor
					GPIO_MODER_MODE4_0 |	// Output Mode - Fan Power On/Off
					GPIO_MODER_MODE5 |		// Analog mode - ADC1_IN19 - Temperature
					GPIO_MODER_MODE6_1 |	// Alternate Fnc - TIM3_CH1 = PWM_OUT_DIM4
					GPIO_MODER_MODE7_1 |	// Alternate Fnc - TIM3_CH2 = PWM_OUT_DIM3
					GPIO_MODER_MODE8_0 |	// Output mode - 			= DMX DIR
					GPIO_MODER_MODE9_1 |	// Alternate Fnc - USART1_TX= DMX TXD
					GPIO_MODER_MODE10_1 |	// Alternate Fnc - USART1_RX= DMX RXD
					//GPIO_MODER_MODE11 |	// Input mode - BUTTON DN
					//GPIO_MODER_MODE12 |	// Input mode - BUTTON UP
					GPIO_MODER_MODE13_1 |	// Alternate Fnc - SWD IO
					GPIO_MODER_MODE14_1 |	// Alternate Fnc - SWD CLK
					GPIO_MODER_MODE15_1 |	// Alternate Fnc - USART2_RX = MODULE TXD
					0;
	GPIOA->OTYPER = 0;						// NO OPEN DRAIN
	GPIOA->OSPEEDR = 0;						// ALL LOW SPEED
	GPIOA->PUPDR = 	  (1 << 0) |			// pull-up FAN TACHO
					  (1 << 22) |			// pull-up Button DN
					  (1 << 24) |			// pull-up Button UP
					  0;
	GPIOA->AFR[0] 	= (14<<4) |				// PA1 = TIM1_CH3
					  (2<<24) |				// PA6 = TIM3_CH1
					  (2<<28) |				// PA7 = TIM3_CH2
					  0;
	GPIOA->AFR[1] 	= (7<<4) |				// PA9 = USART1_TX
					  (7<<8) |				// PA10 = USART1_RX
					  (0<<20) |				// PA13 = SWD_IO
					  (0<<24) |				// PA14 = SWD_CLK
					  (9<<28) |				// PA15 = USART2_RX
					  0;
//-------------------------------------------------------------------------------------
// portB
//-------------------------------------------------------------------------------------
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;

	GPIOB->MODER = 	GPIO_MODER_MODE0_1 |	// Alternate Fnc - TIM3_CH3 = PWM_OUT_DIM2
					GPIO_MODER_MODE1_1 |	// Alternate Fnc - TIM3_CH4 = PWM_OUT_DIM1
					GPIO_MODER_MODE2_1 |	// Alternate Fnc - TIM2_CH1 = PWM_OUT_DIM5
					//GPIO_MODER_MODE3 |	// Input mode - BUTTON ENT
					GPIO_MODER_MODE4_1 |	// Alternate Fnc - USART2_TX = MODULE RXD
					GPIO_MODER_MODE5_1 |	// Alternate Fnc - SPI3_MOSI = OLED_SDIN
					//GPIO_MODER_MODE6 |	// Input mode - MODULE IRQ
					GPIO_MODER_MODE7_1 |	// Alternate Fnc - SPI3_SCK = OLED_SCLK
					GPIO_MODER_MODE8_0 |	// Output mode - OLED_CS
					//GPIO_MODER_MODE10 |	// N/A
					//GPIO_MODER_MODE12 |	// Input mode - BUTTON ESC
					GPIO_MODER_MODE13_1 |	// Alternate Fnc - SPI2_SCK = MODULE_SCK
					GPIO_MODER_MODE14_1 |	// Alternate Fnc - SPI2_MISO = MODULE_MISO
					GPIO_MODER_MODE15_1;	// Alternate Fnc - SPI2_MOSI = MODULE_MOSI

	GPIOB->OTYPER = 0;						// NO OPEN DRAIN
	GPIOB->OSPEEDR = 0;						// ALL LOW SPEED
	GPIOB->PUPDR =	GPIO_PUPDR_PUPD3_0 |	// PULL-UP = SYNCHRONIZATION
					GPIO_PUPDR_PUPD6_0 |	// PULL-UP = BUTTON_ENT
					GPIO_PUPDR_PUPD10_0 |	// PULL-UP = BUTTON_UP
					GPIO_PUPDR_PUPD12_0;	// PULL-UP = BUTTON_DN
	GPIOB->AFR[0] = (2<<0) |				// PB0 = TIM3_CH3
					(2<<4) |				// PB1 = TIM3_CH4
					(14<<8) |				// PB2 = TIM2_CH1
					(13<<16) |				// PB4 = USART2_TX
					(7<<20) |				// PB5 = SPI3_MOSI
					(6<<28) |				// PB7 = SPI3_SCK
					0;
	GPIOB->AFR[1] = (5<<20) |				// PB13 = SPI2_SCK
					(5<<24) |				// PB14 = SPI2_MISO
					(5<<28);				// PB15 = SPI2_MOSI
	GPIOB->ODR = 0xA0;
//-------------------------------------------------------------------------------------
// portC
//-------------------------------------------------------------------------------------
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;
	GPIOC->MODER = 	GPIO_MODER_MODE13_0 |		// Output mode - 			= MODULE_CS
					GPIO_MODER_MODE14_0 |		// Output mode -			= OLED_DC
					GPIO_MODER_MODE15_0;		// Output mode - 			= OLED_RES

	GPIOC->OTYPER = 0;						// NO OPEN DRAIN
	GPIOC->OSPEEDR = 0;						// ALL LOW SPEED
	GPIOC->PUPDR =	0;						// NO PULL-UP, NO PULL-DN
	GPIOC->AFR[0] = 0;						// NO ALTERNATE FUNCTION
	GPIOC->AFR[1] = 0;						// NO ALTERNATE FUNCTION

//-------------------------------------------------------------------------------------
// portH
//-------------------------------------------------------------------------------------
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOHEN;
	GPIOH->MODER = 	GPIO_MODER_MODE0_0 |	// Output mode - LED D6
					GPIO_MODER_MODE1_0 |	// Output mode - LED D7
					0;

	GPIOH->ODR = 3;	// turn off both LEDs
	GPIOH->OTYPER = 0;
	GPIOH->OSPEEDR = 0;
	GPIOH->PUPDR = 	0;
	GPIOH->AFR[0] = 0;
	GPIOH->AFR[1] = 0;
}
#endif

void initSysTick()
{
	// to je perioda 0.5 ms. 250MHz/2000=125000 --> 500us timer
	SysTick->LOAD  = CORE_FREQUENCY_HZ/SYSTICK_TIMER_FREQUENCY_HZ;
	SCB->SHPR[11]=0xF0;
	SysTick->VAL   = 0;
	SysTick->CTRL = SysTick_CTRL_ENABLE_Msk + SysTick_CTRL_TICKINT_Msk + SysTick_CTRL_CLKSOURCE_Msk;
}

// SPI3 for display communication

void initSPI3(void)
{
	RCC->APB1LENR |= RCC_APB1LENR_SPI3EN;

	SPI3->CR1 = SPI_CR1_SSI;
	// Input clock is PLL1Q = 50 MHz
	// Master Baud Rate prescaler is /8 -->> 50M/8=6.25 MHz
	// 6.25 MHz -> period is 160ns
	// Whole clock period is 320ns
#ifdef DISPLAY_CTRL_3WIRE_SPI
	SPI3->CFG1 = (2 << SPI_CFG1_MBR_Pos) + 0x00070008;	// 9 bits data word
#else
	SPI3->CFG1 = (2 << SPI_CFG1_MBR_Pos) + 0x00070007;	// 8 bits data word
#endif
	SPI3->CFG2 = SPI_CFG2_SSM | SPI_CFG2_MASTER | SPI_CFG2_COMM_0;
	SPI3->CR2 = 0;
	SPI3->CR1 |= SPI_CR1_SPE;
	SPI3->IFCR = SPI_IFCR_TXTFC | SPI_IFCR_EOTC;
	SPI3->CR1 |= SPI_CR1_CSTART;
//	NVIC->ISER[1] |= (1<<(SPI3_IRQn-32));				// Enable INTERRUPT in NVIC
}

/* Used Timers
	PB2 			TIM2_CH1 = PWM_OUT_DIM1
	PA1 			TIM2_CH2 = PWM_OUT_DIM2
	PB10 			TIM2_CH3 = PWM_OUT_DIM3
	PA3 			TIM2_CH4 = PWM_OUT_DIM4
	PB0				TIM3_CH3 = PWM_OUT_DIM5
	PB1				TIM3_CH4 = PWM_OUT_DIM6
 */

void initPwmTimer(void)
{
	// fclk = 250 MHz
	PWM_Total_Period = PWM_MAXIMUM_PERIOD_VALUE;
#ifdef HARDWARE_TYPE__DC7
	// TIM2 - for DIM1 + DIM2 + DIM3 + DIM4
	RCC->APB1LENR |= RCC_APB1LENR_TIM2EN;				// povoleni hodin timeru 2
	TIM2->CCR1 = 1000;			// strida chan1
	TIM2->CCR2 = 1000;			// strida chan2
	TIM2->CCR3 = 1000;			// strida chan3
	TIM2->CCR4 = 1000;			// strida chan4

	TIM2->PSC = 0;		 	// 250MHz/500000 -> PWM frequency 500 Hz
	TIM2->ARR = PWM_TIM2_PERIOD_COUNTS - 1;	// perioda 500000 tiku (CCR = duty/2, 100% pri duty = 1000000)
	TIM2->CCMR1 = 0x6868;		// mod PWM
	TIM2->CCMR2 = 0x6868;		// mod PWM

	TIM2->CCER =	TIM_CCER_CC4E |		// OUTPUT ENABLE
//					TIM_CCER_CC4P |		// POLARITY ACTIVE LOW
					TIM_CCER_CC3E |		// OUTPUT ENABLE
//					TIM_CCER_CC3P |		// POLARITY ACTIVE LOW
					TIM_CCER_CC2E |		// OUTPUT ENABLE
//					TIM_CCER_CC2P |		// POLARITY ACTIVE LOW
					TIM_CCER_CC1E |		// OUTPUT ENABLE
//					TIM_CCER_CC1P |		// POLARITY ACTIVE LOW
					0;
	TIM2->EGR = TIM_EGR_UG;			// propsani PSC/ARR (preload) pred startem
	TIM2->SR = 0;
	TIM2->CR1 = TIM_CR1_CEN + TIM_CR1_ARPE;			// start timer

	// TIM3 - for DIM5 + DIM6 (16bit timer + hardware dithering: 62500 x 16 = 1000000 levels, ~20bit)
	RCC->APB1LENR |= RCC_APB1LENR_TIM3EN;				// povoleni hodin timeru 3
	TIM3->CR1 = TIM_CR1_DITHEN;	// dithering (lze menit jen pri CEN=0)
	TIM3->CCR3 = 0;			// strida chan3
	TIM3->CCR4 = 0;			// strida chan4

	TIM3->PSC = 0;		 	// 250MHz/62500 -> PWM frequency 4 kHz
	TIM3->ARR = PWM_TIM3_ARR_DITHER_4kHz;	// perioda 62500 tiku (dither format: integer<<4)
	TIM3->CCMR1 = 0x6868;		// mod PWM
	TIM3->CCMR2 = 0x6868;		// mod PWM

	TIM3->CCER =	TIM_CCER_CC4E |		// OUTPUT ENABLE
//					TIM_CCER_CC4P |		// POLARITY ACTIVE LOW
					TIM_CCER_CC3E |
//					TIM_CCER_CC3P |
					0;
	TIM3->EGR = TIM_EGR_UG;			// propsani PSC/ARR (preload) pred startem
	TIM3->SR = 0;
	TIM3->CR1 = TIM_CR1_CEN + TIM_CR1_ARPE + TIM_CR1_DITHEN;	// start timer
#endif
#ifdef HARDWARE_TYPE__DC5
	// TIM3 - for DIM1 + DIM2 + DIM3 + DIM4
	RCC->APB1LENR |= RCC_APB1LENR_TIM3EN;				// povoleni hodin timeru 3
	TIM3->CCR1 = 1000;			// strida chan1
	TIM3->CCR2 = 1000;			// strida chan2
	TIM3->CCR3 = 1000;			// strida chan3
	TIM3->CCR4 = 1000;			// strida chan4

	TIM3->PSC = 1;		 	// 250MHz/2/62500 -> PWM frequency 2 kHz
	TIM3->ARR = PWM_Total_Period;			// perioda
	TIM3->CCMR1 = 0x6868;		// mod PWM
	TIM3->CCMR2 = 0x6868;		// mod PWM

	TIM3->CCER =	TIM_CCER_CC4E |		// OUTPUT ENABLE
//					TIM_CCER_CC4P |		// POLARITY ACTIVE LOW
					TIM_CCER_CC3E |		// OUTPUT ENABLE
//					TIM_CCER_CC3P |		// POLARITY ACTIVE LOW
					TIM_CCER_CC2E |		// OUTPUT ENABLE
//					TIM_CCER_CC2P |		// POLARITY ACTIVE LOW
					TIM_CCER_CC1E |		// OUTPUT ENABLE
//					TIM_CCER_CC1P |		// POLARITY ACTIVE LOW
					0;
	TIM3->CR1 = TIM_CR1_CEN + TIM_CR1_ARPE;			// start timer
#endif
}

void initVariables(void)
{
	MainMenuItemIndex =
	ManModMenuItemIndex =
	InputControlItemIndex =
	ServiceModeActive =
	WorklightLvlsItemIndex =
	RDM_Identifiing_Device =
	DimmersSetupItemIndex = 0;

//	SET_PWM_DUTY_FOR_DIM1(0);
//	SET_PWM_DUTY_FOR_DIM2(0);
//	SET_PWM_DUTY_FOR_DIM3(0);
//	SET_PWM_DUTY_FOR_DIM4(0);

	memcpy(&UnitSettings,	 	&FLASH_UnitSettings, 	sizeof(UnitSettings));
	memcpy(&RdmSetup, 			&FLASH_RdmSetup,	 	sizeof(RdmSetup));
	memcpy(&WorkHours10min,		&FLASH_WorkHours10min, 	sizeof(WorkHours10min));
	DMX_Is_Present = 0;
#ifdef COMPILATION_FOR__DSL
	for (int i=0; i<MAX_USED_DMX_CHANNELS; i++)
		DMX_XLR_Value[i] = 0;
#endif
#ifdef COMPILATION_FOR__DWL
	DMX_XLR_Value = 0;
#endif
#ifdef COMPILATION_FOR__DLL
	for (int i=0; i<MAX_USED_DMX_CHANNELS; i++)
		DMX_XLR_Value[i] = 0;
#endif
	NumberOfStarts++;
	EXTI->IMR1 = 0;
	FAN_OUTPUT_POWER_OFF;
}

