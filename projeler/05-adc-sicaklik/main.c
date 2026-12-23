#include <stdbool.h>             // true / false kullanımı için
#include <stdint.h>              // uint8_t, int32_t, uint32_t gibi sabit boyutlu tamsayılar için
#include "inc/hw_memmap.h"       // GPIO, UART0, TIMER0, ADC0 taban adresleri
#include "inc/hw_types.h"        // Donanım tip tanımları
#include "driverlib/adc.h"       // ADC0 (Dahili sıcaklık sensörü) fonksiyonları
#include "driverlib/gpio.h"      // GPIO (pin okuma/yazma) fonksiyonları
#include "driverlib/pin_map.h"   // Pinlerin alternatif görev eşlemeleri
#include "driverlib/interrupt.h" // Kesme (interrupt) fonksiyonları
#include "driverlib/sysctl.h"    // Sistem saati ve çevre birimi açma fonksiyonları
#include "driverlib/timer.h"     // Timer0 fonksiyonları
#include "driverlib/uart.h"      // UART seri haberleşme fonksiyonları

#define LCD_PORT GPIO_PORTB_BASE                                     // LCD'nin bağlı olduğu port (Port B)
#define LCD_DATA (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7) // 4-bit veri hatları: PB4..PB7
#define LCD_RS   GPIO_PIN_0                                          // RS pini (0: komut, 1: karakter)
#define LCD_E    GPIO_PIN_1                                          // Enable pini (tetik)

#define BASLANGIC_SANIYESI       0     // Açılışta saat 00:00:00'dan başlar
#define GUNUN_SANIYESI           86400 // 24 saat = 86400 saniye
#define SAAT_UZUNLUGU            8     // "HH:MM:SS" 8 karakterdir (1. satır 0..7)
#define SICAKLIK_UZUNLUGU        6     // "23.6°C"   6 karakterdir (1. satır 10..15)
#define SICAKLIK_SUTUN_BASLANGIC 10    // LCD 1. satır sağ üst başlangıç sütunu
#define ISIM_UZUNLUGU            12    // 2. satırın 0..11 arası isim, 12..15 arası (sağ alt) 4 haneli ADC
#define ADC_UZUNLUGU             4     // 4 basamaklı ADC değeri (0000..4095)
#define ADC_SUTUN_BASLANGIC      12    // LCD 2. satır sağ alt başlangıç sütunu (12, 13, 14, 15)

volatile uint32_t toplam_saniye = BASLANGIC_SANIYESI; // Timer kesmesinde değiştiği için 'volatile'
char Ekrandaki[SAAT_UZUNLUGU];                        // LCD 1. satır sol üstteki saat kopyası
char Ekrandaki_Sicaklik[SICAKLIK_UZUNLUGU];           // LCD 1. satır sağ üstteki sıcaklık kopyası
char Ekrandaki_ADC[ADC_UZUNLUGU];                     // LCD 2. satır sağ alttaki ADC kopyası

// Belirtilen milisaniye kadar işlemciyi bekletir
void bekle_ms(uint32_t ms)
{
    SysCtlDelay((SysCtlClockGet() / 3000) * ms);
}

// 8 bitlik verinin sadece ÜST 4 bitini LCD'ye gönderir (4-bit mod)
void LCD_Yarim(uint8_t veri)
{
    GPIOPinWrite(LCD_PORT, LCD_DATA, veri & 0xF0);
    bekle_ms(2);
    GPIOPinWrite(LCD_PORT, LCD_E, LCD_E);
    bekle_ms(2);
    GPIOPinWrite(LCD_PORT, LCD_E, 0);
    bekle_ms(2);
}

// LCD'ye komut gönderir
void LCD_Komut(uint8_t komut)
{
    GPIOPinWrite(LCD_PORT, LCD_RS, 0);
    LCD_Yarim(komut);
    LCD_Yarim(komut << 4);
    bekle_ms(2);
}

// LCD'ye tek bir karakter yazar
void LCD_Karakter(char c)
{
    GPIOPinWrite(LCD_PORT, LCD_RS, LCD_RS);
    LCD_Yarim(c);
    LCD_Yarim(c << 4);
}

