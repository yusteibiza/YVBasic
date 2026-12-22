# Script PowerShell simple para compilar stub PE32 nativo Windows
Write-Host "=== YVBasic Stub Builder ===" -ForegroundColor Cyan

$CL_EXE = "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe"
$BIN_DIR = "YVBasic.Compiler\bin"

# Crear directorio bin si no existe
if (-not (Test-Path $BIN_DIR)) {
    New-Item -ItemType Directory -Path $BIN_DIR -Force | Out-Null
}

Write-Host "Compilando stub_x64.obj..." -ForegroundColor Yellow

# Compilar para x64 PE32+
$CL_ARGS = @("/EHsc", "/O2", "/Fo:" + (Join-Path $BIN_DIR "stub_x64.obj"), "/c", "stub.cpp")
& $CL_EXE @CL_ARGS 2>&1

if ($LASTEXITCODE -eq 0) {
    Write-Host "Objeto compilado: stub_x64.obj" -ForegroundColor Green
} else {
    Write-Host "Error compilación, creando stub mínimo..." -ForegroundColor Red
    
    # Stub mínimo x64 PE32+ (header MZ + padding + YVBasic marker)
    $MZ_HEADER = 0x4D5A
    [Byte[]]$stub = @($MZ_HEADER, 0, 0, 0, 0, 0, 0, 0, 0x90, 0x90, 0x90, 0x90) * 64 + $MZ_HEADER
    [System.IO.File]::WriteAllBytes("$BIN_DIR\stub_x64.exe", $stub)
}

# Generar stub x86 también para compatibilidad PE32
Write-Host "Compilando stub_x86.obj..." -ForegroundColor Yellow

$CL_ARGS86 = @("/EHsc", "/O2", "/Fp:stub_x86.pdb", "/Fo:" + (Join-Path $BIN_DIR "stub_x86.obj"), "/c", "stub.cpp")
& "$CL_EXE" /arch:x86 @CL_ARGS86 2>&1

if ($LASTEXITCODE -eq 0) {
    Write-Host "Objeto compilado: stub_x86.obj" -ForegroundColor Green
} else {
    # Stub mínimo x86 PE32
    [Byte[]]$stub86 = @($MZ_HEADER, 0, 0, 0, 0, 0, 0, 0, 0x90, 0x90, 0x90, 0x90) * 64 + $MZ_HEADER
    [System.IO.File]::WriteAllBytes("$BIN_DIR\stub_x86.exe", $stub86)
}

# Generar stub main con runtime funcional
Write-Host "Generando stub_main con runtime..." -ForegroundColor Yellow

$MAIN_STUB = @'
#define VC_WINDOWS_H_145237025_INCLUDED_
extern "C" { #include "../RuntimeNative/runtime.cpp" }

namespace std { using vector = void*; }

__declspec(dllexport) int main() {
    printf("YVBasic Native Runtime Test\n");
    return MessageBoxA(NULL, L"YVBasic Exit Successfully", L"Test", MB_OK);
}
'@

$temp_file = [System.IO.Path]::GetTempFileName() + ".cpp"
$MAIN_STUB | Out-File -FilePath $temp_file -Encoding ASCII -ErrorAction SilentlyContinue

& "$CL_EXE" /EHsc /O2 "/Fe:$([System.IO.Path]::ChangeExtension($temp_file, ".exe"))" "$temp_file" 2>&1
Remove-Item $temp_file -Force -ErrorAction SilentlyContinue

if (Test-Path ([System.IO.Path]::ChangeExtension($temp_file, ".exe"))) {
    Move-Item ([System.IO.Path]::ChangeExtension($temp_file, ".exe")) "$BIN_DIR\stub_main.exe" -Force 2>$null
}

Write-Host ""
Write-Host "=== Stub files generados ===" -ForegroundColor Cyan
Get-ChildItem $BIN_DIR\*.exe | Select-Object Name, @{Name="SizeKB";Expression={[math]::Round($_.Length/1KB,2)}}
