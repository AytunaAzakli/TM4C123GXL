using System;
using System.Collections.Generic;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Windows.Forms;

namespace h11
{
	public partial class MainForm : Form
	{
		int beklenenOnay = 0; // Mikrodenetleyiciden beklenen 'A' onay sayısı
		int alinanOnay = 0;   // Şu ana kadar alınan 'A' onay sayısı
		
		// ADC paketi ("D2050\n") ayrıştırma değişkenleri
		bool adcOkunuyor = false;
		string adcTampon = "";
		
		// Kodla otomatik eklenecek ADC, Sıcaklık ve Grafik bileşenleri
		TextBox textBoxAdc;
		TextBox textBoxSicaklik;
		PictureBox pictureBoxGrafik;
		List<double> sicaklikGecmisi = new List<double>();
		const int MAX_NOKTA = 60; // Grafikte son 60 saniyeyi göster
		
		public MainForm()
		{
			InitializeComponent();
			AdcVeGrafikArayuzunuOlustur();
			this.FormClosing += new FormClosingEventHandler(MainFormClosing);
		}
		
		// Mevcut tasarımın altına ADC kutusu, Sıcaklık kutusu ve Canlı Grafik ekler
		void AdcVeGrafikArayuzunuOlustur()
		{
			int altSinir = 0;
			foreach (Control c in this.Controls) {
				if (c.Bottom > altSinir) {
					altSinir = c.Bottom;
				}
			}
			
			int ustY = altSinir + 20;
			
			Label lblAdc = new Label();
			lblAdc.Text = "ADC (4 Hane):";
			lblAdc.AutoSize = true;
			lblAdc.Font = new Font("Segoe UI", 10F, FontStyle.Bold);
			lblAdc.Location = new Point(25, ustY + 3);
			this.Controls.Add(lblAdc);
			
			textBoxAdc = new TextBox();
			textBoxAdc.ReadOnly = true;
			textBoxAdc.Text = "0000";
			textBoxAdc.TextAlign = HorizontalAlignment.Center;
			textBoxAdc.Font = new Font("Consolas", 12F, FontStyle.Bold);
			textBoxAdc.Location = new Point(140, ustY);
			textBoxAdc.Size = new Size(90, 28);
			this.Controls.Add(textBoxAdc);
			
			Label lblSicaklik = new Label();
			lblSicaklik.Text = "Sıcaklık:";
			lblSicaklik.AutoSize = true;
			lblSicaklik.Font = new Font("Segoe UI", 10F, FontStyle.Bold);
			lblSicaklik.Location = new Point(255, ustY + 3);
			this.Controls.Add(lblSicaklik);
			
			textBoxSicaklik = new TextBox();
			textBoxSicaklik.ReadOnly = true;
			textBoxSicaklik.Text = "0.0 °C";
			textBoxSicaklik.TextAlign = HorizontalAlignment.Center;
			textBoxSicaklik.Font = new Font("Consolas", 12F, FontStyle.Bold);
			textBoxSicaklik.Location = new Point(330, ustY);
			textBoxSicaklik.Size = new Size(105, 28);
			this.Controls.Add(textBoxSicaklik);
			
			pictureBoxGrafik = new PictureBox();
			pictureBoxGrafik.Location = new Point(25, ustY + 40);
			pictureBoxGrafik.Size = new Size(Math.Max(520, this.ClientSize.Width - 50), 170);
			pictureBoxGrafik.BorderStyle = BorderStyle.FixedSingle;
			pictureBoxGrafik.BackColor = Color.White;
			pictureBoxGrafik.Paint += new PaintEventHandler(PictureBoxGrafikPaint);
			this.Controls.Add(pictureBoxGrafik);
			
			int yeniGenislik = Math.Max(this.ClientSize.Width, pictureBoxGrafik.Right + 25);
			int yeniYukseklik = pictureBoxGrafik.Bottom + 20;
			this.ClientSize = new Size(yeniGenislik, yeniYukseklik);
		}
		
		// Form kapatılırken açık kalan seri portu güvenle kapatır
		void MainFormClosing(object sender, FormClosingEventArgs e)
		{
			try {
				if (serialPort1.IsOpen) {
					serialPort1.Close();
				}
			} catch {
			}
		}
		
		// Her gönder butonuna basıldığında önceki sonucu temizleyip yeni kontrol başlatır
		void OnayKontrolunuSifirla(int onaySayisi)
		{
			textBoxGelenVeri.Text = "";
			textBoxGelenVeri.Refresh();
			alinanOnay = 0;
			beklenenOnay = onaySayisi;
			if (serialPort1.IsOpen) {
				serialPort1.DiscardInBuffer();
			}
		}
		