// LCD ekranını tamamen siler
void LCD_Temizle(void)
{
    LCD_Komut(0x01);
    bekle_ms(3);
}

// İmleci istenen satır (1 veya 2) ve sütuna (0..15) götürür
void LCD_Git(uint8_t satir, uint8_t sutun)
{
    if (sutun > 15 || (satir != 1 && satir != 2)) {
        return;
    }

    if (satir == 1) {
        LCD_Komut(0x80 + sutun);
    } else {
        LCD_Komut(0xC0 + sutun);
    }
}

// LCD'yi 4-bit modunda başlatır
void LCD_Baslat(void)
{
    GPIOPinWrite(LCD_PORT, LCD_RS | LCD_E | LCD_DATA, 0);
    bekle_ms(50);

    LCD_Yarim(0x30); bekle_ms(5);
    LCD_Yarim(0x30); bekle_ms(5);
    LCD_Yarim(0x30); bekle_ms(5);
    LCD_Yarim(0x20); bekle_ms(5);

    LCD_Komut(0x28); // 4-bit, 2 satır, 5x8 font
    LCD_Komut(0x0C); // Ekran açık, imleç gizli
    LCD_Komut(0x06); // Otomatik sağa kayma
    LCD_Temizle();
}

// 0..99 arası sayıyı 2 ASCII karaktere çevirir
void Iki_Hane_Yaz(char *hedef, uint32_t deger)
{
    hedef[0] = (char)('0' + deger / 10);
    hedef[1] = (char)('0' + deger % 10);
}

// 0..4095 arası ADC değerini 4 ASCII karaktere çevirir (örn: 2050 -> "2050")
void Dort_Hane_Yaz(char *hedef, uint32_t deger)
{
    if (deger > 9999) {
        deger = 9999;
    }
    hedef[0] = (char)('0' + (deger / 1000) % 10);
    hedef[1] = (char)('0' + (deger / 100) % 10);
    hedef[2] = (char)('0' + (deger / 10) % 10);
    hedef[3] = (char)('0' + deger % 10);
}

// Sadece değişen haneleri LCD'nin 1. satır sol üstüne yazar
void LCD_Saati_Guncelle(uint32_t sure)
{
    char yeni[SAAT_UZUNLUGU];
    uint8_t sutun;
    uint8_t sonraki_sutun = SAAT_UZUNLUGU;

    Iki_Hane_Yaz(&yeni[0], sure / 3600);
    yeni[2] = ':';
    Iki_Hane_Yaz(&yeni[3], (sure / 60) % 60);
    yeni[5] = ':';
    Iki_Hane_Yaz(&yeni[6], sure % 60);

    for (sutun = 0; sutun < SAAT_UZUNLUGU; sutun++) {
        if (yeni[sutun] != Ekrandaki[sutun]) {
            if (sutun != sonraki_sutun) {
                LCD_Git(1, sutun);
            }
            LCD_Karakter(yeni[sutun]);
            Ekrandaki[sutun] = yeni[sutun];
            sonraki_sutun = sutun + 1;
        }
    }
}

// Dahili sıcaklık sensörü değerini derece olarak LCD'nin SAĞ ÜSTÜNE (1. satır, 10..15. sütunlar) yazar
void LCD_Sicaklik_Guncelle(uint32_t adc_degeri)
{
    char yeni[SICAKLIK_UZUNLUGU];
    int32_t sicaklik_x10;
    uint32_t tam, ondalik;
    uint8_t i;
    uint8_t sonraki_i = SICAKLIK_UZUNLUGU;

    // Tiva C dahili sıcaklık sensörü formülü: T = 147.5 - ((75 * 3.3 * ADC) / 4096)
    // Ondalık için 10 katı tamsayı hali: T*10 = 1475 - ((2475 * ADC) / 4096)
    sicaklik_x10 = 1475 - (int32_t)((2475U * adc_degeri + 2048U) / 4096U);
    if (sicaklik_x10 < 0) {
        sicaklik_x10 = 0;
    } else if (sicaklik_x10 > 999) {
        sicaklik_x10 = 999;
    }

    tam = (uint32_t)(sicaklik_x10 / 10);
    ondalik = (uint32_t)(sicaklik_x10 % 10);

    yeni[0] = (tam >= 10) ? (char)('0' + (tam / 10)) : ' ';
    yeni[1] = (char)('0' + (tam % 10));
    yeni[2] = '.';
    yeni[3] = (char)('0' + ondalik);
    yeni[4] = (char)0xDF; // LCD derece (°) sembolü
    yeni[5] = 'C';

    for (i = 0; i < SICAKLIK_UZUNLUGU; i++) {
        if (yeni[i] != Ekrandaki_Sicaklik[i]) {
            if (i != sonraki_i) {
                LCD_Git(1, SICAKLIK_SUTUN_BASLANGIC + i);
            }
            LCD_Karakter(yeni[i]);
            Ekrandaki_Sicaklik[i] = yeni[i];
            sonraki_i = i + 1;
        }
    }
}

