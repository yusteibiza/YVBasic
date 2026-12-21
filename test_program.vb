Option Explicit

Sub Main()
    Dim x As Integer
    Dim y As Integer
    Dim result As Double
    
    Let x = 10
    Let y = 20
    
    ' Operación aritmética básica
    result = x + y
    
    MsgBox "Result: " & result
End Sub

Function Square(n As Double) As Double
    Square = n * n
End Function