		// "PORTU AC" butonuna basılınca çalışır
		void ButtonPortAcClick(object sender, EventArgs e)
		{
			try {
				if (serialPort1.IsOpen != true) {
					serialPort1.PortName = textBoxComNo.Text.Trim();
					serialPort1.BaudRate = Convert.ToInt32(textBoxBaudrate.Text.Trim());
					serialPort1.Open();
				}
			} catch (Exception ex) {
				MessageBox.Show("Port açılamadı: " + ex.Message, "Hata", MessageBoxButtons.OK, MessageBoxIcon.Warning);
			}
		}
		
		// "PORTU KAPAT" butonuna basılınca çalışır
		void ButtonPortCloseClick(object sender, EventArgs e)
		{
			if (serialPort1.IsOpen == true) {
				serialPort1.Close();
			}
			beklenenOnay = 0;
			alinanOnay = 0;
			adcOkunuyor = false;
			adcTampon = "";
		}
		
		// "Gönder" (isim/metin gönder) butonuna basılınca çalışır
		void ButtonSeridenGonderClick(object sender, EventArgs e)
		{
			OnayKontrolunuSifirla(1);
			if (!serialPort1.IsOpen) {
				return;
			}
			serialPort1.Write("*" + textBoxGidecekVeri.Text + "\n");
		}
		
		// Mikrodenetleyiciden veri geldikçe arka planda çalışır
		void SerialPort1DataReceived(object sender, System.IO.Ports.SerialDataReceivedEventArgs e)
		{
			try {
				if (!serialPort1.IsOpen || this.IsDisposed || !this.IsHandleCreated) {
					return;
				}
				string gelen = serialPort1.ReadExisting();
				if (!string.IsNullOrEmpty(gelen)) {
					this.BeginInvoke(new Action<string>(VeriGeldi), gelen);
				}
			} catch {
				// Port kapatılırken gelebilecek anlık hataları yoksay
			}
		}
		
		// Ana arayüz thread'inde hem 'A' onaylarını hem de "Dxxxx\n" ADC paketlerini işler
		void VeriGeldi(string veri)
		{
			foreach (char c in veri) {
				if (c == 'A') {
					alinanOnay++;
					if (beklenenOnay > 0 && alinanOnay >= beklenenOnay) {
						textBoxGelenVeri.Text = "veri alındı";
					}
				} else if (c == 'D') {
					adcOkunuyor = true;
					adcTampon = "";
				} else if (adcOkunuyor) {
					if (c == '\n' || c == '\r') {
						if (adcTampon.Length == 4) {
							AdcVerisiniIsle(adcTampon);
						}
						adcOkunuyor = false;
					} else if (char.IsDigit(c) && adcTampon.Length < 4) {
						adcTampon += c;
					} else {
						adcOkunuyor = false;
					}
				}
			}
		}
		
		// Gelen 4 basamaklı ADC değerini ekrana yazar, dahili sensör sıcaklığını hesaplar ve grafiği yeniler
		void AdcVerisiniIsle(string adcMetin)
		{
			int adcDegeri;
			if (!int.TryParse(adcMetin, out adcDegeri)) {
				return;
			}
			
			// 4 basamaklı gösterim (örn: 2050)
			textBoxAdc.Text = adcDegeri.ToString("0000");
			
			// Tiva C dahili sıcaklık sensörü (ADC_CTL_TS) resmi TI formülü
			double sicaklik = 147.5 - ((75.0 * 3.3 * adcDegeri) / 4096.0);
			
			textBoxSicaklik.Text = string.Format("{0:0.0} °C", sicaklik);
			
			sicaklikGecmisi.Add(sicaklik);
			if (sicaklikGecmisi.Count > MAX_NOKTA) {
				sicaklikGecmisi.RemoveAt(0);
			}
			pictureBoxGrafik.Invalidate();
		}
		
