# C# seri port arayüzleri

Her iki uygulama da SharpDevelop 4.4 ile hazırlanmış birer Windows Forms projesidir. Hedef sürüm **.NET Framework 4.0 Client Profile**.

| Ödev | Kart projesi | Açılacak çözüm | Form kodu |
| --- | --- | --- | --- |
| 10. hafta | [h10odev](../04-uart-saat-metin) | [hafta10odevi.sln](hafta10odevi/hafta10odevi.sln) | [MainForm.cs](hafta10odevi/hafta10odevi/MainForm.cs) |
| 11. hafta | [hafta11](../05-adc-sicaklik) | [h11.sln](h11/h11.sln) | [MainForm.cs](h11/h11/MainForm.cs) |

## Kullanım

1. İlgili CCS projesini karta yükle ve çalıştır. Windows Aygıt Yöneticisi’nde **Bağlantı Noktaları (COM ve LPT)** altında kartın portunu bul.
2. SharpDevelop’da tablodaki çözümü aç ve **F5** ile başlat. **comno** kutusuna port adını, **Baudrate** kutusuna `9600` yaz. **PORTU AC** düğmesine bas.
3. **Giden Veri** alanına örneğin `ARDA` yaz. **Gönder** yalnızca metni, **Saati Gönder** bilgisayarın o anki saatini gönderir. **İkisini Gönder** her iki işlemi sırayla yapar.
4. Onay geldikten sonra **Gelen Veri** alanında **veri alındı** mesajını kontrol et. 11. haftada ölçümler port açılınca otomatik gelir.
5. Diğer uygulamaya geçmeden önce **PORTU KAPAT** düğmesiyle bağlantıyı sonlandır. İki uygulama aynı COM portunu eş zamanlı kullanamaz.

## Örnek veri akışı

Aşağıdaki örnekte önce saat ve metin gönderiliyor. Son satır yalnızca 11. hafta uygulamasında gelir.

```text
PC    → Kart    #21:41:58
Kart  → PC      A
PC    → Kart    *ARDA GULER\n
Kart  → PC      A
Kart  → PC      D2133\n
```

Arayüz, paketlerin başındaki `#` ve `*` karakterlerini ve metnin sonundaki LF karakterini kendisi ekler. Metin kutusuna yalnızca ekranda görmek istediğin yazıyı gir.

11. hafta uygulamasında `VeriGeldi` fonksiyonu, seri porttan parçalar hâlinde gelen rakamları biriktirir. Dört rakam ve satır sonu geldiğinde `AdcVerisiniIsle` sıcaklığı hesaplar. Grafik son 60 ölçümü tutar ve en yeni noktayı kırmızıyla işaretler.

[10. hafta ekran görüntüsü](../../docs/gorseller/hafta10.png) · [11. hafta ekran görüntüsü](../../docs/gorseller/hafta11.png) · [Ana sayfaya dön](../../README.md)
