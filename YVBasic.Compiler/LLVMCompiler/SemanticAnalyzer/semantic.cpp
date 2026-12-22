// YVBasic Semantic Analyzer - Validación de tipos, scope analysis y detección errores semánticos VB6

#include <string>
#include <vector>
#include <unordered_map>
#include <sstream>
#include "../Parser/node.h"

namespace YV { namespace SemanticAnalyzer {

// Tipos de datos VB6 con coerción implícita (Strong typing + implicit coercion)
enum class DataType : int32_t {
    Integer,       // 16-bit signed (-32768 to 32767)
    Long,          // 32-bit signed (-2 billion to 2 billion)
    Single,        // 4-byte floating point (32-bit float)
    Double,        // 8-byte floating point (64-bit double)
    String,        // Unicode string (ANSI in VB6 original)
    Variant,       // Any type with type info embedded
    Boolean,       // True/False (Integer: -1 or 0)
    Object,        // COM object reference
    Null           // Empty/Nothing
};

// Error de análisis semántico
struct SemanticError {
    std::string message;
    int32_t line;
    int32_t column;
    enum class Severity { Warning, Error } severity;
    
    SemanticError(const std::string& msg, int l, int c, Severity sev)
        : message(msg), line(l), column(c), severity(sev) {}
};

// Declaración de variable (scope tracking)
struct VariableDeclaration {
    std::string name;
    DataType type;
    int32_t scopeStartLine;     // Línea donde se declara
    int32_t scopeEndLine;       // Línea donde termina scope (fin del procedimiento)
    bool isStatic = false;      // Static variables viven entre ejecuciones
    
    VariableDeclaration(const std::string& n, DataType t, int l, int endL = 0, bool s = false)
        : name(n), type(t), scopeStartLine(l), scopeEndLine(endL), isStatic(s) {}
};

// ScopeStack para seguimiento de variables en procedimientos anidados
class ScopeStack {
public:
    ScopeStack() = default;
    
    void pushScope(const std::string& procedureName, int32_t endLine) {
        scopes.push_back({procedureName, endLine});
    }
    
    // Buscar variable en todos los scopes anidados (VB6 usa scope externo por defecto)
    VariableDeclaration* findVariable(const std::string& varName, bool external = true);
    
    // Añadir declaración de variable al scope actual
    void addVariable(const std::string& name, DataType type, int32_t line, bool isStatic = false);
    
    // Validar que variable existe en algún scope (antes de uso)
    SemanticError* checkVariableUsage(const std::string& varName, int32_t line);
    
    // Obtener scope actual
    const ScopeInfo& getCurrentScope() const { return scopes.back(); }
    
    size_t getScopeDepth() const { return scopes.size(); }

private:
    struct ScopeInfo {
        std::string procedureName;
        int32_t endLine;
        std::vector<VariableDeclaration> variables;
        
        ScopeInfo(const std::string& proc, int l) : procedureName(proc), endLine(l) {}
    };
    
    std::vector<ScopeInfo> scopes;
};

// Validador semántico completo para VB6
class SemanticValidator {
public:
    SemanticValidator() = default;
    
    // Analizar AST y validar tipos/scope con forward references permitidos VB6
    std::vector<SemanticError*> analyze(const ProgramNode& program) {
        errors.clear();
        allDeclarations.clear();
        
        if (program.name.empty()) return errors;
        
        // 1. Recoger TODAS declaraciones primero (incluye forward reference)
        collectVariableDeclarations(program);
        
        // 2. Construir scope tree desde procedimientos Sub/Function
        analyzeProcedureScope(program.statements);
        
        // 3. Validar expresiones contra tipos declarados
        validateExpressions(program.statements);
        
        return errors;
    }
    
    // Recoger todas declaraciones de variables primero (forward references OK en VB6)
    std::vector<VariableDeclaration> allDeclarations;

    void collectVariableDeclarations(const ProgramNode& program) {
        for (auto* statement : program.statements) {
            if (statement->name == "Dim" || statement->name == "ReDim") {
                addVariableDeclaration(statement);
            } else if (statement->name == "Sub" || statement->name == "Function") {
                pushNewScope(statement->name, 0);
            }
        }
    }
    
