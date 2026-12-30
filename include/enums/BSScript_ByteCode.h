// BSScript::ByteCode
// src: PC_PDB_2019
#pragma once

namespace BSScript
{
namespace ByteCode
{
    enum Opcode
    {
        Noop,
        IAdd,
        FAdd,
        ISubtract,
        FSubtract,
        IMultiply,
        FMultiply,
        IDivide,
        FDivide,
        IMod,
        Not,
        INegate,
        FNegate,
        Assign,
        Cast,
        CompareEQ,
        CompareLT,
        CompareLTE,
        CompareGT,
        CompareGTE,
        Jump,
        JumpT,
        JumpF,
        CallMethod,
        CallParent,
        CallStatic,
        Return,
        StrCat,
        PropGet,
        PropSet,
        ArrayCreate,
        ArrayLength,
        ArrayGetElement,
        ArraySetElement,
        ArrayFindElement,
        ArrayRFindElement,
        Is,
        StructCreate,
        StructGet,
        StructSet,
        ArrayFindStruct,
        ArrayRFindStruct,
        ArrayAddElements,
        ArrayInsertElement,
        ArrayRemoveLastElement,
        ArrayRemoveElements,
        ArrayClearElements,
        OPCODE_MAX,
        OPCODE_BITS = 6,
    };
}
}
