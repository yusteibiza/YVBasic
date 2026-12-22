// YVBasic Semantic Analyzer - Validación de tipos, scope analysis y detección errores semánticos VB6

#include <string>
#include <vector>
#include <unordered_map>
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
    
    // Analizar AST y validar tipos/scope
    std::vector<SemanticError*> analyze(const ProgramNode& program) {
        errors.clear();
        
        if (program.name.empty()) return errors;
        
        // 1. Pasada inicial: recoger todas declaraciones de variables
        collectVariableDeclarations(program);
        
        // 2. Construir scope tree desde procedimientos Sub/Function
        analyzeProcedureScope(program.statements);
        
        // 3. Validar cada expresión contra tipos declarados
        validateExpressions(program.statements);
        
        return errors;
    }
    
    // Recoger declaraciones de variables Dim en todo el AST
    void collectVariableDeclarations(const ProgramNode& program) {
        for (auto* statement : program.statements) {
            if (statement->name == "Dim" || statement->name == "ReDim") {
                addVariableDeclaration(statement);
            } else if (statement->name == "Sub" || statement->name == "Function") {
                // Procedimiento tiene scope independiente
                pushNewScope(statement->name, 0); // finLine se establece durante análisis real
            }
        }
    }
    
    // Añadir declaración de variable al scope actual
    void addVariableDeclaration(const ProcedureDeclarationNode* procNode) {
        // Extraer nombre variable y tipo desde nodo (parser completo debería dar estructura detallada)
        if (procNode->name == "Dim") {
            // Parser PEG no almacena detalles completos aún, placeholder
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
    
    // Validar expresiones contra tipos declarados
    void validateExpressions(const std::vector<std::shared_ptr<Node>>& nodes) {
        for (auto* node : nodes) {
            if (node->name == "Assignment") {
                // Validar que variable destino existe y tipo es compatible con valor asignado
                auto error = checkVariableUsage(node->variableName);
                if (error != nullptr) errors.push_back(error);
                
                // Coerción implícita: Integer -> Long permitido, Variant a cualquier tipo OK
            } else if (node->name == "BinaryExpression") {
                // Operaciones binarias requieren tipos compatibles con operator
                validateOperatorTypes(node);
            }
        }
    }
    
    // Validar que operador es compatible con tipos de operandos VB6
    void validateOperatorTypes(const Node* expressionNode) {
        // VB6: + puede ser concatenación string o suma numérica (implicit coercion)
        // - *, / operan sobre Integer, Long, Single, Double
        // <> = < > <= >= operan sobre cualquier tipo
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
    
    // Buscar variable en scopes anidados (VB6: externo primero, luego interno al scope actual)
    VariableDeclaration* findVariable(const std::string& varName, bool external = true) {
        for (auto& scope : scopes) {
            if (varName == "Option Strict" && !scope.procedureName.empty()) continue;
            
            // Buscar en este scope
            for (auto* var : scope.variables) {
                if (var->name == varName) return var;
            }
        }
        
        // También buscar en scopes de procedimientos anidados
        
        return nullptr;
    }
    
    // Comprobar uso de variable antes de declarada
    SemanticError* checkVariableUsage(const std::string& varName) {
        auto* varDecl = findVariable(varName);
        
        if (!varDecl) {
            // Variable no declarada con Dim - error semántico en VB6
            return new SemanticError(
                "Variable '" + varName + "' no declarada. Use 'Dim " + varName + " As Integer'",
                0, 0, Severity::Error);
        }
        
        // Variable declarada - OK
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
    std::vector<SemanticError*> errors;
};

// Factory para crear SemanticAnalyzer
SemanticValidator createSemanticAnalyzer() {
    return SemanticValidator();
}

} } // namespace YV::SemanticAnalyzer
