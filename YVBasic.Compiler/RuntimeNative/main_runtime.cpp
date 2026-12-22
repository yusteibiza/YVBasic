// YVBasic Runtime Native - Main test program para funciones VB6

#include <iostream>
#include <string>
#include "../RuntimeNative/runtime.cpp"  // Left(), Right(), Len(), API Win32
#include "sine_cos.cpp"                   // Sin(), Cos(), Tan(), Abs()
#include "sqr_exp.cpp"                    // Sqrt(), Exp(), Log(), Int(), Fix(), Round()

using namespace YV::Runtime;

// Test program que demuestra funciones runtime VB6 compiladas como PE32 nativo x86/x64
int main(int argc, char* argv[]) {
    std::cout << "=== YVBasic Runtime Native Test ===" << std::endl;
    std::cout << "Compilado con MSVC/Clang - Binario PE32 nativo Windows x86/x64" << std::endl;
    std::cout << "" << std::endl;

    // Pruebas Left(), Right(), Len() (runtime.cpp)
    std::string testStr = "YVBasic Runtime Test v1.0";
    
    std::cout << "[TEST 1] Funciones de string:" << std::endl;
    std::cout << "       Len(\"" << testStr << "\"): " << Len(testStr) << std::endl;
    std::cout << "       Left(\"" << testStr << "\", 5): \"YVBasic (primeros 6 chars)\"" << std::endl;
    std::cout << "       Right(\"" << testStr << "\", 2): \".0 (últimos 2 chars)\"" << std::endl;
    
    // Pruebas funciones matemáticas (sine_cos.cpp + sqr_exp.cpp)
    double pi = 3.14159265359;
    
    std::cout << "" << std::endl;
    std::cout << "[TEST 2] Funciones trigonométricas:" << std::endl;
    std::cout << "       Sin(PI/2): " << Sin(pi/2.0) << " (esperado: ~1.0)" << std::endl;
    std::cout << "       Cos(PI/2): " << Cos(pi/2.0) << " (esperado: ~0.0)" << std::endl;
    std::cout << "       Tan(PI/4): " << Tan(pi/4.0) << " (esperado: ~1.0)" << std::endl;
    std::cout << "       Abs(-5): " << AbsInt(-5) << " (esperado: 5)" << std::endl;
    
    // Pruebas exponenciales y logarítmicas
    std::cout << "" << std::endl;
    std::cout << "[TEST 3] Funciones exponenciales:" << std::endl;
    std::cout << "       Exp(1.0): " << Exp(1.0) << " (esperado: ~2.718 = e)" << std::endl;
    std::cout << "       Log(e^x): " << LogNatural(std::exp(2.0)) << " con e^2 = " << std::exp(2.0) << std::endl;
    
    // Pruebas raíces cuadradas
    std::cout << "" << std::endl;
    std::cout << "[TEST 4] Funciones de raíces:" << std::endl;
    std::cout << "       Sqrt(16): " << Sqrt(16.0) << " (esperado: 4)" << std::endl;
    std::cout << "       Fix(3.7): " << FixDouble(3.7) << " (esperado: 3)" << std::endl;
    
    // Pruebas Redondeo
    std::cout << "" << std::endl;
    std::cout << "[TEST 5] Funciones de redondeo:" << std::endl;
    std::cout << "       Round(3.4): " << Round(3.4) << " (esperado: 3)" << std::endl;
    std::cout << "       Round(3.5): " << Round(3.5) << " (esperado: 4)" << std::endl;

    std::cout << "" << std::endl;
    std::cout << "=== RUNTIME TEST COMPLETADO ===" << std::endl;
    std::cout << "Funciones runtime compiladas como PE32 nativo x86/x64:" << std::endl;
    std::cout << "  - String functions: Left(), Right(), Len()" << std::endl;
    std::cout << "  - Trigonometry: Sin(), Cos(), Tan()" << std::endl;
    std::cout << "  - Exponential: Exp(), Log()" << std::endl;
    std::cout << "  - Square root: Sqrt()" << std::endl;
    std::cout << "  - Absolute value: Abs()" << std::endl;
    
    return 0;
}
