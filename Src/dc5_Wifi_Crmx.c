/*
 * dc4_Wifi_Crmx.c
 *
 *  Created on: 18. 12. 2019
 *      Author: harma
 */

#include "stm32h5xx.h"
#include "dc5_Globals.h"
#include "dc5_UART_Crmx.h"

/* Local Variables */

unsigned char		Crmx_TransmitBuffer[12];		// Chars to be transmited
unsigned int		Crmx_TransmitChrCnt;			// Pocet znaku k odeslani
unsigned char *		Crmx_TransmitChrPtr;			// Ukazatel na znak pro odeslani
unsigned char		Crmx_ReciveBuffer[24];			// Received chard
unsigned int		Crmx_ReceivedChrCnt;			// Pocet prijatych znaku
unsigned int		Crmx_IRQ_Flags;					// Fresh IRQ Flags
int			 		Crmx_IssuedCommand;				// Transmitted command in process
int					Crmx_NextCommunicationCommand;	// Urcuje co se bude komunikovat priste
int 				Crmx_ReadCounter;				// Pocitadlo, po x ctenich se cte vse od zacatku
int 				Crmx_PresentTimer;
int					Crmx_Command_Task_Phase;
int					Crmx_BlindVar;

unsigned int CrmxDmxWindowStrtSize;		// Start Adresa a velikost okna

/*
 * Komunikace s modulem:
 * ---------------------
 * 1. SPI_CRMX_CMND_READ_VERSION: Precist verzi modulu -> pokud ok tak 2
 * 2. SPI_CRMX_CMND_READ_CONFIG:
 */

/*
 * Komunikacni sekvence
 * --------------------
 * Cela komunikace zacina v Wifi_CRMX_Thread, ktera se vola z main 11x za sekundu ( kazdych cca 90 ms)
 * Vola se __start_spi_transmision -> ta rozhodne ktery command se bude aplikovat a vola _spi_send_first_command_byte
 * _spi_send_first_command_byte vysle jeden byte a nastavi interrupt na konec vysilani.
 * Interrupt SPI na konci vysilani povoli preruseni EXTI a ceka se na IRQ pin z modulu
 * EXTI preruseni dava vedet, ze modul akceptoval command byte a muzeme prijmout data (jako zbytek daneho commandu)
 * EXTI preruseni sam sebe zakaze a vola _spi_send_rest_of_data_bytes pro odeslani/prijmuti zbytku dat
 * _spi_send_rest_of_data_bytes vysle zbytek dat (zapise do FIFO, takze se nemusi cekat az se data odeslou)
 * pote se ceka na preruseni SPI ktere dava vedet, ze je konec vysilani.
 * SPI interrupt nastavuje CS na 1 a konci vysilani.
 * Prijem dat se deje opet v Wifi_CRMX_Thread, kde se jeste pred celou touto procedurou kontroluje, zda jsou v bufferu nejake data.
 */

#define	SPI_CRMX_CMND_NO_ISSUED_COMMAND			-1
#define	SPI_CRMX_CMND_READ_CONFIG				0x00
#define	SPI_CRMX_CMND_READ_STATUS				0x01
#define	SPI_CRMX_CMND_READ_IRQ_MASK				0x02
#define	SPI_CRMX_CMND_READ_IRQ_FLAGS			0x03
#define	SPI_CRMX_CMND_READ_DMX_WINDOW			0x04
#define	SPI_CRMX_CMND_READ_ASC_FRAME			0x05
#define	SPI_CRMX_CMND_READ_LINK_QUALITY			0x06
#define	SPI_CRMX_CMND_READ_ANTENNA_SEL			0x07
#define	SPI_CRMX_CMND_READ_VERSION				0x10
#define	SPI_CRMX_CMND_READ_BINDING_UID			0x20
#define	SPI_CRMX_CMND_WRITE_CONFIG				0x40
#define	SPI_CRMX_CMND_WRITE_STATUS				0x41
#define	SPI_CRMX_CMND_WRITE_IRQ_MASK			0x42
#define	SPI_CRMX_CMND_WRITE_DMX_WINDOW			0x44
#define	SPI_CRMX_CMND_WRITE_ANTENNA_SEL			0x47
#define	SPI_CRMX_CMND_WRITE_BINDING_UID			0x60
#define	SPI_CRMX_CMND_READ_DMX_DATA				0x81

