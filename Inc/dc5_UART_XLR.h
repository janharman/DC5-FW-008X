/*
 * dc4_UART_XLR.h
 *
 *  Created on: 14. 2. 2019
 *      Author: J�n Harman
 */

#ifndef DC4_UART_XLR_H_
#define DC4_UART_XLR_H_

/* Global Variables */
extern int				Process_DMX_XLR_Data;		// To know to process received DMX data

/* Global Functions */
void initializationUartXLR(void);
void UART_to_XLR_Manager(void);
void Process_RDM_RS485_Discovery_Response(void);

#endif /* DC4_UART_XLR_H_ */
