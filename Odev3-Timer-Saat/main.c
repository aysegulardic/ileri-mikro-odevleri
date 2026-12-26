/* Timer0A kesmesi ile saat */
#include <stdio.h>
#include <stdint.h>
#include "inc/tm4c123gh6pm.h"
#include "lcd.h"

static volatile long zaman = 19L * 3600 + 20 * 60;   /* saniye */
static volatile int guncelle = 1;

void TIMER0A_Handler(void)
{
    TIMER0_ICR_R = 0x01;
    zaman = (zaman + 1) % 86400;
    guncelle = 1;
}

static void saat_yaz(void)
{
    char s[17];
    long t = zaman;
    sprintf(s, "    %02d:%02d:%02d", (int)(t / 3600), (int)(t / 60 % 60), (int)(t % 60));
    LCD_Satir(0, s);
}

static void Timer_Init(void)
{
    SYSCTL_RCGCTIMER_R |= 0x01;
    while ((SYSCTL_PRTIMER_R & 0x01) == 0) {}
    TIMER0_CTL_R = 0;
    TIMER0_CFG_R = 0;
    TIMER0_TAMR_R = 0x02;            /* periyodik */
    TIMER0_TAILR_R = 16000000 - 1;   /* 1 saniye */
    TIMER0_ICR_R = 0x01;
    TIMER0_IMR_R = 0x01;
    NVIC_EN0_R |= 1 << 19;          /* Timer0A kesmesi */
    TIMER0_CTL_R = 0x01;
}

int main(void)
{
    LCD_Init();
    LCD_Satir(1, " AYSEGUL ARDIC");
    Timer_Init();
    while (1) {
        if (guncelle) { guncelle = 0; saat_yaz(); }
    }
}