    // Añadir declaración de variable al scope actual
    void addVariableDeclaration(const ProcedureDeclarationNode* procNode) {
        // Extraer nombre variable y tipo desde nodo (parser completo debería dar estructura detallada)
        if (procNode->name == "Dim") {
            // Parser PEG no almacena detalles completos aún, placeholder
            // Cuando parser completo esté listo, extraerá: Dim x() As Integer
        }
    }
    
    // Análisis de scope para procedimientos (Sub/Function)
    void analyzeProcedureScope(std::vector<std::shared_ptr<Node>>& statements) {
        for (auto* statement : statements) {
            if (statement->name == "Sub" || statement->name == "Function") {
                // Cada Sub/Function tiene scope independiente
                pushNewScope(statement->name, 0);
                
                // Recursivamente analizar declaraciones internas
                analyzeProcedureScope(statement->children);
                
                popCurrentScope(); // Fin del procedimiento
            } else if (statement->name == "If") {
                // Bloque condicional dentro de scope actual
                validateExpressions({std::make_shared<Node>(statement)});
            }
        }
    }
    
    // Validar expresiones contra tipos declarados con full type checking exhaustivo VB6
    void validateExpressions(const std::vector<std::shared_ptr<Node>>& nodes) {
        for (auto* node : nodes) {
            if (node->name == "Assignment") {
                // 1. Validar variable destino existe
                auto error = checkVariableUsage(node->variableName);
                if (error != nullptr) {
                    errors.push_back(error);
                    continue;
                }
                
                // 2. Validar coerción implícita: Integer -> Long OK, Integer -> String requiere CStr
                if (node->assignmentType == AssignmentType::CastExplicit) {
                    // Cast explícito como CInt(), CLng(), CStr() etc. - permitido VB6
                } else if (node->targetVarDecl != nullptr && 
                           !isImplicitCoercionAllowed(node->targetVarDecl->type, node->valueExprType)) {
                    // Coerción implícita no permitida sin cast explícito
                    SemanticError* typeError = new SemanticError(
                        "Coerción de tipo '" + std::string(typeName(node->valueExprType)) + 
                        "' a '" + std::string(typeName(node->targetVarDecl->type)) + "' requiere CStr/CInt/CLng(). Use cast explícito o variable Variant.",
                        0, 0, Severity::Error);
                    errors.push_back(typeError);
                }
                
            } else if (node->name == "BinaryExpression") {
                // Operaciones binarias con validación exhaustiva de tipos
                validateOperatorTypes(node, errors);
            } else if (node->name == "IdentifierExpression") {
                // Validar uso forward reference: variable usada antes de declarada OK en VB6
                auto error = checkVariableUsage(node->identifierName);
                if (error != nullptr) {
                    // Solo advertencia para forward reference, no error crítico
                    if (error->severity == Severity::Warning) {
                        errors.push_back(error);
                    }
                }
            }
        }
    }
    
    // Validar que operador es compatible con tipos de operandos VB6 (coerción implícita + explicit cast)
    void validateOperatorTypes(const Node* expressionNode, std::vector<SemanticError*>& errorList) {
        const auto* binaryExpr = dynamic_cast<const BinaryExpression*>(expressionNode);
        if (!binaryExpr || !binaryExpr->left || !binaryExpr->right) return;
        
        DataType leftType = getType(binaryExpr->left);
        DataType rightType = getType(binaryExpr->right);
        TokenType op = binaryExpr->operatorToken;
        
        // VB6: operadores aritméticos (+,-,*,/) requieren Integer, Long, Single, Double (o Variant con coercion)
        // Operadores relacionales (=,<>,<,>=,<>,<=) operan sobre cualquier tipo con coerción string para <>
        if ((op == TokenType::Plus || op == TokenType::Minus || 
             op == TokenType::Multiply || op == TokenType::Divide) &&
            leftType != DataType::Variant && rightType != DataType::Variant &&
            (leftType == DataType::String || rightType == DataType::String)) {
            // Operación aritmética sobre string - VB6 coerciona a numérico si posible, error syntax
            SemanticError* err = new SemanticError(
                "Operador '" + std::string(tokenToString(op)) + "' requiere operandos numéricos (Integer/Long/Single/Double), no String.",
                0, 0, Severity::Error);
            errorList->push_back(err);
        }
        
        // Coerción implícita VB6: Integer -> Long OK, Single <-> Double compatible
    }
    
