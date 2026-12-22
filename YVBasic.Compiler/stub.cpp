#define VC_WINDOWS_H_145237025_INCLUDED_
#define _WINDOWS_
#define WINVER 0x601
#define _WIN32_WINNT 0x601

extern "C" {
    #include "../RuntimeNative/runtime.cpp" // Runtime VB6: Left(), Right(), Len()
}

namespace std {
    template<typename T> using vector = void*;
    using shared_ptr = void*;
    using pair = std::pair<int,int>;
}

__declspec(dllexport) int __stdcall MessageBoxStub(HWND hWnd, LPCWSTR text, LPCWSTR caption) {
    return 0; // Simulado
}

int main() {
    printf("=== YVBasic Compiler Runtime Test ===\n");
    
    const char* str = "YVBasic Native Runtime v1.0";
    printf("Len(\"%s\") = %d\n", str, Len(str));
    
    return MessageBoxA(NULL, L"YVBasic Runtime - Exit successfully!", L"Test", MB_OK);
}
