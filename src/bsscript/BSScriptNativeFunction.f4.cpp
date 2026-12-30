// Functions of bsscript/BSScriptNativeFunction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/Scratch.h"
#include "BSFixedString.h"

// @f4 0x14270d440  bsscript/BSScriptNativeFunction.cpp:124
namespace ns_BSScript_NF_util_NativeFunctionBase_GetVarNameForStackIndex {
extern "C" int __cdecl atexit(void (__cdecl* func)(void));

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* pString);
    BSFixedString& operator=(const BSFixedString& rhs);
    void* pData;
};

namespace BSScript {

struct VDescEntry_
{
    BSFixedString kName;
    uint64_t kType;
};

}

extern "C" uint32_t BSScript_Internal_VDescTable_QEmpty_local_static_guard;
extern "C" BSScript::VDescEntry_ BSScript_Internal_VDescTable_QEmpty_instance;
extern "C" void __cdecl atexit_BSScript_Internal_VDescTable_QEmpty_instance(void);
extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" const char str_empty[];
extern "C" void __cdecl atexit_BSFixedString_QEmptyString_empty(void);

namespace BSScript {

class IFunction
{
public:
    virtual ~IFunction();
    volatile long uiRefCount;
};

namespace NF_util {

class NativeFunctionBase : public IFunction
{
public:
    virtual bool GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString& asName) const;
    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    uint64_t kRetType;
    struct VDescTable_
    {
        const VDescEntry_& GetEntry(unsigned int idx) const;
        VDescEntry_* pEntries;
        uint16_t uiParamCount;
        uint16_t uiTotalEntries;
    } kDescTable;
};

inline const VDescEntry_& NativeFunctionBase::VDescTable_::GetEntry(unsigned int idx) const
{
    if (idx < uiTotalEntries)
        return pEntries[idx];
    if (!(BSScript_Internal_VDescTable_QEmpty_local_static_guard & 1))
    {
        BSScript_Internal_VDescTable_QEmpty_local_static_guard |= 1;
        new (&BSScript_Internal_VDescTable_QEmpty_instance.kName) BSFixedString();
        BSScript_Internal_VDescTable_QEmpty_instance.kType = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Internal_VDescTable_QEmpty_instance.kType) = 0;
        atexit(atexit_BSScript_Internal_VDescTable_QEmpty_instance);
    }
    return BSScript_Internal_VDescTable_QEmpty_instance;
}

// src: PC_PDB_2019 0x14270d440
bool NativeFunctionBase::GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString& arsVariableName) const
{
    const bool bValid = auiIndex < kDescTable.uiTotalEntries;
    if (bValid)
    {
        arsVariableName = kDescTable.GetEntry(auiIndex).kName;
    }
    else
    {
        if (!(BSFixedString_QEmptyString_local_static_guard & 1))
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        arsVariableName = BSFixedString_QEmptyString_empty;
    }
    return bValid;
}

} }
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_GetVarNameForStackIndex

// @f4 0x14270d550  bsscript/BSScriptNativeFunction.cpp:216
namespace ns_BSScript_NF_util_NativeFunctionBase_Call {
// Calls a native script function: checks that the call can run, marshals the arguments and dispatches, then stores
// the result on the stack or reports why the call failed.

// src: symbol map
struct CachedErrorMessage;
namespace BSScript {
class ICachedErrorMessage;
}

int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
void BSFixedString_ctor(Scratch* scratch);
void BSFixedString_dtor(Scratch* scratch);
void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage* message);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* items, CachedErrorMessage* message, uint32_t count);

// The vtable of the cached error message that wraps a text buffer.
extern const char BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
extern const char str_Latent_function_s_did_not_successfully_s[];
extern const char str_Unable_to_call_s_no_native_object_bound[];
extern const char str_Cannot_call_native_function_s_because_th[];
extern const char str_Cannot_call_native_function_s_because_th_2[];

// The memory context the current thread allocates under.
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's memory context for the life of the object.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

const char* BSFixedString_QString(const BSFixedString* string);

// An error message that formats itself lazily from a text buffer: the interface part, the text, the cached string.
struct ErrorMessage {
    explicit ErrorMessage(char* text)
    {
        BSScript_ICachedErrorMessage_ctor(reinterpret_cast<BSScript::ICachedErrorMessage*>(this));
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
        message = text;
        BSFixedString_ctor(reinterpret_cast<Scratch*>(&cachedValue));
    }

    ~ErrorMessage()
    {
        BSFixedString_dtor(reinterpret_cast<Scratch*>(&cachedValue));
        BSScript_ICachedErrorMessage_dtor(reinterpret_cast<BSScript::ICachedErrorMessage*>(this));
    }

    const void* vtable;
    const char* message;
    const char* cachedValue;
};

// The reference count the script objects carry.
struct RefCount {
    uint32_t count;
};

// src: PC_PDB_2019 0x14270d550
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 0x14270d550
template <class T, class Manager>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSScript {

// src: PC_PDB_2019 0x14270d550
class ErrorLogger;
class Stack;
class Variable;

// src: PC_PDB_2019 0x14270d550
class TypeInfo {
public:
    TypeInfo()
    {
        uData.complexType = 0;
        uData.rawType = 0;
    }

    union {
        uint64_t complexType;
        uint32_t rawType;
    } uData;
};

}

int BSScript_TypeInfo_GetRawType(const BSScript::TypeInfo* type);
void BSScript_Variable_Assign(BSScript::Variable* destination, const BSScript::Variable* source);
void BSScript_Variable_Cleanup(BSScript::Variable* variable);
const BSScript::Variable* BSScript_Variable_QNoneValue();
void BSScript_FormatError_Stack(BSScript::Stack* stack, const char* text, uint32_t severity, char* buffer, uint32_t size);