// 4 basamaklı ADC değerini LCD'nin SAĞ ALTINA (2. satır, 12..15. sütunlar) yazar
void LCD_ADC_Guncelle(uint32_t adc_degeri)
{
    char yeni[ADC_UZUNLUGU];
    uint8_t i;
    uint8_t sonraki_i = ADC_UZUNLUGU;

    Dort_Hane_Yaz(yeni, adc_degeri);

    for (i = 0; i < ADC_UZUNLUGU; i++) {
        if (yeni[i] != Ekrandaki_ADC[i]) {
            if (i != sonraki_i) {
                LCD_Git(2, ADC_SUTUN_BASLANGIC + i);
            }
            LCD_Karakter(yeni[i]);
            Ekrandaki_ADC[i] = yeni[i];
            sonraki_i = i + 1;
        }
    }
}

/* ================== ADC (TİVA C DAHİLİ SICAKLIK SENSÖRÜ) ================== */

// ADC0'ı işlemcinin dahili sıcaklık sensörü (ADC_CTL_TS) için başlatır (harici pin gerekmez)
void ADC_Baslat(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_ADC0)) {}

    ADCSequenceDisable(ADC0_BASE, 3);
    ADCHardwareOversampleConfigure(ADC0_BASE, 64); // 64 örnek donanımsal ortalama (kararlı ölçüm)
    ADCSequenceConfigure(ADC0_BASE, 3, ADC_TRIGGER_PROCESSOR, 0);

    // Dahili sıcaklık sensörü: ADC_CTL_TS
    ADCSequenceStepConfigure(ADC0_BASE, 3, 0, ADC_CTL_TS | ADC_CTL_IE | ADC_CTL_END);

    ADCSequenceEnable(ADC0_BASE, 3);
    ADCIntClear(ADC0_BASE, 3);
}

// ADC0 üzerinden dahili sensörün 0..4095 arası 12-bit ham değerini okur
uint32_t ADC_Oku(void)
{
    uint32_t okunan = 0;

    ADCIntClear(ADC0_BASE, 3);
    ADCProcessorTrigger(ADC0_BASE, 3);
    while (!ADCIntStatus(ADC0_BASE, 3, false)) {}
    ADCSequenceDataGet(ADC0_BASE, 3, &okunan);
    ADCIntClear(ADC0_BASE, 3);

    return okunan;
}

/* ================== UART ve VERİ HABERLEŞMESİ ================== */

// UART0'ı (PA0=RX, PA1=TX) 9600 baud 8N1 olarak başlatır
void UART_Baslat(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_UART0)) {}
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA)) {}

    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);

    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), 9600, UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE);
    UARTEnable(UART0_BASE);
}

// 4 basamaklı ADC değerini PC'ye "D2050\n" formatında gönderir
void UART_ADC_Gonder(uint32_t adc_degeri)
{
    char metin[ADC_UZUNLUGU];
    uint8_t i;

    Dort_Hane_Yaz(metin, adc_degeri);

    UARTCharPut(UART0_BASE, 'D'); // ADC paketi başlangıç karakteri
    for (i = 0; i < ADC_UZUNLUGU; i++) {
        UARTCharPut(UART0_BASE, metin[i]);
    }
    UARTCharPut(UART0_BASE, '\n'); // Paket bitişi
}

