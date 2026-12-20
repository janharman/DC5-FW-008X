/*
 * dc4_Boot_Init.c
 *
 *  Created on: Feb 28, 2024
 *      Author: harma
 */

#include "stm32h5xx.h"
#include "dc5_Boot_Glob.h"
#include "dc5_Globals.h"
//#include "dc4_RdmDef.h"


void bl_SystemInit(void)
{
	uint32_t reg_opsr;
	/* FPU settings ------------------------------------------------------------*/
	#if (__FPU_PRESENT == 1) && (__FPU_USED == 1)
	    SCB->CPACR |= ((3UL << 10*2)|(3UL << 11*2));  /* set CP10 and CP11 Full Access */
	#endif

	/* Reset the RCC clock configuration to the default reset state ------------*/
	/* Set HSION bit */
	RCC->CR = RCC_CR_HSION;

	/* Reset CFGR register */
	RCC->CFGR1 = 0U;
	RCC->CFGR2 = 0U;

	/* Reset HSEON, HSECSSON, HSEBYP, HSEEXT, HSIDIV, HSIKERON, CSION, CSIKERON, HSI48 and PLLxON bits */
	RCC->CR &= ~(RCC_CR_HSEON | RCC_CR_HSECSSON | RCC_CR_HSEBYP | RCC_CR_HSEEXT | RCC_CR_HSIDIV | RCC_CR_HSIKERON | \
				 RCC_CR_CSION | RCC_CR_CSIKERON |RCC_CR_HSI48ON | RCC_CR_PLL1ON | RCC_CR_PLL2ON);

	/* Reset PLLxCFGR register */
	RCC->PLL1CFGR = 0U;
	RCC->PLL2CFGR = 0U;

	/* Reset PLL1DIVR register */
	RCC->PLL1DIVR = 0x01010280U;
	/* Reset PLL1FRACR register */
	RCC->PLL1FRACR = 0x00000000U;
	/* Reset PLL2DIVR register */
	RCC->PLL2DIVR = 0x01010280U;
	/* Reset PLL2FRACR register */
	RCC->PLL2FRACR = 0x00000000U;

	/* Reset HSEBYP bit */
	RCC->CR &= ~(RCC_CR_HSEBYP);

	/* Disable all interrupts */
	RCC->CIER = 0U;

	/* Configure the Vector Table location add offset address ------------------*/
	SCB->VTOR = FLASH_BASE | 0; //VECT_TAB_OFFSET; /* Vector Table Relocation in Internal FLASH */

	/* Check OPSR register to verify if there is an ongoing swap or option bytes update interrupted by a reset */
	reg_opsr = FLASH->OPSR & FLASH_OPSR_CODE_OP;
	if ((reg_opsr == FLASH_OPSR_CODE_OP) || (reg_opsr == (FLASH_OPSR_CODE_OP_2 | FLASH_OPSR_CODE_OP_1)))
	{
		/* Check FLASH Option Control Register access */
		if ((FLASH->OPTCR & FLASH_OPTCR_OPTLOCK) != 0U)
		{
			/* Authorizes the Option Byte registers programming */
			FLASH->OPTKEYR = 0x08192A3BU;
			FLASH->OPTKEYR = 0x4C5D6E7FU;
		}
		/* Launch the option bytes change operation */
		FLASH->OPTCR |= FLASH_OPTCR_OPTSTART;

		/* Lock the FLASH Option Control Register access */
		FLASH->OPTCR |= FLASH_OPTCR_OPTLOCK;
	}
}

