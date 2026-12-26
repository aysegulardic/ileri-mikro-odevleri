#include <stdint.h>
#include "inc/tm4c123gh6pm.h"
#include "uart.h"

void UART_Init(void)
{
    SYSCTL_RCGCUART_R |= 0x01;
    SYSCTL_RCGCGPIO_R |= 0x01;
    while ((SYSCTL_PRUART_R & 0x01) == 0) {}
    while ((SYSCTL_PRGPIO_R & 0x01) == 0) {}

    GPIO_PORTA_AFSEL_R |= 0x03;
    GPIO_PORTA_PCTL_R = (GPIO_PORTA_PCTL_R & ~0xFFu) | 0x11;
    GPIO_PORTA_DEN_R |= 0x03;

    UART0_CTL_R &= ~0x01u;
    UART0_IBRD_R = 104;        /* 16 MHz / (16 * 9600) = 104.1667 */
    UART0_FBRD_R = 11;
    UART0_LCRH_R = 0x70;       /* 8 bit, FIFO acik */
    UART0_CC_R = 0;
    UART0_CTL_R = 0x301;       /* UART, TX, RX acik */
}

int UART_VeriVar(void) { return (UART0_FR_R & 0x10) == 0; }

char UART_Oku(void)
{
    while (!UART_VeriVar()) {}
    return (char)(UART0_DR_R & 0xFF);
}

void UART_Yaz(const char *yazi)
{
    while (*yazi) {
        while (UART0_FR_R & 0x20) {}
        UART0_DR_R = *yazi++;
    }
}
