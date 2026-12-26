/* UART ile gelen saat ve veriyi LCD'ye yazar */
#include <stdio.h>
#include <stdint.h>
#include "inc/tm4c123gh6pm.h"
#include "lcd.h"
#include "uart.h"

static volatile long zaman = 0L * 3600 + 0 * 60;   /* saniye */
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

static char veri[17] = "";

/* "T:14:35:20" saati ayarlar, "D:metin" veriyi alir */
static void komut_isle(const char *k)
{
    int h, m, s;
    if (sscanf(k, "T:%d:%d:%d", &h, &m, &s) == 3)
        zaman = h * 3600L + m * 60 + s;
    else if (k[0] == 'D' && k[1] == ':')
        sprintf(veri, "%.16s", k + 2);
    guncelle = 1;
}

int main(void)
{
    char tampon[24];
    int n = 0;

    LCD_Init();
    UART_Init();
    Timer_Init();

    while (1) {
        while (UART_VeriVar()) {
            char c = UART_Oku();
            if (c == '\n' || c == '\r') {
                tampon[n] = '\0';
                if (n) komut_isle(tampon);
                n = 0;
            } else if (n < 23) {
                tampon[n++] = c;
            }
        }
        if (guncelle) {
            guncelle = 0;
            saat_yaz();
            LCD_Satir(1, veri);
        }
    }
}
