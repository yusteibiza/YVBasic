using System;
using System.Collections.Generic;
using System.Drawing;
using System.Windows.Forms;

namespace IDE.YVBasic
{
    static class Program
    {
        [STAThread]
        static void Main()
        {
            Application.EnableVisualStyles();
            Application.SetCompatibleTextRenderingDefault(false);
            
            var designerForm = new DragDropDesigner();
            Application.Run(designerForm);
        }
    }

    public partial class DragDropDesigner : Form
    {
        private readonly Panel canvasPanel;
        private readonly TextBox codeEditor;
        private sealed record ControlTemplate(string DisplayName, Func<Control> Create, string VB6Type);

        // Controles VB6 disponibles para drag & drop
        private readonly List<ControlTemplate> availableControls = new()
        {
            new("Text Box", () => new TextBox(), "TextBox"),
            new("Label", () => new Label(), "Label"),
            new("Command Button", () => new Button(), "CommandButton"),
            new("List Box", () => new ListBox(), "ListBox")
        };

        public DragDropDesigner()
        {
            InitializeComponent();
            this.Text = "YVBasic Designer - Drag & Drop Formularios VB6";
            this.Size = new System.Drawing.Size(1200, 800);
            
            // Toolbar con controles disponibles
            var toolboxPanel = new FlowLayoutPanel();
            toolboxPanel.Dock = DockStyle.Left;
            toolboxPanel.Width = 200;
            toolboxPanel.FlowDirection = FlowDirection.TopDown;
            
            foreach (var template in availableControls)
            {
                var toolButton = new Button();
                toolButton.Text = template.DisplayName;
                toolButton.Width = 180;
                toolButton.Click += (s, e) => OnControlDragDrop(template);
                toolboxPanel.Controls.Add(toolButton);
            }
            
            // Canvas para dropping controles
            canvasPanel = new Panel();
            canvasPanel.Dock = DockStyle.Top;
            canvasPanel.BackColor = Color.FromArgb(240, 240, 245);
            canvasPanel.Height = 150;
            
            // Editor de código generado
            codeEditor = new TextBox();
            codeEditor.Dock = DockStyle.Fill;
            codeEditor.Multiline = true;
            codeEditor.ScrollBars = ScrollBars.Both;
            codeEditor.Font = new System.Drawing.Font("Consolas", 9.5F);
            codeEditor.ReadOnly = false;
            this.Controls.Add(codeEditor);
            this.Controls.Add(canvasPanel);
            this.Controls.Add(toolboxPanel);
            Load += DragDropDesigner_Load;
        }

        private void OnControlDragDrop(ControlTemplate template)
        {
            // Crear instancia control en canvas
            var controlInstance = template.Create();
            controlInstance.Size = new System.Drawing.Size(150, 30);
            controlInstance.Location = new System.Drawing.Point(20, 20);
            
            canvasPanel.Controls.Add(controlInstance);
            
            // Generar código VB6 correspondiente (placeholder para implementación real)
            codeEditor.AppendText($"' Control '{template.DisplayName}' añadido{Environment.NewLine}");
            codeEditor.AppendText($"Dim {template.VB6Type}{canvasPanel.Controls.Count} As {template.VB6Type}{Environment.NewLine}");
        }

        private void DragDropDesigner_Load(object? sender, EventArgs e)
        {
            codeEditor.Text = "' YVBasic Designer - Drag & Drop Formularios\n" +
                              "' Selecciona un control de la caja de herramientas para añadirlo.\n\n" +
                              "Private Sub Form_Load()\n' Inicialización formulario\nEnd Sub\n\n";
        }
    }
}
