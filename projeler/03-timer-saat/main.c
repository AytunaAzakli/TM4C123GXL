#include <stdbool.h>
#include <stdint.h>
#include "inc/hw_memmap.h"
#include "driverlib/gpio.h"
#include "driverlib/interrupt.h"
#include "driverlib/sysctl.h"
#include "driverlib/timer.h"

#define LCD_PORT GPIO_PORTB_BASE // port b
#define LCD_DATA (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)
#define LCD_RS GPIO_PIN_0
#define LCD_E GPIO_PIN_1

#define BASLANGIC_SANIYESI 86395  // öylesine denemek için 23:59:55 olacak şekilde saniyesini girdim 0 dan başlatıcaz
#define GUNUN_SANIYESI 86400
#define SAAT_UZUNLUGU 8

volatile uint32_t toplam_saniye = BASLANGIC_SANIYESI;
char Ekrandaki[SAAT_UZUNLUGU];

void bekle_ms(uint32_t ms)
{
    SysCtlDelay((SysCtlClockGet() / 3000) * ms);
}

void LCD_Yarim(uint8_t veri)
{
    GPIOPinWrite(LCD_PORT, LCD_DATA, veri & 0xF0);
    bekle_ms(2);
    GPIOPinWrite(LCD_PORT, LCD_E, LCD_E);
    bekle_ms(2);
    GPIOPinWrite(LCD_PORT, LCD_E, 0);
    bekle_ms(2);
}

void LCD_Komut(uint8_t komut)
{
    GPIOPinWrite(LCD_PORT, LCD_RS, 0);
    LCD_Yarim(komut);
    LCD_Yarim(komut << 4);
    bekle_ms(2);
}

void LCD_Karakter(char c)
{
    GPIOPinWrite(LCD_PORT, LCD_RS, LCD_RS);
    LCD_Yarim(c);
    LCD_Yarim(c << 4);
}

void LCD_Temizle(void)
{
    LCD_Komut(0x01);
    bekle_ms(3);
}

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

void LCD_Baslat(void)
{
    GPIOPinWrite(LCD_PORT, LCD_RS | LCD_E | LCD_DATA, 0);
    bekle_ms(50);

    LCD_Yarim(0x30);
    bekle_ms(5);
    LCD_Yarim(0x30);
    bekle_ms(5);
    LCD_Yarim(0x30);
    bekle_ms(5);
    LCD_Yarim(0x20);  // 4 bit moduna gec.
    bekle_ms(5);

    LCD_Komut(0x28);  // 4 bit, iki satir, 5x8 karakter.
    LCD_Komut(0x0C);  // Ekrani ac, imleci gizle.
    LCD_Komut(0x06);  // Yazdikca imleci bir saga al.
    LCD_Temizle();
}

void Iki_Hane_Yaz(char *hedef, uint32_t deger) // char hedef* rakamın yazılacağı ilk hücre adresidir. Fonk bu hücreye ve hemen yanındaki hücreye yazar
{
    hedef[0] = (char)('0' + deger / 10); // değer / 10 tam sayı bölmesiyle onlar basamağını bulur 55%10 = 5 buradaki 5 onlar basamağı 0 birler basamağını 5 yapar ve sonuç 05 olur
    hedef[1] = (char)('0' + deger % 10); // değer % 10 bölümden kalanı alarak birler basamağını bulur 59%10 = 9 '0' + 9 aslında sayısal olarak 9 karakterini çağırmak için yapılan hesaptır
} // bu fonklar kısaca 2 karakteri belleğe hazırlar