		// Canlı sıcaklık grafiğini çizer
		void PictureBoxGrafikPaint(object sender, PaintEventArgs e)
		{
			Graphics g = e.Graphics;
			g.SmoothingMode = SmoothingMode.AntiAlias;
			
			int genislik = pictureBoxGrafik.ClientSize.Width;
			int yukseklik = pictureBoxGrafik.ClientSize.Height;
			
			int solBosluk = 45;
			int sagBosluk = 15;
			int ustBosluk = 24;
			int altBosluk = 20;
			
			int grafikGenislik = genislik - solBosluk - sagBosluk;
			int grafikYukseklik = yukseklik - ustBosluk - altBosluk;
			
			// Maksimum eksen (varsayılan 50 °C, sıcaklık 45 °C'yi geçerse otomatik büyür)
			double maxSicaklik = 50.0;
			for (int i = 0; i < sicaklikGecmisi.Count; i++) {
				if (sicaklikGecmisi[i] > maxSicaklik - 5.0) {
					maxSicaklik = Math.Ceiling(sicaklikGecmisi[i] / 10.0) * 10.0 + 10.0;
				}
			}
			
			using (Font baslikFont = new Font("Segoe UI", 9F, FontStyle.Bold))
			using (Font eksenFont = new Font("Segoe UI", 8F))
			using (Pen izgaraKalemi = new Pen(Color.FromArgb(230, 230, 230)))
			using (Pen eksenKalemi = new Pen(Color.Gray))
			using (Pen cizgiKalemi = new Pen(Color.Crimson, 2F))
			using (Brush yaziFircasi = new SolidBrush(Color.DimGray))
			using (Brush noktaFircasi = new SolidBrush(Color.Crimson))
			{
				g.DrawString("Canlı Sıcaklık Grafiği - Dahili Sensör (°C)", baslikFont, Brushes.Black, solBosluk, 4);
				
				// Yatay ızgara çizgileri ve Y ekseni değerleri
				for (int k = 0; k <= 5; k++) {
					double deger = (maxSicaklik * k) / 5.0;
					float y = ustBosluk + grafikYukseklik - (float)((deger / maxSicaklik) * grafikYukseklik);
					g.DrawLine(izgaraKalemi, solBosluk, y, solBosluk + grafikGenislik, y);
					g.DrawString(string.Format("{0:0}°", deger), eksenFont, yaziFircasi, 6, y - 7);
				}
				
				// Eksen çerçevesi
				g.DrawLine(eksenKalemi, solBosluk, ustBosluk, solBosluk, ustBosluk + grafikYukseklik);
				g.DrawLine(eksenKalemi, solBosluk, ustBosluk + grafikYukseklik, solBosluk + grafikGenislik, ustBosluk + grafikYukseklik);
				
				if (sicaklikGecmisi.Count == 0) {
					g.DrawString("Port açıldığında veri bekleniyor...", eksenFont, yaziFircasi, solBosluk + 10, ustBosluk + grafikYukseklik / 2 - 8);
					return;
				}
				
				// Veri noktalarını çiz
				float adimX = (float)grafikGenislik / (MAX_NOKTA - 1);
				PointF[] noktalar = new PointF[sicaklikGecmisi.Count];
				
				for (int i = 0; i < sicaklikGecmisi.Count; i++) {
					double sicaklik = sicaklikGecmisi[i];
					if (sicaklik < 0) sicaklik = 0;
					if (sicaklik > maxSicaklik) sicaklik = maxSicaklik;
					
					float x = solBosluk + (i * adimX);
					float y = ustBosluk + grafikYukseklik - (float)((sicaklik / maxSicaklik) * grafikYukseklik);
					noktalar[i] = new PointF(x, y);
				}
				
				if (noktalar.Length >= 2) {
					g.DrawLines(cizgiKalemi, noktalar);
				}
				
				// Son ölçülen noktayı vurgula
				PointF sonNokta = noktalar[noktalar.Length - 1];
				g.FillEllipse(noktaFircasi, sonNokta.X - 3, sonNokta.Y - 3, 6, 6);
			}
		}
		
		// "Saati Gönder" butonuna basılınca çalışır
		void ButtonSaatgonderClick(object sender, EventArgs e)
		{
			OnayKontrolunuSifirla(1);
			if (!serialPort1.IsOpen) {
				return;
			}
			textBoxSaat.Text = DateTime.Now.ToString("HH:mm:ss");
			serialPort1.Write("#" + textBoxSaat.Text);
		}
		
		// "İkisini Gönder" (hem saat hem isim) butonuna basılınca çalışır
		void ButtonIkisiniGonderClick(object sender, EventArgs e)
		{
			OnayKontrolunuSifirla(2);
			if (!serialPort1.IsOpen) {
				return;
			}
			textBoxSaat.Text = DateTime.Now.ToString("HH:mm:ss");
			serialPort1.Write("#" + textBoxSaat.Text);
			System.Threading.Thread.Sleep(100);
			serialPort1.Write("*" + textBoxGidecekVeri.Text + "\n");
		}
	}
}
