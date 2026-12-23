#include <stdbool.h>            // true / false kullanımı için
#include <stdint.h>             // uint8_t, uint32_t gibi sabit boyutlu tamsayılar için
#include "inc/hw_memmap.h"      // GPIO_PORTB_BASE, UART0_BASE, TIMER0_BASE adresleri
#include "inc/hw_types.h"       // Donanım tip tanımları
#include "driverlib/gpio.h"     // GPIO (pin okuma/yazma) fonksiyonları
#include "driverlib/pin_map.h"  // Pinlerin UART/Timer gibi alternatif görev eşlemeleri
#include "driverlib/interrupt.h"// Kesme (interrupt) fonksiyonları
#include "driverlib/sysctl.h"   // Sistem saati ve çevre birimi açma fonksiyonları
#include "driverlib/timer.h"    // Timer0 fonksiyonları
#include "driverlib/uart.h"     // UART seri haberleşme fonksiyonları

#define LCD_PORT GPIO_PORTB_BASE                               // LCD'nin bağlı olduğu port (Port B)
#define LCD_DATA (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7) // 4-bit veri hatları: PB4..PB7
#define LCD_RS GPIO_PIN_0                                      // RS pini (0: komut, 1: karakter)
#define LCD_E  GPIO_PIN_1                                      // Enable pini (LCD'ye "veriyi oku" tetiği)

#define BASLANGIC_SANIYESI 0   // Açılışta saat 00:00:00'dan başlar
#define GUNUN_SANIYESI 86400   // 24 saat = 86400 saniye
#define SAAT_UZUNLUGU 8        // "HH:MM:SS" 8 karakterdir
#define ISIM_UZUNLUGU 16       // LCD bir satırı 16 karakterdir

volatile uint32_t toplam_saniye = BASLANGIC_SANIYESI; // Timer kesmesinde değiştiği için 'volatile'
char Ekrandaki[SAAT_UZUNLUGU];                        // LCD 1. satırda o an yazılı olan saati tutar

// Belirtilen milisaniye kadar işlemciyi bekletir
void bekle_ms(uint32_t ms)
{
    SysCtlDelay((SysCtlClockGet() / 3000) * ms); // SysCtlDelay döngüsü 3 clock sürer -> saat/3000 = 1 ms
}

// 8 bitlik verinin sadece ÜST 4 bitini LCD'ye gönderir (4-bit mod)
void LCD_Yarim(uint8_t veri)
{
    GPIOPinWrite(LCD_PORT, LCD_DATA, veri & 0xF0); // Üst 4 biti PB4-PB7 pinlerine yaz
    bekle_ms(2);
    GPIOPinWrite(LCD_PORT, LCD_E, LCD_E);          // E = 1 yap (tetikle)
    bekle_ms(2);
    GPIOPinWrite(LCD_PORT, LCD_E, 0);              // E = 0 yap (LCD veriyi düşen kenarda okur)
    bekle_ms(2);
}

// LCD'ye komut gönderir (ekran temizle, imleci taşı vb.)
void LCD_Komut(uint8_t komut)
{
    GPIOPinWrite(LCD_PORT, LCD_RS, 0); // RS = 0 -> Komut modu
    LCD_Yarim(komut);                  // Önce üst 4 biti gönder
    LCD_Yarim(komut << 4);             // Alt 4 biti sola kaydırıp üst 4 bit gibi gönder
    bekle_ms(2);
}

// LCD'ye tek bir harf/rakam yazar
void LCD_Karakter(char c)
{
    GPIOPinWrite(LCD_PORT, LCD_RS, LCD_RS); // RS = 1 -> Veri (karakter) modu
    LCD_Yarim(c);                           // Üst 4 bit
    LCD_Yarim(c << 4);                      // Alt 4 bit
}

// LCD ekranını tamamen siler
void LCD_Temizle(void)
{
    LCD_Komut(0x01); // Ekran temizleme komutu
    bekle_ms(3);     // Temizleme komutu biraz uzun sürer
}

// İmleci istenen satır (1 veya 2) ve sütuna (0..15) götürür
void LCD_Git(uint8_t satir, uint8_t sutun)
{
    if (sutun > 15 || (satir != 1 && satir != 2)) { // Geçersiz koordinatsa çık
        return;
    }

    if (satir == 1) {
        LCD_Komut(0x80 + sutun); // 1. satır başlangıç adresi 0x80
    } else {
        LCD_Komut(0xC0 + sutun); // 2. satır başlangıç adresi 0xC0
    }
}

