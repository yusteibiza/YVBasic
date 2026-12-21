// YVBasic Lexer - Lexer para Visual Basic 6
// Compilado con MSVC++ Clang/ClangC
// Genera tokens y los pasa al parser

#include <string>
#include <vector>
#include <unordered_map>
#include "llvm/Support/raw_ostream.h"
#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/Type.h"
#include "llvm/IR/BasicBlock.h"
#include "llvm/IR/InstBuilder.h"
#include "llvm/IR/Intrinsics.h"

// Definición de tokens para VB6
namespace YV { namespace Lexer {

enum class TokenType {
    // Palabras clave
    And, Or, Xor, Not, Eqv, Imp,
    
    Is, As, Static,
    Public, Private, Protected,
    Friend, Default,
    ByVal, ByRef, 
    Dim, Redim, Preserve,
    ReDim,
    
    Call, Sub, Function,
    Type, Class, Enum, Const, Modifiers,
    Select, Case,
    For, Next, Do, Loop, Until, While, Wend,
    If, Then, Else, ElseIf, EndIf,
    On, Goto, Gosub, Return, Resume, Restart, Erase,
    
    Property, Get, Set, Let, Class_Initialize, Class_Terminate,
    
    TrueKeyword, FalseKeyword, EmptyKeyword, NothingKeyword,
    
    To, Step,
    ModuloOperator, Rem,
    
    IntegerLiteral, LongLiteral, DoubleLiteral, SingleLiteral, StringLiteral, CharLiteral,
    Identifier, Operator, Punctuation, Comment, WhiteSpace, NewLine,
    EndOfInput, Error
};

struct Token {
    TokenType type;
    std::string value;
    int line;
    int column;
};

// Mapa de keywords VB6 a tokens
const std::unordered_map<std::string, TokenType> KEYWORDS = {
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
    {"Wend", TokenType::EndIf}, // Wend es sinónimo de Loop
    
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
    
    {"On Error GoTo", TokenType::Goto},
    {"Resume", TokenType::Resume},
    {"Restart", TokenType::Return},
    {"Erase", TokenType::Erase},
    
    {"Dim", TokenType::Dim},
    {"Redim", TokenType::Redim},
    {"Preserve", TokenType::Preserve},
    
    {"Class_Initialize", TokenType::Class_Initialize},
    {"Class_Terminate", TokenType::Class_Terminate},
};

// Operadores
const std::unordered_map<std::string, TokenType> OPERATORS = {
    {"="},
    {">"},
    {"<"},
    {"<>"},
    {"<>"},
    {"<>"},
    {"And"},
    {"Or"},
    {"Xor"},
    {"Not"},
    {"Eqv"},
    {"Imp"},
    {"Mod"}
};

TokenType parseIdentifier(const std::string& str) {
    if (KEYWORDS.count(str)) {
        return KEYWORDS.at(str);
    }
    
    // Operadores binarios/ternarios
    if (str == "=") return TokenType::Eq;
    if (str == "<") return TokenType::Lt;
    if (str == ">") return TokenType::Gt;
    if (str == "<=") return TokenType::Le;
    if (str == ">=") return TokenType::Ge;
    if (str == "<>") return TokenType::Ne;
    if (str == "+") return TokenType::Plus;
    if (str == "-") return TokenType::Minus;
    if (str == "*") return TokenType::Mul;
    if (str == "/") return TokenType::Div;
    if (str == "\\") return TokenType::IntDiv; // División entera VB6
    if (str == "^") return TokenType::Pow;
    
    return TokenType::Identifier;
}

}}
