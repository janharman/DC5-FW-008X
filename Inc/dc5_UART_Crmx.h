/*
 * dc4_UART_Crmx.h
 *
 *  Created on: 18. 12. 2019
 *      Author: harma
 */

#ifndef DC4_UART_CRMX_H_
#define DC4_UART_CRMX_H_

/* Global Variables and MACROS */
#define NUMBER_OF_REC_DMX_FRAMES		513
#define CRMX_RX_BUFFER_SIZE				516

extern int				Process_DMX_CRMX_Data;		// To know to process received DMX data from CRMX
extern int				DmxCRMX_Buffer[CRMX_RX_BUFFER_SIZE];
extern int				crmxtemp[6];

void Initialization_Uart_CRMX(void);
int Uart_CRMX_Enabled(void);
void Disable_Uart_CRMX(void);

#endif /* DC4_UART_CRMX_H_ */
