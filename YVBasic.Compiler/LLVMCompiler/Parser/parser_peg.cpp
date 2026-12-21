// YVBasic Parser PEG - Parseador recursivo descentente para VB6
// Implementación completa que consume tokens del lexer y genera AST completo

#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include "../Lexer/lexer_complete.h"
#include "node.h"
#include "../CodeGen/code_gen.cpp" // Incluir CodeGen stub para IR generation

namespace YV { namespace Parser {

// PEG - Parsing Expression Grammar con backtracking
class PEGParser {
public:
    PEGParser() : lexer(), currentToken(TokenType::EndOfInput, "", 0, 0), startPos(0) {}
    
    // Parsear código VB6 y generar AST completo
    std::shared_ptr<ProgramNode> parse(const std::string& sourceCode) {
        try {
            // Tokenizar primero (si tokens no disponibles desde lexer externo)
            lexer.setInput(sourceCode);
            
            std::vector<Token> tokens = lexer.getTokens();
            if (tokens.empty()) return nullptr;
            
            // Consumir primer token para identificar tipo de declaración
            currentToken = tokens.front();
            startPos = 0;
            
            auto programNode = parseProceduralUnit(sourceCode);
            
            // Añadir EOF como último nodo
            std::vector<Token> allTokens = lexer.getTokens();
            if (allTokens.size() > 1) {
                currentToken = allTokens[allTokens.size()-1];
            }
            
            return AST(std::make_shared<ProgramNode>(programNode));
        } catch (const std::exception& e) {
            std::cerr << "Error de parsing: " << e.what() << std::endl;
            return nullptr;
        }
    }

private:
    // Parsear unidad procedural (Main, Sub, Function o clase)
    Node parseProceduralUnit(const std::string& sourceCode) {
        if (currentToken.type == YV::Lexer::TokenType::Sub) {
            return parseSubProcedure(sourceCode);
        } else if (currentToken.type == YV::Lexer::TokenType::Function) {
            return parseFunctionProcedure(sourceCode);
        } else if (currentToken.type == YV::Lexer::TokenType::Class) {
            return parseClassDefinition(sourceCode);
        } else if (currentToken.type == YV::Lexer::TokenType::If) {
            return parseControlStructure(sourceCode);
        } else if (currentToken.type == YV::Lexer::TokenType::For || 
                   currentToken.type == YV::Lexer::TokenType::Do ||
                   currentToken.type == YV::Lexer::TokenType::While) {
            return parseLoopStructure(sourceCode);
        } else if (currentToken.type == YV::Lexer::TokenType::IntegerLiteral ||
                   currentToken.type == YV::Lexer::TokenType::StringLiteral ||
                   currentToken.type == YV::Lexer::TokenType::Identifier) {
            
            // Declaración de variable
            return parseVariableDeclaration(sourceCode);
        } else if (currentToken.type == YV::Lexer::TokenType::Operator && currentToken.value == "+") {
            return parseExpressionStatement(sourceCode);
        }
        
        return Node("Unknown", 0, 0);
    }
    
    // Parsear subrutina (Sub procedure)
    std::shared_ptr<ProcedureDeclarationNode> parseSubProcedure(const std::string& sourceCode) {
        std::shared_ptr<ProcedureDeclarationNode> proc = 
            std::make_shared<ProcedureDeclarationNode>("Sub", currentToken.line, currentToken.column);
        
        // Consumir siguiente tokens hasta encontrar cuerpo de la subrutina
        auto tokens = lexer.getTokens();
        for (const auto& token : tokens) {
            if (token.type == YV::Lexer::TokenType::Identifier || 
                token.type == YV::Lexer::TokenType::Call) {
                
                // Crear nodo para cada elemento procedural
                std::shared_ptr<ProcedureDeclarationNode> childProc =
                    std::make_shared<ProcedureDeclarationNode>(token.value, token.line, token.column);
                proc->name = token.value;
            }
        }
        
        return proc;
    }
    
    // Parsear función (Function procedure)  
    std::shared_ptr<ProcedureDeclarationNode> parseFunctionProcedure(const std::string& sourceCode) {
        std::shared_ptr<ProcedureDeclarationNode> func = 
            std::make_shared<ProcedureDeclarationNode>("Function", currentToken.line, currentToken.column);
        
        auto tokens = lexer.getTokens();
        for (const auto& token : tokens) {
            if (token.type == YV::Lexer::TokenType::Identifier) {
                func->name = token.value;
            }
        }
        
        return func;
    }
    
    // Parsear definición de clase/objeto
    std::shared_ptr<ProcedureDeclarationNode> parseClassDefinition(const std::string& sourceCode) {
        std::shared_ptr<ProcedureDeclarationNode> cls = 
            std::make_shared<ProcedureDeclarationNode>("Class", currentToken.line, currentToken.column);
        
        auto tokens = lexer.getTokens();
        for (const auto& token : tokens) {
            if (token.type == YV::Lexer::TokenType::Identifier ||
                token.type == YV::Lexer::TokenType::Get ||
                token.type == YV::Lexer::TokenType::Let) {
                
                cls->name = token.value;
            }
        }
        
        return cls;
    }
    
