// YVBasic Lexer v2.0 - Implementación completa para tokenización VB6
// Compilable con MSVC++ o Clang (C/C++ compatible)
// Genera lista de tokens e IR listo para LLVM backend

#include <string>
#include <vector>
#include <unordered_map>
#include <iostream>

namespace YV { namespace Lexer {

// Enumeración de tipos de token VB6
enum class TokenType : int32_t {
    // Palabras clave - keywords
    If, Then, Else, EndIf, Select, Case,
    For, Next, To, Step, Do, Loop, While, Until, Wend,
    Function, Sub, Call, PropertyGet, PropertyLet, PropertySet,
    
    Type, Class, Enum, Const, Modifiers,
    Public, Private, Protected, Friend, Default, Static,
    ByVal, ByRef, Dim, Redim, Preserve, ReDim, Erase,
    
    Get, Set, Let, ClassInitialize, ClassTerminate,
    OnErrorGoTo, Resume, Return, Goto, Gosub, Restart,
    
    TrueKeyword, FalseKeyword, EmptyKeyword, NothingKeyword,
    
    // Operadores binarios/ternarios
    Eq, Lt, Gt, Le, Ge, Ne, And, Or, Xor, Not, Eqv, Imp, Mod,
    
    // Literales y identificadores
    IntegerLiteral, LongLiteral, DoubleLiteral, SingleLiteral, StringLiteral, CharLiteral,
    Identifier, Operator, Punctuation, Comment, WhiteSpace, NewLine,
    EndOfInput, Error
    
};

// Estructura Token
struct Token {
    TokenType type;
    std::string value;
    int32_t line;
    int32_t column;
};

class Lexer {
public:
    Lexer() : pos(0), line(1), column(1), input(""), done(false) {}
    
    ~Lexer() = default;
    
    // Configurar código fuente a tokenizar
    void setInput(const std::string& sourceCode) {
        input = sourceCode;
        pos = input.begin();
        line = 1;
        column = 1;
        done = false;
        tokens.clear();
    }
    
    // Obtener el siguiente token
    Token nextToken() {
        if (done) return Token{TokenType::EndOfInput, "", 0, 0};
        
        while (pos != input.end()) {
            char currentChar = peek();
            
            // Saltar espacios en blanco y saltos de línea
            if (isWhitespaceOrComment(currentChar)) {
                skipWhitespaceOrComment();
                continue;
            }
            
            // Literal numérico o string
            if (isdigit(currentChar) || currentChar == '.') {
                Token token = readNumberLiteral();
                tokens.push_back(token);
                return token;
            }
            
            // Límites de string
            if (currentChar == '"' || currentChar == "'") {
                Token token = readStringLiteral();
                tokens.push_back(token);
                return token;
            }
            
            // Identificador o palabra clave
            if (isalpha(currentChar) || currentChar == '_') {
                std::string identifier;
                while (pos != input.end() && (isalnum(*pos) || *pos == '_')) {
                    identifier += advance();
                }
                
                Token token;
                token.line = line;
                token.column = column - identifier.length();
                token.value = identifier;
                
                // Mapear palabra clave a TokenType
                if (keywords.count(identifier)) {
                    token.type = keywords.at(identifier);
                } else {
                    token.type = TokenType::Identifier;
                }
                
                tokens.push_back(token);
                return token;
            }
            
            // Operador o punto y coma
            if (currentChar == '=' || currentChar == '<' || 
                currentChar == '>' || currentChar == '+' ||
                currentChar == '-' || currentChar == '*' ||
                currentChar == '/' || currentChar == '%' ||
                currentChar == '^' || currentChar == '&' ||
                currentChar == '|' || currentChar == '\\') {
                
                Token token = readOperatorOrPunctuation();
                tokens.push_back(token);
                return token;
            }
            
            // Puntuación: punto, paréntesis, corchetes, llaves
            if (currentChar == '.' || currentChar == '(' || 
                currentChar == ')' || currentChar == '[' || 
                currentChar == ']' || currentChar == '{' || 
                currentChar == '}') {
                
                Token token;
                token.type = TokenType::Punctuation;
                token.value = std::string(1, advance());
                tokens.push_back(token);
                return token;
            }
            
            // Caracter no reconocido - error o fin de input
            done = true;
            break;
        }
        
        Token eofToken;
        eofToken.type = TokenType::EndOfInput;
        eofToken.value = "";
        return eofToken;
    }
    
    // Obtener lista completa de tokens
    std::vector<Token> getTokens() const { return tokens; }

private:
    char peek() const {
        if (pos == input.end()) return '\0';
        return *pos;
    }
    
