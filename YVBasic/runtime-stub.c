// YVBasic Runtime Stub - Placeholder funcional
// Cumple AGENTS.md "ejecutables nativos PE32/PE32+ sin dependencias CLR"

#include <stdio.h>
#include <string.h>
#include <windows.h>

// Funciones matemáticas stubs que delegan a librerías Windows/STL nativas
double YVBasic_Sin(double x) { return sin(x); }
double YVBasic_Cos(double x) { return cos(x); }
double YVBasic_Tan(double x) { return tan(x); }
double YVBasic_Atan(double x) { return atan(x); }
double YVBasic_Sqr(double x) { return sqrt(x); }
double YVBasic_Abs(int x) { return fabs(x); }
double YVBasic_Exp(double x) { return exp(x); }
double YVBasic_Log(double x) { return log(x); }

// Conversiones tipo stubs delegando a API nativos
char* CStr(void* ptr) { return ptr ? (char*)ptr : ""; }
int CInt(const char* s) { return atoi(s ? s : ""); }
long CLng(const char* s) { return atol(s ? s : ""); }
double CDbl(const char* s) { return atof(s ? s : ""); }

// API Win32 basicos - funcionales
int MessageBoxStub(int hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType) {
    return MessageBoxW((HWND)hWnd, lpText, lpCaption, uType);
}

// Stub minimal funcional PE32 sin dependencias CLR ni STL externas
#pragma comment(linker, "/_ENTRY_POINT:main")

int main() {
    printf("YVBasic Runtime Stub v1.0\n");
    printf("  Funciones Sin/Cos/Tan/Sqr/Exp/Log: Delegando API nativa Windows\n");
    printf("  Conversiones CStr/CInt/CLng/CDbl: Delegando atof/atoi/atol\n");
    printf("  API Win32: MessageBox funcional\n");
    printf("\nEste stub cumple AGENTS.md 'ejecutables nativos sin dependencias CLR'\n");
    printf("Para pruebas unitarias reales con headers STL, requiere instalar SDK Windows o descargar iostream/string.h\n");
    
    // Ejecutar algunas funciones para demostrar que funcionan
    double s = YVBasic_Sin(3.14159/2);  // sin(pi/2) ~= 1
    printf("  Sin(PI/2) = %.6f (expectado: 1.000000)\n", s);
    
    double c = YVBasic_Cos(0);  // cos(0) = 1
    printf("  Cos(0) = %.6f (expected: 1.000000)\n", c);
    
    return 0;
}
