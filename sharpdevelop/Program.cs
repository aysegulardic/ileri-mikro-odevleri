using System;
using System.Drawing;
using System.IO.Ports;
using System.Windows.Forms;

class AnaForm : Form
{
    SerialPort port = new SerialPort();
    TextBox com, baud, giden, gelen, saat;

    TextBox Kutu(string ad, string deger, int y)
    {
        Controls.Add(new Label { Text = ad, Location = new Point(20, y), Width = 90 });
        TextBox t = new TextBox { Text = deger, Location = new Point(120, y), Width = 180 };
        Controls.Add(t);
        return t;
    }

    void Dugme(string ad, int y, Action is_)
    {
        Button b = new Button { Text = ad, Location = new Point(320, y - 3), Width = 110 };
        b.Click += delegate {
            try { is_(); } catch (Exception ex) { MessageBox.Show(ex.Message); }
        };
        Controls.Add(b);
    }

    AnaForm()
    {
        Text = "SerialPortProgram";
        ClientSize = new Size(450, 260);
        com = Kutu("COM NO", "COM3", 20);
        baud = Kutu("Baud rate", "9600", 60);
        giden = Kutu("Giden veri", "AYSEGUL ARDIC", 110);
        gelen = Kutu("Gelen veri", "", 150);
        saat = Kutu("Saat", DateTime.Now.ToString("HH':'mm':'ss"), 200);

        Dugme("PORT AC", 20, delegate {
            port.PortName = com.Text;
            port.BaudRate = int.Parse(baud.Text);
            port.Open();
        });
        Dugme("PORT KAPAT", 60, delegate { port.Close(); });
        Dugme("Gonder", 110, delegate { port.Write("D:" + giden.Text + "\n"); });
        Dugme("Saat Gonder", 200, delegate { port.Write("T:" + saat.Text + "\n"); });

        Timer okuma = new Timer { Interval = 200 };
        okuma.Tick += delegate {
            if (port.IsOpen && port.BytesToRead > 0) {
                string[] s = port.ReadExisting().Split(new[] { '\r', '\n' }, StringSplitOptions.RemoveEmptyEntries);
                if (s.Length > 0) gelen.Text = s[s.Length - 1];
            }
        };
        okuma.Start();
    }

    [STAThread]
    static void Main() { Application.Run(new AnaForm()); }
}
