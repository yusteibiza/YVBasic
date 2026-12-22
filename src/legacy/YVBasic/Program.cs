using System;


namespace YVBasic
{
    static class Program
    {
        static void Main(string[] args)
        {
            YVBasic.Runtime.Runtime.Init();
            Console.WriteLine("YVBasic runtime initialized.");
            if (args.Length > 0)
            {
                try
            {
                string source = System.IO.File.ReadAllText(args[0]);
                var lexer = new YVBasic.Lexer.Lexer(source);
                YVBasic.Lexer.Token t;
                do {
                    t = lexer.NextToken();
                    Console.WriteLine($"Token {t.Type} '{t.Value}'");
                } while (t.Type != YVBasic.Lexer.TokenType.EndOfFile);
                var parser = new YVBasic.Parser.Parser(source);
                var program = parser.ParseProgram();
                Console.WriteLine($"Parsed program with {program.Statements.Count} statements.");
            }
            catch (Exception ex)
            {
                Console.WriteLine("Error: " + ex.Message);
            }            }
            else
            {
                Console.WriteLine("No source file provided.");
            }
        }
    }
}

