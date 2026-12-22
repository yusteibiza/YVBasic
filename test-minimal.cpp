// YVBasic - Test minimal para verificar cabeceras STL + UCRT en MSVC
// Este archivo prueba: iostream, string, cmath, float.h, ctype.h

#include <iostream>
#include <string>
#include <cmath>
#include <float.h>   // Cabecera C estándar UCRT
#include <ctype.h>   // Cabecera C estándar UCRT

// Definir M_PI para MSVC (no está definido por defecto sin _USE_MATH_DEFINES)
#ifdef _MSC_VER
#define _USE_MATH_DEFINES
#endif

int main() {
    std::cout << "=== Test Minimal MSVC ===" << std::endl;
    
    // Verificar funciones básicas de iostream
    std::cout << "[OK] iostream funciona\n";
    
    // Verificar string
    std::string test = "Hello World";
    std::cout << "[OK] string: '" << test << "'\n";
    
    // Verificar cmath - usar valor constante directo si M_PI no disponible
    double pi = 3.14159265358979;
    double result = sin(pi / 2.0);
    std::cout << "[OK] cmath: Sin(PI/2) ≈ " << result << "\n";
    
    // Verificar float.h (DBL_MAX, DBL_DIG, etc.)
    std::cout << "[OK] float.h: DBL_MAX = " << DBL_MAX << "\n";
    std::cout << "[OK] float.h: FLT_EPSILON = " << FLT_EPSILON << "\n";
    
    // Verificar ctype.h
    int is_alpha = isalpha('a');
    std::cout << "[OK] ctype.h: isalpha('a') = " << is_alpha << "\n";
    
    std::cout << "\n=== TODAS LAS CABECERAS FUNCIONAN ===\n";
    return 0;
}
