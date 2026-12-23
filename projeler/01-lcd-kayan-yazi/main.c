#include <stdint.h>             // uint8_t ve uint32_t için
#include <stdbool.h>            // bool, true ve false için
#include "inc/hw_memmap.h"      // portların base adresleri için
#include "driverlib/sysctl.h"   // saat ayarı, portu açma ve bekleme işlemleri için
#include "driverlib/gpio.h"     // Pinleri çıkış yapabilmek ve pinlere değer yazabilmek için

#define LCD_PORT GPIO_PORTB_BASE // port B kullancaz
#define LCD_RS   GPIO_PIN_0      // RS=0 komut, RS=1 karakter
#define LCD_E    GPIO_PIN_1      // E den darbe verip veri aldırıyoruz
#define LCD_DATA (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

#define AD_SOYAD "AYTUNA AZAKLI"
#define NUMARA   "B230100075"

void bekle_ms(uint32_t ms)
{
    SysCtlDelay((SysCtlClockGet() / 3000) * ms); // her tur 3 çevrim 1ms için x/3000 gibi bir mantık
}

void LCD_Yarim(uint8_t veri) // bir baytın yalnızca üst dört bitini gönderiyorum
{
    GPIOPinWrite(LCD_PORT, LCD_DATA, veri & 0xF0); // hep üst 4 bit alır
    bekle_ms(2);
    GPIOPinWrite(LCD_PORT, LCD_E, LCD_E); // darbe başla
    bekle_ms(2);
    GPIOPinWrite(LCD_PORT, LCD_E, 0); // darbe biter düşen kenarla veriyi alır
    bekle_ms(2);
}

void LCD_Komut(uint8_t komut)
{
    GPIOPinWrite(LCD_PORT, LCD_RS, 0);  // RS komut dendi
    LCD_Yarim(komut);                   // üst bit yollandı
    LCD_Yarim(komut << 4);              // alt dört biti sola kaydırıp üst bit yaptık ve tekrar üst bit yollamış olduk
    bekle_ms(2);                        // RW toprağa bağlı olduğundan işlem bitti mi emin olmak için bekleme
    // bu bekleme doğrudan gönderilen temizleme ve başa dönme komutları için de yeterli süre bırakır
}

void LCD_Karakter(char c)
{
    GPIOPinWrite(LCD_PORT, LCD_RS, LCD_RS); // RS karakter verisi
    LCD_Yarim(c);                  // üst 4 bit
    LCD_Yarim(c << 4);             // alt 4 bit yollandı
}

void LCD_Temizle(void)
{
    LCD_Komut(0x01); // ekranı siler, yazma konumunu başa alır ve ekran kaymasını sıfırlar
    bekle_ms(3);     // komuttaki beklemeye ek bekleme ekranın temizlemesini bekler
}

void LCD_Git(uint8_t satir, uint8_t sutun)
{
    if ((sutun > 15) || ((satir != 1) && (satir != 2))) // Satır 1-2, görünen sütun 0-15 değilse geri dönder
    {
        return;
    }
    if (satir == 1) // satir 1 ise 1.satır başlangıç adresi 0x80 e gel kaçıncı sütundan başlıycak ekle
    {
        LCD_Komut(0x80 + sutun);
    }
    else
    {
        LCD_Komut(0xC0 + sutun); // satir 1 değil ise 2.satır başlangıç adresi 0xC0 a gel kaçıncı sütundan başlıycak ekle
    }
}

void LCD_Yazi(const char *s) // s metni gösteriyor, const sayesinde metnin içeriğini değiştirmiyorum
{
    while (*s != '\0')       // metnin sonuna gelene kadar devam et
    {
        LCD_Karakter(*s);    // işaretçinin gösterdiği karakteri yaz
        s++;                 // sıradaki karakter adresine geç
    }
}

void LCD_Baslat(void)
{
    GPIOPinWrite(LCD_PORT, LCD_RS | LCD_E | LCD_DATA, 0); // çıkışlar 0 lanır
    bekle_ms(50);            // LCD hazırlansın diye bekle

    LCD_Yarim(0x30);
    bekle_ms(5);
    LCD_Yarim(0x30);
    bekle_ms(5);
    LCD_Yarim(0x30);         // tek anladığım 3. tekrarda LCD'yi senkronize etmiş oluyo olmamız
    bekle_ms(5);

    LCD_Yarim(0x20);         // 4 bite geçti
    bekle_ms(5);
    LCD_Komut(0x28);         // 4-bit veri, iki satır ve 5x8 noktalı karakterler
    LCD_Komut(0x0C);         // ekran açık, imleç ve imlecin yanıp sönmesi kapalı
    LCD_Komut(0x06);         // yazdıkça adres ilerlesin, ekran kendiliğinden kaymasın
    LCD_Temizle();           // yazıdan önce ekran temizleme
}