// LCD'yi 4-bit modunda çalışmaya hazırlar (HD44780 standart açılış sırası)
void LCD_Baslat(void)
{
    GPIOPinWrite(LCD_PORT, LCD_RS | LCD_E | LCD_DATA, 0); // Tüm LCD pinlerini 0 yap
    bekle_ms(50);                                         // LCD açılış beklemesi

    LCD_Yarim(0x30); bekle_ms(5); // Standart reset dizisi (3 kez 0x30)
    LCD_Yarim(0x30); bekle_ms(5);
    LCD_Yarim(0x30); bekle_ms(5);
    LCD_Yarim(0x20); bekle_ms(5); // 4-bit moduna geç

    LCD_Komut(0x28); // 4-bit, 2 satır, 5x8 piksel font
    LCD_Komut(0x0C); // Ekranı aç, imleci gizle
    LCD_Komut(0x06); // Karakter yazdıkça imleç otomatik sağa kaysın
    LCD_Temizle();   // Ekranı temizle
}

// 0..99 arası sayıyı 2 ASCII karaktere çevirir (örn: 7 -> '0', '7')
void Iki_Hane_Yaz(char *hedef, uint32_t deger)
{
    hedef[0] = (char)('0' + deger / 10); // Onlar basamağı
    hedef[1] = (char)('0' + deger % 10); // Birler basamağı
}

// Sadece değişen haneleri LCD'nin 1. satırına yazar (kırpışma olmaz)
void LCD_Saati_Guncelle(uint32_t sure)
{
    char yeni[SAAT_UZUNLUGU];
    uint8_t sutun;
    uint8_t sonraki_sutun = SAAT_UZUNLUGU; // İlk değişen hanede LCD_Git çağrılsın diye 8

    Iki_Hane_Yaz(&yeni[0], sure / 3600);      // Saat
    yeni[2] = ':';
    Iki_Hane_Yaz(&yeni[3], (sure / 60) % 60); // Dakika
    yeni[5] = ':';
    Iki_Hane_Yaz(&yeni[6], sure % 60);        // Saniye

    for (sutun = 0; sutun < SAAT_UZUNLUGU; sutun++) {
        if (yeni[sutun] != Ekrandaki[sutun]) { // Sadece önceki değerden farklıysa yaz
            if (sutun != sonraki_sutun) {      // İmleç zaten doğru yerde değilse oraya git
                LCD_Git(1, sutun);
            }
            LCD_Karakter(yeni[sutun]);         // Yeni rakamı LCD'ye yaz
            Ekrandaki[sutun] = yeni[sutun];    // Hafızadaki ekran kopyasını güncelle
            sonraki_sutun = sutun + 1;         // İmleç otomatik 1 sağa kaydı
        }
    }
}

/* ================== UART ve VERİ ALMA KISMI ================== */

// UART0'ı (PA0=RX, PA1=TX) 9600 baud 8N1 olarak başlatır
void UART_Baslat(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);          // UART0 modülünü aç
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);          // Port A'yı aç
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_UART0)) {}// Hazır olana kadar bekle
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA)) {}

    GPIOPinConfigure(GPIO_PA0_U0RX);                      // PA0'ı UART0 RX yap
    GPIOPinConfigure(GPIO_PA1_U0TX);                      // PA1'i UART0 TX yap
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1); // Pinleri UART tipine al

    // 9600 baud, 8 veri biti, 1 stop biti, parity yok
    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), 9600, UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE);
    UARTEnable(UART0_BASE); // UART0'ı etkinleştir
}

// 16 karakterlik ismi LCD'nin 2. satırına yazar
void LCD_Isim_Yaz(char *isim)
{
    uint8_t i;

    LCD_Git(2, 0);                        // 2. satır 0. sütuna git
    for (i = 0; i < ISIM_UZUNLUGU; i++) { // 16 karakteri sırayla yaz
        LCD_Karakter(isim[i]);
    }
}

