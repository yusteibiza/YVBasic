#requires -Version 7.4
[CmdletBinding()]
param(
    [ValidateSet('Debug', 'Release')][string]$Configuration = 'Release',
    [switch]$SmokeIde
)

. "$PSScriptRoot/build.ps1" -Configuration $Configuration

foreach ($suite in 'YVBasic.Parser.Tests', 'YVBasic.Expressions.Tests') {
    Invoke-YVBasicProcess dotnet @('test', "tests/$suite/$suite.csproj", '-c', $Configuration,
        '--no-build', '--no-restore') -TimeoutSeconds 30
}

Add-Type -AssemblyName System.Reflection.Metadata
foreach ($platform in 'Win32', 'x64') {
    $test = Join-Path $repositoryRoot "tests/runtime/bin/$platform/$Configuration/Runtime.Tests.exe"
    $expectedMachine = if ($platform -eq 'Win32') { 'I386' } else { 'Amd64' }
    $expectedMagic = if ($platform -eq 'Win32') { 'PE32' } else { 'PE32Plus' }
    $stream = [System.IO.File]::OpenRead($test)
    try {
        $pe = [System.Reflection.PortableExecutable.PEReader]::new($stream)
        try {
            $headers = $pe.PEHeaders
            if ($headers.CoffHeader.Machine -ne $expectedMachine -or
                $headers.PEHeader.Magic -ne $expectedMagic -or $headers.CorHeader) {
                throw "PE nativo inesperado para ${platform}: $test"
            }
            Write-Host "${platform}: $($headers.CoffHeader.Machine), $($headers.PEHeader.Magic), sin cabecera CLR"
        } finally {
            $pe.Dispose()
        }
    } finally {
        $stream.Dispose()
    }
    Invoke-YVBasicProcess $test -TimeoutSeconds 30
}

if ($SmokeIde) {
    $ide = Join-Path $repositoryRoot "dist/IDE/$Configuration/YVBasic.IDE.exe"
    Invoke-YVBasicProcess powershell.exe @('-NoProfile', '-NonInteractive',
        '-File', 'tests/ide/Smoke.ps1', '-Executable', $ide) -TimeoutSeconds 25
}
