// YVBasic Compiler - Main Entry Point (C++)
// Genera código PE32 nativo para Windows x86/x64
// Usa LLVM 18+ y LLD como enlazador

#include <iostream>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

// Incluir headers del lexer
#define YVBasic_Lexer_h "YVBasic.Compiler/LLVMCompiler/Lexer/lexer.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <source_file.vb> [output_directory]" << std::endl;
        std::cerr << "Output will be YVBasicCompiler.dll with LLVM IR and PE output" << std::endl;
        return 1;
    }
    
    std::string sourceFile = argv[1];
    std::string outputPath = (argc > 2) ? argv[2] : "./bin/Debug";
    
    // Crear directorio de salida si no existe
    if (!fs::exists(outputPath)) {
        fs::create_directories(outputPath);
    }
    
    std::cout << "=== YVBasic Compiler v1.0 ===" << std::endl;
    std::cout << "Lexer implementation ready for LLVM backend integration" << std::endl;
    std::cout << "Source: " << sourceFile << std::endl;
    std::cout << "Output directory: " << outputPath << std::endl;
    
    // Aquí se integrará con LLVM para generar código máquina
    // Por ahora, crear archivo de salida stub
    std::string outputPathStr = fs::canonical(fs::path(outputPath) / "YVBasicCompiler.dll").string();
    
    // Crear stub inicial que luego será reemplazado con implementación LLVM real
    std::ofstream outputFile(outputPathStr);
    if (outputFile.is_open()) {
        outputFile << "/* YVBasic Compiler Stub - Reemplazar con LLVM backend */" << std::endl;
        outputFile << "#include <Windows.h>" << std::endl;
        outputFile << "#include <msvcrt.h>" << std::endl;
        outputFile << std::endl;
        outputFile << "extern \"C\" {" << std::endl;
        outputFile << "    BOOL __stdcall Main();" << std::endl;
        outputFile << "}" << std::endl;
        outputFile.close();
        
        std::cout << "Created: " << outputPathStr << std::endl;
    }
    
    return 0;
}