namespace BSScript {

// A script value: its type and its data.
// src: PC_PDB_2019 0x14270d550
class Variable {
public:
    Variable() : uiValue(0) {}
    Variable(const Variable& source) : uiValue(0) { BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    Variable& operator=(const Variable& source)
    {
        BSScript_Variable_Assign(this, &source);
        return *this;
    }

    // True when the value is a boolean that is set.
    bool IsTrue() const { return BSScript_TypeInfo_GetRawType(&VarType) == 5 ? uiValue != 0 : false; }

    TypeInfo VarType;
    uint64_t uiValue;
};

// The frame of one running function.
// src: PC_PDB_2019 0x14270d550
class StackFrame {
public:
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

// The script stack running the call.
// src: PC_PDB_2019 0x14270d550
class Stack : public RefCount {
public:
    void* rkPolicy;
    void* pProfilePolicy;
    uint8_t kPages[0x40];
    uint32_t uiFrames;
    StackFrame* pTop;
    uint32_t eState;
    uint32_t eFreezeState;
    Variable kReturnValue;
    uint32_t uiStackID;
};

namespace Internal {
class VirtualMachine;
}

}

void BSScript_Internal_VirtualMachine_SetWaitingForLatent(BSScript::Internal::VirtualMachine* vm, uint32_t stackID);

namespace BSScript {
namespace Internal {

// src: PC_PDB_2019 0x14270d550
class VirtualMachine {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void Unk15();
    virtual void Unk16();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188(uint32_t stackID, const Variable& value);
};

}

// src: PC_PDB_2019 0x14270d550
class IFunction : public RefCount {
public:
    enum CallResult {
        kCallDone = 0,
        kCallWaiting = 2,
        kCallFailed = 4
    };

    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual CallResult Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& apStack, ErrorLogger& arkErrorLogger,
                            Internal::VirtualMachine& arkVM, bool abInScriptTasklet) const = 0;
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
};

namespace NF_util {

// src: PC_PDB_2019 0x14270d550
class NativeFunctionBase : public IFunction {
public:
    virtual CallResult Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& apStack, ErrorLogger& arkErrorLogger,
                            Internal::VirtualMachine& arkVM, bool abInScriptTasklet) const;
    virtual bool Unk15() const;
    virtual bool Unk16(Variable& self, Internal::VirtualMachine& vm, uint32_t stackID, Variable& result,
                       const StackFrame* frame) const;

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    void* kDescTable[2];
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};

}
}

// Hands a cached error message to the logger.
static inline void PostError(BSScript::ErrorLogger& logger, const ErrorMessage& message, uint32_t severity)
{
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, reinterpret_cast<CachedErrorMessage*>(const_cast<ErrorMessage*>(&message)), severity);
}

// Adds the stack's context to an error text and posts the result.
static inline void LogError(const BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>& stack,
                                      BSScript::ErrorLogger& logger, const char* text, char* fullText, uint32_t severity)
{
    BSScript_FormatError_Stack(stack.pPtr, text, severity, fullText, 1024);
    PostError(logger, ErrorMessage(fullText), severity);
}

namespace BSScript {
namespace NF_util {

// src: PC_PDB_2019 0x14270d550
IFunction::CallResult NativeFunctionBase::Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& apStack,
                                               ErrorLogger& arkErrorLogger, Internal::VirtualMachine& arkVM,
                                               bool abInScriptTasklet) const
{
    MemoryContextScope context(0x12);
    CallResult eresult = kCallFailed;
    char serrorStr[1024];
    char serrorText[1024];

    if (apStack.pPtr) {
        Variable kretVal;
        StackFrame* pframe = apStack->pTop;
        Variable knonConstSelf(pframe->kSelf);

        if (Unk15()) {
            const uint32_t uistackID = apStack->uiStackID;
            if (bLatent) {
                BSScript_Internal_VirtualMachine_SetWaitingForLatent(&arkVM, uistackID);
                eresult = kCallWaiting;
                bool bstarted = Unk16(knonConstSelf, arkVM, uistackID, kretVal, pframe);
                if (bstarted) {
                    bstarted = kretVal.IsTrue();
                    if (!bstarted)
                        BSsprintf_char_uint64(serrorStr, 1024, str_Latent_function_s_did_not_successfully_s, BSFixedString_QString(&sName));
                } else {
                    BSsprintf_char_uint64(serrorStr, 1024, str_Unable_to_call_s_no_native_object_bound, BSFixedString_QString(&sName));
                }
                if (!bstarted) {
                    LogError(apStack, arkErrorLogger, serrorStr, serrorText, 2);
                    arkVM.unk188(uistackID, *BSScript_Variable_QNoneValue());
                }
            } else if (Unk16(knonConstSelf, arkVM, uistackID, kretVal, pframe)) {
                eresult = kCallDone;
                apStack->kReturnValue = kretVal;
            } else {
                BSsprintf_char_uint64(serrorStr, 1024, str_Unable_to_call_s_no_native_object_bound, BSFixedString_QString(&sName));
                LogError(apStack, arkErrorLogger, serrorStr, serrorText, 2);
            }
        } else {
            BSsprintf_char_uint64(serrorStr, 1024, str_Cannot_call_native_function_s_because_th, BSFixedString_QString(&sName));
            LogError(apStack, arkErrorLogger, serrorStr, serrorText, 2);
        }
    } else {
        BSsprintf_char_uint64(serrorStr, 1024, str_Cannot_call_native_function_s_because_th_2, BSFixedString_QString(&sName));
        LogError(apStack, arkErrorLogger, serrorStr, serrorText, 2);
    }
    return eresult;
}

}
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_Call
