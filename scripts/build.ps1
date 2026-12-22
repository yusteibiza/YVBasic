#requires -Version 7.4
[CmdletBinding()]
param([ValidateSet('Debug', 'Release')][string]$Configuration = 'Release')

$ErrorActionPreference = 'Stop'
$repositoryRoot = Split-Path -Parent $PSScriptRoot

function Invoke-YVBasicProcess {
    param(
        [string]$FilePath,
        [string[]]$Arguments = @(),
        [ValidateRange(1, 180)][int]$TimeoutSeconds = 180
    )

    $startInfo = [System.Diagnostics.ProcessStartInfo]::new($FilePath)
    $startInfo.WorkingDirectory = $repositoryRoot
    $startInfo.UseShellExecute = $false
    foreach ($argument in $Arguments) {
        $startInfo.ArgumentList.Add($argument)
    }

    Write-Host "$FilePath $($Arguments -join ' ')"
    $process = [System.Diagnostics.Process]::Start($startInfo)
    try {
        if (-not $process.WaitForExit($TimeoutSeconds * 1000)) {
            $process.Kill($true)
            [void]$process.WaitForExit(3000)
            throw "Tiempo agotado (${TimeoutSeconds}s): $FilePath"
        }
        if ($process.ExitCode -ne 0) {
            throw "$FilePath terminó con código $($process.ExitCode)."
        }
    } finally {
        $process.Dispose()
    }
}

if ($MyInvocation.InvocationName -eq '.') { return }

$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (-not (Test-Path -LiteralPath $vswhere -PathType Leaf)) {
    throw 'Falta vswhere.exe: instala Visual Studio 2026 o Build Tools con Desarrollo para el escritorio con C++.'
}
$msbuild = & $vswhere -latest -products '*' -version '[18.0,19.0)' `
    -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 `
    -find 'MSBuild\Current\Bin\amd64\MSBuild.exe'
if ($LASTEXITCODE -ne 0 -or -not $msbuild) {
    throw 'Faltan MSBuild y MSVC x86/x64 de Visual Studio 2026. Instala el toolset v145 y el Windows SDK.'
}

foreach ($platform in 'x64', 'x86') {
    Invoke-YVBasicProcess $msbuild @('YVBasic.sln', '/restore', '/m', '/nr:false', '/nologo',
        '/verbosity:minimal', "/p:Configuration=$Configuration", "/p:Platform=$platform",
        '/p:UseSharedCompilation=false')
}