void bl_initClock(void)
{
//	PWR->VOSCR = PWR_VOSCR_VOS;	// Voltage Scaling Control Register
//	while(!READ_BIT(PWR->VOSSR, PWR_VOSSR_VOSRDY)) {}
//
//	RCC->CR = RCC_CR_HSIDIV_0;
//	RCC->HSICFGR = 0x40 << RCC_HSICFGR_HSITRIM_Pos;	// 0x40 is default value
//	while (READ_BIT(RCC->CR, RCC_CR_HSIRDY) == 0U){}
//
//	RCC->PLL1CFGR = RCC_PLL1CFGR_PLL1SRC_0 + (8 << RCC_PLL1CFGR_PLL1M_Pos);
//	RCC->PLL1FRACR = 0x1000 << 3;	// Fractional part of the N multiplicator
//	// PLL must be disabled (PLL1ON = 0 and PLL1RDY = 0)
//	RCC->PLL1DIVR = 123											// N
//				  + (1 << RCC_PLL1DIVR_PLL1P_Pos)				// P
//				  + (9 << RCC_PLL1DIVR_PLL1Q_Pos)				// Q	500M/10=50M
//				  + (1 << RCC_PLL1DIVR_PLL1R_Pos)				// R
//				  ;
//	RCC->PLL1CFGR |= RCC_PLL1CFGR_PLL1FRACEN_Msk;
//	RCC->PLL1CFGR |= RCC_PLL1CFGR_PLL1RGE_0;
//	RCC->PLL1CFGR |= RCC_PLL1CFGR_PLL1PEN | RCC_PLL1CFGR_PLL1QEN;
//	RCC->CR |= RCC_CR_PLL1ON;
//	while (READ_BIT(RCC->CR, RCC_CR_PLL1RDY) == 0U){}
//
//	FLASH->ACR = 0x15;	// FLASH LATENCY  + WRHIGHFREQ
//	RCC->CFGR1 = RCC_CFGR1_SW;
//	RCC->CFGR2 = (0b100 << RCC_CFGR2_PPRE2_Pos);	// APB2 PRESCALER -> rcc_pclk2 = rcc_hclk1 / 2 = 125 MHz
}

void bl_initPins(void)
{
	// nastaveni pinu. interrupty si resi kazdy driver sam
	//
//-------------------------------------------------------------------------------------
// portA
//-------------------------------------------------------------------------------------
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
	GPIOA->ODR = 0xC0;
	GPIOA->MODER =
					//GPIO_MODER_MODE0_1 |	// Input Mode - FAN TACHO
					GPIO_MODER_MODE1_0 |	// Output Mode = PWM_OUT_FAN -> switch Off
					GPIO_MODER_MODE2_0 |	// Output Mode - LED DMX
					GPIO_MODER_MODE3 |		// Analog mode - ADC1_IN15 - Power Supervisor
					//GPIO_MODER_MODE4 |	// N/A
					GPIO_MODER_MODE5 |		// Analog mode - ADC1_IN19 - Temperature
					GPIO_MODER_MODE6_0 |	// OUTPUT in bootloader -> Alternate Fnc - TIM3_CH1 = PWM_OUT_DIM4	RED
					GPIO_MODER_MODE7_0 |	// OUTPUT in bootloader -> Alternate Fnc - TIM3_CH2 = PWM_OUT_DIM3	GREEN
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

#ifdef HARDWARE_TYPE__DC7
    GPIOB->ODR = 0xA0;
#else
    GPIOB->ODR = 0xA3;
#endif	
	GPIOB->MODER = 	GPIO_MODER_MODE0_0 |	// OUTPUT in bootloader -> Alternate Fnc - TIM3_CH3 = PWM_OUT_DIM2	WARM
					GPIO_MODER_MODE1_0 |	// OUTPUT in bootloader -> Alternate Fnc - TIM3_CH4 = PWM_OUT_DIM1	COOL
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

	GPIOH->ODR = 0;
	GPIOH->OTYPER = 0;
	GPIOH->OSPEEDR = 0;
	GPIOH->PUPDR = 	0;
	GPIOH->AFR[0] = 0;
	GPIOH->AFR[1] = 0;
}

// SPI3 for display communication

void bl_initSPI3(void)
{
	RCC->CCIPR3 = 0b100 << RCC_CCIPR3_SPI3SEL_Pos;
	RCC->APB1LENR |= RCC_APB1LENR_SPI3EN;	// Switch SPI3 to kernel clock

	SPI3->CR1 = SPI_CR1_SSI;
	// Input clock is PLL1Q = 50 MHz
	// Master Baud Rate prescaler is /8 -->> 50M/8=6.25 MHz
	// 6.25 MHz -> period is 160ns
	// Whole clock period is 320ns
#ifdef DISPLAY_CTRL_3WIRE_SPI
	SPI3->CFG1 = (2 << SPI_CFG1_MBR_Pos) + 0x00070008;	// 9 bits data word
#else
	SPI3->CFG1 = (2 << SPI_CFG1_MBR_Pos) + 0x00070007;	// 9 bits data word
#endif
	SPI3->CFG2 = SPI_CFG2_SSM | SPI_CFG2_MASTER | SPI_CFG2_COMM_0;
	SPI3->CR2 = 0;
	SPI3->CR1 |= SPI_CR1_SPE;
	SPI3->IFCR = SPI_IFCR_TXTFC | SPI_IFCR_EOTC;
	SPI3->CR1 |= SPI_CR1_CSTART;
//	NVIC->ISER[1] |= (1<<(SPI3_IRQn-32));				// Enable INTERRUPT in NVIC
}