#define CRMX_MIN_DRIVER_VERSION			0x00000008
#define CRMX_MIN_HARDWARE_VERSION		0x01000103

#define CRMX_VALID_CONFIG_REGISTER				0x81
#define CRMX_VALID_IRQ_MASK_REGISTER			0x04
#define CRMX_VALID_IRQ_MASK_REGISTER_DISABLED	0x00
#define CRMX_WRITE_TO_STATUS_FOR_UNLINK_DEVICE	1

#define CRMX_READ_COUNTER_RESET_VAL				10
#define CRMX_MODULE_DEAD_TIMEOUT				30

#define DISP_NR_DYNAMIC_LINKED_CRMX_MODULE		0
#define DISP_NR_DYNAMIC_NO_CRMX_MODULE			1
#define DISP_NR_DYNAMIC_UNLINKED_CRMX_MODULE	2

#define CRMX_IRQ_PIN							0x40
#define ENABLE_CRMX_INTERRUPT					EXTI->IMR1 |= CRMX_IRQ_PIN;
#define DISABLE_CRMX_INTERRUPT					EXTI->IMR1 &= ~CRMX_IRQ_PIN;
#define CRMX_CS_0__START_FRAME					(GPIOC->BSRR = GPIO_BSRR_BR13)
#define CRMX_CS_1__STOP_FRAME					(GPIOC->BSRR = GPIO_BSRR_BS13)

#define CMND_PHASE__SEND_FIRST_BYTE				0
#define CMND_PHASE__SEND_REST_DATA				1

#define SPI2__STOP								SPI2->CR1 = SPI_CR1_SSI;
#define SPI2__START								SPI2->CR1 = SPI_CR1_SSI + SPI_CR1_SPE;
#define SPI2__CSTART							SPI2->CR1 = SPI_CR1_SSI + SPI_CR1_SPE + SPI_CR1_CSTART;

int __read_to_big_endian_int(unsigned char * c)
{
	return (c[0]<<24)+(c[1]<<16)+(c[2]<<8)+c[3];
}

void _spi_send_first_command_byte(void)
{
	CRMX_CS_0__START_FRAME;
	SPI2__STOP;
	SPI2->CR2 = 1;
	SPI2->IFCR = SPI_IFCR_TXTFC | SPI_IFCR_EOTC;
	SPI2->IER = SPI_IER_EOTIE;	// enable interrupt for detection end of transmit
	SPI2__START;
	SPI2__CSTART;
	*(char *)&SPI2->TXDR = *Crmx_TransmitChrPtr++;
}

void _spi_send_rest_of_data_bytes(void)
{
	CRMX_CS_0__START_FRAME;
	SPI2__STOP;
	SPI2->CR2 = Crmx_TransmitChrCnt;
	SPI2->IFCR = SPI_IFCR_TXTFC | SPI_IFCR_EOTC;
	SPI2->IER = SPI_IER_EOTIE;	// enable interrupt for detection end of transmit
	SPI2__START;
	SPI2__CSTART;
	for (int i=0; i<Crmx_TransmitChrCnt; i++)
		*(char *)&SPI2->TXDR = *Crmx_TransmitChrPtr++;
}

void EXTI6_IRQHandler(void)
{
	EXTI->RPR1 = CRMX_IRQ_PIN;		// Reset interrupt pending bit
	EXTI->FPR1 = CRMX_IRQ_PIN;		// Reset interrupt pending bit
	DISABLE_CRMX_INTERRUPT;
	while (SPI2->SR & SPI_SR_RXP) Crmx_BlindVar = *(char*)&SPI2->RXDR;
	_spi_send_rest_of_data_bytes();
	Crmx_Command_Task_Phase = CMND_PHASE__SEND_REST_DATA;
}