void LCD_Saati_Guncelle(uint32_t sure) // yukarda hazırlanan 2 karakteri lcdye gönderme işini bu fonk yapyo
{
    char yeni[SAAT_UZUNLUGU]; // hesaplanan saatin 8 karakterini tutar ve her karaktere dizideki konumuyla eriştiğim için sona \0 koymaya gerek yok
    uint8_t sutun; // döngüde kontrol edilen konum saat ekranın ilk sütunundan başladığı için dizi konumuyla lcd sütunu aynı
    uint8_t sonraki_sutun = SAAT_UZUNLUGU; // LCD nin sonraki yazacağı yeri takip eder. başta 8 verilir döngü yalnızca 0-7 arası gezdiği için ilk değişiklikte imleç mutlaka ayarlanır.

    Iki_Hane_Yaz(&yeni[0], sure / 3600); // &yeni6[0] iki rakamı 0 ve 1 numaralı hücreye yazdırır ( sure/3600 23 saati verir )
    yeni[2] = ':'; //3. sutuna : koydurur
    Iki_Hane_Yaz(&yeni[3], (sure / 60) % 60); // tamamlanmış saatleri ayırıp  kalan dakikayı verir. rakamları 3 ve 4. sutuna yazar
    yeni[5] = ':';
    Iki_Hane_Yaz(&yeni[6], sure % 60); // tamamlanmış dakkadan kalan saniyeyi verir. rakamlar 6 7 ye yazılır

    for (sutun = 0; sutun < SAAT_UZUNLUGU; sutun++) { // 8 sütunu soldan sağa kontrol ettiriyom
        if (yeni[sutun] != Ekrandaki[sutun]) { // yeni karakterle lcdye son yazılan karakteri karşılaştırır aynıysa lcdye bir şey gitmez
            if (sutun != sonraki_sutun) { // imleç doğru yerde mi bakar başka yerdeyse ( bir alt satırı oku)
                LCD_Git(1, sutun); // bu satırdaki kodla birinci satırdaki doğru sütuna gider
            }
            LCD_Karakter(yeni[sutun]); // sadece o karakteri yollar
            Ekrandaki[sutun] = yeni[sutun]; // bellekteki kopyayı lcd ye eşitler bir sonraki saniyede karşılaştırmayı bu karakter üstünden yapar
            sonraki_sutun = sutun + 1; // karakter yazılınca imleci bir sağa kaydırdı bilgisini kaydeder
        }
    }
}

void timerkesmesifonk(void) // süre dolduysa gelir
{
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT); // TF 0 bayrağını temizler mikroda süre dolunca 1 lenen şey bu işte onu temizliyor
                            // TimerA time out interrupt

    toplam_saniye++; // toplam saniye 1 artırır
    if (toplam_saniye == GUNUN_SANIYESI) { // 24 saat olduysa alttakiyle saati komple 0 latır değilse birdaha 1 sn artırır
        toplam_saniye = 0;
    }
}

int main(void)
{
    uint32_t son_gosterilen = BASLANGIC_SANIYESI; // lcd en son yazılmış saati saniye olarak tutar  (Ekrandaki fonksiyonumuz aynı sayıyı karakter olarak tutuyordu)
                                                  // güncelleme lazım mı                               hane değişti mi
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN); // 40mhz

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB); // portb aç
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)){} // port hazır olana kadar bekle
    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA); // çıkışları belirle

    LCD_Baslat(); // lcd başlatıyoz
    LCD_Saati_Guncelle(son_gosterilen); // açılış değerini ekrana yazdırır

    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0); // timer 0 açar
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0)) {} // timer 0 açılmasını bekler

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC); // T0 periyodik moda alır süre dolunca sayaç yeniden yüklenip saymaya devam eder
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1); // sayacı 39.999.999 değerinden başlatıcak şekilde ayarlar. Sıfır sayıma dahil old için 1 periyot 40M çevre yani 40MHz
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT); // başlatmadan önce varsa bayrak dolduyu temizler
    TimerIntRegister(TIMER0_BASE, TIMER_A, timerkesmesifonk); // kesme geldiğinde çalışacak fonk kaydeder. timerkesmesifonk() diye yazılmaz çünkü fonk adresini timerkesmesifonk diye veriyoz
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT); // TimerA süresi dolduğunda kesme üretsin diye yazılır
    IntMasterEnable(); // kesmeleri kabul et demek
    TimerEnable(TIMER0_BASE, TIMER_A); // Timer A başlat. ilk bir saniyelik periyot bu noktadan sonra sayılır

    while (1) { // sürekli çalış
        uint32_t suan = toplam_saniye; // kesmenin güncellediği sayacı 1 kez okur yerel bir değişkene alır. Böylece karşılatırma ve LCD ye yazma aynı zaman değerini kullanır

        if (suan != son_gosterilen) { // farklı sn ye geçti mi kontrolü aynı saniye değilse güncelle aynıysa son gösterilenle şuankini eşitle
            LCD_Saati_Guncelle(suan);
            son_gosterilen = suan;
        }
    }
}
