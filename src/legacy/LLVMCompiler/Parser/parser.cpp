// YVBasic Parser - Parseador recursivo descentente para VB6
// Genera AST a partir de tokens del lexer
// Integrado con LLVM backend

#include <string>
#include <vector>
#include <iostream>
#include "../Lexer/lexer_complete.h"
#include "node.h"

namespace YV { namespace Parser {

class Parser {
public:
    // Parsear código fuente y generar AST
    AST parse(const std::string& sourceCode) {
        Lexer lexer;
        lexer.setInput(sourceCode);
        
        auto tokens = lexer.getTokens();
        
        // Construir AST desde tokens
        ProgramNode program;
        program.name = "Program";
        program.line = 0;
        program.column = 0;
        
        for (const auto& token : tokens) {
            if (token.type == YV::Lexer::TokenType::Identifier || 
                token.type == YV::Lexer::TokenType::Sub ||
                token.type == YV::Lexer::TokenType::Function) {
                
                // Detectar declaración de procedimiento
                std::shared_ptr<ProcedureDeclarationNode> procNode = 
                    std::make_shared<ProcedureDeclarationNode>(token.value, token.line, token.column);
                
                program.statements.push_back(procNode);
            } else if (token.type == YV::Lexer::TokenType::EndOfInput) {
                break;
            }
        }
        
        return AST(std::make_shared<ProgramNode>(program));
    }
    
    // Obtener tokens parseados
    std::vector<Token> getTokens() const {
        return lexer.getTokens();
    }

private:
    Lexer lexer;
};

// Factory de parser para integración con IDE C# 
Parser createParser() {
    return Parser();
}

}} // namespace YV::Parser
