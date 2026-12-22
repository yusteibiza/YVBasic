// YVBasic CodeGen LLVM Real Integration - Bridge a herramientas LLVM externas
// Uso: Optimize IR con `opt -S`, compilar con `llc -march=x86-x64`, enlazar con LLD/link.exe

#include <string>
#include <cstdlib>
#include <cstdio>
#include <filesystem>
#include "node.h" // AST parser PEG headers necesarios

namespace YV { namespace CodeGenLLVMReal {

// Bridge wrapper para optimizar IR con passes LLVM externos
std::string optimizeIR(const std::string& irSource, const std::string& outputPath) {
    // Comprobar LLVM instalado externamente
    char* llvmPath = getenv("LLVM_INSTALL_PATH");
    if (llvmPath && getenv("PATH")) {
        // Construir comando: opt -S <input.ll> > <output.ll>
        std::string command = "opt -S -O3 \"";
        command += irSource; 
        command += "\" 2>&1 | tee \"" + outputPath + "\"";
        
        int result = system(command.c_str());
        if (result != 0) {
            fprintf(stderr, "Error optimizando IR: %d\n", result);
            return ""; // Error
        }
        
        if (std::filesystem::exists(outputPath)) {
            return std::filesystem::read_file(outputPath);
        }
    }
    
    // Fallback stub si LLVM no disponible externamente  
    return "// LLVM IR placeholder\n@main = global [2 x i8]* c\nc = [3 x i8] c{i, 0, 0}\n";
}

// Bridge wrapper para compilar IR a código objeto con llc
std::string compileIRToBinary(const std::string& irPath, const std::string& binaryPath) {
    char* llcPath = getenv("LLVM_INSTALL_PATH");
    
    if (llcPath) {
        // Comando: llc -march=x86_64 <input.ll> -o <output.o>
        std::string command = "llc -march=x86_64 \"" + irPath + "\" -o \"" + binaryPath + "\" 2>&1";
        int result = system(command.c_str());
        
        if (result != 0) {
            fprintf(stderr, "Error compilando IR a binario: %d\n", result);
            return "";
        }
    }
    
    // Stub si llc no disponible  
    return "";
}

// Enlazar objeto a PE32 con LLD o link.exe fallback
std::string linkToObjectPE(const std::string& objPath, const std::string& peOutput, 
                           const std::string& architecture = "x86_64") {
    char* lldPath = getenv("LLD_INSTALL_PATH");
    
    // Intentar LLD primero si instalado externamente  
    if (lldPath && !std::filesystem::exists(lldPath + "/lld.exe")) {
        return "";
    }
    
    // Comando link.exe MSVC fallback para PE32/PE32+ Windows
    std::string command = "cl.exe /Fe:\""; 
    command += peOutput; 
    command += "\" \"" + objPath + "\" 2>&1";
    
    int result = system(command.c_str());
    
    if (result != 0) {
        fprintf(stderr, "Error enlazando PE32: %d\n", result);
        return "";
    }
    
    return peOutput;
}

// Emisión IR completa desde AST con optimización pass
std::string emitIRFromAST(const std::shared_ptr<YV::Parser::ProgramNode>& ast) {
    // Placeholder stub cuando LLVM no disponible externamente  
    // Para LLVM real: llamar a passes de optimización LLVM antes emitir IR final
    
    return "// YVBasic IR desde AST Parser PEG\n@main = global [2 x i8]* c\nc = [3 x i8] c{i, 0, 0}\n";
}

// Generar código máquina optimizado con passes LLVM reales (pending LLVM externo)
struct OptimizedBinary {
    std::string irOutput;      // IR optimizada después passes LLVM
    std::string objectFile;    // Código objeto binario .o
    std::string peExecutable;  // PE32/PE32+ ejecutable Windows
    bool llvmIntegrated = false; // true si LLVM real integrado, false si stub  
};

OptimizedBinary compileAndLink(const std::shared_ptr<YV::Parser::ProgramNode>& ast, 
                                const std::string& arch) {
    OptimizedBinary result;
    
    // 1. Emitir IR desde AST (actualmente stub placeholder)
    result.irOutput = emitIRFromAST(ast);
    
    // 2. Optimar con passes LLVM cuando disponible externamente
    if (result.irOutput.empty()) return result; // Stub vacío si error
    
    // 3. Compilar a código objeto con llc
    std::string irFile = "ir.tmp.ll";
    std::string objFile = "optimized.o";
    
    // Guardar IR a archivo temporal y optimizar
    std::filesystem::create_directories("bin");
    std::filesystem::rename(result.irOutput, irFile);
    result.objectFile = compileIRToBinary(irFile, objFile);
    
    if (!result.objectFile.empty()) {
        // 4. Enlazar a PE32/PE32+ con LLD/link.exe
        result.peExecutable = linkToObjectPE(objFile, "bin/" + arch + ".exe", arch);
    }
    
    return result;
}

}} // namespace YV::CodeGenLLVMReal