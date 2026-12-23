# TM4C123GXL | İleri Mikrodenetleyiciler

Bu repoda **EK-TM4C123GXL Tiva C LaunchPad** üzerinde yaptığım beş ödevi ve son iki ödev için SharpDevelop ile hazırladığım C# arayüzlerini bir araya getirdim.

İlk ödevde yazdığım LCD sürücüsünü ikinci ödevde dijital saat için kullandım. 10. haftada saati bilgisayardan ayarlayıp ekrana metin gönderdim. 11. haftada ise kartın dahili sıcaklık sensörünü okuyup ölçümleri hem LCD’de hem de bilgisayarda canlı bir grafikte gösterdim.

## Projeler

| Ödev | CCS projesi | Uygulama | Kayıt |
| --- | --- | --- | --- |
| 1.1 | [LCD ve kayan yazı](projeler/01-lcd-kayan-yazi) | 16×2 LCD’yi 4 bit modunda sürme, metni ortalama ve kaydırma | [GIF](docs/gorseller/01-lcd-kayan-yazi.gif) · [MP4](docs/videolar/odev1.1.mp4) |
| 1.2 | [LED ve butonlar](projeler/02-led-buton) | İki butonla kırmızı LED’in yanma ve sönme sürelerini değiştirme | [GIF](docs/gorseller/02-led-buton.gif) · [MP4](docs/videolar/odev1.2.mp4) |
| 2 | [Timer0A ile dijital saat](projeler/03-timer-saat) | Saniyede bir kesme üretme ve LCD’de yalnızca değişen haneleri yazma | [GIF](docs/gorseller/03-timer-saat.gif) · [MP4](docs/videolar/odev2.mp4) |
| 10. hafta | [UART ile saat ve metin](projeler/04-uart-saat-metin) | [C# arayüzünden](projeler/pc-arayuz-csharp/hafta10odevi) bilgisayarın saatini ve metni karta gönderme | [GIF](docs/gorseller/04-uart-saat-metin.gif) · [MP4](docs/videolar/hafta10.mp4) |
| 11. hafta | [ADC ile sıcaklık ölçümü](projeler/05-adc-sicaklik) | Dahili sensörü okuma ve son 60 ölçümü [C# arayüzünde](projeler/pc-arayuz-csharp/h11) çizme | [GIF](docs/gorseller/05-adc-sicaklik.gif) · [MP4](docs/videolar/hafta11.mp4) |

## Çalışma görüntüleri

| 1.1 · Kayan yazı | 1.2 · LED kontrolü | 2 · Dijital saat |
| :---: | :---: | :---: |
| [![LCD’de sağdan sola kayan AYTUNA yazısı](docs/gorseller/01-lcd-kayan-yazi.gif)](docs/gorseller/01-lcd-kayan-yazi.gif) | [![Kartın butonlarıyla kırmızı LED’in hızını değiştirme](docs/gorseller/02-led-buton.gif)](docs/gorseller/02-led-buton.gif) | [![LCD’nin üst satırında ilerleyen saniyeler](docs/gorseller/03-timer-saat.gif)](docs/gorseller/03-timer-saat.gif) |
| [main.c](projeler/01-lcd-kayan-yazi/main.c) | [main.c](projeler/02-led-buton/main.c) | [main.c](projeler/03-timer-saat/main.c) |

- **Ödev 1.1** — Açılışta adımı ve öğrenci numaramı iki satıra ortaladım. İmleç ve ekran kaydırma denemelerinden sonra alt satırda `AYTUNA` yazısı sağdan sola kayıyor.
- **Ödev 1.2** — LED başlangıçta 500 ms yanıyor ve 500 ms sönük kalıyor. SW1 her iki süreyi 100 ms artırıyor, SW2 ise 100 ms azaltıyor. Her süre 100–2000 ms arasında kalıyor.
- **Ödev 2** — Gece yarısı geçişini görebilmek için saati `23:59:55` değerinden başlattım. Sayaç 86.400 saniyeye ulaştığında sıfırlanıyor. Videoda yeni günün ilk saniyeleri görünüyor.

### 10. hafta · Bilgisayardan saat ve metin gönderme

**İkisini Gönder** düğmesine basınca arayüz önce bilgisayarın saatini, 100 ms sonra metni gönderiyor. Kart saati üst satıra, metni alt satıra yazıyor. İki onay da geldiğinde arayüzde **veri alındı** mesajı çıkıyor.

| [Kart ve LCD · GIF](docs/gorseller/04-uart-saat-metin.gif) | [SharpDevelop · Ekran görüntüsü](docs/gorseller/hafta10.png) |
| :---: | :---: |
| [![LCD’de 23:27:59’dan 23:28:00’a geçiş ve ARDA metni](docs/gorseller/04-uart-saat-metin.gif)](docs/gorseller/04-uart-saat-metin.gif) | [![Saat ve metin gönderme düğmeleriyle seri port arayüzü](docs/gorseller/hafta10.png)](docs/gorseller/hafta10.png) |
| [Kart kodu](projeler/04-uart-saat-metin/main.c) | [Arayüz kodu](projeler/pc-arayuz-csharp/hafta10odevi/hafta10odevi/MainForm.cs) |

### 11. hafta · Dahili sıcaklık sensörü ve canlı grafik

`ADC0` her ölçümde 64 örneğin ortalamasını donanımda alıyor. Kart saniyede bir ham ADC değerini bilgisayara gönderiyor. LCD’nin üst satırında saat ve sıcaklık, alt satırında metin ve dört haneli ADC değeri yer alıyor.

| [Kart ve LCD · GIF](docs/gorseller/05-adc-sicaklik.gif) | [SharpDevelop · Ekran görüntüsü](docs/gorseller/hafta11.png) |
| :---: | :---: |
| [![LCD’de saat, sıcaklık, metin ve ADC değeri](docs/gorseller/05-adc-sicaklik.gif)](docs/gorseller/05-adc-sicaklik.gif) | [![C# arayüzünde ADC değeri 2133, sıcaklık 18,6 °C ve canlı grafik](docs/gorseller/hafta11.png)](docs/gorseller/hafta11.png) |
| [Kart kodu](projeler/05-adc-sicaklik/main.c) | [Arayüz kodu](projeler/pc-arayuz-csharp/h11/h11/MainForm.cs) |

Ekran görüntüsündeki `2133` okuması, `T (°C) = 147,5 − (75 × 3,3 × ADC) / 4096` hesabıyla **18,6 °C** veriyor. Bu değer mikrodenetleyicinin dahili sensörüne ait.

## Donanım bağlantıları

| Birim | TM4C123GH6PM | İşlev |
| --- | --- | --- |
| Kırmızı LED | `PF1` | Kart üzerindeki RGB LED’in kırmızı kanalı |
| SW1 / SW2 | `PF4` / `PF0` | Dahili pull-up ile buton okuma. Kod önce PF0 kilidini açıyor. |
| LCD kontrol | `PB0` / `PB1` | Sırasıyla RS ve E |
| LCD veri | `PB4`–`PB7` | Sırasıyla D4–D7 |
| UART0 | `PA0` / `PA1` | Kartın RX ve TX hatları |
| Dahili sensör | `ADC0` · SS3 · `ADC_CTL_TS` | Harici analog giriş gerekmiyor. |

## Seri haberleşme

İki uygulama da **9600 baud, 8 veri biti, parite yok, 1 durdurma biti (8N1)** kullanıyor.

| Yön | Örnek | Anlamı |
| --- | --- | --- |
| Bilgisayar → kart | `#21:41:58` | Saati ayarla. Saatten sonra satır sonu gönderilmez. |
| Bilgisayar → kart | `*ARDA\n` | Alt satıra metin yaz. 10. haftada 16, 11. haftada 12 karakter görünür. |
| Kart → bilgisayar | `A` | Saat veya metin alındı. Her işlem için ayrı onay döner. |
| Kart → bilgisayar | `D2133\n` | 11. haftada dört haneli ADC ölçümü. |

`\n` tek bir satır sonu karakterini (LF) gösteriyor. [C# arayüzlerinin kullanımına ve örnek veri akışına git](projeler/pc-arayuz-csharp/README.md).

## Derleme ve çalıştırma

1. **Code Composer Studio 12** içinde **File → Import → CCS Projects** menüsünden [projeler](projeler) klasörünü seç. CCS projeleri sırasıyla `odev1.1`, `odev1.2`, `odev.2`, `h10odev` ve `hafta11` adlarıyla görünür.
2. Projeler **TI ARM 20.2.7.LTS** derleyicisini ve **TivaWare 2.2.0.295** kütüphanesini kullanıyor. TivaWare farklı bir dizindeyse `C:\ti\TivaWare_C_Series-2.2.0.295` yolunu derleyicinin başlık dosyası ayarlarında ve bağlayıcının `driverlib\ccs\Debug\driverlib.lib` yolunda güncelle.
3. Kartı USB üzerinden bağla. Seçtiğin projeyi **Build Project** ile derle, **Debug** ile karta yükle ve **Resume** ile başlat.
4. Son iki ödev için ilgili SharpDevelop çözümünü açıp çalıştır. Kartın COM numarasını gir, hızı `9600` olarak ayarla ve **PORTU AC** düğmesine bas. Ekran görüntülerindeki `COM5` bilgisayara göre değişebilir.
