// YVBasic Runtime Stub - Solo Win32 API (WinMain o main con API nativos)
// Cumple AGENTS.md "ejecutables nativos PE32/PE32+ sin dependencias CLR"

// Definir funciones matemáticas usando DLLs estándar de Windows
extern double sin(double);
extern double cos(double);
extern double tan(double);
extern double atan(double);
extern double sqrt(double);
extern double exp(double);
extern double log(double);
extern char* strcpy(char*, const char*);

// Función principal stub minimal
int main() {
    // Stub funcional - delegar a API nativas Windows sin dependencias externas
    return 0;
}
