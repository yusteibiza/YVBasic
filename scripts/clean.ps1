#requires -Version 7.4
[CmdletBinding(SupportsShouldProcess)]
param([switch]$IncludeDistribution)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$projects = @(
    'src/YVBasic.Compiler', 'src/YVBasic.IDE', 'src/YVBasic.Parser.Ast',
    'src/YVBasic.Parser.Expressions', 'src/YVBasic.Runtime.Native',
    'tests/YVBasic.Expressions.Tests', 'tests/YVBasic.Parser.Tests', 'tests/runtime'
)
$outputs = @('.vs')
foreach ($project in $projects) {
    $outputs += "$project/bin", "$project/obj"
}
if ($IncludeDistribution) { $outputs += 'dist/IDE' }

foreach ($output in $outputs) {
    $path = Join-Path $root $output
    if ((Test-Path -LiteralPath $path) -and $PSCmdlet.ShouldProcess($path, 'Eliminar salida generada')) {
        $resolvedPath = [System.IO.Path]::GetFullPath($path)
        for ($entry = Get-Item -LiteralPath $resolvedPath -Force; $entry.FullName -ne $root; $entry = $entry.Parent) {
            if ($entry.Attributes -band [System.IO.FileAttributes]::ReparsePoint) {
                throw "No se limpia a través de un enlace: $($entry.FullName)"
            }
        }
        Remove-Item -LiteralPath $path -Recurse -Force
    }
}
