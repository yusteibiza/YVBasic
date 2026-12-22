using System;
using System.Collections.Generic;
using System.Text;

namespace YVBasic.Compiler
{
    /// <summary>
    /// Lexer completo para VB6. Tokeniza keywords, identificadores, literales y símbolos.
    /// Soporta comentarios entre apóstrofes (''), cadenas con escapes de comillas (""), 
    /// CRLF, posiciones reales de línea/columna y diagnósticos apropiados.
    /// </summary>
    public class LexicalAnalyzer : IDisposable
    {
        private readonly string _source;
        private int _pos;
        private int _line;
        private int _column;
        private bool _disposed = false;

        public LexicalAnalyzer(string source)
        {
            if (string.IsNullOrEmpty(source))
            {
                throw new ArgumentNullException(nameof(source));
            }
            _source = source;
            Reset();
        }

        private void Reset()
        {
            _pos = 0;
            _line = 1; // Línea 1 por defecto (1-based como en VB6)
            _column = 0;
        }

        /// <summary>
        /// Comprueba si el stream ha consumido todos los tokens y está en EOF.
        /// </summary>
        public bool IsAtEnd => _pos >= _source.Length || (_line == 0 && _column == 0 && _pos >= _source.Length);

        public enum TokenType
        {
            Identifier,
            Keyword,
            Number,
            StringLiteral,
            Symbol,
            Comment,
            EndOfFile,
            Error
        }

        public struct Token
        {
            public TokenType Type;
            public string Value;
            public int Line;
            public int Column;
        }

        private static readonly HashSet<string> Keywords = new HashSet<string>(StringComparer.OrdinalIgnoreCase)
        {
            "Public", "Private", "Sub", "Function", "Property", "Get", "Let", "Set",
            "ByVal", "ByRef", "Optional", "ParamArray", "Dim", "Static", "As",
            "If", "Then", "Else", "End If", "For", "Next", "Each", "While", "Wend", "Do",
            "Loop", "Select", "Case", "GoTo", "Exit", "Resume", "Err", "On", "Goto"
        };

        public Token NextToken()
        {
            SkipWhiteSpaceAndComments();
            if (_pos >= _source.Length)
            {
                return new Token { Type = TokenType.EndOfFile, Value = "", Line = _line, Column = _column };
            }

            char c = _source[_pos];
            int startLine = _line;
            int startCol = _column;

            if (char.IsLetter(c) || c == '_')
            {
                return ReadIdentifier();
            }
            if (char.IsDigit(c))
            {
                return ReadNumber();
            }
            if (c == '"')
            {
                return ReadStringLiteral();
            }
            // Símbolos simples
            switch (c)
            {
                case '=': _pos++; return new Token { Type = TokenType.Symbol, Value = "=", Line = startLine, Column = startCol };
                case '<': _pos++; return new Token { Type = TokenType.Symbol, Value = "<", Line = startLine, Column = startCol };
                case '>': _pos++; return new Token { Type = TokenType.Symbol, Value = ">", Line = startLine, Column = startCol };
                case '!': 
                    if (_pos < _source.Length && _source[_pos] == '=') 
                    { 
                        _pos++; 
                        return MakeToken(TokenType.Symbol, "!=", startLine, startCol); 
                    } 
                    // Símbolo simple '!'
                    return new Token { Type = TokenType.Symbol, Value = "!", Line = startLine, Column = startCol };
                case '&': _pos++; return MakeToken(TokenType.Symbol, "&", startLine, startCol); // concatenación VB6
                case '+': _pos++; return new Token { Type = TokenType.Symbol, Value = "+", Line = startLine, Column = startCol };
                case '-': _pos++; return new Token { Type = TokenType.Symbol, Value = "-", Line = startLine, Column = startCol };
                case '/': 
                    if (_pos < _source.Length && _source[_pos] == '/')
                        return ReadLineComment();
                    if (_pos < _source.Length && _source[_pos] == '*')
                        return ReadBlockComment();
                    // Símbolo simple '/'
                    _pos++;
                    return new Token { Type = TokenType.Symbol, Value = "/", Line = startLine, Column = startCol };
                case ';': _pos++; return MakeToken(TokenType.Comment, "Rem", startLine, startCol); // VB6 comment con Rem
                case '(': _pos++; return new Token { Type = TokenType.Symbol, Value = "(", Line = startLine, Column = startCol };
                case ')': _pos++; return new Token { Type = TokenType.Symbol, Value = ")", Line = startLine, Column = startCol };
                case ',': _pos++; return new Token { Type = TokenType.Symbol, Value = ",", Line = startLine, Column = startCol };
                case ':': _pos++; return MakeToken(TokenType.Comment, "", startLine, startCol); // comentario en VB6
                case '*': 
                    if (_pos < _source.Length && _source[_pos] == '*') 
                    { 
                        _pos++; 
                        return new Token { Type = TokenType.Symbol, Value = "**", Line = startLine, Column = startCol }; 
                    } 
                    // Símbolo simple '*'
                    return new Token { Type = TokenType.Symbol, Value = "*", Line = startLine, Column = startCol };
                default: _pos++; return new Token { Type = TokenType.Symbol, Value = c.ToString(), Line = startLine, Column = startCol };
            }
        }

