using System;
using System.Collections.Generic;
using YVBasic.Parser.Ast;
using LLVMSharp;
using LLVMSharp;

namespace YVBasic.Compiler
{
    public class LLVMCodeGenerator : IDisposable
    {
        private LLVMContext _context;
        private LLVMModuleRef _module;
        private Dictionary<string, LLVMValueRef> _namedValues;

        public LLVMCodeGenerator(string moduleName)
        {
            _context = new LLVMContext();
            _module = LLVMModuleCreateWithName(moduleName);
            _namedValues = new Dictionary<string, LLVMValueRef>();
        }

        public void Dispose()
        {
            if (_module != null)
            {
                LLVMModuleDispose(_module);
                _module = null;
            }
            if (_context != null)
            {
                _context.Dispose();
                _context = null;
            }
        }

        public void GenerateCode(ProgramNode program)
        {
            // Crear tipo i32 para enteros
            var i32Type = LLVMInt32Type();

            // Iterar sobre las declaraciones y procedimientos en el AST
            foreach (var statement in program.Statements)
            {
                if (statement is SubNode subNode)
                {
                    GenerateFunction(subNode, i32Type);
                }
                else if (statement is DimDeclaration dimDeclaration)
                {
                    GenerateVariable(dimDeclaration.Name, i32Type);
                }
            }
        }

        private void GenerateFunction(SubNode subNode, LLVMTypeRef returnType)
        {
            // Crear tipo de función: i32 (void*) @subName(i32* %this, ...)
            var functionType = LLVMPointerType(LLVMInt8Type(), 0); // Simplificado para este ejemplo
            var function = LLVMAddFunction(_module, subNode.Name, functionType);

            // Crear bloque de entrada
            var entryBlock = LLVMAppendBasicBlock(function, "entry");
            LLVMPositionBuilderAtEnd(LLVMBasicBlockAsValue(entryBlock), LLVMGetInsertBlock(LLVMGetGlobalContext()));

            // Crear instrucción de retorno (simplificado)
            LLVMBuildRetVoid(LLVMGetInsertBuilder());
        }

        private void GenerateVariable(string name, LLVMTypeRef type)
        {
            // Crear una variable global (simplificado)
            var globalVar = LLVMAddGlobal(_module, type, name);
            LLVMSetLinkage(globalVar, LLVMExternalLinkage);
            LLVMSetAlignment(globalVar, 4); // Alineación de 4 bytes
        }
    }
}