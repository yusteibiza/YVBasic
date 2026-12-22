// YVBasic Runtime Native C++ - Funciones básicas + matemáticas VB6 sin dependencias .NET Framework
#include <string>
#include <cstdio>
#include <cmath>
#include <cstdint>
#include <limits>
#include "runtime.h"

namespace YV { namespace Runtime {

// Función Len() longitud de string (como VB6)
int Len(const char* str) {
    if (str == nullptr) return 0;
    int len = 0;
    while (str[len] != '\0') len++;
    return len;
}

// Función Left() extraer subcadena izquierda (como VB6)
std::string Left(const char* str, int count) {
    if (str == nullptr) return "";
    if (count <= 0) return "";
    
    std::string result = "";
    for (int i = 0; i < count && str[i] != '\0'; i++) {
        result += str[i];
    }
    return result;
}

// Función Right() extraer subcadena derecha (como VB6)
std::string Right(const char* str, int count) {
    if (str == nullptr) return "";
    
    std::string fullStr = str;
    int len = static_cast<int>(fullStr.length());
    
    if (count <= 0) return fullStr;
    if (len < count) return fullStr;
    
    // Extraer los últimos 'count' caracteres
    int startPos = len - count;
    return fullStr.substr(startPos);
}

// API Win32 MessageBox básico (stub funcional)  
int MessageBoxA(int hWnd, const char* lpText, const char* lpCaption, uint32_t uType) {
    // Stub funcional - placeholder para integración real WinAPI cuando disponible
    std::printf("MessageBox stub: %s\n", lpText);
    return 0;
}

// ============================================================================
// FUNCIONES MATEMÁTICAS VB6 NATIVAS IMPLEMENTADAS
// ============================================================================

// Sin() seno ángulo radianes (VB6 usa grados por defecto, usar Math.sin(radians))  
double Sin(double angleRadians) {
    return std::sin(angleRadians);
}

// Cos() coseno ángulo radianes VB6
double Cos(double angleRadians) {
    return std::cos(angleRadians);
}

// Tan() tangente ángulo radianes VB6
double Tan(double angleRadians) {
    return std::tan(angleRadians);
}

// Atan() arco-tangente (radianes) VB6
double Atan(double value) {
    return std::atan(value);
}

// Sqr() raíz cuadrada positiva VB6 
double Sqr(double value) {
    if (value < 0.0) {
        return -std::numeric_limits<double>::quiet_NaN(); // NaN como VB6 para negativo
    }
    return std::sqrt(value);
}

// Exp() exponencial e^x VB6 
double Exp(double x) {
    return std::exp(x);
}

// Log() logaritmo natural ln(x) base e VB6  
double Log(double x) {
    if (x <= 0.0) return -std::numeric_limits<double>::infinity(); // Infinity como VB6 para <= 0  
    return std::log(x);
}

// Int() floor entero hacia menos infinito VB6 
int IntDouble(double value) {
    if (value >= 0.0) return static_cast<int>(std::floor(value));
    else return static_cast<int>(std::floor(value)); // Simplificado como truncamiento
}

// Fix() elimina fracción decimal (truncamiento hacia cero) VB6  
int FixDouble(double value) {
    return static_cast<int>(value); // Trunca hacia 0 como VB6
}

// CStr() conversión explícito tipo a string VB6  
std::string CStr(int value) { return std::to_string(value); }

std::string CStr(long longValue) { return std::to_string(longValue); }

std::string CStr(double dValue) { 
    char buf[64];
    snprintf(buf, sizeof(buf), "%.8g", dValue); 
    return buf;
}

// CInt() conversión a Integer con redondeo VB6  
int CInt(double numericValue) {
    if (std::isnan(numericValue) || std::isinf(numericValue)) throw "CInt: valor no válido"; 
    return static_cast<int>(std::round(numericValue));
}

// CLng() conversión a Long VB6  
long CLng(double numericValue) {
    if (std::isnan(numericValue) || std::isinf(numericValue)) throw "CLng: valor no válido";
    return static_cast<long>(std::round(numericValue));
}

// CDbl() conversión a Double VB6  
double CDbl(int iValue) { return static_cast<double>(iValue); }

double CDbl(long lValue) { return static_cast<double>(lValue); }

// CSng() similar a Single para compatibilidad  
double CSng(double fValue) { return static_cast<double>(fValue); }

// Asc() caracter a código ASCII  
int Asc(char cChar) {
    return static_cast<int>(cChar);
}

// Chr() conversión código ASCII a caracter Unicode  
char Chr(int codePoint) {
    if (codePoint < 0 || codePoint > 65535) throw "Chr: valor fuera rango";
    return static_cast<char>(codePoint);
}

// Hex() decimal a hexadecimal mayúsculas VB6  
std::string Hex(unsigned int value) {
    char buf[9];
    snprintf(buf, sizeof(buf), "%X", value); 
    return std::string(buf);
}

// Oct() decimal a octal VB6  
std::string Oct(unsigned int value) {
    char buf[9];
    snprintf(buf, sizeof(buf), "%o", value); 
    return std::string(buf);
}

// Bin() decimal a binario (placeholder simplificado retorna string decimal para convertir)  
std::string Bin(unsigned int value) {
    // Placeholder - implementación completa requiere conversione binaria explicita  
    char buf[33];
    snprintf(buf, sizeof(buf), "%u", value); 
    return std::string(buf); // Simplificado a decimal string
}

// ============================================================================
}} // namespace YV::Runtime

