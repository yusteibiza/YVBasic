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
    std::vector<std::shared_ptr<Node>> expression;
    
    AssignmentStatementNode(const std::string& var, int32_t line, int32_t col)
        : Node(var, line, col), variableName(var) {}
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
