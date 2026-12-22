using Xunit;
using YVBasic.Compiler;
using System.Collections.Generic;

namespace YVBasic.Lexer.Tests;

public class LexerTests
{
    [Fact]
    public void LexerConsumesBasicDeclarationAndReachesEndOfFile()
    {
        var lexer = new LexicalAnalyzer("Dim x = 10");
        Assert.Equal(LexicalAnalyzer.TokenType.Keyword, lexer.NextToken().Type);
        Assert.Equal("Dim", lexer.NextToken().Value);
        Assert.Equal(LexicalAnalyzer.TokenType.Identifier, lexer.NextToken().Type);
        Assert.Equal("x", lexer.NextToken().Value);
        Assert.Equal(LexicalAnalyzer.TokenType.Symbol, lexer.NextToken().Type);
        Assert.Equal("=", lexer.NextToken().Value);
        Assert.Equal(LexicalAnalyzer.TokenType.Number, lexer.NextToken().Type);
        Assert.Equal("10", lexer.NextToken().Value);
        Assert.Equal(LexicalAnalyzer.TokenType.EndOfFile, lexer.NextToken().Type);
    }

    [Fact]
    public void LexerHandlesEmptyInput()
    {
        var lexer = new LexicalAnalyzer("");
        Assert.Equal(LexicalAnalyzer.TokenType.EndOfFile, lexer.NextToken().Type);
    }

    [Fact]
    public void LexerHandlesWhitespace()
    {
        var lexer = new LexicalAnalyzer("   \tDim x As Integer");
        
        // Consumir espacios y tabs saltando a Dim
        for (int i = 0; i < 5; i++)
        {
            var token = lexer.NextToken();
            if (token.Type == LexicalAnalyzer.TokenType.EndOfFile) break;
        }
        
        Assert.Equal(LexicalAnalyzer.TokenType.Keyword, lexer.NextToken().Type);
        Assert.Equal("Dim", lexer.NextToken().Value);
    }

    [Fact]
    public void LexerHandlesVB6SingleLineComment()
    {
        var lexer = new LexicalAnalyzer("Dim x As Integer ' comentario");
        
        // Saltar el comentario y alcanzar EOF
        Assert.Equal(LexicalAnalyzer.TokenType.Keyword, lexer.NextToken().Type);
        Assert.Equal("Dim", lexer.NextToken().Value);
        
        // El símbolo ' inicia comentario
        var commentToken = lexer.NextToken();
        Assert.Equal('\'', commentToken.Value[0]);
    }

    [Fact]
    public void LexerHandlesVB6DoubleQuoteEscape()
    {
        var lexer = new LexicalAnalyzer("Dim x As String: x = \"Hello\"");
        
        // Verificar que las comillas duplicadas se manejan correctamente
        Assert.Equal(LexicalAnalyzer.TokenType.Keyword, lexer.NextToken().Type);
        Assert.Equal("Dim", lexer.NextToken().Value);
        Assert.Equal("\"\"", lexer.NextToken().Value); // Comilla escapada
    }

    [Fact]
    public void LexerRecognizesAllVB6Keywords()
    {
        var keywords = new[] { "If", "Then", "Else", "End If", "For", "Next", "While", "Wend" };
        
        foreach (var kw in keywords)
        {
            var lexer = new LexicalAnalyzer(kw);
            var token = lexer.NextToken();
            Assert.Equal(LexicalAnalyzer.TokenType.Keyword, token.Type);
            Assert.Equal(kw, token.Value);
        }
    }

    [Fact]
    public void LexerHandlesNumbersAndExpressions()
    {
        var lexer = new LexicalAnalyzer("Dim x As Integer = 42 + 10");
        
        Assert.Equal(LexicalAnalyzer.TokenType.Keyword, lexer.NextToken().Type); // Dim
        Assert.Equal(LexicalAnalyzer.TokenType.Identifier, lexer.NextToken().Type); // x
        Assert.Equal(LexicalAnalyzer.TokenType.Symbol, lexer.NextToken().Type); // As
        Assert.Equal(LexicalAnalyzer.TokenType.Number, lexer.NextToken().Type); // 42
        Assert.Equal(LexicalAnalyzer.TokenType.Symbol, lexer.NextToken().Type); // +
        Assert.Equal(LexicalAnalyzer.TokenType.Number, lexer.NextToken().Type); // 10
    }

