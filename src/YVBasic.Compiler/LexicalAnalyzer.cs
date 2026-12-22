using System;
using System.Collections.Generic;
using System.Text;

namespace YVBasic.Compiler
{
    /// <summary>
    /// Very small lexical analyzer for VB6 source.
    /// It tokenises keywords, identifiers, literals and punctuation.
    /// This is a placeholder; full implementation required later.
    /// </summary>
    public class LexicalAnalyzer
    {
        private readonly string _source;
        private int _pos;

        public LexicalAnalyzer(string source)
        {
            _source = source ?? string.Empty;
            _pos = 0;
        }

        public enum TokenType
        {
            Identifier,
            Keyword,
            Number,
            StringLiteral,
            Symbol,
            EndOfFile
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
            "ByVal", "ByRef", "Optional", "ParamArray", "Dim", "Dim", "Static",
            "If", "Then", "Else", "End", "For", "Each", "While", "Do",
            "Select", "Case", "GoTo", "Exit", "Resume", "Err"
        };

        public Token NextToken()
        {
            SkipWhiteSpace();
            if (_pos >= _source.Length)
                return new Token { Type = TokenType.EndOfFile };

            char c = _source[_pos];
            int startLine = _pos; // placeholder for line/col
            int startCol = _pos;

            if (char.IsLetter(c) || c == '_')
                return ReadIdentifier();
            if (char.IsDigit(c))
                return ReadNumber();
            if (c == '"')
                return ReadStringLiteral();
            // Symbols
            _pos++;
            return new Token { Type = TokenType.Symbol, Value = c.ToString(), Line = startLine, Column = startCol };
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
                Line = start,
                Column = start
            };
        }

        private Token ReadNumber()
        {
            int start = _pos;
            while (_pos < _source.Length && char.IsDigit(_source[_pos]))
                _pos++;
            string val = _source.Substring(start, _pos - start);
            return new Token { Type = TokenType.Number, Value = val, Line = start, Column = start };
        }

        private Token ReadStringLiteral()
        {
            _pos++; // skip opening quote
            int start = _pos;
            while (_pos < _source.Length && _source[_pos] != '"')
                _pos++;
            string val = _source.Substring(start, _pos - start);
            if (_pos < _source.Length)
                _pos++; // skip closing quote
            return new Token { Type = TokenType.StringLiteral, Value = val, Line = start, Column = start };
        }

        private void SkipWhiteSpace()
        {
            while (_pos < _source.Length && char.IsWhiteSpace(_source[_pos]))
                _pos++;
        }
    }
}