void SPI2_IRQHandler(void)
{
	SPI2->IFCR = SPI_IFCR_EOTC;
	CRMX_CS_1__STOP_FRAME;
	if (Crmx_Command_Task_Phase == CMND_PHASE__SEND_FIRST_BYTE)
	{
		ENABLE_CRMX_INTERRUPT;	// Waitin for module IRQ falling down
		return;
	}
}

void __start_spi_transmision(unsigned int command)
{
	Crmx_Command_Task_Phase = CMND_PHASE__SEND_FIRST_BYTE;
	Crmx_IssuedCommand = command;
	Crmx_TransmitBuffer[0] = command;
	Crmx_TransmitBuffer[1] = 0xff;
	Crmx_TransmitChrPtr = Crmx_TransmitBuffer;
	Crmx_ReceivedChrCnt = 0;

    switch (Crmx_IssuedCommand)
    {
    case SPI_CRMX_CMND_NO_ISSUED_COMMAND: // IRQ BY DMX_CHANGED_IRQ
    		return;
    case SPI_CRMX_CMND_READ_CONFIG:
    		Crmx_TransmitChrCnt = 2;
    		break;
    case SPI_CRMX_CMND_READ_STATUS:
    		Crmx_TransmitChrCnt = 2;
    		break;
    case SPI_CRMX_CMND_READ_IRQ_MASK:
    		Crmx_TransmitChrCnt = 2;
    		break;
    case SPI_CRMX_CMND_READ_DMX_WINDOW:
    		Crmx_TransmitChrCnt = 5;
    		break;
    case SPI_CRMX_CMND_READ_LINK_QUALITY:
    		Crmx_TransmitChrCnt = 2;
    		break;
    case SPI_CRMX_CMND_READ_VERSION:
    		Crmx_TransmitChrCnt = 9;
    		break;
    case SPI_CRMX_CMND_WRITE_CONFIG:
    		Crmx_TransmitChrCnt = 2;
    		Crmx_TransmitBuffer[2] = CRMX_VALID_CONFIG_REGISTER;
    		break;
    case SPI_CRMX_CMND_WRITE_STATUS:
    		Crmx_TransmitChrCnt = 2;
    		Crmx_TransmitBuffer[2] = CRMX_WRITE_TO_STATUS_FOR_UNLINK_DEVICE;
    		break;
    case SPI_CRMX_CMND_WRITE_IRQ_MASK:
    		Crmx_TransmitChrCnt = 2;
    		Crmx_TransmitBuffer[2] = CRMX_VALID_IRQ_MASK_REGISTER_DISABLED;
    		break;
    case SPI_CRMX_CMND_WRITE_DMX_WINDOW:
    		Crmx_TransmitChrCnt = 5;
			*(int*)Crmx_TransmitBuffer = (int)(0 + (512 << 16));
    		break;
    }
    _spi_send_first_command_byte();
}

