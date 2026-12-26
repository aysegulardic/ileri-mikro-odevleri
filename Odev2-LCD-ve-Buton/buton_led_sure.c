/* SW1 (PF4) sureyi 300 ms artirir, SW2 (PF0) azaltir.
   Kirmizi LED bu sureyle yanip soner, sure LCD'de gorunur. */
#include <stdio.h>
#include <stdint.h>
#include "inc/tm4c123gh6pm.h"
#include "lcd.h"

static void goster(int sure)
{
    char s[17];
    sprintf(s, "%d ms", sure);
    LCD_Satir(1, s);
}

int main(void)
{
    int sure = 300, sayac = 0, onceki = 0x11;
    SYSCTL_RCGCGPIO_R |= 0x20;
    while ((SYSCTL_PRGPIO_R & 0x20) == 0) {}
    GPIO_PORTF_LOCK_R = 0x4C4F434B;   /* PF0 kilidini ac */
    GPIO_PORTF_CR_R |= 0x01;
    GPIO_PORTF_DIR_R = (GPIO_PORTF_DIR_R & ~0x11u) | 0x02;
    GPIO_PORTF_PUR_R |= 0x11;
    GPIO_PORTF_DEN_R |= 0x13;

    LCD_Init();
    LCD_Satir(0, "SURE:");
    goster(sure);

    while (1) {
        int simdi = GPIO_PORTF_DATA_R & 0x11;
        int basildi = onceki & ~simdi;
        onceki = simdi;

        if ((basildi & 0x10) && sure < 1500) { sure += 300; goster(sure); }
        if ((basildi & 0x01) && sure > 300)  { sure -= 300; goster(sure); }

        delay_ms(10);
        sayac += 10;
        if (sayac >= sure) { GPIO_PORTF_DATA_R ^= 0x02; sayac = 0; }
    }
}
