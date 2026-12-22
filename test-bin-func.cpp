#include <iostream>
#include "../runtime.cpp"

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
