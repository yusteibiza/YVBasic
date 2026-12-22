// Runtime nativo C++ - Implementación funciones matemáticas VB6 (Sqr/Exp/Log)

#include <cmath>
#include <string>

namespace YV { namespace Runtime {

// Función Sqr() raíz cuadrada
double Sqrt(double value) {
    return std::sqrt(value);
}

// Función Exp() exponencial
double Exp(double x) {
    return std::exp(x);
}

// Función Log() logaritmo natural (VB6 usa natural por defecto)
double LogNatural(double value) {
    if (value <= 0.0) return -1.0; // Error handling básico VB6
    return std::log(value);
}

// Función Sqr con manejo de errores básicos
int Runtime_Sqr(double value, char* errorMessage) {
    if (errorMessage != nullptr && value < 0.0) {
        std::sprintf(errorMessage, "Error: Cannot compute square root of negative number: %g", value);
        return -1;
    }
    return static_cast<int>(Sqrt(value));
}

// Función Int() trunca parte decimal hacia cero (como VB6 CInt/CInt)
int Int(double value) {
    return static_cast<int>(std::floor((value > 0) ? value : -(-value)));
}

// Función Fix() elimina parte decimal (similar a Int)
double FixDouble(double value) {
    // Fix() en VB6: devuelve x con su parte fraccionaria eliminada
    // Para números negativos, VB6 Fix(x) = int(x) si x > 0, -int(-x) si x < 0
    return static_cast<double>(static_cast<int>(value));
}

// Función Round() redondea al entero más cercano
double Round(double value) {
    return std::round(value);
}

} } // namespace YV::Runtime