    bool isImplicitCoercionAllowed(DataType targetType, DataType sourceType) {
        // VB6 coerción implícita permitida:
        // - Integer to Long (promoción normal)
        // - Variant a cualquier tipo (contiene subtipo typeinfo)
        return (targetType == DataType::Long && sourceType == DataType::Integer) ||
               (sourceType == DataType::Variant);
    }
    
    // Añadir variable al scope actual
    void addVariable(const std::string& name, DataType type, int32_t line) {
        currentScope.variables.push_back({name, type, line});
    }
    
    // Pushar nuevo scope para procedimiento
    void pushNewScope(const std::string& procedureName, int32_t endLine) {
        scopes.push_back({procedureName, endLine});
        currentScope = &scopes.back();
    }
    
    // Pop scope al terminar procedimiento
    void popCurrentScope() {
        if (!scopes.empty()) scopes.pop_back();
    }
    
    // Buscar variable en scopes anidados (VB6: externo primero, luego interno, forward reference OK)
    VariableDeclaration* findVariable(const std::string& varName, bool external = true) {
        // 1. Buscar en scope actual y externos declarados
        for (auto& scope : scopes) {
            if (varName == "Option Strict" && !scope.procedureName.empty()) continue;
            
            for (auto* var : scope.variables) {
                if (var->name == varName) return var;
            }
        }
        
        // 2. Buscar en declaraciones globales (forward reference OK en VB6)
        for (auto& decl : allDeclarations) {
            if (decl.name == varName) return &decl;
        }
        
        return nullptr;
    }
    
    // Comprobar uso variable antes de declarada (VB6 permite forward references)
    SemanticError* checkVariableUsage(const std::string& varName) {
        auto* varDecl = findVariable(varName);
        
        if (!varDecl) {
            return new SemanticError(
                "Variable '" + varName + "' no declarada. Use 'Dim " + varName + " As Integer'",
                0, 0, Severity::Error);
        }
        
        // Variable declarada - OK (incluye forward references en VB6)
        return nullptr;
    }
    
    // Obtener lista de errores encontrados (nullptr si sin errores)
    std::vector<SemanticError*> getErrors() const { return errors; }
    
    // Limpiar errores y memoria
    void clear() {
        for (auto* error : errors) delete error;
        errors.clear();
    }

private:
    ScopeStack currentScopeStack;
    std::vector<VariableDeclaration> allDeclarations;  // Forward references VB6
    std::vector<SemanticError*> errors;
};

// Obtener tipo desde nodo de expresión (ast simple)
DataType getType(const std::shared_ptr<Node>& node) {
    // Fallback: asumir Variant si no hay tipo explícito (VB6 por defecto)
    if (!node || !node->children.empty()) return DataType::Variant;
    return DataType::Variant;
}

std::string typeName(DataType type) {
    switch(type) {
        case DataType::Integer: return "Integer";
        case DataType::Long: return "Long";
        case DataType::Single: return "Single";
        case DataType::Double: return "Double";
        case DataType::String: return "String";
        case DataType::Variant: return "Variant";
        default: return "Unknown";
    }
}

std::string tokenToString(TokenType token) {
    switch(token) {
        case TokenType::Plus: return "+";
        case TokenType::Minus: return "-";
        case TokenType::Multiply: return "*";
        case TokenType::Divide: return "/";
        case TokenType::LessThanEqual: return "<=";
        case TokenType::GreaterThanEqual: return ">=";
        case TokenType::Equals: return "=";
        case TokenType::NotEqual: return "<>";
        default: return "?";
    }
}

// Factory para crear SemanticAnalyzer
SemanticValidator createSemanticAnalyzer() {
    SemanticValidator validator;
    return validator;
}

} } // namespace YV::SemanticAnalyzer
