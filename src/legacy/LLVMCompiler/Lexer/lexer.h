#pragma once

#include <string>
#include "lexer.cpp" // Incluir para forward declarations

namespace YV { namespace Lexer {

class Lexer {
public:
    Lexer() : pos(0), line(1), column(1), input(""), done(false) {}
    
    ~Lexer() = default;
    
    void setInput(const std::string& sourceCode);
    void skipWhitespace();
    Token nextToken();
    
    int getCurrentLine() const { return line; }
    int getCurrentColumn() const { return column; }
    bool isDone() const { return done; }

private:
    char currentChar() const;
    char previousChar() const;
    void skipComments();
    Token readStringLiteral();
    Token readNumberLiteral();
    
    std::string input;
    std::string::iterator pos;
    int line, column;
    bool done;
};

// Factory para crear lexer y generar IR de LLVM
class CodeGenerator {
public:
    // Genera tokens y exporta a formato intercambiable (JSON o binario)
    void generateIR(const std::string& sourceCode, llvm::Module& module);
    
    // Exportar AST a formato externo para integración con IDE C#
    std::vector<Token> getTokens() const { return tokens; }

private:
    Lexer lexer;
    std::vector<Token> tokens;
};

}}
