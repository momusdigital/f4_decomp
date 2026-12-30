// Functions of game/script/bindings/BGSTESGlobalBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stddef.h>
#include "shared/HandlePolicy.h"
#include "shared/ScriptObjectRef.h"
#include "shared/Sink.h"

// @f4 0x1413f0a40  game/script/bindings/BGSTESGlobalBindings.cpp:25
namespace ns_GameScript_mem_GlobalVariable_SetValue {
// The engine's fixed string (only its destructor is needed here).  src: reasoned name
class BSFixedString
{
public:
    ~BSFixedString();

    void* m_pData;  // 0x00
};

// The flag word with the error bit.  src: reasoned name
struct ErrorFlags
{
    uint32_t m_uiUnk00  : 6;
    uint32_t m_bError   : 1;   // bit 6
    uint32_t m_uiUnk07  : 25;
};

// The object whose value is set or reported.  src: reasoned name
struct ValueObject
{
    uint8_t m_auUnk000[0x10];
    ErrorFlags m_kFlags;        // 0x10
    uint8_t m_auUnk014[0x1c];
    float m_fValue;             // 0x30
};

// Base cached-error-message constructor and destructor.  src: reasoned name
extern "C" void BSScript_ICachedErrorMessage_ctor(void* pMessage);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* pMessage);
extern "C" void BSFixedString_ctor(void* pString);

// The CachedErrorMessageImpl<const char*> vtable and its message text.  src: reasoned name
extern "C" void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern "C" uint8_t str_Cannot_set_the_value_of_a_constant_Globa[];

// Reports one error through the object's error virtual.  src: reasoned name
typedef void (*ReportErrorFn)(void* pThis, void* pMessage, uint32_t uiId, uint32_t uiSeverity);

inline bool HasError(const ValueObject* pValue)
{
    return pValue->m_kFlags.m_bError;
}

void GameScript_mem_GlobalVariable_SetValue(void* apVM, uint32_t auiStackID, ValueObject* apSelf, float arg1)
{
    if (!HasError(apSelf))
    {
        apSelf->m_fValue = arg1;
        return;
    }

    uint8_t kError[0x18];
    BSScript_ICachedErrorMessage_ctor(kError);
    *(void**)kError = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    *(void**)(kError + 8) = str_Cannot_set_the_value_of_a_constant_Globa;
    BSFixedString* pString = (BSFixedString*)(kError + 0x10);
    BSFixedString_ctor(pString);

    (*(ReportErrorFn*)((char*)*(void***)apVM + 0x1e0))(apVM, kError, auiStackID, 2);

    pString->~BSFixedString();
    BSScript_ICachedErrorMessage_dtor(kError);
}
}   // namespace ns_GameScript_mem_GlobalVariable_SetValue

// @f4 0x1413f0ae0  game/script/bindings/BGSTESGlobalBindings.cpp:36
struct Holder {
    Sink* sink;
};

// Reports entry 11 as "GlobalVariable".  src: STRING "GlobalVariable"
void GameScript_BindTESGlobalTypeToScript(Holder* holder)
{
    holder->sink->Report(11, "GlobalVariable");
}

// @f4 0x1413f0cf0  game/script/bindings/BGSTESGlobalBindings.cpp:45
struct Record
{
    unsigned char unknown[0x30];
    float value;
};

float GameScript_BindTESGlobalToScript_mem_GlobalVariable_GetValue_GlobalVariable_GetValue(void*, void*, const Record* self)
{
    return self->value;
}

// @f4 0x1413f0d00  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESGlobal_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_TESGlobal_float_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_TESGlobal_float_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_TESGlobal_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_TESGlobal_float_ctor

// @f4 0x1413f0d80  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESGlobal_void_float_ctor {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context


struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }

    uint32_t saved;
};

class TESGlobal;

namespace BSScript
{
    // Script type descriptor: raw type id in the low dword (0 = none, 3 = int, 4 = float, 5 = bool).
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct ParameterInfo
    {
        void* name;      // 0x00
        TypeInfo type;   // 0x08
    };

    // Stand-in for BSScript::NF_util::NativeFunctionBase (src: RTTI); its constructor is BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2.
    class BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_
    {
    public:
        BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_(const char* name, const char* className, bool isStatic, uint32_t parameterCount);
        virtual ~BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        ParameterInfo* parameters;   // 0x30
        char pad38[0x18];
    };


