using System;
using System.Collections.Generic;
using System.Drawing;
using System.Windows.Forms;

namespace hafta10odevi
{
	public partial class MainForm : Form
	{
		int beklenenOnay = 0; // Mikrodenetleyiciden beklenen onay sayısı
		int alinanOnay = 0;   // Şu ana kadar alınan onay sayısı
		
		public MainForm()
		{
			InitializeComponent();
			this.FormClosing += new FormClosingEventHandler(MainFormClosing);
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
		
		// Mikrodenetleyiciden onay ('A' veya "OK") gelince Gelen Veri kutusuna "veri alındı" yazar
		void VeriGeldi(string veri)
		{
			foreach (char c in veri) {
				if (c == 'A' || c == 'K') {
					alinanOnay++;
					if (beklenenOnay > 0 && alinanOnay >= beklenenOnay) {
						textBoxGelenVeri.Text = "veri alındı";
					}
				}
			}
		}
	}
}
