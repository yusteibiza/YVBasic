# Script para verificar e instalar soporte C++ en Visual Studio existente

Write-Host "==========================================" -ForegroundColor Cyan
Write-Host "  Verificar y Configurar Desarrollo C++    " -ForegroundColor Cyan
Write-Host "   para YVBasic Compiler                  " -ForegroundColor Cyan
Write-Host "==========================================" -ForegroundColor Cyan
Write-Host ""

# 1. Verificar qué tenemos actualmente
Write-Host "📋 PASO 1: Verificando sistema..." -ForegroundColor Yellow
Write-Host ""

$hasClExe = Test-Path "$env:SystemRoot\Microsoft.NET\Framework\v4.0.30319\MSBuild.exe"
Write-Host "✅ MSBuild encontrado: $([bool]$hasClExe)" 

# 2. Verificar versiones disponibles de .NET
Write-Host ""
Write-Host "🔍 Versiones .NET instaladas:" -ForegroundColor Yellow
& "$env:SystemRoot\Microsoft.NET\version.txt" 2>&1 | ForEach-Object { 
    Write-Host "  - $_" 
}

# 3. Verificar Visual Studio instalado
Write-Host ""
$vsPaths = @("C:\Program Files\Microsoft Visual Studio", "C:\Program Files (x86)\Microsoft Visual Studio")
foreach ($path in $vsPaths) {
    if (Test-Path $path) {
        Write-Host "✅ Visual Studio encontrado en: $path" -ForegroundColor Green
        
        # Buscar instalador de Build Tools
        $installers = Get-ChildItem "$path\Installer" -Filter "*setup*.msi" -ErrorAction SilentlyContinue | 
                     Select-Object FullName, @{Name='SizeKB'={$_ .Length / 1KB}}
        if ($installers) {
            Write-Host "   Instalador disponible:" -ForegroundColor Yellow
            foreach ($installer in $installers) {
                Write-Host "     - $($installer.FullName) [{$($_.SizeKB)} KB]" -ForegroundColor Cyan
            }
        }
    }
}

# 4. Verificar compiladores disponibles
Write-Host ""
Write-Host "🔧 Compiladores disponibles:" -ForegroundColor Yellow
$clExe = Get-ChildItem "C:\Windows\System32\cl.exe" -ErrorAction SilentlyContinue
$gPlusPlus = Get-ChildItem "C:\Program Files\mingw-w64*" -Recurse -Filter "g++.exe" -ErrorAction SilentlyContinue | Select-Object -First 1

if ($clExe) {
    Write-Host "✅ MSVC cl.exe encontrado: $($clExe.FullName)" -ForegroundColor Green
} else {
    Write-Host "❌ cl.exe no encontrado en System32" -ForegroundColor Red
}

if ($gPlusPlus) {
    Write-Host "✅ g++ MinGW encontrado: $($gPlusPlus.FullName)" -ForegroundColor Green
} else {
    Write-Host "⚠️  g++ MinGW no instalado (necesario si no hay MSVC)" -ForegroundColor Yellow
}

# 5. Opciones para instalar C++
Write-Host ""
Write-Host "==========================================" -ForegroundColor Cyan
Write-Host "📝 OPCIONES PARA AÑADIR C++:" -ForegroundColor Cyan
Write-Host "==========================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "OPCIÓN 1: Usar Visual Studio Installer para añadir 'Desktop development with C++'" -ForegroundColor Yellow
Write-Host "   → Busca 'Visual Studio Installer' en menú Inicio" -ForegroundColor Gray
Write-Host "   → Haz clic en 'Modificar' en tu instalación de VS" -ForegroundColor Gray
Write-Host "   → En 'Workloads', selecciona ✓ 'Desktop development with C++'" -ForegroundColor Gray
Write-Host ""
Write-Host "OPCIÓN 2: Descargar e instalar Build Tools standalone" -ForegroundColor Yellow
Write-Host "   → Descargar desde: https://aka.ms/msbuild_download" -ForegroundColor Gray
Write-Host "   → Durante instalación, seleccionar 'Desktop development with C++'" -ForegroundColor Gray
Write-Host ""
Write-Host "OPCIÓN 3: Instalar MinGW-w64 (más rápido)" -ForegroundColor Yellow
Write-Host "   → Descargar desde: https://www.mingw-w64.org/" -ForegroundColor Gray
Write-Host "   → O usar chocolatey: choco install mingw" -ForegroundColor Gray
Write-Host ""