void LCD_Ortala(uint8_t satir, const char *s)
{
    uint32_t uzunluk = 0;
    uint32_t i;          // yazılacak karakterleri sırayla takip edecek sayaç

    while (s[uzunluk] != '\0') // metnin sonuna gelmediyse saymaya devam
    {
        uzunluk++;
    }

    if (uzunluk > 16) // bir satırda yalnızca 16 hücre var
    {
        uzunluk = 16; // daha uzun metinse ilk 16 karakterini göster
    }
    LCD_Git(satir, 0);         // seçilen satırın başına git
    LCD_Yazi("                "); // 16 boşlukla önceki yazıyı temizle
    LCD_Git(satir, (uint8_t)((16 - uzunluk) / 2)); // kalan boşluğun yarısını solda bırakır

    for (i = 0; i < uzunluk; i++) // 0. karakterden seçilen metnin uzunluğuna kadar yazdırıyoruz
    {
        LCD_Karakter(s[i]);      // metnin i numaralı karaterini yazdırıyoruz
    }
}

void LCD_KayanYazi(const char *s) // bu fonksiyon metni bir kez geçirir. tekrarını main yaptırıyor
{
    int uzunluk = 0;              // kayan metnin uzunluğunu saymak için
    int konum;                    // ilk harf konumu
    int sutun;                    // bildiğimiz sütun
    int indeks;                   // o sütuna metnin hangi karakterinin geldiğini tutacak

    while (s[uzunluk] != '\0') // sona gelene kadar karakter saydırır
    {
        uzunluk++;
    }

    for (konum = 16; konum >= -uzunluk; konum--) // sağdaki görünmeyen konumdan başlayıp sola gelir
    {
        LCD_Git(2, 0); // yazıya ikinci satırın başından başla
        for (sutun = 0; sutun < 16; sutun++) // her seferinde 16 hücrenin tamamını yeniler
        {
            indeks = sutun - konum; // örneğin konum=15, sütun=15 ise metnin 0. karakteri görünür
            if ((indeks >= 0) && (indeks < uzunluk)) // indeks metnin içinde mi?
            {
                LCD_Karakter(s[indeks]); // indekse denk gelen harfi yaz
            }
            else
            {
                LCD_Karakter(' '); // denk gelen yoksa boşluk yaz
            }
        }
        bekle_ms(150); // gözle takip için bekleme
    }
    // son turda bütün yazı soldan çıkmış olur
}

int main(void)
{
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN); // sınır 80 Mhz çıkış
    // 16 MHz kristali ve PLL'yi kullanıp bölücüyle sistem saatini 40 MHz ayarlar
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB); // B port saatini açar
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {} // hazır olana kadar bekler
    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA); // LCD ye veri göndermek için çıkış yap

    LCD_Baslat();               // önce LCD'yi komut almaya ve yazı göstermeye hazırladım
    LCD_Ortala(1, AD_SOYAD);    // adımın uzunluğuna göre birinci satırda ortalansın diye
    LCD_Ortala(2, NUMARA);      // üstteki ama numara için
    bekle_ms(3000);             // ad ve numara gözüktükten sonra 3 saniye beklettiriyorum
    LCD_Temizle();              // 3 saniye sonu ekran temizlet

    LCD_Git(2, 0);              // imleç göstermek için en baştan bi satır seçtim
    LCD_Komut(0x0E);            // imleç açık ekran açık
    bekle_ms(500);              // yarım saniye göster
    LCD_Komut(0x0C);            // Sonra imleci kapat
    bekle_ms(500);
    LCD_Komut(0x0E);            // imleç açma kapanma gibi gözüksün diye 2 kez yazdım
    bekle_ms(500);
    LCD_Komut(0x0C);

    LCD_Git(2, 7);              // kaydırma komutlarını göstermek için ortaya bir A koyuyorum bir sol bir sağ yapcak sonra kayma olcak
    LCD_Karakter('A');
    bekle_ms(500);
    LCD_Komut(0x18);            // ekranı bir hücre sola kaydırıyorum
    bekle_ms(500);
    LCD_Komut(0x1C);            // bir hücre sağa kaydırıp eski konumuna getiriyorum
    bekle_ms(500);
    LCD_Temizle();              // A yı silip kayan yazıya geçiriyorum

    while (1)                   // program durana kadar tekrar ettirir sonsuz döngü kısaca
    {
        LCD_KayanYazi("AYTUNA"); // kayan metni buradan değiştirilir türkçe harf kullanılmaz
    }
}
