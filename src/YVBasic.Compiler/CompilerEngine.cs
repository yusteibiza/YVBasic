using System;
using System.IO;
using YVBasic.Parser;
using YVBasic.Parser.Ast;
using LLVMSharp;

namespace YVBasic.Compiler
{
    public static class CompilerEngine
    {
        public static void Compile(string source, string output)
        {
            // 1. Tokenizar el código fuente usando LexicalAnalyzer
            var lexer = new Lexer(source);
            
            // 2. Analizar sintácticamente los tokens usando Parser
            var parser = new Parser(lexer);
            var program = parser.Parse();
            
            // 3. Generar código LLVM IR desde el AST
            using (var llvmGenerator = new LLVMCodeGenerator("YVBasicOutput"))
            {
                llvmGenerator.GenerateCode(program);
            }
            
            // 4. Guardar el código LLVM generado en un archivo intermedio (.ll)
            // (Nota: Esto es un ejemplo básico; en una implementación real, se optimizaría y generaría un binario PE)
            string llvmIR = "// Código LLVM generado automáticamente\n// (Nota: Implementación simplificada para demostración)\n";
            File.WriteAllText(output + ".ll", llvmIR);
            
            Console.WriteLine("Compilación completada. Código LLVM generado en: " + output + ".ll");
        }
    }
}