void bl_initPwmTimer(void)
{
	// fclk = 250 MHz

	RCC->APB1LENR |= RCC_APB1LENR_TIM3EN;				// povoleni hodin timeru 2
	TIM3->CCR1 = 2;			// strida chan1
	TIM3->CCR2 = 2;			// strida chan2
	TIM3->CCR3 = 10;			// strida chan3
	TIM3->CCR4 = 10;			// strida chan4

	TIM3->PSC = 6400;		 	// Set prescaler to PWM frequency 10000 Hz
	TIM3->ARR = 10000;			// perioda 1 sekunda
	TIM3->CCMR1 = 0x6868;		// mod PWM
	TIM3->CCMR2 = 0x6868;		// mod PWM

	TIM3->CCER =	TIM_CCER_CC4E |		// OUTPUT ENABLE
					TIM_CCER_CC4P |		// POLARITY ACTIVE LOW
					TIM_CCER_CC3E |
					TIM_CCER_CC3P |
					TIM_CCER_CC2E |
					TIM_CCER_CC2P |
					TIM_CCER_CC1E |
					TIM_CCER_CC1P;

	TIM3->CR1 = TIM_CR1_CEN + TIM_CR1_ARPE;			// start timer

	GPIOA->MODER =
					//GPIO_MODER_MODE0_1 |	// Input Mode - FAN TACHO
					GPIO_MODER_MODE1_0 |	// Output Mode = PWM_OUT_FAN -> switch Off
					GPIO_MODER_MODE2_0 |	// Output Mode - LED DMX
					GPIO_MODER_MODE3 |		// Analog mode - ADC1_IN15 - Power Supervisor
					//GPIO_MODER_MODE4 |	// N/A
					GPIO_MODER_MODE5 |		// Analog mode - ADC1_IN19 - Temperature
					GPIO_MODER_MODE6_1 |	// Alternate Fnc - TIM3_CH1 = PWM_OUT_DIM4	RED
					GPIO_MODER_MODE7_1 |	// Alternate Fnc - TIM3_CH2 = PWM_OUT_DIM3	GREEN
					GPIO_MODER_MODE8_0 |	// Output mode - 			= DMX DIR
					GPIO_MODER_MODE9_1 |	// Alternate Fnc - USART1_TX= DMX TXD
					GPIO_MODER_MODE10_1 |	// Alternate Fnc - USART1_RX= DMX RXD
					//GPIO_MODER_MODE11 |	// Input mode - BUTTON DN
					//GPIO_MODER_MODE12 |	// Input mode - BUTTON UP
					GPIO_MODER_MODE13_1 |	// Alternate Fnc - SWD IO
					GPIO_MODER_MODE14_1 |	// Alternate Fnc - SWD CLK
					GPIO_MODER_MODE15_1 |	// Alternate Fnc - USART2_RX = MODULE TXD
					0;
}

void bl_initVariables(void)
{
	blRxFramesCnt = 0;
	blRdmPresentLED = 10;	// short blink LED after start

	// init TIM4 for display refresh
	// 64MHz is input clock
	RCC->APB1LENR |= RCC_APB1LENR_TIM7EN;
	TIM7->PSC = 640;	// -> resulting clock is 100kHz
	TIM7->ARR = 1250;	// -> period 12.5mS = 80Hz refresh rate for display
	TIM7->CR1 = TIM_CR1_CEN;

	blFlashFrameActual =
	blFlashFramesTotal =
	blFlashSectorActual =
	blFlashSectorsTotal = 0;
}

