// YVBasic Lexer Main - Programa principal para probar el lexer C++
// Genera tokens de VB6 y exporta a formato intercambiable (JSON o LLVM IR)

#include <iostream>
#include <string>
#include "lexer_complete.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <source_file.vb>" << std::endl;
        return 1;
    }
    
    // Leer archivo de entrada
    std::ifstream file(argv[1]);
    if (!file.is_open()) {
        std::cerr << "Error: No se puede abrir el archivo: " << argv[0] << std::endl;
        return 1;
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string sourceCode = buffer.str();
    
    // Tokenizar con lexer
    YV::Lexer::Lexer lexer;
    lexer.setInput(sourceCode);
    
    auto tokens = lexer.getTokens();
    
    // Exportar tokens a stdout en formato JSON (para integración con IDE)
    std::cout << "[";
    for (const auto& token : tokens) {
        std::cout << "{";
        std::cout << "\"line\": " << token.line << ",";
        std::cout << "\"column\": " << token.column << ",";
        
        // Convertir TokenType enum a string para JSON
        switch (static_cast<int32_t>(token.type)) {
            case 0: std::cout << "\"type\": \"EndOfInput\""; break;
            case 1: std::cout << "\"type\": \"Identifier\""; break;
            case 2: std::cout << "\"type\": \"Operator\""; break;
            case 3: std::cout << "\"type\": \"Punctuation\""; break;
            case 4: std::cout << "\"type\": " << (token.type == YV::Lexer::TokenType::StringLiteral ? "\"StringLiteral\"" : "") << std::endl; break;
            default: std::cout << "\"type\": \"Unknown\""; break;
        }
        
        std::cout << ",\"value\": \"" << token.value << "\"}";
    }
    std::cout << "]" << std::endl;
    
    return 0;
}
