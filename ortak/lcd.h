/* 16x2 LCD, 4 bit mod: RS=PB0, E=PB1, D4-D7=PB4-PB7, RW=GND */
#ifndef LCD_H
#define LCD_H
void delay_us(unsigned long us);
void delay_ms(unsigned long ms);
void LCD_Init(void);
void LCD_Komut(unsigned char komut);
void LCD_Karakter(char c);
void LCD_Satir(int satir, const char *yazi);   /* satir: 0 veya 1 */
#endif
