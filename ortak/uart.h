/* UART0: PA0=RX, PA1=TX (USB sanal COM port), 9600 8N1 */
#ifndef UART_H
#define UART_H
void UART_Init(void);
int  UART_VeriVar(void);
char UART_Oku(void);
void UART_Yaz(const char *yazi);
#endif
