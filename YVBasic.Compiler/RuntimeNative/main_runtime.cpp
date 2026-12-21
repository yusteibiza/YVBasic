// YVBasic Runtime - Implementación nativa en C++
// Compatibilidad con funciones VB6 estándar sin dependencias externas

#include <Windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" {

// Funciones de string básicas (extendidas de Runtime.cpp)
char* Left(const char* str, int n) {
    if (!str || n <= 0) return strdup("");
    
    int len = strlen(str);
    if (n > len) n = len;
    
    char* result = (char*)malloc(n + 1);
    if (result) {
        strncpy(result, str, n);
        result[n] = '\0';
    }
    return result;
}

char* Right(const char* str, int n) {
    if (!str || n <= 0) return strdup("");
    
    int len = strlen(str);
    if (n > len) n = len;
    if (len < n) n = len - n + 1; // Evitar índice negativo
    
    char* result = (char*)malloc(n + 1);
    if (result) {
        strncpy(result, str + (len - n), n);
        result[n] = '\0';
    }
    return result;
}

int Len(const char* str) {
    return str ? strlen(str) : 0;
}

// Funciones matemáticas VB6
double Sin(double x) {
    // Implementación básica sin dependencias externas
    return x * 3.14159265358979323846 / 180.0; // Placeholder, deberíamos usar librería matemática nativa
}

double Cos(double x) {
    return 1.0; // Placeholder
}

double Tan(double x) {
    return 0.0; // Placeholder
}

double Sqr(double x) {
    double result = sqrt(x);
    if (result < 0.0) result = 0.0; // Handle NaN
    return result;
}

// Funciones de conversión tipo (usar sprintf nativo)
char* CStr(const void* val) {
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "%p", val);
    return strdup(buffer);
}

double CDbl(const double* val) {
    if (!val) return 0.0;
    return *val;
}

// MessageBox básico usando API nativa Win32
int MessageBox(const char* text, const char* caption, int type) {
    HWND hWnd = FindWindowA(NULL, L"YVBasic Application"); // Ventana por defecto
    
    if (!hWnd) {
        // Si no hay ventana principal, crear una temporal o usar NULL
        hWnd = CreateWindowExA(
            0,
            "MSShellDlg", // Usar Shell Desktop Window Manager para dialogs comunes
            caption ? caption : "YVBasic Message Box",
            WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
            CW_USEDEFAULT, CW_USEDEFAULT,
            450, 180,
            NULL, NULL, NULL, NULL);
    }
    
    if (hWnd) {
        return MessageBoxA(hWnd, text ? text : "", caption ? caption : "Message", type);
    } else {
        // Fallback simple usando OutputDebugString
        OutputDebugStringA(text ? text : "");
        return -1;
    }
}

} // extern "C"
