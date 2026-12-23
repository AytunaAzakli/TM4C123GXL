#include <stdint.h>             // uint8_t ve uint32_t için
#include <stdbool.h>            // bool türü için
#include "inc/hw_memmap.h"      // port adresleri için
#include "inc/hw_types.h"       // yazmaçlara erişmek için
#include "inc/hw_gpio.h"        // gpio kütüphanesi
#include "driverlib/sysctl.h"   // saat ayarı ve bekleme için
#include "driverlib/gpio.h"     // pinleri ayarlamak ve okumak için

#define KIRMIZI_LED GPIO_PIN_1  // kırmızı led pin 1 de
#define SW1 GPIO_PIN_4          // artırma
#define SW2 GPIO_PIN_0          // azaltma
#define ADIM_MS 100
#define MIN_MS 100
#define MAX_MS 2000

volatile uint32_t sure_ms = 500;
void bekle_ms(uint32_t ms) { SysCtlDelay((SysCtlClockGet() / 3000) * ms); }

void Butonlari_Kontrol_Et(void) // SW1: sure_ms += ADIM_MS, SW2: sure_ms -= ADIM_MS
{
if(GPIOPinRead(GPIO_PORTF_BASE, SW1) == 0) //ilk basma
{
bekle_ms(20); //ark önleme
    if(GPIOPinRead(GPIO_PORTF_BASE, SW1) == 0) //basılı mı
    {
        if(sure_ms < MAX_MS) //sınır kontrol
        {
            sure_ms += ADIM_MS; // sınırdan kücükse artır
        }
        while(GPIOPinRead(GPIO_PORTF_BASE, SW1) == 0){} //buton bırakılana kadar bekle
    }
}

if(GPIOPinRead(GPIO_PORTF_BASE, SW2) == 0)
{
    bekle_ms(20); //ark önleme
    if(GPIOPinRead(GPIO_PORTF_BASE, SW2) == 0)
           {
               if(sure_ms > MIN_MS) //sınır kontrol
               {
                   sure_ms -= ADIM_MS; // sınırdan büyüükse azalt
               }
               while(GPIOPinRead(GPIO_PORTF_BASE, SW2) == 0){} //buton bırakılana kadar bekle
}

}
}

void Bekle_ve_Dinle(uint32_t ms) // beklerken her 10 ms'de butonlari kontrol eder
{
// TODO
uint32_t gecen_sure=0;
while(gecen_sure < ms)
{
bekle_ms(10);
gecen_sure += 10;
Butonlari_Kontrol_Et(); // 2 butonda kontrol edilir
}
}

int main(void)
{
SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN); // 40 MHz
SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF); // F port saati aç
while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)) {} // port hazırlanana kadar beklenir
// PF0 kilidini ac
HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = GPIO_LOCK_KEY; // kilit anahtarını yaz
HWREG(GPIO_PORTF_BASE + GPIO_O_CR) |= SW2;            // pf0 ayarlarının değişmesine izin ver
HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = 0;             // tekrar kitle

 GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, KIRMIZI_LED);  // led pinini çıkış yap
GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, SW1 | SW2);     // butonları giriş yap
GPIOPadConfigSet(GPIO_PORTF_BASE, SW1 | SW2, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU); // iç pull up aç basılmayınca 1 okunsun

 while (1) //sonsuz döngü
{
GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, KIRMIZI_LED); // ledi yak
Bekle_ve_Dinle(sure_ms); //led yanarken bekle butonları kontrol et
GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, 0); // ledi sönndür
Bekle_ve_Dinle(sure_ms); //led sönükken bekle butonları kontrol et
}
}
