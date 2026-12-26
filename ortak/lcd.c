#include <stdint.h>
#include "inc/tm4c123gh6pm.h"
#include "lcd.h"

#define RS 0x01
#define EN 0x02

/* SysTick ile bekleme (sistem saati 16 MHz) */
void delay_us(unsigned long us)
{
    while (us--) {
        NVIC_ST_RELOAD_R = 16 - 1;
        NVIC_ST_CURRENT_R = 0;
        NVIC_ST_CTRL_R = 0x05;
        while ((NVIC_ST_CTRL_R & 0x10000) == 0) {}
    }
    NVIC_ST_CTRL_R = 0;
}

void delay_ms(unsigned long ms)
{
    while (ms--) delay_us(1000);
}

/* Ust 4 biti D4-D7'ye koyup E darbesi verir */
static void nibble(unsigned char veri, unsigned char rs)
{
    GPIO_PORTB_DATA_R = (veri & 0xF0) | rs;
    delay_us(1);
    GPIO_PORTB_DATA_R |= EN;
    delay_us(1);
    GPIO_PORTB_DATA_R &= ~EN;
    delay_us(50);
}

static void gonder(unsigned char veri, unsigned char rs)
{
    nibble(veri, rs);
    nibble((unsigned char)(veri << 4), rs);
}

void LCD_Komut(unsigned char komut)
{
    gonder(komut, 0);
    if (komut < 4) delay_ms(2);   /* temizle ve basa don yavas */
}

void LCD_Karakter(char c)
{
    gonder((unsigned char)c, RS);
}

/* Satiri yazar, kalan yeri boslukla siler */
void LCD_Satir(int satir, const char *yazi)
{
    int i;
    LCD_Komut(satir ? 0xC0 : 0x80);
    for (i = 0; i < 16; i++)
        LCD_Karakter(*yazi ? *yazi++ : ' ');
}

void LCD_Init(void)
{
    SYSCTL_RCGCGPIO_R |= 0x02;
    while ((SYSCTL_PRGPIO_R & 0x02) == 0) {}
    GPIO_PORTB_DIR_R |= 0xF3;
    GPIO_PORTB_DEN_R |= 0xF3;

    delay_ms(50);
    nibble(0x30, 0); delay_ms(5);
    nibble(0x30, 0); delay_us(150);
    nibble(0x30, 0);
    nibble(0x20, 0);          /* 4 bit moda gec */

    LCD_Komut(0x28);          /* 4 bit, 2 satir, 5x8 */
    LCD_Komut(0x0C);          /* ekran acik, imlec kapali */
    LCD_Komut(0x06);          /* imlec saga */
    LCD_Komut(0x01);          /* temizle */
}
