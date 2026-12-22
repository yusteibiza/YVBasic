#pragma once

#include <string>
#include <vector>
#include "../Lexer/lexer_complete.h"

namespace YV { namespace Parser {

// Representación Intermedia (IR) - Nodo AST simplificado
struct Node {
    std::string name;
    int32_t line;
    int32_t column;
};

// LiteralExpressionNode
struct LiteralExpressionNode : public Node {
    int value;
    LiteralExpressionNode(int val, int32_t line, int32_t col) 
        : Node("LiteralExpression", line, col), value(val) {}
};

// IdentifierExpressionNode  
struct IdentifierExpressionNode : public Node {
    std::string identifier;
    IdentifierExpressionNode(const std::string& id, int32_t line, int32_t col)
        : Node(id, line, col), identifier(id) {}
};

// BinaryExpressionNode
struct BinaryExpressionNode : public Node {
    std::vector<std::shared_ptr<Node>> left;
    char operatorChar;
    std::vector<std::shared_ptr<Node>> right;
    
    BinaryExpressionNode(int32_t line, int32_t col) 
        : Node("BinaryExpression", line, col), operatorChar('+') {}
};

// UnaryExpressionNode  
struct UnaryExpressionNode : public Node {
    char operatorChar;
    std::vector<std::shared_ptr<Node>> operand;
    
    UnaryExpressionNode(int32_t line, int32_t col) 
        : Node("UnaryExpression", line, col), operatorChar('-') {}
};

// AssignmentStatementNode
struct AssignmentStatementNode : public Node {
    std::string variableName;
    DataType variableType = DataType::Variant;       // Integer, Long, String, Variant, etc.
    bool isArray = false;                             // Array Dim(name) o Dim(name,x,y)  
    int arrayDim1 = 0;                                // Dim(name)(max) primera dimensión
    int arrayDim2 = 0;                                // Dim(name,x,y) segunda dimensión
    std::string typeName = "";                        // As Integer, As String literal tipo VB6
    bool isCollection = false;                        // Collection, List (VB6 ListBox/ListBox)
    
    AssignmentStatementNode(const std::string& var, int32_t line, int32_t col)
        : Node(var, line, col), variableName(var) {}
};

// ArrayVariableDeclaration - Declaración de array VB6 con múltiples dimensiones
struct ArrayVariableDeclaration : public Node {
    std::string arrayName;                            // Nombre base del array (sin dimensiones)
    std::vector<int32_t> dimensions;                  // Vec dim: Dim(name)(5) -> [5] o Dim(x,y) -> [x,y]
    DataType elementType = DataType::Variant;          // Elemento tipo (Integer, String, Variant)
    bool hasDefault = true;                           // Array con dimensiones predeterminadas VB6
    
    ArrayVariableDeclaration(const std::string& arrName, int32_t line, int32_t col)
        : Node(arrName, line, col), arrayName(arrName) {}
};

// CollectionDeclaration - Colección VB6: Dim col As New Collection, Set obj = CreateObject(...)
struct CollectionDeclaration : public Node {
    std::string collectionName;                       // Nombre colección
    DataType targetType = DataType::Variant;           // Type de elemento Collection/List
    bool isNew = true;                                // As New inicializado inmediatamente VB6
    
    CollectionDeclaration(const std::string& collName, int32_t line, int32_t col)
        : Node(collName, line, col), collectionName(collName) {}
};

// ProcedureDeclarationNode
struct ProcedureDeclarationNode : public Node {
    std::string name;
    std::vector<std::shared_ptr<Node>> statements;
    
    ProcedureDeclarationNode(const std::string& procName, int32_t line, int32_t col)
        : Node(procName, line, col), name(procName) {}
};

// ProgramNode
struct ProgramNode : public Node {
    std::vector<std::shared_ptr<Node>> statements;
    
    ProgramNode() : Node("Program", 0, 0) {}
};

// AST - Árbol Sintáctico Abstracto
using AST = std::shared_ptr<ProgramNode>;

}} // namespace YV::Parser