    // src: RTTI (vtable ??_7?$NativeFunction1@VObject@BSScript@@XMI@BSScript@@6B@)
    template <class Base, class R, class A1>
    class NativeFunction1 : public BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_
    {
    public:
        NativeFunction1(const char* name, const char* className, void* function);
        virtual ~NativeFunction1();

        void* callback;              // 0x50
    };
}

template <>
BSScript::NativeFunction1<TESGlobal, void, float>::NativeFunction1(const char* name, const char* className, void* function)
    : BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_(name, className, false, 1), callback(function)
{
    ScopedMemoryContext context(0x12);
    TypeInfo* ret = &returnType;
    *ret = TypeInfo(0);
    for (uint32_t i = 0; i < 1; ++i)
        parameters[i].type = TypeInfo(4);
}
}   // namespace ns_BSScript_NativeFunction1_TESGlobal_void_float_ctor

// @f4 0x1413f0e40
namespace ns_BSScript_NativeFunction0_TESGlobal_float_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESGlobal_float_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_TESGlobal_float_scalar_deleting_dtor

// @f4 0x1413f0ea0
namespace ns_BSScript_NativeFunction1_TESGlobal_void_float_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_TESGlobal_void_float_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_TESGlobal_void_float_scalar_deleting_dtor

// @f4 0x1413f0fc0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESGlobal_float {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_TESGlobal_float: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, float extra);

Item* BSScript_TypeTraits_TESGlobal_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESGlobal_float(ItemSource* arSelf, ItemCallback apStub, float p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESGlobal_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESGlobal_float

// @f4 0x1413f10a0  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESGlobal_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0xb)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0xbu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0xbu, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESGlobal_ExtractFromVariable

// @f4 0x1413f1160  bsscript/bsscriptnativefunctionimpl.inl:160
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESGlobal_float_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}

// @f4 0x1413f1170  bsscript/bsscriptnativefunctionimpl.inl:160
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction1_TESGlobal_void_float_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction1_TESGlobal_void_float_HasStub()
{
    return handle != 0;
}

// @f4 0x1413f1180  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_TESGlobal_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_TESGlobal_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413f1190  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESGlobal_float_MarshallAndDispatch {
class TESGlobal;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESGlobal(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESGlobal, float>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESGlobal(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESGlobal, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESGlobal_float_MarshallAndDispatch

// @f4 0x1413f11f0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_TESGlobal_void_float_MarshallAndDispatch {
class TESGlobal;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline float UnpackFloat(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 4 ? variable->value.f : 0.0f;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_TESGlobal_float(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESGlobal, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESGlobal_float(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESGlobal, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESGlobal_void_float_MarshallAndDispatch

// @f4 0x1413f1290  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESGlobal_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool ok = (BSScript_TypeInfo_GetRawType(akVar) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->Check(0xb, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESGlobal_TypeMatches

// @f4 0x142adaa20  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESGlobalBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSTESGlobalBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESGlobalBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESGlobalBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESGlobalBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESGlobalBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESGlobalBindings

// @f4 0x142adaa50  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESGlobalBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESGlobalBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESGlobalBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESGlobalBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESGlobalBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESGlobalBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESGlobalBindings

// @f4 0x142adaa80  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESGlobalBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSTESGlobalBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSTESGlobalBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESGlobalBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESGlobalBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESGlobalBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESGlobalBindings

// @f4 0x142adaab0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESGlobalBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSTESGlobalBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSTESGlobalBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESGlobalBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESGlobalBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESGlobalBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESGlobalBindings

// @f4 0x142adaae0  bsscript/bsscriptconstants.h:43
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESGlobalBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESGlobalBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESGlobalBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESGlobalBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESGlobalBindings);
}

// @f4 0x142bfa0e0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESGlobalBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESGlobalBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESGlobalBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESGlobalBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESGlobalBindings

// @f4 0x142bfa0f0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESGlobalBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESGlobalBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESGlobalBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESGlobalBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESGlobalBindings

// @f4 0x142bfa100
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESGlobalBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESGlobalBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESGlobalBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESGlobalBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESGlobalBindings

// @f4 0x142bfa110
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESGlobalBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESGlobalBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESGlobalBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESGlobalBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESGlobalBindings

// @f4 0x142bfa120
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESGlobalBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESGlobalBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESGlobalBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESGlobalBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESGlobalBindings
