// Runtime nativo C++ - Implementación funciones matemáticas VB6 (Sin/Cos/Tan)
// Pendiente integrar en runtime.cpp principal

#include <cmath>
#include <string>

namespace YV { namespace Runtime {

// Función Sin() para valores angulares (radianes como VB6)
double Sin(double angle) {
    return std::sin(angle);
}

// Función Cos() para valores angulares (radianes como VB6)  
double Cos(double angle) {
    return std::cos(angle);
}

// Función Tan() tan hiperbólica
double Tan(double angle) {
    return std::tan(angle);
}

// Función Atan2() arctan con dos argumentos para cuadrante correcto
double Atan2(double y, double x) {
    return std::atan2(y, x);
}

// Función Abs() valor absoluto
int AbsInt(int value) {
    return (value < 0) ? -value : value;
}

double AbsDouble(double value) {
    return (value < 0.0) ? -value : value;
}

} } // namespace YV::Runtime
