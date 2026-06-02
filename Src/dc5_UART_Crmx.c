/*
 * dc4_UART_Crmx.c
 *
 *  Created on: 18. 12. 2019
 *      Author: harma
 */

#include "stm32h5xx.h"
#include "dc5_Globals.h"
#include "dc5_UART_Crmx.h"

/* Global Variables */
int			Process_DMX_CRMX_Data;		// To know to process received DMX data
int			DmxCRMX_Buffer[CRMX_RX_BUFFER_SIZE];

/* Local variables and MACROS */
#define DSX_BREAK_IS_AWAITING				0
#define DSX_READY_TO_REC_START_C			1
#define DSX_RECEIVING_DATA_FRAME			2

int 		DmxCRMX_RecStatus;
int			DmxCRMX_ReceivedStartCode;
int			DmxCRMX_ReceivedChrCnt;
int			DmxCRMX_LastReceivedChans;
int			DmxCRMX_OverrunError;

void Reset_UART_CRMX_For_ReceivingDMX(void)
{
	DmxCRMX_RecStatus = DSX_BREAK_IS_AWAITING;
//	DMX_XLR_DIR_RECEIVE;
	USART2->CR1 = 	USART_CR1_M0;			// 9 Data Bits
	USART2->CR2 = 	0;						// 1 Stop Bits
	// Module clock for UART3 is System clock = 80MHz.
	// Baud Rate = Module clock / (16 x SBR + BRFD) = 80000000 / (16 x 20 + 0) = 250000
	USART2->BRR = 1000;
	USART2->CR1 |= (	USART_CR1_UE |		// USART ENABLE
						USART_CR1_RE | 		// RECEIVER ENABLE
						USART_CR1_RXNEIE	// RECEIVER INTERRUPT ENABLE
					);
}

int				crmxtemp[6];

void USART2_IRQHandler(void)
{
	if (!(USART2->ISR & USART_ISR_RXNE)) return;
	unsigned int d = USART2->RDR;
	unsigned int stopBit = d & 0x100;
	d &= 0xff;
	if (USART2->ISR & (USART_ISR_ORE))// | USART_ISR_FE))// | USART_ISR_NE))
	{
		DmxCRMX_OverrunError++;
		USART2->ICR = USART_ICR_ORECF | USART_ICR_FECF | USART_ICR_NECF;
		DmxCRMX_RecStatus = DSX_BREAK_IS_AWAITING;
	}
	if (!stopBit) DmxCRMX_RecStatus = DSX_BREAK_IS_AWAITING;
	switch (DmxCRMX_RecStatus)
	{
	case DSX_READY_TO_REC_START_C:
			DmxCRMX_ReceivedStartCode = d;
			if (d) break;
			DmxCRMX_RecStatus = DSX_RECEIVING_DATA_FRAME;
			// no break
	case DSX_RECEIVING_DATA_FRAME:
			DmxCRMX_Buffer[DmxCRMX_ReceivedChrCnt++] = d;
			if (DmxCRMX_ReceivedChrCnt >= NUMBER_OF_REC_DMX_FRAMES)
				DmxCRMX_RecStatus = DSX_BREAK_IS_AWAITING;
			break;
	default:
			if (!stopBit)
			{
				DmxCRMX_RecStatus = DSX_READY_TO_REC_START_C;
				if (!DmxCRMX_OverrunError)
					if (DmxCRMX_LastReceivedChans == DmxCRMX_ReceivedChrCnt)
						if (DmxCRMX_ReceivedChrCnt >= NUMBER_OF_REC_DMX_FRAMES)
						{
							Process_DMX_CRMX_Data = 1;
						}
				DmxCRMX_LastReceivedChans = DmxCRMX_ReceivedChrCnt;
				DmxCRMX_ReceivedChrCnt = 0;
				DmxCRMX_OverrunError = 0;
			}
	}
}

int Uart_CRMX_Enabled(void)
{
	return USART2->CR1 & USART_CR1_UE;
}

void Disable_Uart_CRMX(void)
{
	USART2->CR1 = 0;
}

void Initialization_Uart_CRMX(void)
{
	RCC->APB1LENR |= RCC_APB1LENR_USART2EN;
	Reset_UART_CRMX_For_ReceivingDMX();
	NVIC->ISER[1] |= (1<<(USART2_IRQn-32));				// Enable INTERRUPT in NVIC
}


