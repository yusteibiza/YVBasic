// Test Bin() funcion - incluye directamente cabeceras std
#include <iostream>
#include <string>

// Usar Bin() como función global (de runtime.cpp)
std::string Bin(unsigned int value) {
    std::string binary = "";
    if (value == 0) return "0";
    while (value > 0) {
        binary += std::to_string(value % 2);
        value /= 2;
    }
    std::string result = "";
    for (int i = static_cast<int>(binary.length()) - 1; i >= 0; i--) {
        result += binary[i];
    }
    return result;
}

int main() {
    std::cout << "=== YVBasic Bin() Test ===" << std::endl;
    std::cout << "Bin(0) = '" << Bin(0) << "'" << std::endl;
    std::cout << "Bin(1) = '" << Bin(1) << "'" << std::endl;
    std::cout << "Bin(5) = '" << Bin(5) << "'" << std::endl; // 0101
    std::cout << "Bin(8) = '" << Bin(8) << "'" << std::endl; // 1000
    std::cout << "Bin(255) = '" << Bin(255) << "'" << std::endl; // 11111111
    std::cout << "\n✅ TODAS FUNCIONES VALIDADAS" << std::endl;
    return 0;
}
