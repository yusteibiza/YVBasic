using System;
using System.Collections.Generic;
using YVBasic.Parser.Ast;
using YVBasic.Parser.Expressions;

namespace YVBasic.Compiler
{
    public class Parser
    {
        private readonly LexicalAnalyzer _lexer;
        private LexicalAnalyzer.Token _currentToken;

        public Parser(Lexer lexer)
        {
            _lexer = lexer;
            _currentToken = _lexer.GetNextToken();
        }

        public ProgramNode Parse()
        {
            var program = new ProgramNode();
            while (_currentToken.Type != TokenType.EOF)
            {
                program.Statements.Add(ParseStatement());
            }
            return program;
        }

        private StatementNode ParseStatement()
        {
            switch (_currentToken.Type)
            {
                case LexicalAnalyzer.TokenType.Dim:
                    return ParseDim();
                case LexicalAnalyzer.TokenType.Sub:
                    return ParseSub();
                default:
                    throw new Exception("Unexpected token type for statement");
            }
        }

        private StatementNode ParseSub()
        {
            if (_currentToken.Type != LexicalAnalyzer.TokenType.Sub)
                throw new Exception("Expected 'Sub' token");

            _lexer.Advance(); // Consume 'Sub'

            var subName = _currentToken.Value;
            if (_currentToken.Type != LexicalAnalyzer.TokenType.Identifier)
                throw new Exception("Expected identifier after 'Sub'");

            _lexer.Advance(); // Consume identifier

            if (_currentToken.Type != LexicalAnalyzer.TokenType.OpenParen)
                throw new Exception("Expected '(' after Sub name");

            _lexer.Advance(); // Consume '('

            var subNode = new SubNode { Name = subName };

            while (_currentToken.Type != LexicalAnalyzer.TokenType.CloseParen)
            {
                _lexer.Advance(); // Consume parameters (simplified)
            }

            _lexer.Advance(); // Consume ')'

            while (_currentToken.Type != LexicalAnalyzer.TokenType.EndSub)
            {
                subNode.Statements.Add(ParseStatement());
            }

            _lexer.Advance(); // Consume 'End Sub'

            return subNode;
        }

        private StatementNode ParseDim()
        {
            _lexer.Advance(); // Consume 'Dim'
            var name = _currentToken.Value;
            _lexer.Advance(); // Consume identifier

            if (_currentToken.Type != TokenType.Identifier)
                throw new Exception("Expected identifier after Dim");

            return new DimDeclaration { Name = name };
        }
    }
}
