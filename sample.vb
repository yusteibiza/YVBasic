' YVBasic Sample Program - Ejemplo de programa VB6 para probar compilador

Option Explicit

' Declaración de variables con tipos explícitos (VB6 style)
Dim x As Integer
Dim y As Long
Dim result As Double
Dim message As String

Sub Main()
    ' Asignaciones con valores literales
    Let x = 10
    Let y = 20
    
    ' Operación binaria aritmética
    Let result = x + y
    
    ' Mensaje usando MsgBox API Win32 (runtime nativo)
    message = "Resultado: " & result
    Call MsgBox(message, vbInformation, "YVBasic Test")
End Sub

Function Multiply(a As Double, b As Double) As Double
    ' Operación de multiplicación con coerción implícita VB6
    Multiply = a * b
End Function

' Función que usa la función definida anteriormente
Sub Demo()
    Dim product As Double
    
    Call MsgBox("5 x 3 = " & Multiply(5, 3), vbInformation, "Demo")
    
    ' Llamada a subrutina externa (simulada)
    ' Call OtherProcedure
End Sub
