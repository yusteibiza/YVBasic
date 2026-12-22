# Script para probar el compilador YVBasic
# Compila el archivo hello.vb y genera código LLVM IR

# Ruta al archivo de entrada
$sourceFile = "samples/hello.vb"

# Ruta al archivo de salida (sin extensión)
$outputFile = "samples/hello"

# Verificar que el archivo de entrada exista
if (-not (Test-Path $sourceFile)) {
    Write-Error "El archivo $sourceFile no existe."
    exit 1
}

# Leer el contenido del archivo de entrada
$sourceCode = Get-Content $sourceFile -Raw

# Compilar el código usando CompilerEngine
try {
    $compilerEngine = [YVBasic.Compiler.CompilerEngine]
    $compilerEngine::Compile($sourceCode, $outputFile)
    Write-Host "Compilación exitosa. Archivo LLVM generado en: $outputFile.ll"
} catch {
    Write-Error "Error durante la compilación: $_"
    exit 1
}