void __process_received_frame(void)
{
	unsigned int dmx_wnd;
	register int crmx_status;

    switch (Crmx_IssuedCommand)
    {
    case SPI_CRMX_CMND_NO_ISSUED_COMMAND: // IRQ BY DMX_CHANGED_IRQ
    		return;
    case SPI_CRMX_CMND_READ_CONFIG:
    		if (Crmx_ReciveBuffer[0] != CRMX_VALID_CONFIG_REGISTER)
    				Crmx_NextCommunicationCommand = SPI_CRMX_CMND_WRITE_CONFIG;
    		else
    				Crmx_NextCommunicationCommand = SPI_CRMX_CMND_READ_IRQ_MASK;
    		break;
    case SPI_CRMX_CMND_READ_STATUS:
    		crmx_status = Crmx_ReciveBuffer[0];
    		// DMX
			if (crmx_status & 8) Wifi.DMX_oka = 1;	else Wifi.DMX_oka = 0;
			// RF_LINK
			if (crmx_status & 2) Wifi.RadioSignal = 1; else Wifi.RadioSignal = 0;
			// LINKED
			if (crmx_status & 1) Wifi.Linked = 1; else Wifi.Linked = 0;
			Crmx_ReadCounter++;
			if (!(Crmx_ReadCounter & 0x7F))
					Crmx_NextCommunicationCommand = SPI_CRMX_CMND_READ_CONFIG;
			else
			if (!(Crmx_ReadCounter & 0x07))
					Crmx_NextCommunicationCommand = SPI_CRMX_CMND_READ_DMX_WINDOW;
			else
					Crmx_NextCommunicationCommand = SPI_CRMX_CMND_READ_LINK_QUALITY;
    		break;
    case SPI_CRMX_CMND_READ_IRQ_MASK:
			if (Crmx_ReciveBuffer[0] != CRMX_VALID_IRQ_MASK_REGISTER_DISABLED)
					Crmx_NextCommunicationCommand = SPI_CRMX_CMND_WRITE_IRQ_MASK;
			else
					Crmx_NextCommunicationCommand = SPI_CRMX_CMND_READ_DMX_WINDOW;
    		break;
    case SPI_CRMX_CMND_READ_DMX_WINDOW:
    		CrmxDmxWindowStrtSize = *(unsigned int*)Crmx_ReciveBuffer;
			dmx_wnd = 0 + (512 << 16);
			if (CrmxDmxWindowStrtSize != dmx_wnd)
					Crmx_NextCommunicationCommand = SPI_CRMX_CMND_WRITE_DMX_WINDOW;
			else
					Crmx_NextCommunicationCommand = SPI_CRMX_CMND_READ_LINK_QUALITY;
    		break;
    case SPI_CRMX_CMND_READ_LINK_QUALITY:
    		Wifi.LinkQuality = Crmx_ReciveBuffer[0]*100/255;
			Crmx_NextCommunicationCommand = SPI_CRMX_CMND_READ_STATUS;
    		break;
    case SPI_CRMX_CMND_READ_VERSION:
    		// Kontrola verze CRMX
    		// Verze musi byt >= minimalni, ale nemuzou byt 0xffffffff.
    		Wifi.DriverVersion = __read_to_big_endian_int(Crmx_ReciveBuffer);
    		Wifi.HardwareVersion = __read_to_big_endian_int(&Crmx_ReciveBuffer[4]);
    		if (((Wifi.DriverVersion >= CRMX_MIN_DRIVER_VERSION) && (Wifi.HardwareVersion >= CRMX_MIN_HARDWARE_VERSION))
    			&& (Wifi.DriverVersion < 0xffffffff) && (Wifi.HardwareVersion < 0x08000000))
			{
					Wifi.Present = 1;
    				Crmx_NextCommunicationCommand = SPI_CRMX_CMND_READ_CONFIG;
			}
    		break;
    case SPI_CRMX_CMND_WRITE_CONFIG:
    		Crmx_NextCommunicationCommand = SPI_CRMX_CMND_READ_IRQ_MASK;
    		break;
    case SPI_CRMX_CMND_WRITE_STATUS:
    		Crmx_NextCommunicationCommand = SPI_CRMX_CMND_READ_STATUS;
    		break;
    case SPI_CRMX_CMND_WRITE_IRQ_MASK:
    		Crmx_NextCommunicationCommand = SPI_CRMX_CMND_READ_DMX_WINDOW;
    		break;
    case SPI_CRMX_CMND_WRITE_DMX_WINDOW:
			Crmx_NextCommunicationCommand = SPI_CRMX_CMND_READ_LINK_QUALITY;
    		break;
    }
	Crmx_PresentTimer = CRMX_MODULE_DEAD_TIMEOUT;	// cca 3 sekundy
    Crmx_IssuedCommand = SPI_CRMX_CMND_NO_ISSUED_COMMAND;
}

