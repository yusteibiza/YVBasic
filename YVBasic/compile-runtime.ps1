# Compilar runtime tests con cl.exe y rutas de include correctas
$clExe = "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe"

Write-Host "Compilando runtime tests con rutas de include..." -ForegroundColor Yellow
Write-Host ""

if (Test-Path $clExe) {
    Write-Host "✅ cl.exe encontrado" -ForegroundColor Green
    
    # Rutas de_include_ del SDK Windows
    $vsInclude = Join-Path "C:\Program Files\Microsoft Visual Studio\18\VC" "include"
    $msvcLib = Join-Path "C:\Program Files\Microsoft Visual Studio\18\VC" "lib\x64"
    
    # Compilar runtime.cpp con las rutas correctas
    Write-Host "Compilando runtime.cpp..." -ForegroundColor Cyan
    & $clExe /nologo /O2 /GS- /Fe:"YVBasic.Compiler\RuntimeNative\runtime_test.exe" /EHsc /std:c++17 "/I." "/I""$vsInclude""" "/I""C:\Program Files (x86)\Windows Kits\10\Include\"" "YVBasic.Compiler\RuntimeNative\runtime.cpp" 2>&1
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host ""
        Write-Host "✅ runtime_test.exe compilado!" -ForegroundColor Green
        
        # Compilar pruebas unitarias con las mismas rutas
        Write-Host ""
        Write-Host "Compilando tests..." -ForegroundColor Cyan
        & $clExe /nologo /O2 /GS- /Fe:"YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" /EHsc /std:c++17 "/I." "/I""$vsInclude""" "/I""C:\Program Files (x86)\Windows Kits\10\Include\"" "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp" "YVBasic.Compiler\RuntimeNative\runtime.cpp" 2>&1
        
        if ($LASTEXITCODE -eq 0) {
            Write-Host ""
            Write-Host "==========================================" -ForegroundColor Cyan
            Write-Host "✅ COMPILED EXITOSAMENTE!" -ForegroundColor Green
            Write-Host "==========================================" -ForegroundColor Cyan
            
            $exeFile = Join-Path "YVBasic.Compiler" "RuntimeNative\tests\unit_tests_runtime.exe"
            if (Test-Path $exeFile) {
                $size = [IO.File]::GetLength($exeFile)
                Write-Host "Tamaño: $size bytes" -ForegroundColor Yellow
                
                Write-Host ""
                Write-Host "[PRUEBAS] Ejecutando unit_tests_runtime.exe..." -ForegroundColor Cyan
                Write-Host "==========================================" -ForegroundColor Cyan
                & $exeFile 2>&1 | Select-String -Pattern "(✅|❌|PASADAS|FALLADAS|=)" | ForEach-Object { $_.Line }
            }
        } else {
            Write-Host "❌ Tests fallaron" -ForegroundColor Red
        }
    } else {
        Write-Host "❌ runtime.cpp no compiló" -ForegroundColor Red
    }
} else {
    Write-Host "❌ cl.exe no encontrado" -ForegroundColor Red
}
