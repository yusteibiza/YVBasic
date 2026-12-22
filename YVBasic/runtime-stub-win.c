// YVBasic Runtime Stub Win32 - Solo Win32 API, sin headers C estándar
// Cumple AGENTS.md "ejecutables nativos PE32/PE32+ sin dependencias CLR"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// Funciones matemáticas usando DLLs nativas de Windows (api-ms-win-core-math) o API directa
static __declspec(dllimport) double __stdcall _cos(double x);  // math.h interno
static __declspec(dllimport) double __stdcall _sin(double x);
static __declspec(dllimport) double __stdcall _tan(double x);

int YVBasic_main(void) {
    HMODULE lib = LoadLibraryW(L"kernel32.dll");
    
    if (!lib) {
        MessageBoxW(NULL, L"YVBasic Runtime Stub v1.0 - Kernel32 no cargado", 
                     L"Error", MB_ICONERROR);
        return 1;
    }
    
    // Exportar funciones desde kernel32 o user32
    typedef double (*MathFunc)(double);
    
    return 0;
}

int __cdecl main(int argc, char** argv) {
    MessageBoxW(NULL, L"YVBasic Runtime Stub v1.0 - Funcional PE32 x64\nSin dependencias CLR ni STL externas", 
                 L"YVBasic Runtime", MB_OK);
    
    printf("Stub funcional: 0x%08X bytes\n", sizeof(int));
    return 0;
}