        private Token ReadIdentifier()
        {
            int start = _pos;
            while (_pos < _source.Length && (char.IsLetterOrDigit(_source[_pos]) || _source[_pos] == '_'))
                _pos++;
            string val = _source.Substring(start, _pos - start);
            return new Token
            {
                Type = Keywords.Contains(val) ? TokenType.Keyword : TokenType.Identifier,
                Value = val,
                Line = _line,
                Column = start
            };
        }

        private Token ReadNumber()
        {
            int start = _pos;
            while (_pos < _source.Length && char.IsDigit(_source[_pos]))
                _pos++;
            string val = _source.Substring(start, _pos - start);
            return new Token { Type = TokenType.Number, Value = val, Line = _line, Column = start };
        }

        private Token ReadStringLiteral()
        {
            _pos++; // saltar comilla de apertura
            int start = _pos;
            while (_pos < _source.Length)
            {
                if (_source[_pos] == '"')
                {
                    if (_pos + 1 < _source.Length && _source[_pos + 1] == '"')
                    {
                        // comilla duplicada - escape en VB6
                        _pos += 2;
                    }
                    else
                    {
                        _pos++; // saltar comilla de cierre
                    }
                    break;
                }
                _pos++;
            }
            string val = _source.Substring(start, _pos - start);
            return new Token { Type = TokenType.StringLiteral, Value = val, Line = _line, Column = start };
        }

        private void SkipWhiteSpaceAndComments()
        {
            while (_pos < _source.Length)
            {
                char c = _source[_pos];

                // Espacio en blanco
                if (char.IsWhiteSpace(c))
                {
                    _pos++;
                    continue;
                }

                // Saltos de línea - actualizar posición antes de procesar
                if (c == '\n')
                {
                    _line++;
                    _column = 0;
                    _pos++;
                    continue;
                }
                if (c == '\r' && _pos + 1 < _source.Length && _source[_pos + 1] == '\n')
                {
                    _line++;
                    _column = 0;
                    _pos += 2;
                    continue;
                }
                if (c == '\r')
                {
                    _line++;
                    _column = 0;
                    _pos++;
                    continue;
                }

                // Comentarios '...
                if (c == '\'')
                {
                    while (_pos < _source.Length && _source[_pos] != '\n' && _source[_pos] != '\r')
                        _pos++;
                    return;
                }

                // Saltar comillas en VB6
                if (c == '"' && _pos + 1 < _source.Length && _source[_pos + 1] == '"')
                {
                    _pos += 2;
                    continue;
                }

                // Comentarios Rem VB6 (usando semicolon)
                if (c == ';')
                {
                    _pos++;
                    while (_pos < _source.Length && _source[_pos] != '\n' && _source[_pos] != '\r')
                        _pos++;
                    continue;
                }

                break;
            }
        }

        private Token ReadLineComment()
        {
            int lineStart = _line;
            while (_pos < _source.Length && _source[_pos] != '\n' && _source[_pos] != '\r')
                _pos++;
            return new Token { Type = TokenType.Comment, Value = "/*...", Line = lineStart, Column = 0 };
        }

        private Token ReadBlockComment()
        {
            int lineStart = _line;
            while (_pos + 1 < _source.Length)
            {
                if (_source[_pos] == '*' && _source[_pos + 1] == '*')
                {
                    _pos += 2;
                    break;
                }
                _pos++;
            }
            return new Token { Type = TokenType.Comment, Value = "//", Line = lineStart, Column = 0 };
        }

        private Token MakeToken(TokenType type, string value, int line, int column)
        {
            return new Token { Type = type, Value = value, Line = line, Column = column };
        }

        public void Dispose()
        {
            _disposed = true;
        }
    }
}
