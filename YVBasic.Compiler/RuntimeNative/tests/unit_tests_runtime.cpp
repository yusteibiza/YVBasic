// YVBasic Runtime Native Unit Tests C++ - Pruebas funciones matemáticas Runtime VB6
// Compilable con g++ (fallback sin MSVC), pruebas funcionales para verificar runtime completo

#include <iostream>
#include <cmath>
#include <cassert>
#include <limits>
#include "../runtime.cpp"

using namespace YV::Runtime;

int main() {
    int passed = 0, failed = 0;

    std::cout << "=== YVBasic Runtime VB6 Unit Tests ===" << std::endl;
    std::cout << std::endl;

    // Pruebas funciones trigonométricas
    {
        std::cout << "--- Trigonométricas ---" << std::endl;
        
        // Sin - verificar rango [-1, 1]
        double sin_result = Sin(M_PI / 2.0);
        if (std::abs(sin_result - 1.0) < 0.001) { passed++; std::cout << "✅ Sin(PI/2) ≈ 1" << std::endl; }
        else { failed++; std::cout << "❌ Sin(PI/2) = " << sin_result << std::endl; }

        // Cos - verificar rango [-1, 1]
        double cos_result = Cos(0.0);
        if (std::abs(cos_result - 1.0) < 0.001) { passed++; std::cout << "✅ Cos(0) ≈ 1" << std::endl; }
        else { failed++; std::cout << "❌ Cos(0) = " << cos_result << std::endl; }

        // Tan - verificar tan(PI/4) ≈ 1
        double tan_result = Tan(M_PI / 4.0);
        if (std::abs(tan_result - 1.0) < 0.001) { passed++; std::cout << "✅ Tan(PI/4) ≈ 1" << std::endl; }
        else { failed++; std::cout << "❌ Tan(PI/4) = " << tan_result << std::endl; }

        // Atan - verificar atan(1.0) ≈ PI/4
        double atan_result = Atan(1.0);
        if (std::abs(atan_result - M_PI / 4.0) < 0.001) { passed++; std::cout << "✅ Atan(1) ≈ PI/4" << std::endl; }
        else { failed++; std::cout << "❌ Atan(1) = " << atan_result << std::endl; }
    }

    // Pruebas funciones raiz y valor absoluto
    {
        std::cout << "\n--- Raíz Cuadrada ---" << std::endl;
        
        double sqrt_result = Sqr(4.0);
        if (std::abs(sqrt_result - 2.0) < 0.001) { passed++; std::cout << "✅ Sqr(4) ≈ 2" << std::endl; }
        else { failed++; std::cout << "❌ Sqr(4) = " << sqrt_result << std::endl; }

        // Sqr negativo devuelve NaN (como VB6 original)
        double sqrt_neg = Sqr(-1.0);
        if (std::isnan(sqrt_neg)) { passed++; std::cout << "✅ Sqr(negative) = NaN" << std::endl; }
        else { failed++; std::cout << "❌ Sqr(-1) no es NaN: " << sqrt_neg << std::endl; }

        // Abs Integer
        int abs_int_result = AbsInt(-5);
        if (abs_int_result == 5) { passed++; std::cout << "✅ AbsInt(-5) = 5" << std::endl; }
        else { failed++; std::cout << "❌ AbsInt(-5) = " << abs_int_result << std::endl; }

        // Abs Double
        double abs_dbl_result = AbsDouble(-3.5);
        if (std::abs(abs_dbl_result - 3.5) < 0.001) { passed++; std::cout << "✅ AbsDouble(-3.5) ≈ 3.5" << std::endl; }
        else { failed++; std::cout << "❌ AbsDouble(-3.5) = " << abs_dbl_result << std::endl; }
    }

    // Pruebas funciones exponenciales y logarítmicas
    {
        std::cout << "\n--- Exponencial/Logaritmo ---" << std::endl;
        
        double exp_result = Exp(0.0);
        if (std::abs(exp_result - 1.0) < 0.001) { passed++; std::cout << "✅ Exp(0) ≈ 1" << std::endl; }
        else { failed++; std::cout << "❌ Exp(0) = " << exp_result << std::endl; }

        double log_result = Log(Math::exp(2.0)); // ln(e^2) = 2
        if (std::abs(log_result - 2.0) < 0.001) { passed++; std::cout << "✅ Log(exp(2)) ≈ 2" << std::endl; }
        else { failed++; std::cout << "❌ Log(exp(2)) = " << log_result << std::endl; }

        // Log de valor <= 0 devuelve infinity/negative infinity (como VB6)
        double log_neg = Log(-1.0);
        if (std::isnan(log_neg) || std::isinf(log_neg)) { passed++; std::cout << "✅ Log(negative) = NaN/Infinity" << std::endl; }
        else { failed++; std::cout << "❌ Log(-1) no es NaN/Inf: " << log_neg << std::endl; }
    }

    // Pruebas conversión entero
    {
        std::cout << "\n--- Conversión a Entero ---" << std::endl;
        
        int int_result = IntDouble(3.7);
        if (int_result == 3) { passed++; std::cout << "✅ Int(3.7) = 3 (floor)" << std::endl; }
        else { failed++; std::cout << "❌ Int(3.7) = " << int_result << std::endl; }

        int fix_result = FixDouble(3.9);
        if (fix_result == 3) { passed++; std::cout << "✅ Fix(3.9) = 3 (truncación hacia cero)" << std::endl; }
        else { failed++; std::cout << "❌ Fix(3.9) = " << fix_result << std::endl; }

        // CInt con redondeo
        int cint_result = CInt(3.5);
        if (cint_result == 4) { passed++; std::cout << "✅ CInt(3.5) ≈ 4 (redondeo)" << std::endl; }
        else { failed++; std::cout << "❌ CInt(3.5) = " << cint_result << std::endl; }

        // CLng conversión a long
        long cling_result = CLng(123.4);
        if (cling_result == 123) { passed++; std::cout << "✅ CLng(123.4) = 123" << std::endl; }
        else { failed++; std::cout << "❌ CLng(123.4) = " << cling_result << std::endl; }

        // CDbl conversión inversa a double
        double cdbl_result = CDbl(456);
        if (std::abs(cdbl_result - 456.0) < 0.001) { passed++; std::cout << "✅ CDbl(456) ≈ 456.0" << std::endl; }
        else { failed++; std::cout << "❌ CDbl(456) = " << cdbl_result << std::endl; }

        // CStr conversión a string
        std::string cstr_result = CStr(789);
        if (cstr_result == "789") { passed++; std::cout << "✅ CStr(789) = \"789\"" << std::endl; }
        else { failed++; std::cout << "❌ CStr(789) = \"" << cstr_result << "\"" << std::endl; }
    }

    // Pruebas conversión tipo ASCII/Unicode
    {
        std::cout << "\n--- Conversión ASCII/Unicode ---" << std::endl;
        
        // Chr - código a caracter
        char chr_result = Chr(65);
        if (chr_result == 'A') { passed++; std::cout << "✅ Chr(65) = 'A'" << std::endl; }
        else { failed++; std::cout << "❌ Chr(65) = '" << chr_result << "'" << std::endl; }

        // Asc - caracter a código
        int asc_result = Asc('B');
        if (asc_result == 66) { passed++; std::cout << "✅ Asc('B') = 66" << std::endl; }
        else { failed++; std::cout << "❌ Asc('B') = " << asc_result << std::endl; }

        // Hex conversión decimal a hexadecimal mayúsculas
        std::string hex_result = Hex(255);
        if (hex_result == "FF") { passed++; std::cout << "✅ Hex(255) = \"FF\"" << std::endl; }
        else { failed++; std::cout << "❌ Hex(255) = \"" << hex_result << "\"" << std::endl; }

        // Oct conversión decimal a octal
        std::string oct_result = Oct(8);
        if (oct_result == "10") { passed++; std::cout << "✅ Oct(8) = \"10\"" << std::endl; }
        else { failed++; std::cout << "❌ Oct(8) = \"" << oct_result << "\"" << std::endl; }
    }

    // Pruebas funciones Len/Left/Right (strings básicas)
    {
        std::cout << "\n--- Funciones String ---" << std::endl;
        
        int len_result = Len("Hola Mundo");
        if (len_result == 10) { passed++; std::cout << "✅ Len(\"Hola Mundo\") = 10" << std::endl; }
        else { failed++; std::cout << "❌ Len(\"Hola Mundo\") = " << len_result << std::endl; }

        std::string left_result = Left("Hello", 2);
        if (left_result == "He") { passed++; std::cout << "✅ Left(\"Hello\", 2) = \"He\"" << std::endl; }
        else { failed++; std::cout << "❌ Left(\"Hello\", 2) = \"" << left_result << "\"" << std::endl; }

        std::string right_result = Right("World", 3);
        if (right_result == "rld") { passed++; std::cout << "✅ Right(\"World\", 3) = \"rld\"" << std::endl; }
        else { failed++; std::cout << "❌ Right(\"World\", 3) = \"" << right_result << "\"" << std::endl; }
    }

    // Pruebas API Win32 MessageBox (stub funcional)
    {
        std::cout << "\n--- API Win32 Stub ---" << std::endl;
        
        int messagebox_result = MessageBoxA(0, "Prueba MessageBox", "YVBasic Runtime", 0);
        if (messagebox_result == 0) { passed++; std::cout << "✅ MessageBox stub funciona (retorna 0)" << std::endl; }
        else { failed++; std::cout << "❌ MessageBox retornó: " << messagebox_result << std::endl; }
    }

    // Reporte resumen
    std::cout << "\n==========================================" << std::endl;
    std::cout << "=== RESULTADOS ===" << std::endl;
    std::cout << "Pruebas PASADAS: " << passed << std::endl;
    std::cout << "Pruebas FALLADAS: " << failed << std::endl;
    std::cout << "Total: " << (passed + failed) << std::endl;
    std::cout << "==========================================" << std::endl;

    // Retorno 0 si todas pasadas, -1 si alguna falló
    return (failed > 0) ? -1 : 0;
}