// '#' geldikten sonra çalışır; arkasından gelen "HH:MM:SS" bilgisini okur
void Saat_Al(void)
{
    char t[SAAT_UZUNLUGU];
    uint8_t i;
    uint32_t sa, dk, sn;

    for (i = 0; i < SAAT_UZUNLUGU; i++) {
        t[i] = (char)UARTCharGet(UART0_BASE); // 8 karakteri tek tek bekleyip oku
    }

    sa = (t[0] - '0') * 10 + (t[1] - '0');    // Karakterleri sayıya çevir (örn: '1','4' -> 14)
    dk = (t[3] - '0') * 10 + (t[4] - '0');    // t[2] ':' olduğu için atlanır
    sn = (t[6] - '0') * 10 + (t[7] - '0');    // t[5] ':' olduğu için atlanır

    if (sa > 23 || dk > 59 || sn > 59) {      // Geçersiz saat geldiyse işlem yapma
        return;
    }

    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet()-1); // 1 saniyelik sayacı sıfırla
    toplam_saniye = sa * 3600 + dk * 60 + sn;                 // Yeni saati toplam saniye olarak kaydet
    UARTCharPut(UART0_BASE, 'A');                             // PC'ye "saati aldım" onayı ('A') gönder
}

// '*' geldikten sonra çalışır; '\n' gelene kadar ismi okur
void Isim_Al(void)
{
    char isim[ISIM_UZUNLUGU];
    char c;
    uint8_t i = 0;

    while (1) {
        c = (char)UARTCharGet(UART0_BASE); // Sıradaki karakteri bekle ve oku
        if (c == '\n' || c == '\r') {      // Satır sonu geldiyse isim bitti
            break;
        }
        if (i < ISIM_UZUNLUGU) {           // İlk 16 karakteri diziye kaydet, fazlasını at
            isim[i] = c;
            i++;
        }
    }
    while (i < ISIM_UZUNLUGU) {            // İsim 16'dan kısaysa kalan yerleri boşlukla doldur
        isim[i] = ' ';                     // (eski uzun isimden kalan harfler silinsin)
        i++;
    }

    LCD_Isim_Yaz(isim);                    // İsmi LCD'nin 2. satırına yaz
    UARTCharPut(UART0_BASE, 'A');          // PC'ye "ismi aldım" onayı ('A') gönder
}

/* ================== TIMER KESMESİ ve MAIN ================== */

// Timer0 her 1 saniyede bir dolduğunda bu fonksiyon otomatik çağrılır
void timerkesmesifonk(void)
{
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT); // Kesme bayrağını temizle (yoksa sürekli tekrar girer)

    toplam_saniye++;                                // Saati 1 saniye ilerlet
    if (toplam_saniye >= GUNUN_SANIYESI) {          // 23:59:59 -> 00:00:00 dönüşü
        toplam_saniye = 0;
    }
}

int main(void)
{
    uint32_t son_gosterilen = BASLANGIC_SANIYESI; // LCD'ye en son yazılan saniye
    char gelen;

    // Sistem saatini 16 MHz kristal + PLL ile 40 MHz yap
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);           // Port B'yi aç (LCD için)
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {} // Hazır olana kadar bekle
    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA); // LCD pinlerini çıkış yap

    LCD_Baslat();                        // LCD'yi başlat
    LCD_Saati_Guncelle(son_gosterilen);  // İlk saat olan 00:00:00'ı ekrana yaz

    UART_Baslat();                       // Seri portu (UART0) başlat

    // Timer0 kurulumu (her 1 saniyede bir kesme üretecek)
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0)) {}

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);          // Periyodik (tekrarlı) mod
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1); // 40.000.000 - 1 tick = tam 1 saniye
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);           // Eski bayrak varsa temizle
    TimerIntRegister(TIMER0_BASE, TIMER_A, timerkesmesifonk); // Kesme gelince çalışacak fonksiyonu bağla
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);          // Timer0 kesmesini aç
    IntMasterEnable();                                        // Genel kesmeleri aç
    TimerEnable(TIMER0_BASE, TIMER_A);                        // Sayacı başlat

    while (1) { // Sonsuz ana döngü

        // 1) PC'den seri portla veri geldi mi kontrol et
        if (UARTCharsAvail(UART0_BASE)) {
            gelen = (char)UARTCharGet(UART0_BASE); // İlk karakteri oku

            if (gelen == '#') {        // '#' ise arkasından saat geliyor
                Saat_Al();
            } else if (gelen == '*') { // '*' ise arkasından isim geliyor
                Isim_Al();
            }
            // Başka bir karakterse görmezden gel
        }

        // 2) Saniye değiştiyse (Timer artırdıysa veya PC yeni saat gönderdiyse) LCD'yi güncelle
        uint32_t suan = toplam_saniye;

        if (suan != son_gosterilen) {
            LCD_Saati_Guncelle(suan);
            son_gosterilen = suan;
        }
    }
}