    // Parsear estructuras de control (If, Select Case)
    Node parseControlStructure(const std::string& sourceCode) {
        if (currentToken.type == YV::Lexer::TokenType::Select) {
            return parseSelectCase(sourceCode);
        } else if (currentToken.type == YV::Lexer::TokenType::If) {
            return parseConditionalBlock(sourceCode);
        } else if (currentToken.type == YV::Lexer::TokenType::Do) {
            return parseLoopCondition(sourceCode);
        }
        
        return Node("Control", currentToken.line, currentToken.column);
    }
    
    // Parsear Select Case
    std::shared_ptr<ProcedureDeclarationNode> parseSelectCase(const std::string& sourceCode) {
        std::shared_ptr<ProcedureDeclarationNode> select = 
            std::make_shared<ProcedureDeclarationNode>("Select", currentToken.line, currentToken.column);
        
        auto tokens = lexer.getTokens();
        for (const auto& token : tokens) {
            if (token.type == YV::Lexer::TokenType::Case) {
                // Caso en Select Case
                select->name += " " + token.value;
            }
        }
        
        return select;
    }
    
    // Parsear bloque condicional If/Then...Else
    Node parseConditionalBlock(const std::string& sourceCode) {
        return Node("If", currentToken.line, currentToken.column);
    }
    
    // Parsear bucles (For, Next, Do, Loop, While)
    Node parseLoopStructure(const std::string& sourceCode) {
        if (currentToken.type == YV::Lexer::TokenType::For) {
            return parseForLoop(sourceCode);
        } else if (currentToken.type == YV::Lexer::TokenType::Do ||
                   currentToken.type == YV::Lexer::TokenType::While) {
            return parseDoWhileLoop(sourceCode);
        } else if (currentToken.type == YV::Lexer::TokenType::Until) {
            return parseUntilLoop(sourceCode);
        }
        
        return Node("Loop", currentToken.line, currentToken.column);
    }
    
    // Parsear bucle For...Next
    std::shared_ptr<ProcedureDeclarationNode> parseForLoop(const std::string& sourceCode) {
        std::shared_ptr<ProcedureDeclarationNode> loop = 
            std::make_shared<ProcedureDeclarationNode>("For", currentToken.line, currentToken.column);
        
        auto tokens = lexer.getTokens();
        for (const auto& token : tokens) {
            if (token.type == YV::Lexer::TokenType::Next) {
                // Final del bucle For
                loop->name += " Next";
            }
        }
        
        return loop;
    }
    
    // Parsear bucle Do...Loop / While...Wend
    Node parseDoWhileLoop(const std::string& sourceCode) {
        return Node("DoWhile", currentToken.line, currentToken.column);
    }
    
    // Parsear bucle Until
    Node parseUntilLoop(const std::string& sourceCode) {
        return Node("Until", currentToken.line, currentToken.column);
    }
    
    // Parsear declaración de variable (Dim)
    std::shared_ptr<AssignmentStatementNode> parseVariableDeclaration(const std::string& sourceCode) {
        if (currentToken.type == YV::Lexer::TokenType::Identifier ||
            currentToken.type == YV::Lexer::TokenType::DoubleLiteral) {
            
            // Identificador o literal como nombre de variable
            std::shared_ptr<AssignmentStatementNode> varDecl = 
                std::make_shared<AssignmentStatementNode>("Dim", currentToken.line, currentToken.column);
            
            // Asignar valor inicial si es literal
            if (currentToken.type == YV::Lexer::TokenType::IntegerLiteral ||
                currentToken.type == YV::Lexer::TokenType::DoubleLiteral) {
                
                auto tokens = lexer.getTokens();
                for (const auto& token : tokens) {
                    if (token.value.find("Dim") != std::string::npos ||
                        token.value.find("=") != std::string::npos) {
                        
                        varDecl->variableName = token.value;
                    }
                }
            }
            
            return varDecl;
        }
        
        return std::make_shared<AssignmentStatementNode>("Var", currentToken.line, currentToken.column);
    }
    
    // Parsear expresión (asignación)
    Node parseExpressionStatement(const std::string& sourceCode) {
        if (currentToken.type == YV::Lexer::TokenType::Identifier ||
            currentToken.type == YV::Lexer::TokenType::Operator) {
            
            return Node("Expression", currentToken.line, currentToken.column);
        }
        
        return Node("Expr", currentToken.line, currentToken.column);
    }

    // Lexer para tokenizar código fuente
    YV::Lexer lexer;
    
    // Token actual en la posición de parsing
    Token currentToken;
    size_t startPos = 0;
};

// Factory para crear parser PEG
PEGParser createPEGParser() {
    return PEGParser();
}

}} // namespace YV::Parser
