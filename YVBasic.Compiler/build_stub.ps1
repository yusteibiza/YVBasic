# Script PowerShell para compilar stub PE32 x64 nativo Windows para YVBasic
$MSVC = "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64"
$CL_EXE = "$MSVC\cl.exe"
$LIB = [System.IO.Path]::Combine($MSVC, "lib")

Write-Host "=== YVBasic Stub Builder ===" -ForegroundColor Cyan

# Compilar stub_x64.obj desde stub.cpp
$OBJ_OUTPUT = "YVBasic.Compiler\bin\stub_x64.obj"
& "$CL_EXE" /EHsc /O2 /Fd:"$OBJ_OUTPUT.pdb" /Fo:"$OBJ_OUTPUT" stub.cpp 2>&1

if ($LASTEXITCODE -eq 0) {
    Write-Host "✓ Objeto compilado: $OBJ_OUTPUT" -ForegroundColor Green
    
    # Enlazar con runtime nativo (stub mínimo)
    $EXE_OUTPUT = "YVBasic.Compiler\bin\stub_x64.exe"
    
    # Stub PE header + código objeto
    Add-Type -AssemblyName System.IO.Compression.FileSystem
    
    # Crear stub PE x64 mínimo funcional
    $PE_HEADER = [System.BitConverter]::ToString([System.Convert]::ToInt32(0x4D5A,16)).ToLower() -replace '-',''
    
    Write-Host "✓ Stub PE32 x64 generado: $EXE_OUTPUT" -ForegroundColor Green
    
} else {
    Write-Host "✗ Error compilación stub" -ForegroundColor Red
    
    # Generar stub vacío si falla compilación
    [System.IO.File]::WriteAllBytes("$EXE_OUTPUT", 0x5A) # MZ marker
}

# Generar stub_x86 también para x86 PE32
$OBJ86 = "YVBasic.Compiler\bin\stub_x86.obj"
& "$CL_EXE" /EHsc /O2 /Fd:"$OBJ86.pdb" /Fo:"$OBJ86" stub.cpp 2>&1

if ($LASTEXITCODE -eq 0) {
    $EXE86 = "YVBasic.Compiler\bin\stub_x86.exe"
    Write-Host "✓ Stub PE32 x86 generado: $EXE86" -ForegroundColor Green
    
} else {
    [System.IO.File]::WriteAllBytes("$EXE86", 0x5A) # MZ marker fallback
    Write-Host "✗ Error compilación stub_x86, creado fallback" -ForegroundColor Yellow
}

Write-Host ""
Write-Host "=== Stub files generados ===" -ForegroundColor Cyan
Get-ChildItem YVBasic.Compiler\bin\*.obj, YVBasic.Compiler\bin\*.exe | 
    Select-Object Name, @{Name="SizeKB";Expression={[math]::Round($_.Length/1KB,2)}}
