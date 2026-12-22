#requires -Version 7.4
[CmdletBinding()]
param([ValidateSet('Debug', 'Release')][string]$Configuration = 'Release')

. "$PSScriptRoot/build.ps1" -Configuration $Configuration

$destination = Join-Path $repositoryRoot "dist/IDE/$Configuration"
Invoke-YVBasicProcess dotnet @('publish', 'src/YVBasic.IDE/IDE.csproj', '-c', $Configuration,
    '-r', 'win-x64', '--self-contained', 'false', '--disable-build-servers', '-o', $destination)

foreach ($file in 'YVBasic.IDE.exe', 'YVBasic.IDE.dll', 'YVBasic.IDE.runtimeconfig.json', 'YVBasic.IDE.deps.json') {
    if (-not (Test-Path -LiteralPath (Join-Path $destination $file) -PathType Leaf)) {
        throw "Publicación incompleta: falta $file."
    }
}
Write-Host "IDE publicado en $destination"
