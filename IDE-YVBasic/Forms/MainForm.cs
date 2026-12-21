using System;
using System.Windows.Forms;

namespace YVBasic.IDE
{
    partial class MainForm : Form
    {
        public MainForm()
        {
            InitializeComponent();
            
            this.Text = "YVBasic IDE v1.0 - C# .NET 11";
            this.Size = new System.Drawing.Size(1200, 800);
            this.StartPosition = FormStartPosition.CenterScreen;
            
            // Toolbar
            ToolStripMenuItem fileMenu = new ToolStripMenuItem("File", null, (s,e) => ShowFileMenu());
            ToolStripMenuItem projectMenu = new ToolStripMenuItem("Project", null, (s,e) => ShowProjectMenu());
            
            // Editor de código con resaltado sintáctico VB6
            this.TextAreaCodeViewer.Anchor = ((System.Windows.Forms.AnchorStyles)((((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Bottom) 
                | System.Windows.Forms.AnchorStyles.Left) 
                | System.Windows.Forms.AnchorStyles.Right)));
            
            this.StatusBarLabel.Text = "Ready";
        }
        
        private void InitializeComponent()
        {
            // Editor de texto para código VB6
            this.TextAreaCodeViewer = new RichTextBox();
            this.StatusBarLabel = new Label();
            
            this.MenuStrip = new MenuStrip();
            MenuToolStripMenuItem menuItemFile = new ToolStripMenuItem("&File");
            ExitToolStripMenuItem menuItemExit = new ToolStripMenuItem("E&xit", null, (s,e) => Close());
            
            // Editor de texto inicial con plantilla VB6
            this.TextAreaCodeViewer.Text = "Option Explicit\n\n' YVBasic program\nclass Main\n\tstatic Sub Main()\n\t\tMsgBox 'Hello from YVBasic!'\n\tEnd Sub\n}\n";
        }
        
        private void ShowFileMenu()
        {
            MessageBox.Show("New Project, Open, Save - IDE Features (WinForms visual)", "YVBasic IDE", MessageBoxButtons.OK, MessageBoxIcon.Information);
        }
        
        private void ShowProjectMenu()
        {
            MessageBox.Show("Project Explorer Tree View for .bas, .frm, .cls files", "YVBasic Project", MessageBoxButtons.OK, MessageBoxIcon.Information);
        }
        
        // Componentes del IDE visual
        public RichTextArea TextAreaCodeViewer { get; set; }
        public Label StatusBarLabel { get; set; }
    }
}
