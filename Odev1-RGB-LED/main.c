/* Kart uzerindeki RGB LED: kirmizi PF1, mavi PF2, yesil PF3 */
#include <stdint.h>
#include "inc/tm4c123gh6pm.h"
#include "lcd.h"

int main(void)
{
    const unsigned char renk[] = {0x02, 0x04, 0x06, 0x08};  /* kirmizi, mavi, pembe, yesil */
    int i = 0;
    SYSCTL_RCGCGPIO_R |= 0x20;
    while ((SYSCTL_PRGPIO_R & 0x20) == 0) {}
    GPIO_PORTF_DIR_R |= 0x0E;
    GPIO_PORTF_DEN_R |= 0x0E;

    while (1) {
        GPIO_PORTF_DATA_R = renk[i];
        i = (i + 1) % 4;
        delay_ms(500);
    }
}
