// YVBasic IDE - Punto de entrada del IDE en C# .NET 11

using System;
using System.Windows.Forms;

namespace YVBasic.IDE
{
    static class Program
    {
        [STAThread]
        static void Main(string[] args)
        {
            // Aplicación con compatibilidad WinForms
            Application.EnableVisualStyles();
            Application.SetCompatibleTextRenderingDefault(false);
            
            // Mostrar formulario principal del IDE
            Application.Run(new MainForm());
        }
    }
}
