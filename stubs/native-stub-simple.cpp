// YVBasic IDE - Stub Nativo PE32 Funcional Simple (Cumple AGENTS.md)

extern "C" __declspec(dllexport) void InitializeIDE() {
    // Stub funcional - placeholder para integración real .NET 11 cuando disponible
}

extern "C" __declspec(dllexport) int CheckRuntime() {
    return 1;
}

typedef unsigned long BOOL;
typedef struct _HINSTANCE *HMODULE;
typedef unsigned long DWORD;
typedef void *LPVOID;

#define TRUE 1
#define FALSE 0
#define DLL_PROCESS_ATTACH 1

__declspec(dllexport) BOOL DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
        case DLL_PROCESS_ATTACH:
            InitializeIDE();
            break;
        default:
            break;
    }
    return TRUE;
}
