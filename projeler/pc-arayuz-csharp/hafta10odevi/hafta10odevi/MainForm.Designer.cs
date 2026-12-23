namespace hafta10odevi
{
	partial class MainForm
	{
		private System.ComponentModel.IContainer components = null;

		protected override void Dispose(bool disposing)
		{
			if (disposing) {
				if (components != null) {
					components.Dispose();
				}
			}
			base.Dispose(disposing);
		}

		private void InitializeComponent()
		{
			this.components = new System.ComponentModel.Container();
			this.serialPort1 = new System.IO.Ports.SerialPort(this.components);
			this.label1 = new System.Windows.Forms.Label();
			this.label2 = new System.Windows.Forms.Label();
			this.label3 = new System.Windows.Forms.Label();
			this.label4 = new System.Windows.Forms.Label();
			this.label5 = new System.Windows.Forms.Label();
			this.textBoxComNo = new System.Windows.Forms.TextBox();
			this.textBoxBaudrate = new System.Windows.Forms.TextBox();
			this.textBoxGidecekVeri = new System.Windows.Forms.TextBox();
			this.textBoxGelenVeri = new System.Windows.Forms.TextBox();
			this.textBoxSaat = new System.Windows.Forms.TextBox();
			this.buttonPortAc = new System.Windows.Forms.Button();
			this.buttonPortClose = new System.Windows.Forms.Button();
			this.buttonSeridenGonder = new System.Windows.Forms.Button();
			this.buttonSaatgonder = new System.Windows.Forms.Button();
			this.buttonIkisiniGonder = new System.Windows.Forms.Button();
			this.SuspendLayout();
			//
			// serialPort1
			//
			this.serialPort1.DataReceived += new System.IO.Ports.SerialDataReceivedEventHandler(this.SerialPort1DataReceived);
			//
			// label1
			//
			this.label1.Font = new System.Drawing.Font("Microsoft Sans Serif", 14F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(162)));
			this.label1.Location = new System.Drawing.Point(50, 45);
			this.label1.Name = "label1";
			this.label1.Size = new System.Drawing.Size(110, 28);
			this.label1.TabIndex = 0;
			this.label1.Text = "comno";
			//
			// label2
			//
			this.label2.Font = new System.Drawing.Font("Microsoft Sans Serif", 14F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(162)));
			this.label2.Location = new System.Drawing.Point(35, 115);
			this.label2.Name = "label2";
			this.label2.Size = new System.Drawing.Size(125, 28);
			this.label2.TabIndex = 1;
			this.label2.Text = "Baudrate";
			//
			// label3
			//
			this.label3.Font = new System.Drawing.Font("Microsoft Sans Serif", 14F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(162)));
			this.label3.Location = new System.Drawing.Point(35, 210);
			this.label3.Name = "label3";
			this.label3.Size = new System.Drawing.Size(125, 28);
			this.label3.TabIndex = 2;
			this.label3.Text = "Giden Veri";
			//
			// label4
			//
			this.label4.Font = new System.Drawing.Font("Microsoft Sans Serif", 14F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(162)));
			this.label4.Location = new System.Drawing.Point(35, 275);
			this.label4.Name = "label4";
			this.label4.Size = new System.Drawing.Size(125, 28);
			this.label4.TabIndex = 3;
			this.label4.Text = "Gelen Veri";
			//
			// label5
			//
			this.label5.Font = new System.Drawing.Font("Microsoft Sans Serif", 14F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(162)));
			this.label5.Location = new System.Drawing.Point(35, 340);
			this.label5.Name = "label5";
			this.label5.Size = new System.Drawing.Size(125, 28);
			this.label5.TabIndex = 4;
			this.label5.Text = "SAAT";
			//
			// textBoxComNo
			//
			this.textBoxComNo.Font = new System.Drawing.Font("Microsoft Sans Serif", 14F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(162)));
			this.textBoxComNo.Location = new System.Drawing.Point(175, 42);
			this.textBoxComNo.Name = "textBoxComNo";
			this.textBoxComNo.Size = new System.Drawing.Size(165, 29);
			this.textBoxComNo.TabIndex = 5;
			this.textBoxComNo.Text = "COM5";
			//
			// textBoxBaudrate
			//
			this.textBoxBaudrate.Font = new System.Drawing.Font("Microsoft Sans Serif", 14F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(162)));
			this.textBoxBaudrate.Location = new System.Drawing.Point(175, 112);
			this.textBoxBaudrate.Name = "textBoxBaudrate";
			this.textBoxBaudrate.Size = new System.Drawing.Size(165, 29);
			this.textBoxBaudrate.TabIndex = 6;
			this.textBoxBaudrate.Text = "9600";
			//
			// textBoxGidecekVeri
			//
			this.textBoxGidecekVeri.Font = new System.Drawing.Font("Microsoft Sans Serif", 14F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(162)));
			this.textBoxGidecekVeri.Location = new System.Drawing.Point(175, 207);
			this.textBoxGidecekVeri.Name = "textBoxGidecekVeri";
			this.textBoxGidecekVeri.Size = new System.Drawing.Size(165, 29);
			this.textBoxGidecekVeri.TabIndex = 7;
			//
			// textBoxGelenVeri
			//
			this.textBoxGelenVeri.Font = new System.Drawing.Font("Microsoft Sans Serif", 14F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(162)));
			this.textBoxGelenVeri.Location = new System.Drawing.Point(175, 272);
			this.textBoxGelenVeri.Name = "textBoxGelenVeri";
			this.textBoxGelenVeri.Size = new System.Drawing.Size(165, 29);
			this.textBoxGelenVeri.TabIndex = 8;
			//
			// textBoxSaat
			//
			this.textBoxSaat.Font = new System.Drawing.Font("Microsoft Sans Serif", 14F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(162)));
			this.textBoxSaat.Location = new System.Drawing.Point(175, 337);
			this.textBoxSaat.Name = "textBoxSaat";
			this.textBoxSaat.Size = new System.Drawing.Size(165, 29);
			this.textBoxSaat.TabIndex = 9;
			this.textBoxSaat.Text = "12:23:56";
			//
			// buttonPortAc
			//
			this.buttonPortAc.Font = new System.Drawing.Font("Microsoft Sans Serif", 14F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(162)));
			this.buttonPortAc.Location = new System.Drawing.Point(375, 25);
			this.buttonPortAc.Name = "buttonPortAc";
			this.buttonPortAc.Size = new System.Drawing.Size(135, 65);
			this.buttonPortAc.TabIndex = 10;
			this.buttonPortAc.Text = "PORTU AC";
			this.buttonPortAc.UseVisualStyleBackColor = true;
			this.buttonPortAc.Click += new System.EventHandler(this.ButtonPortAcClick);
			//
			// buttonPortClose
			//
			this.buttonPortClose.Font = new System.Drawing.Font("Microsoft Sans Serif", 14F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(162)));
			this.buttonPortClose.Location = new System.Drawing.Point(375, 98);
			this.buttonPortClose.Name = "buttonPortClose";
			this.buttonPortClose.Size = new System.Drawing.Size(135, 65);
			this.buttonPortClose.TabIndex = 11;
			this.buttonPortClose.Text = "PORTU KAPAT";
			this.buttonPortClose.UseVisualStyleBackColor = true;
			this.buttonPortClose.Click += new System.EventHandler(this.ButtonPortCloseClick);
			//
			// buttonSeridenGonder
			//
			this.buttonSeridenGonder.Font = new System.Drawing.Font("Microsoft Sans Serif", 14F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(162)));
			this.buttonSeridenGonder.Location = new System.Drawing.Point(375, 195);
			this.buttonSeridenGonder.Name = "buttonSeridenGonder";
			this.buttonSeridenGonder.Size = new System.Drawing.Size(135, 55);
			this.buttonSeridenGonder.TabIndex = 12;
			this.buttonSeridenGonder.Text = "Gönder";
			this.buttonSeridenGonder.UseVisualStyleBackColor = true;
			this.buttonSeridenGonder.Click += new System.EventHandler(this.ButtonSeridenGonderClick);
			//
			// buttonSaatgonder
			//
			this.buttonSaatgonder.Font = new System.Drawing.Font("Microsoft Sans Serif", 14F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(162)));
			this.buttonSaatgonder.Location = new System.Drawing.Point(375, 325);
			this.buttonSaatgonder.Name = "buttonSaatgonder";
			this.buttonSaatgonder.Size = new System.Drawing.Size(135, 55);
			this.buttonSaatgonder.TabIndex = 13;
			this.buttonSaatgonder.Text = "Saati Gönder";
			this.buttonSaatgonder.UseVisualStyleBackColor = true;
			this.buttonSaatgonder.Click += new System.EventHandler(this.ButtonSaatgonderClick);
			//
			// buttonIkisiniGonder
			//
			this.buttonIkisiniGonder.Font = new System.Drawing.Font("Microsoft Sans Serif", 14F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(162)));
			this.buttonIkisiniGonder.Location = new System.Drawing.Point(545, 195);
			this.buttonIkisiniGonder.Name = "buttonIkisiniGonder";
			this.buttonIkisiniGonder.Size = new System.Drawing.Size(165, 185);
			this.buttonIkisiniGonder.TabIndex = 14;
			this.buttonIkisiniGonder.Text = "İkisini Gönder";
			this.buttonIkisiniGonder.UseVisualStyleBackColor = true;
			this.buttonIkisiniGonder.Click += new System.EventHandler(this.ButtonIkisiniGonderClick);
			//
			// MainForm
			//
			this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(740, 405);
			this.Controls.Add(this.buttonIkisiniGonder);
			this.Controls.Add(this.buttonSaatgonder);
			this.Controls.Add(this.buttonSeridenGonder);
			this.Controls.Add(this.buttonPortClose);
			this.Controls.Add(this.buttonPortAc);
			this.Controls.Add(this.textBoxSaat);
			this.Controls.Add(this.textBoxGelenVeri);
			this.Controls.Add(this.textBoxGidecekVeri);
			this.Controls.Add(this.textBoxBaudrate);
			this.Controls.Add(this.textBoxComNo);
			this.Controls.Add(this.label5);
			this.Controls.Add(this.label4);
			this.Controls.Add(this.label3);
			this.Controls.Add(this.label2);
			this.Controls.Add(this.label1);
			this.Name = "MainForm";
			this.Text = "hafta10odevi";
			this.ResumeLayout(false);
			this.PerformLayout();
		}

		private System.IO.Ports.SerialPort serialPort1;
		private System.Windows.Forms.Label label1;
		private System.Windows.Forms.Label label2;
		private System.Windows.Forms.Label label3;
		private System.Windows.Forms.Label label4;
		private System.Windows.Forms.Label label5;
		private System.Windows.Forms.TextBox textBoxComNo;
		private System.Windows.Forms.TextBox textBoxBaudrate;
		private System.Windows.Forms.TextBox textBoxGidecekVeri;
		private System.Windows.Forms.TextBox textBoxGelenVeri;
		private System.Windows.Forms.TextBox textBoxSaat;
		private System.Windows.Forms.Button buttonPortAc;
		private System.Windows.Forms.Button buttonPortClose;
		private System.Windows.Forms.Button buttonSeridenGonder;
		private System.Windows.Forms.Button buttonSaatgonder;
		private System.Windows.Forms.Button buttonIkisiniGonder;
	}
}