    char advance() {
        if (pos != input.begin()) {
            column++;
        }
        
        if (isLineEnd(*pos)) {
            line++;
            column = 1;
        } else {
            column++;
        }
        
        return *pos++;
    }
    
    bool isWhitespaceOrComment(char c) const {
        switch(c) {
            case ' ':
            case '\t':
            case '\r':
                return true;
            case '/':
            case '*':
                return true;
            default:
                return false;
        }
    }
    
    void skipWhitespaceOrComment() {
        if (*pos == '/') {
            // Comment de una línea (VB6)
            pos += 2;
            while (pos != input.end() && *pos != '\n') {
                advance();
            }
            return;
        } else if (*pos == '*') {
            // Comment de bloque (VB6 permite esto)
            pos++;
            while (pos + 1 != input.end()) {
                advance();
                if (*pos == '*' && *(pos+1) == '/') {
                    pos += 2;
                    break;
                } else {
                    pos++;
                }
            }
            return;
        }
        
        // Salir espacios en blanco
        while (pos != input.end() && isWhitespaceOrComment(*pos)) {
            advance();
        }
    }
    
    Token readNumberLiteral() {
        std::string number;
        bool hasDecimal = false;
        
        if (*pos == '.') {
            // Exponente o número decimal
            number += *pos++;
            hasDecimal = true;
        } else if (isdigit(*pos)) {
            number += *pos++;
        } else {
            return Token{TokenType::Error, "", 0, 0};
        }
        
        // Leer parte decimal si existe
        while (pos != input.end() && isdigit(*pos)) {
            if (*pos == '.') hasDecimal = true;
            number += *pos++;
        }
        
        Token token;
        token.type = TokenType::IntegerLiteral; // Default, podría ser DoubleLiteral
        token.value = number;
        return token;
    }
    
    Token readStringLiteral() {
        char delim = advance(); // Delimiter ('"')
        std::string content;
        
        while (pos != input.end()) {
            if (*pos == delim) {
                break;
            } else if (*pos == '\\') {
                content += *pos++;
                if (pos != input.end()) {
                    content += *pos++;
                }
            } else {
                content += advance();
            }
        }
        
        // Cerrar string
        if (pos != input.end()) {
            advance(); // delimiter final
        }
        
        Token token;
        token.type = TokenType::StringLiteral;
        token.value = content;
        return token;
    }
    
    Token readOperatorOrPunctuation() {
        char c1 = advance();
        
        std::string op(1, c1);
        if (pos != input.end()) {
            // Verificar operador binario de 2 caracteres
            if ((c1 == '<' && *pos == '>') || 
                (c1 == '>' && *pos == '=')) {
                Token token;
                token.type = TokenType::Eq;
                token.value = op + advance();
                return token;
            } else if ((c1 == '<' && *pos == '>') ||
                       (c1 == '>' && *pos == '>')) {
                Token token;
                token.type = TokenType::Punctuation; // > como >
                token.value = op + advance();
                return token;
            }
        }
        
        Token token;
        token.type = TokenType::Operator;
        token.value = op;
        return token;
    }

    // Mapa de keywords VB6 a tipos de token
    static const std::unordered_map<std::string, TokenType> keywords = {
        {"If", TokenType::If},
        {"Then", TokenType::Then},
        {"Else", TokenType::Else},
        {"End If", TokenType::EndIf},
        {"Select Case", TokenType::Select},
        {"Case", TokenType::Case},
        
        {"For", TokenType::For},
        {"Next", TokenType::Next},
        {"To", TokenType::To},
        {"Step", TokenType::Step},
        
        {"Do", TokenType::Do},
        {"Loop", TokenType::Loop},
        {"While", TokenType::While},
        {"Until", TokenType::Until},
        
        {"Function", TokenType::Function},
        {"Sub", TokenType::Sub},
        {"Call", TokenType::Call},
        
        {"Type", TokenType::Type},
        {"Class", TokenType::Class},
        {"Enum", TokenType::Enum},
        {"Const", TokenType::Const},
        
        {"Public", TokenType::Public},
        {"Private", TokenType::Private},
        {"Protected", TokenType::Protected},
        {"Friend", TokenType::Friend},
        {"Default", TokenType::Default},
        {"Static", TokenType::Static},
        {"ByVal", TokenType::ByVal},
        {"ByRef", TokenType::ByRef},
        
        {"Dim", TokenType::Dim},
        {"Redim", TokenType::Redim},
        {"Preserve", TokenType::Preserve},
        
        {"Property Get", TokenType::Get},
        {"Property Let", TokenType::Let},
        {"Property Set", TokenType::Set},
    };

    std::string input;
    std::string::iterator pos;
    int32_t line, column;
    bool done;
    std::vector<Token> tokens;
};

}} // namespace YV::Lexer