// 12 karakterlik ismi LCD'nin 2. satır sol tarafına yazar (sağ alttaki ADC'yi silmez)
void LCD_Isim_Yaz(char *isim)
{
    uint8_t i;

    LCD_Git(2, 0);
    for (i = 0; i < ISIM_UZUNLUGU; i++) {
        LCD_Karakter(isim[i]);
    }
}

// '#' geldikten sonra "HH:MM:SS" okur
void Saat_Al(void)
{
    char t[SAAT_UZUNLUGU];
    uint8_t i;
    uint32_t sa, dk, sn;

    for (i = 0; i < SAAT_UZUNLUGU; i++) {
        t[i] = (char)UARTCharGet(UART0_BASE);
    }

    sa = (t[0] - '0') * 10 + (t[1] - '0');
    dk = (t[3] - '0') * 10 + (t[4] - '0');
    sn = (t[6] - '0') * 10 + (t[7] - '0');

    if (sa > 23 || dk > 59 || sn > 59) {
        return;
    }

    toplam_saniye = sa * 3600 + dk * 60 + sn;
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1);
    UARTCharPut(UART0_BASE, 'A');
}

// '*' geldikten sonra '\n' gelene kadar ismi okur (en fazla 12 karakter)
void Isim_Al(void)
{
    char isim[ISIM_UZUNLUGU];
    char c;
    uint8_t i = 0;

    while (1) {
        c = (char)UARTCharGet(UART0_BASE);
        if (c == '\n' || c == '\r') {
            break;
        }
        if (i < ISIM_UZUNLUGU) {
            isim[i] = c;
            i++;
        }
    }
    while (i < ISIM_UZUNLUGU) {
        isim[i] = ' ';
        i++;
    }

    LCD_Isim_Yaz(isim);
    UARTCharPut(UART0_BASE, 'A');
}

/* ================== TIMER KESMESİ ve MAIN ================== */

void timerkesmesifonk(void)
{
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);

    toplam_saniye++;
    if (toplam_saniye >= GUNUN_SANIYESI) {
        toplam_saniye = 0;
    }
}

int main(void)
{
    uint32_t son_gosterilen = BASLANGIC_SANIYESI;
    uint32_t adc_degeri;
    char gelen;

    // 16 MHz kristal + PLL -> 40 MHz sistem saati
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {}
    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA);

    LCD_Baslat();
    LCD_Saati_Guncelle(son_gosterilen);

    UART_Baslat();
    ADC_Baslat();

    // İlk okumayı boşa yapıp ardından açılış sıcaklık (sağ üst) ve ADC (sağ alt) değerlerini yaz
    ADC_Oku();
    adc_degeri = ADC_Oku();
    LCD_Sicaklik_Guncelle(adc_degeri);
    LCD_ADC_Guncelle(adc_degeri);

    // Timer0 kurulumu (1 saniyede bir kesme)
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0)) {}

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1);
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    TimerIntRegister(TIMER0_BASE, TIMER_A, timerkesmesifonk);
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    IntMasterEnable();
    TimerEnable(TIMER0_BASE, TIMER_A);

    while (1) {

        // 1) PC'den seri portla veri geldi mi kontrol et
        if (UARTCharsAvail(UART0_BASE)) {
            gelen = (char)UARTCharGet(UART0_BASE);

            if (gelen == '#') {
                Saat_Al();
            } else if (gelen == '*') {
                Isim_Al();
            }
        }

        // 2) Her saniye saati, sıcaklığı (sağ üst) ve ADC'yi (sağ alt) güncelle, ADC'yi PC'ye gönder
        uint32_t suan = toplam_saniye;

        if (suan != son_gosterilen) {
            LCD_Saati_Guncelle(suan);
            son_gosterilen = suan;

            adc_degeri = ADC_Oku();
            LCD_Sicaklik_Guncelle(adc_degeri);
            LCD_ADC_Guncelle(adc_degeri);
            UART_ADC_Gonder(adc_degeri);
        }
    }
}
