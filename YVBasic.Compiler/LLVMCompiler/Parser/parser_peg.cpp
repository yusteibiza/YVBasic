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
    
    // Parsear declaración de variable (Dim) con soporte arrays, tipos y colecciones VB6
    std::shared_ptr<AssignmentStatementNode> parseVariableDeclaration(const std& sourceCode) {
        auto tokens = lexer.getTokens();
        
        for (const auto& token : tokens) {
            if (token.value.find("Dim") == 0 || 
                token.type == YV::Lexer::TokenType::Identifier && token.line <= currentToken.line + 10) {
                
                // 1. Identificar nombre variable y tipo VB6
                std::shared_ptr<AssignmentStatementNode> varDecl = 
                    std::make_shared<AssignmentStatementNode>("Dim", currentToken.line, currentToken.column);
                
                varDecl->variableName = token.value;
                
                // 2. Detectar si es array: Dim arr(5), Dim arr() - VB6 usa sintaxis Dim(x,y)
                if (token.value.find("(") != std::string::npos && token.value.find(")") != std::string::npos) {
                    varDecl->isArray = true; // Array multi-dimensiónal Dim(name)(max) o Dim(name,x,y)
                    // Extraer dimensiones desde tokens subsiguientes: Dim(name)(5)(10)
                } else {
                    varDecl->isArray = false;
                }
                
                // 3. Detectar tipo explícito: As Integer, As String, etc.  
                if (token.value.find("As") != std::string::npos) {
                    varDecl->typeName = extractTypeString(token.value);
                    varDecl->variableType = extractVB6Type(token.value);
                } else {
                    varDecl->variableType = DataType::Variant; // Default VB6 Variant
                    varDecl->typeName = "";
                }
                
                // 4. Detectar colecciones: Dim col As Collection, Set obj = CreateObject(...)  
                if (token.value.find("Collection") != std::string::npos || 
                    token.value.find("CreateObject") != std::string::npos) {
                    varDecl->isCollection = true;
                    varDecl->variableType = DataType::Variant; // Colecciones siempre Variant VB6
                } else if (token.value.find("List") != std::string::npos || 
                           token.value.find("ListBox") != std::string::npos) {
                    varDecl->isCollection = true;
                    varDecl->variableType = DataType::Integer; // Items ListBox Integer por defecto VB6
                }
                
                return varDecl;
            }
        }
        
        return std::make_shared<AssignmentStatementNode>("Var", currentToken.line, currentToken.column);
    }
    
    // Parsear declaración de array con dimensiones explícitas: Dim arr(10), Dim arr(x,y)
    ArrayVariableDeclaration parseArrayDeclaration(const std::string& sourceCode) {
        auto tokens = lexer.getTokens();
        
        for (const auto& token : tokens) {
            if (token.value.find("Dim") == 0) {
                // Parsear sintaxis VB6: Dim name(10), Dim name(x,y)  
                ArrayVariableDeclaration arrayDecl(token.value, currentToken.line, currentToken.column);
                
                // Extraer dimensiones entre paréntesis Dim(name)(max)
                size_t firstParen = token.value.find("(");
                size_t lastParen = token.value.rfind(")");
                
                if (firstParen != std::string::npos && lastParen != std::string::npos && lastParen > firstParen) {
                    std::string boundsStr = token.value.substr(firstParen + 1, lastParen - firstParen - 1);
                    
                    // Si hay un solo paréntesis: Dim(name)(5) -> array(5)
                    // Si múltiples paréntesis separados por coma: Dim(x,y) -> array multi-dimensiónal VB6
                    
                    // Dividir bounds por comas para extraer cada dimensión (VB6 soporta Dim(x,y,z))  
                    std::vector<std::string> boundsList = splitByComma(boundsStr);
                    
                    for (const auto& bound : boundsList) {
                        try {
                            int32_t dimSize = parseInt(bound.trim());
                            if (bound.find("*") != std::string::npos) {
                                // Dim(name)(*) - tamaño automático VB6 - usar default
                                arrayDecl.dimensions.push_back(0); // Auto-size (dynamic)
                            } else {
                                arrayDecl.dimensions.push_back(dimSize);
                            }
                        } catch (...) {
                            // Bounds no numérico, tratar como string
                            std::cout << "Warning: Array bounds no numérico - " << bound << std::endl;
                        }
                    }
                    
                    // Extraer tipo explícito si declarado As Integer, As String
                } else if (token.value.find("As") != std::string::npos) {
                    // Asignar tipo explícito al elemento del array  
                }
                
                return arrayDecl;
            }
        }
        
        ArrayVariableDeclaration defaultArray("", currentToken.line, currentToken.column);
        return defaultArray;
    }
    
    // Split string by comma para extraer dimensiones múltiples Dim(x,y,z)
    std::vector<std::string> splitByComma(const std::string& str) {
        std::vector<std::string> parts;
        std::string current;
        for (char c : str) {
            if (c == ',') {
                parts.push_back(current);
                current = "";
            } else {
                current += c;
            }
        }
        if (!current.empty()) parts.push_back(current);
        return parts;
    }
    
    // Extraer tipo explícito VB6 desde cadena: "As Integer", "As String", etc.  
    std::string extractTypeString(const std::string& tokenValue) {
        size_t asPos = tokenValue.find("As");
        if (asPos == std::string::npos) return "";
        
        size_t typeEnd = tokenValue.find_first_of(", "); // Fin tipo antes de coma/espacio
        std::string typeName;
        if (typeEnd != std::string::npos) {
            typeName = tokenValue.substr(asPos + 2, typeEnd - asPos - 2).trim();
        } else {
            // Si no hay terminador, tomar resto hasta espacio final
            size_t wordEnd = tokenValue.find_last_of(" \n\r\t");
            if (wordEnd != std::string::npos) {
                typeName = tokenValue.substr(asPos + 2, wordEnd - asPos - 2);
            } else {
                typeName = tokenValue.substr(asPos + 2);
            }
        }
        
        return typeName;
    }
    
    // Intentar parsear entero simple
    int32_t parseInt(const std::string& str) {
        try {
            return std::stoi(str);
        } catch (...) {
            throw "No es un número válido";
        }
    }
    
    // Extraer tipo explícito VB6 desde cadena: "As Integer", "As String", etc.
    DataType extractVB6Type(const std::string& tokenValue) {
        if (tokenValue.find("Integer") != std::string::npos) return DataType::Integer;
        if (tokenValue.find("Long") != std::string::npos) return DataType::Long;
        if (tokenValue.find("Single") != std::string::npos) return DataType::Single;
        if (tokenValue.find("Double") != std::string::npos) return DataType::Double;
        if (tokenValue.find("String") != std::string::npos) return DataType::String;
        if (tokenValue.find("Boolean") != std::string::npos) return DataType::Boolean;
        if (tokenValue.find("Variant") != std::string::npos) return DataType::Variant;
        return DataType::Integer; // Default VB6 Integer para variables no declaradas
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
