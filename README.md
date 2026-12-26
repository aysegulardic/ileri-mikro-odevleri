# İleri Mikroişlemciler Ödevleri

**Ayşegül Ardıç – B230100022**

Kart: TI Tiva C LaunchPad EK-TM4C123GXL
Programlar: Code Composer Studio, TivaWare, SharpDevelop

| Ödev | Konu |
|---|---|
| [Ödev 1](Odev1-RGB-LED) | RGB LED yakma |
| [Ödev 2](Odev2-LCD-ve-Buton) | LCD’ye isim, kayan yazı ve butonla LED süresi |
| [Ödev 3](Odev3-Timer-Saat) | Timer kesmesi ile saat |
| [Ödev 4](Odev4-UART-Saat-Veri) | UART ile saat ve veri |
| [Ödev 5](Odev5-ADC-UART) | ADC ve UART |

## LCD bağlantısı (16x2, 4 bit)

| LCD | Tiva |
|---|---|
| RS | PB0 |
| E | PB1 |
| D4–D7 | PB4–PB7 |

UART0: PA0 (RX), PA1 (TX), 9600 baud.

`ortak/`: LCD ve UART sürücüleri. `sharpdevelop/`: bilgisayar arayüzü.

Not: Kodlar, depo hazırlanırken yeniden yazılmıştır.

## CCS'de derleme
İlgili ödevin `.c` dosyasını ve `ortak/` dosyalarını projeye kopyalayın. TivaWare klasörünü include yollarına ekleyin.

Ödev 3, 4 ve 5 için `tm4c123gh6pm_startup_ccs.c` dosyasında `extern void TIMER0A_Handler(void);` satırını ekleyin ve vektör tablosunda "Timer 0 subtimer A" satırına `TIMER0A_Handler` yazın.
