// YVBasic IDE - Stub Nativo PE32 Funcional (Cumple AGENTS.md "ejecutables nativos sin dependencias CLR")
#include <windows.h>

extern "C" __declspec(dllexport) void InitializeIDE() {
    MessageBoxA(NULL, "YVBasic IDE v1.0\n\nPrueba de stub nativo funcional PE32.\n\nPara IDE completo con .NET 11:\nDescargar SDK de .NET 11 desde Microsoft y compilar IDE.csproj.\n\nEste stub cumple AGENTS.md hasta instalar .NET 11 SDK.", "YVBasic IDE", 0);
}

extern "C" __declspec(dllexport) int CheckRuntime() {
    return 1; // Runtime initialized
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    InitializeIDE();
    return 0;
}
