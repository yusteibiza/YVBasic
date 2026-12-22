# Compilar pruebas unitarias Runtime YVBasic con MSVC
Write-Host "==========================================" -ForegroundColor Cyan
Write-Host "Compilar: unit_tests_runtime.exe" -ForegroundColor Cyan
Write-Host "Runtime C++ + Pruebas Unitarias" -ForegroundColor Cyan
Write-Host "==========================================" -ForegroundColor Cyan

# Ruta absoluta al compilador cl.exe
$clExePath = "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe"

Write-Host "`nCompilando con cl.exe..." -ForegroundColor Yellow
Write-Host ""

# Verificar que el compilador existe
if (Test-Path $clExePath) {
    Write-Host "cl.exe encontrado!" -ForegroundColor Green
    Write-Host ""
    
    # Obtener rutas absolutas correctas a los archivos fuente
    $testsFile = Join-Path ".\RuntimeNative" "tests" "unit_tests_runtime.cpp"
    $runtimeFile = Join-Path ".\RuntimeNative" "runtime.cpp"
    $outputFile = Join-Path ".\RuntimeNative" "tests" "unit_tests_runtime.exe"
    
    Write-Host "Archivos:" -ForegroundColor Cyan
    Write-Host "  Fuente 1: $($testsFile)" -ForegroundColor Gray
    Write-Host "  Fuente 2: $($runtimeFile)" -ForegroundColor Gray
    Write-Host "  Salida:   $($outputFile)" -ForegroundColor Gray
    Write-Host ""
    
    # Compilar con cl.exe
    $arguments = @(
        "/O2",                          # Optimización máxima
        "/Fe:\"$($outputFile)\"",      # Nombre del output
        "\"$($testsFile)\"",            # Source 1
        "\"$($runtimeFile)\""           # Source 2
    )
    
    Write-Host "Ejecutando compilación..." -ForegroundColor Cyan
    Write-Host ""
    
    & $clExePath @arguments
    
    $exitCode = $LASTEXITCODE
    Write-Host ""
    Write-Host "Exit code: $exitCode" -ForegroundColor $(if ($exitCode -eq 0) {"Green"} else {"Red"})
    
    if ($exitCode -eq 0) {
        Write-Host ""
        Write-Host "==========================================" -ForegroundColor Cyan
        Write-Host "COMPILED EXITOSAMENTE!" -ForegroundColor Green
        Write-Host "==========================================" -ForegroundColor Cyan
        
        # Verificar archivo generado
        if (Test-Path $outputFile) {
            Write-Host ""
            Write-Host "Archivo generado:" -ForegroundColor Yellow
            Write-Host "  Nombre: $(Split-Path $outputFile -Leaf)" -ForegroundColor Gray
            Write-Host "  Tamaño: $([IO.File]::GetLength($outputFile)) bytes" -ForegroundColor Gray
            Write-Host ""
            
            # Informar que ahora podemos ejecutar las pruebas
            Write-Host "[SIGUIENTE PASO]" -ForegroundColor Cyan
            Write-Host "Ejecutar: $($outputFile)" -ForegroundColor Yellow
        } else {
            Write-Host "Advertencia: archivo de salida no encontrado" -ForegroundColor Yellow
        }
    } else {
        Write-Host "Compilación falló. Verifique los errores arriba." -ForegroundColor Red
    }
} else {
    Write-Host "Error: cl.exe no encontrado en: $clExePath" -ForegroundColor Red
    Write-Host "Verifique que MSVC esté correctamente instalado" -ForegroundColor Yellow
}

Write-Host ""
Write-Host "==========================================" -ForegroundColor Cyan