void Wifi_CRMX_Thread(void)
{
	Wifi.Enabled = UnitSettings.WifiEna;

	while (SPI2->SR & SPI_SR_RXP)
	{
		if (!Crmx_ReceivedChrCnt)
		{
				Crmx_IRQ_Flags = *(char*)&SPI2->RXDR;
		}
		else
		{
			if (Crmx_ReceivedChrCnt <= sizeof(Crmx_ReciveBuffer))
				Crmx_ReciveBuffer[Crmx_ReceivedChrCnt-1] = *(char*)&SPI2->RXDR;
		}
		Crmx_ReceivedChrCnt++;
	}

	if (Crmx_ReceivedChrCnt) __process_received_frame();

	if (Wifi.UnlinkByUser) // Odlinkovat CRMX - akce spustena uzivatelem pres menu
	{
			Wifi.UnlinkByUser = 0;
			Crmx_NextCommunicationCommand = SPI_CRMX_CMND_WRITE_STATUS;
	}
	__start_spi_transmision(Crmx_NextCommunicationCommand);


	// Nastaveni stavovych promennych
	if (!--Crmx_PresentTimer)
	{
		Wifi.Linked = 0;
		Wifi.Present = 0;
		Wifi.RadioSignal = 0;
		Wifi.DMX_oka = 0;
		Crmx_NextCommunicationCommand = SPI_CRMX_CMND_READ_VERSION;
		Crmx_IssuedCommand = SPI_CRMX_CMND_NO_ISSUED_COMMAND;
		DISABLE_CRMX_INTERRUPT;
		Crmx_ReadCounter = 0;
	}

	if (Wifi.Enabled)
	{
			if (!(Wifi.Present) && (Crmx_IssuedCommand != SPI_CRMX_CMND_READ_VERSION))
			{
					Crmx_NextCommunicationCommand = SPI_CRMX_CMND_READ_VERSION;
					Crmx_IssuedCommand = SPI_CRMX_CMND_NO_ISSUED_COMMAND;
			}
			if (Wifi.DMX_oka)
					if (!Uart_CRMX_Enabled())
							Initialization_Uart_CRMX();
	}
	else
	{
			if (Uart_CRMX_Enabled())
					Disable_Uart_CRMX();
	}
}

void init_Wifi_CRMX(void)
{
	EXTI->FTSR1 = CRMX_IRQ_PIN;		// Falling edge trigger
	EXTI->RTSR1 &= ~CRMX_IRQ_PIN;	// Rising edge trigger not active
	EXTI->RPR1 = CRMX_IRQ_PIN;		// Reset interrupt pending bit
	EXTI->FPR1 = CRMX_IRQ_PIN;		// Reset interrupt pending bit
	EXTI->EXTICR[1] = EXTI_EXTICR2_EXTI6_0;	// PORT B6
	DISABLE_CRMX_INTERRUPT;
	NVIC->ISER[0] |= (1<<EXTI6_IRQn);		// Enable INTERRUPT in NVIC
	Crmx_NextCommunicationCommand = SPI_CRMX_CMND_READ_VERSION;
	Crmx_IssuedCommand = SPI_CRMX_CMND_NO_ISSUED_COMMAND;
	Crmx_ReadCounter = 0;
	Crmx_PresentTimer = 6;
	Crmx_ReceivedChrCnt = 0;

	Initialization_Uart_CRMX();

	RCC->APB1LENR |= RCC_APB1LENR_SPI2EN;
	SPI2->CR1 = SPI_CR1_SSI;
	// Input clock is PLL1Q = 50 MHz
	// Master Baud Rate prescaler is /8 -->> 50M/8=6.25 MHz
	// 6.25 MHz -> period is 160ns
	// Whole clock period is 320ns
	SPI2->CFG1 = (5 << SPI_CFG1_MBR_Pos) + 0x00070007;	// 8 bits data word
	SPI2->CFG2 = SPI_CFG2_SSM | SPI_CFG2_MASTER | (0 << SPI_CFG2_MSSI_Pos); // | (1 << SPI_CFG2_MIDI_Pos) | SPI_CFG2_SSOE;
	SPI2->CR2 = 0;
	NVIC->ISER[1] |= (1<<(SPI2_IRQn-32));				// Enable INTERRUPT in NVIC
}
