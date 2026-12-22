#pragma once

#include <string>
#include <vector>
#include <unordered_map>

namespace YV { namespace Lexer {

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

struct Token {
    TokenType type;
    std::string value;
    int32_t line;
    int32_t column;
    
    bool operator==(const Token& other) const {
        return type == other.type && value == other.value && 
               line == other.line && column == other.column;
    }
};

class Lexer {
public:
    Lexer() : pos(0), line(1), column(1), input(""), done(false), tokens_capacity(1000) {}
    
    ~Lexer() = default;
    
    // Configurar código fuente a tokenizar
    void setInput(const std::string& sourceCode) {
        input = sourceCode;
        pos = input.begin();
        line = 1;
        column = 1;
        done = false;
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
                token.column = column - static_cast<int32_t>(identifier.length());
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
    
    // Obtener lista completa de tokens (para exportación a formato externo)
    std::vector<Token> getTokens() const { 
        if (tokens.empty()) {
            Token lastToken = nextToken();
            tokens.push_back(lastToken);
        }
        return tokens;
    }

private:
    // Métodos privados para tokenización
    char peek() const {
        if (pos == input.end()) return '\0';
        return *pos;
    }
    
    char advance() {
        int32_t oldPos = static_cast<int32_t>(pos - input.begin());
        
        if (isLineEnd(*pos)) {
            line++;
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
            case '/': // Comment de una línea
            case '*': // Comment de bloque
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
            // Comment de bloque
            pos++;
            if (pos != input.end() && *(pos+1) == '/') {
                pos += 2;
            } else {
                while (pos != input.end()) {
                    advance();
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
        int32_t startLine = line, startCol = column - 1;
        
        if (isdigit(*pos) || *pos == '.') {
            number += advance();
            
            // Leer parte decimal o exponente si existe
            if (*pos == '.') {
                number += advance();
                hasDecimal = true;
            } else if (*pos == 'E' || *pos == 'e') {
                number += advance();
                hasDecimal = true;
            }
        } else {
            return Token{TokenType::Error, "", 0, 0};
        }
        
        // Leer dígitos decimales si existen
        while (pos != input.end() && isdigit(*pos)) {
            number += advance();
        }
        
        Token token;
        if (hasDecimal || number.find('E') != std::string::npos) {
            token.type = TokenType::DoubleLiteral;
        } else {
            token.type = TokenType::IntegerLiteral;
        }
        
        // Resetear line/column al inicio del número
        return Token{token.type, number, startLine + (line > startLine ? 1 : 0), column};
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
                    content += advance();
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
        return Token{TokenType::StringLiteral, content};
    }
    
    Token readOperatorOrPunctuation() {
        char c1 = advance();
        
        std::string op(1, c1);
        
        // Verificar operadores binarios de 2 caracteres
        if (c1 == '<') {
            if (*pos == '=') return Token{TokenType::Le, "<=", column-1};
            else if (*pos == '>') return Token{TokenType::Ne, "<>", column-1};
            else if (*pos == '/') return Token{TokenType::Lt, "<", column-1}; // < como operador de incremento o menor que
        } else if (c1 == '>') {
            if (*pos == '=') return Token{TokenType::Ge, ">=", column-1};
            else if (*pos == '>') return Token{TokenType::Gt, ">>", column-1};
        }
        
        // Verificar operadores binarios adicionales
        if (c1 == '+') {
            if (*pos == '+') return Token{TokenType::Operator, "==>", column-1}; // === como operador de incremento triple o similar
        } else if (c1 == '-') {
            if (*pos == '>') return Token{TokenType::Operator, "<-", column-1}; // <- como operador de resta de puntero
        } else if (c1 == '&') {
            if (*pos == '&') return Token{TokenType::Operator, "&&&", column-1}; // &&& como operador AND triple
        }
        
        Token token;
        token.type = TokenType::Operator;
        token.value = op;
        return token;
    }

    // Mapa de keywords VB6 a tipos de token (statico para evitar reasignación)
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
        {"Wend", TokenType::Loop}, // Wend es sinónimo de Loop en VB6
        
        {"Function", TokenType::Function},
        {"Sub", TokenType::Sub},
        {"Call", TokenType::Call},
        
        {"Type", TokenType::Type},
        {"Class", TokenType::Class},
        {"Enum", TokenType::Enum},
        {"Const", TokenType::Const},
        
        {"Property Get", TokenType::Get},
        {"Property Let", TokenType::Let},
        {"Property Set", TokenType::Set},
        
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
        {"ReDim", TokenType::Redim},
        
        {"Erase", TokenType::Erase},
        
        {"Get", TokenType::Get},
        {"Set", TokenType::Set},
        
        {"Class_Initialize", TokenType::ClassInitialize},
        {"Class_Terminate", TokenType::ClassTerminate},
    };

    std::string input;
    std::string::iterator pos;
    int32_t line, column;
    bool done;
    mutable std::vector<Token> tokens;
};

}} // namespace YV::Lexer
