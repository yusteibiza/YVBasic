using YVBasic.Compiler;

namespace YVBasic.Parser.Tests;

public class UnitTest1
{
    [Fact(Skip = "Aún no existe un parser C# conectado a un AST.")]
    public void ProgramParserPending()
    {
    }

    [Fact]
    public void LexerConsumesBasicDeclarationAndReachesEndOfFile()
    {
        var lexer = new LexicalAnalyzer("Dim x = 10");
        Assert.Equal(LexicalAnalyzer.TokenType.Keyword, lexer.NextToken().Type);
        Assert.Equal("x", lexer.NextToken().Value);
        Assert.Equal("=", lexer.NextToken().Value);
        Assert.Equal("10", lexer.NextToken().Value);
        Assert.Equal(LexicalAnalyzer.TokenType.EndOfFile, lexer.NextToken().Type);
    }

    [Fact]
    public void IncompleteCompilerDoesNotWriteAnExecutable()
    {
        string output = Path.Combine(Path.GetTempPath(), $"{Guid.NewGuid():N}.exe");
        try
        {
            Assert.Throws<NotSupportedException>(() => CompilerEngine.Compile("Sub Main()\nEnd Sub", output));
            Assert.False(File.Exists(output));
        }
        finally
        {
            File.Delete(output);
        }
    }
}
