/* ADC degerini LCD'ye yazar ve UART ile bilgisayara gonderir */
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

static void ADC_Init(void)
{
    SYSCTL_RCGCADC_R |= 0x01;
    while ((SYSCTL_PRADC_R & 0x01) == 0) {}
    ADC0_ACTSS_R &= ~0x08u;
    ADC0_EMUX_R &= ~0xF000u;
    ADC0_SSCTL3_R = 0x0E;            /* dahili sicaklik sensoru */
    ADC0_ACTSS_R |= 0x08;
}

static int ADC_Oku(void)
{
    int d;
    ADC0_PSSI_R = 0x08;
    while ((ADC0_RIS_R & 0x08) == 0) {}
    d = ADC0_SSFIFO3_R & 0xFFF;
    ADC0_ISC_R = 0x08;
    return d;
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
    ADC_Init();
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
            int adc = ADC_Oku();
            char s[24];
            saat_yaz();
            sprintf(s, "%.11s %d", veri, adc);
            LCD_Satir(1, s);
            sprintf(s, "%d\r\n", adc);
            UART_Yaz(s);
        }
    }
}