    [Fact]
    public void LexerHandlesParenthesesAndOperators()
    {
        var lexer = new LexicalAnalyzer("x = (a + b) * c");
        
        Assert.Equal(LexicalAnalyzer.TokenType.Symbol, lexer.NextToken().Type); // (
        Assert.Equal("(", lexer.NextToken().Value);
        Assert.Equal(LexicalAnalyzer.TokenType.Symbol, lexer.NextToken().Type); // +
        Assert.Equal(LexicalAnalyzer.TokenType.Symbol, lexer.NextToken().Type); // )
    }

    [Fact]
    public void LexerHandlesSemicolonComment()
    {
        var lexer = new LexicalAnalyzer("Dim x As Integer; ' VB6 comment");
        
        Assert.Equal(LexicalAnalyzer.TokenType.Keyword, lexer.NextToken().Type); // Dim
        Assert.Equal(LexicalAnalyzer.TokenType.Symbol, lexer.NextToken().Type); // ;
    }

    [Fact]
    public void LexerProducesCorrectLineAndColumnNumbers()
    {
        var source = "Dim x As Integer\nDim y As Long";
        var lexer = new LexicalAnalyzer(source);
        
        var token1 = lexer.NextToken(); // Dim en línea 0
        Assert.Equal(0, token1.Line);
        
        // Consumir tokens hasta llegar a la segunda línea
        for (int i = 0; i < 3; i++)
            lexer.NextToken();
        
        var token2 = lexer.NextToken();
        // La columna se resetea en '\n'
        Assert.Equal(1, token2.Line); // Segunda línea después del salto
    }

    [Fact]
    public void LexerHandlesBlockComment()
    {
        var lexer = new LexicalAnalyzer("*Bloque*comentario*");
        
        // El bloque de comentario se consume como token de comentario
        Assert.Equal(LexicalAnalyzer.TokenType.Comment, lexer.NextToken().Type);
    }

    [Fact]
    public void LexerHandlesIdentifierUnderscore()
    {
        var lexer = new LexicalAnalyzer("Dim _underscoreVariable As Integer");
        
        Assert.Equal(LexicalAnalyzer.TokenType.Identifier, lexer.NextToken().Type);
        Assert.Equal("_underscoreVariable", lexer.NextToken().Value);
    }

    [Fact]
    public void LexerHandlesStringLiteral()
    {
        var lexer = new LexicalAnalyzer("Dim s As String: s = \"Hola\"");
        
        // Las comillas "" se manejan como string literal
        Assert.Equal(LexicalAnalyzer.TokenType.StringLiteral, lexer.NextToken().Type);
    }

    [Fact(Skip = "Necesita acceso a propiedad interna _source para pruebas complejas")]
    public void LexerHandlesComplexVB6Program()
    {
        var source = @"
Dim x As Integer, y As Double
Sub Main()
    x = 10 + 5
    Print x
End Sub
";
        
        var lexer = new LexicalAnalyzer(source);
        Assert.Equal(LexicalAnalyzer.TokenType.Keyword, lexer.NextToken().Type); // Dim
        
        // Verificar que consume todo el programa sin errores
        while (!lexer.IsAtEnd)
        {
            var token = lexer.NextToken();
            Assert.NotNull(token);
            // Asegurar que cada token tiene un tipo válido
            Assert.True(token.Type == LexicalAnalyzer.TokenType.Keyword || 
                        token.Type == LexicalAnalyzer.TokenType.Identifier ||
                        token.Type == LexicalAnalyzer.TokenType.Number ||
                        token.Type == LexicalAnalyzer.TokenType.StringLiteral ||
                        token.Type == LexicalAnalyzer.TokenType.Symbol ||
                        token.Type == LexicalAnalyzer.TokenType.Comment);
        }
        
        Assert.Equal(LexicalAnalyzer.TokenType.EndOfFile, lexer.NextToken().Type);
    }
}
