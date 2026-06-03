using System;
using System.IO.Ports;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace CarGUI_new
{
    public partial class Form1 : Form
    {
        private SerialPort serialPort1 = new SerialPort();

        public Form1()
        {
            InitializeComponent();

            // Only connect form events here.
            // Do NOT connect button1.Click or button2.Click here,
            // because they are already connected by the Designer.
            this.Load += Form1_Load;
            this.FormClosing += Form1_FormClosing;
        }

        private async void Form1_Load(object sender, EventArgs e)
        {
            txtOut.Multiline = true;
            txtOut.ScrollBars = ScrollBars.Vertical;
            txtOut.ReadOnly = true;

            serialPort1.PortName = "COM6";   // Your Arduino port
            serialPort1.BaudRate = 9600;
            serialPort1.DataReceived += SerialPort1_DataReceived;

            try
            {
                serialPort1.Open();

                txtOut.AppendText("Connected to Arduino on " + serialPort1.PortName + "\r\n\r\n");

                // Wait because Arduino resets when serial port opens
                await Task.Delay(1500);

                // Ask Arduino to print the starting car
                if (serialPort1.IsOpen)
                {
                    serialPort1.Write("S");
                }
            }
            catch (Exception ex)
            {
                txtOut.AppendText("Could not connect to Arduino.\r\n");
                txtOut.AppendText("Error: " + ex.Message + "\r\n\r\n");
                txtOut.AppendText("Check COM port and make sure Serial Monitor is closed.\r\n");
            }
        }

        private void button1_Click(object sender, EventArgs e)
        {
            // Previous button
            if (serialPort1.IsOpen)
            {
                serialPort1.Write("P");
            }
            else
            {
                MessageBox.Show("Arduino is not connected.");
            }
        }

        private void button2_Click(object sender, EventArgs e)
        {
            // Next button
            if (serialPort1.IsOpen)
            {
                serialPort1.Write("N");
            }
            else
            {
                MessageBox.Show("Arduino is not connected.");
            }
        }

        private void SerialPort1_DataReceived(object sender, SerialDataReceivedEventArgs e)
        {
            string data = serialPort1.ReadExisting();

            this.Invoke(new MethodInvoker(delegate
            {
                txtOut.AppendText(data);
            }));
        }

        private void txtOut_TextChanged(object sender, EventArgs e)
        {
            // Leave this empty
        }

        private void Form1_FormClosing(object sender, FormClosingEventArgs e)
        {
            if (serialPort1.IsOpen)
            {
                serialPort1.Close();
            }
        }
    }
}