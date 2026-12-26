/* Isim ve numara, ardindan sagdan sola kayan yazi */
#include "lcd.h"

int main(void)
{
    const char yazi[] = "MIKRODENETLEYICILER";
    int uzunluk = sizeof(yazi) - 1;
    char satir[17];
    int i, k;

    LCD_Init();
    LCD_Satir(0, " AYSEGUL ARDIC");
    LCD_Satir(1, "   B230100022");
    delay_ms(3000);
    LCD_Komut(0x01);

    while (1) {
        for (k = -15; k < uzunluk; k++) {
            for (i = 0; i < 16; i++)
                satir[i] = (k + i >= 0 && k + i < uzunluk) ? yazi[k + i] : ' ';
            satir[16] = '\0';
            LCD_Satir(0, satir);
            delay_ms(300);
        }
    }
}