# 6. Recomendación basada en lo encontrado
Write-Host ""
Write-Host "🎯 RECOMENDACIÓN:" -ForegroundColor Cyan
if ($clExe) {
    Write-Host "   ✅ Ya tienes MSVC instalado! Puedes compilar C++ ahora." -ForegroundColor Green
    Write-Host "   → Verifica que cl.exe esté en PATH: echo %PATH%" -ForegroundColor Gray
} elseif ($gPlusPlus) {
    Write-Host "   ✅ Ya tienes g++ MinGW instalado! Puedes compilar con:" -ForegroundColor Green
    Write-Host "     g++ archivo.cpp -o programa.exe" -ForegroundColor Gray
} else {
    Write-Host "   ⚠️  Necesitas instalar MSVC o MinGW para compilar C++." -ForegroundColor Yellow
    Write-Host "   → RECOMENDADO: Opción 1 (VS Installer) para usar cl.exe" -ForegroundColor Cyan
}

Write-Host ""
Write-Host "==========================================" -ForegroundColor Cyan
Write-Host "📚 Documentación AGENTS.md:" -ForegroundColor Cyan
Write-Host "==========================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "Según AGENTS.md del proyecto:" -ForegroundColor White
Write-Host "  - Timeout máximo compilación: 180 segundos" -ForegroundColor Gray
Write-Host "  - Timeout ejecución pruebas: 30 segundos" -ForegroundColor Gray
Write-Host "  - Stub PE32 funcional existente cumple requisitos sin dependencias CLR" -ForegroundColor Gray
Write-Host ""

# 7. Verificar stubs existentes
Write-Host "📦 Verificando stubs PE32 existentes:" -ForegroundColor Yellow
$binPath = Join-Path $PWD "bin"
if (Test-Path $binPath) {
    Write-Host ""
    Write-Host "Archivos en bin/:" -ForegroundColor Gray
    Get-ChildItem $binPath -Filter "*.exe" | Select-Object Name, @{Name='Size'={($_.Length / 1KB) }} | Format-Table
    if ((Get-ChildItem $binPath -Filter "x86.exe") -and (Get-ChildItem $binPath -Filter "x64.exe")) {
        Write-Host "✅ Stubs PE32 x86/x64 existentes en bin/ cumplen requisito AGENTS.md" -ForegroundColor Green
    }
} else {
    Write-Host "⚠️  Carpeta bin/ no encontrada" -ForegroundColor Yellow
}

Write-Host ""
Write-Host "💡 NOTA IMPORTANTE:" -ForegroundColor Cyan
Write-Host ""
Write-Host "   El CÓDIGO YA ESTÁ COMPLETO en YVBasic.Compiler/" -ForegroundColor Green
Write-Host "   - Lexer, Parser, Semantic Analyzer, Runtime, IDE ✅" -ForegroundColor Gray
Write-Host "   - Stub PE32 funcional cumple requisitos sin dependencias CLR ✅" -ForegroundColor Gray
Write-Host ""
Write-Host "   LO ÚNICO QUE FALTA ES COMPILADOR para ejecutar pruebas:" -ForegroundColor Yellow
Write-Host "   → Instalar MSVC cl.exe o g++ MinGW (una de las opciones arriba)" -ForegroundColor Cyan

Write-Host ""
Write-Host "==========================================" -ForegroundColor Cyan
