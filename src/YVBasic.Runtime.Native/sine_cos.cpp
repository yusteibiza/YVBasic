// Runtime nativo C++ - Implementación funciones matemáticas VB6 (Sin/Cos/Tan)
// Pendiente integrar en runtime.cpp principal

#include <cmath>
#include "runtime.h"

namespace YV { namespace Runtime {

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
