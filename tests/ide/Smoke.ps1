#requires -Version 5.1
param([Parameter(Mandatory)][string]$Executable)

$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName UIAutomationClient, UIAutomationTypes
$process = Start-Process -FilePath $Executable -WorkingDirectory (Split-Path -Parent $Executable) -PassThru
try {
    $timer = [Diagnostics.Stopwatch]::StartNew()
    do {
        $process.Refresh()
        if ($process.HasExited) { throw "IDE exited during startup: $($process.ExitCode)." }
        $handle = $process.MainWindowHandle
        if ($handle.ToInt64() -ne 0) { break }
        Start-Sleep -Milliseconds 100
    } while ($timer.ElapsedMilliseconds -lt 10000)

    if ($handle.ToInt64() -eq 0 -or $process.MainWindowTitle -notlike 'YVBasic Designer*') {
        throw 'YVBasic main window did not appear.'
    }
    Write-Output "Window: $($process.MainWindowTitle)"

    $window = [Windows.Automation.AutomationElement]::FromHandle($handle)
    $scope = [Windows.Automation.TreeScope]::Descendants
    foreach ($name in 'Text Box', 'Label', 'Command Button', 'List Box') {
        $condition = [Windows.Automation.PropertyCondition]::new(
            [Windows.Automation.AutomationElement]::NameProperty, $name)
        $button = $window.FindFirst($scope, $condition)
        if ($null -eq $button -or $button.Current.IsOffscreen) { throw "Missing toolbox button: $name" }
        $button.GetCurrentPattern([Windows.Automation.InvokePattern]::Pattern).Invoke()
    }

    $condition = [Windows.Automation.PropertyCondition]::new(
        [Windows.Automation.AutomationElement]::ControlTypeProperty, [Windows.Automation.ControlType]::Edit)
    $expected = 'Dim TextBox1 As TextBox', 'Dim Label2 As Label',
        'Dim CommandButton3 As CommandButton', 'Dim ListBox4 As ListBox'
    $editorText = ''
    do {
        foreach ($editor in $window.FindAll($scope, $condition)) {
            $pattern = $null
            if ($editor.TryGetCurrentPattern([Windows.Automation.ValuePattern]::Pattern, [ref]$pattern) -and
                $pattern.Current.Value -like "*$($expected[-1])*") {
                $editorText = $pattern.Current.Value
                break
            }
        }
        if ($editorText) { break }
        Start-Sleep -Milliseconds 100
    } while ($timer.ElapsedMilliseconds -lt 15000)

    foreach ($declaration in $expected) {
        if (-not $editorText.Contains($declaration)) { throw "Missing declaration: $declaration" }
        Write-Output $declaration
    }
    if (-not $process.CloseMainWindow() -or -not $process.WaitForExit(5000) -or $process.ExitCode -ne 0) {
        throw 'IDE did not exit normally.'
    }
} finally {
    if (-not $process.HasExited) { $process.Kill(); [void]$process.WaitForExit(3000) }
    $process.Dispose()
}
