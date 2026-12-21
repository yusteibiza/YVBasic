namespace YVBasic.IDE
{
    partial class MainForm
    {
        private System.ComponentModel.IContainer components = null;

        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        private void InitializeComponent()
        {
            this.TextAreaCodeViewer = new RichTextBox();
            this.StatusBarLabel = new Label();
            
            // Configurar editor de texto VB6
            this.TextAreaCodeViewer.Name = "TextAreaCodeViewer";
            this.TextAreaCodeViewer.Font = new Font("Consolas", 10f);
            this.TextAreaCodeViewer.Dock = DockStyle.Fill;
            this.TextAreaCodeViewer.ReadOnly = true;
            
            // Configuración de etiquetas
            this.StatusBarLabel.Name = "StatusLabel";
            this.StatusBarLabel.Location = new Point(0, 0);
            this.StatusBarLabel.Dock = DockStyle.Bottom;
            this.StatusBarLabel.Size = new Size(50, 20);
            
            // Toolbar y menús (simulados para stub inicial)
        }

        #endregion
    }
}
