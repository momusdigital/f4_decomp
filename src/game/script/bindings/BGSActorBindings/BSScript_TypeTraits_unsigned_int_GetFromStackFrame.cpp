#include "f4_common.h"

// BSScript's script stack types, read here: private stand-ins in the form of the shared headers until those carry
// BSScript (layout from the 2019 PDB: StackFrame 0x40, Variable 0x10 with its value union at +8).
namespace BSScript
{
class IFunction;
class IVirtualMachine;
class ObjectTypeInfo;
class Stack;
class StackFrame;
}

template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;

template<> class BSTSmartPointer<BSScript::IFunction, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSScript::IFunction* pPtr;   // 0x0
};

template<> class BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSScript::ObjectTypeInfo* pPtr;   // 0x0
};

namespace BSScript
{
// The type of a script variable: one of the raw types, or a complex type.
class TypeInfo
{
public:
    enum RawType
    {
        kInt = 3
    };

    RawType GetRawType() const;

private:
    uintptr_t m_type;   // 0x0
};

// A script variable: its type and its value.
class Variable
{
public:
    TypeInfo varType;   // 0x0
    union
    {
        int intValue;   // 0x8
        uintptr_t storage;
    };
};

// One frame of a script stack.
class StackFrame
{
public:
    Stack& rkParent;   // 0x0
    StackFrame* pPreviousFrame;   // 0x8
    BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> pOwningFunction;   // 0x10
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pOwningObjectType;   // 0x18
    unsigned int uiIP;   // 0x20
    Variable kSelf;   // 0x28
    unsigned int uiSize;   // 0x38
    bool bInstructionsValid;   // 0x3c
};

// A script stack.
class Stack
{
public:
    Variable& GetStackFrameVariable(const StackFrame* akFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

// What a C++ type is as a script argument.
template <class T>
struct TypeTraits;

template <>
struct TypeTraits<unsigned int>
{
    static unsigned int GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM);

    static unsigned int ExtractFromVariable(Variable& arVariable, IVirtualMachine& arVM);
};

// Reads argument auiIndex of akFrame: the value of an int variable that is not negative, else 0.
// src: PC_PDB_2019 0x1413a00a0
unsigned int TypeTraits<unsigned int>::GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex,
    unsigned int auiPageHint, IVirtualMachine& arVM)
{
    // Q14: the bounds check is one conditional expression around the call. Written as an if with its own
    // return, the zero is loaded once for both exits and the bytes differ.
    return auiIndex < akFrame.uiSize
        ? ExtractFromVariable(akFrame.rkParent.GetStackFrameVariable(&akFrame, auiIndex, auiPageHint), arVM)
        : 0;
}

unsigned int TypeTraits<unsigned int>::ExtractFromVariable(Variable& arVariable, IVirtualMachine& arVM)
{
    unsigned int result;
    if (arVariable.varType.GetRawType() == TypeInfo::kInt)
        result = arVariable.intValue < 0 ? 0 : arVariable.intValue;
    else
        result = 0;
    return result;
}
}
