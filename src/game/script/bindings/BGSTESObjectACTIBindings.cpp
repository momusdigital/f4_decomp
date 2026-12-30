// Functions of game/script/bindings/BGSTESObjectACTIBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <utility>
#include "shared/HandlePolicy.h"
#include "shared/ScriptObjectRef.h"
#include "shared/Sink.h"

// @f4 0x1413f7680  game/script/bindings/BGSTESObjectACTIBindings.cpp:20
struct Holder {
    Sink* sink;
};

// Reports entry 27 as "Activator".  src: STRING "Activator"
void GameScript_BindTESObjectACTITypeToScript(Holder* holder)
{
    holder->sink->Report(27, "Activator");
}

// @f4 0x1413f76a0  game/script/bindings/BGSTESObjectACTIBindings.cpp:27
namespace ns_GameScript_BindTESObjectACTIToScript {
extern unsigned tls_index;                     // _tls_index
extern "C" __declspec(thread) int etMemContextS;   // current allocation tag
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern const char str_Activator[];                 // "Activator"
extern const char str_IsRadio[];                 // "IsRadio"
extern const unsigned char BSScript_NativeFunction0_TESObjectACTI_bool_vftable[];

extern "C" void* MemoryManager_Allocate(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
extern "C" void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);
extern "C" void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* self, const char* aName, const char* aObjectName, bool aStatic, int aUserFlags);
extern "C" void GameScript_BindTESObjectACTIToScript_mem_Activator_IsRadio_Activator_IsRadio();

namespace BSScript
{
struct IVirtualMachine;

struct IVirtualMachineVtbl
{
    char pad0[0xd8];
    void (__fastcall* BindNativeMethod)(IVirtualMachine* self, void* method);
    char padE0[8];
    void (__fastcall* SetCallableFromTasklets)(IVirtualMachine* self, const char* objectName, const char* methodName, bool callable);
};

struct IVirtualMachine
{
    IVirtualMachineVtbl* vftable;
};
} // namespace BSScript

template <class T, class Policy>
struct BSTSmartPointer
{
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

union TypeInfo // src: PDB 1.10.155
{
    unsigned __int64 bits;
    unsigned int rawType;
};

struct NativeFunction // src: PDB 1.10.155
{
    const void* vftable;       // 0x00
    char pad08[0x20];
    TypeInfo retType;          // 0x28
    char pad30[0x20];
    void (*stub)();            // 0x50
};

// Saves the thread-local allocation tag for the scope.  // src: PDB 1.10.155
struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) : saved(etMemContextS) { etMemContextS = tag; }
};

struct TagRestore
{
    int saved;
    TagRestore() : saved(etMemContextS) {}
    ~TagRestore() { etMemContextS = saved; }
};

namespace GameScript
{
void BindTESObjectACTIToScript(BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> const& apVM) // src: PC_PDB_2019 0x1413f76a0
{
    AllocationTagScope scope(23);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    NativeFunction* method = (NativeFunction*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (method != nullptr)
    {
        BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(method, str_IsRadio, str_Activator, false, 0);
        TypeInfo returnType;
        returnType.bits = 0;
        returnType.rawType = 5;
        method->vftable = BSScript_NativeFunction0_TESObjectACTI_bool_vftable;
        method->stub = &GameScript_BindTESObjectACTIToScript_mem_Activator_IsRadio_Activator_IsRadio;
        {
            TagRestore restore;
            method->retType = returnType;
        }
    }
    else
    {
        method = nullptr;
    }

    apVM.pPtr->vftable->BindNativeMethod(apVM.pPtr, method);
    apVM.pPtr->vftable->SetCallableFromTasklets(apVM.pPtr, str_Activator, str_IsRadio, true);
    etMemContextS = scope.saved;
}
} // namespace GameScript
}   // namespace ns_GameScript_BindTESObjectACTIToScript

// @f4 0x1413f77c0  game/script/bindings/BGSTESObjectACTIBindings.cpp:29
namespace ns_GameScript_BindTESObjectACTIToScript_mem_Activator_IsRadio_Activator_IsRadio {
struct Record
{
    unsigned char unknown[0x140];
    unsigned short value;
};

unsigned GameScript_BindTESObjectACTIToScript_mem_Activator_IsRadio_Activator_IsRadio(void*, void*, const Record* apSelf)
{
    return (apSelf->value >> 4) & 1;
}
}   // namespace ns_GameScript_BindTESObjectACTIToScript_mem_Activator_IsRadio_Activator_IsRadio

// @f4 0x1413f77d0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESObjectACTI_bool_ctor {
extern char BSScript_NativeFunction0_TESObjectACTI_bool_vftable;
extern __declspec(thread) int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* object, void* first, void* second, int third, int fourth);

struct TypeInfo {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeInfo() { uData = 0; }
    union {
        uint64_t uData;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~ScopedTag() { etMemContextS = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeInfo returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* BSScript_NativeFunction0_TESObjectACTI_bool_ctor(Function* object, void* asName, void* asObjName, void* apStub) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 0);
    object->callback = apStub;
    object->vtable = &BSScript_NativeFunction0_TESObjectACTI_bool_vftable;
    TypeInfo code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectACTI_bool_ctor

// @f4 0x1413f7860
namespace ns_BSScript_NativeFunction0_TESObjectACTI_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESObjectACTI_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_TESObjectACTI_bool_scalar_deleting_dtor

// @f4 0x1413f78c0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectACTI {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct LocalVariable;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo
{
	TypeInfo() {}
	explicit TypeInfo(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct VariableCopy
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit VariableCopy(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~VariableCopy() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	VariableCopy& operator=(VariableCopy&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESObjectACTI_ExtractFromVariable(const LocalVariable& arVariable, IVirtualMachine& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectACTI(LocalVariable& arSelf, bool (*apStub)(IVirtualMachine*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, VariableCopy& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_TESObjectACTI_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		VariableCopy kResult(apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectACTI

// @f4 0x1413f7980  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESObjectACTI_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x1b)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x1bu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x1bu, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectACTI_ExtractFromVariable

// @f4 0x1413f7a40  bsscript/bsscriptnativefunctionimpl.inl:160
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_TESObjectACTI_bool_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_TESObjectACTI_bool_HasStub()
{
    return handle != 0;
}

// @f4 0x1413f7a50  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_TESObjectACTI_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_TESObjectACTI_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413f7a60  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectACTI_bool_MarshallAndDispatch {
class TESObjectACTI;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectACTI(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectACTI, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectACTI(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESObjectACTI, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESObjectACTI_bool_MarshallAndDispatch

// @f4 0x1413f7ac0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESObjectACTI_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x1b, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectACTI_TypeMatches

// @f4 0x142adb400  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectACTIBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESObjectACTIBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectACTIBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectACTIBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESObjectACTIBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectACTIBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectACTIBindings

// @f4 0x142adb430  bsscript/bsscriptconstants.h:42
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESObjectACTIBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectACTIBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectACTIBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESObjectACTIBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectACTIBindings);
}

// @f4 0x142adb460  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectACTIBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESObjectACTIBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectACTIBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESObjectACTIBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESObjectACTIBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectACTIBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectACTIBindings

// @f4 0x142adb490  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectACTIBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESObjectACTIBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectACTIBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESObjectACTIBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESObjectACTIBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectACTIBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectACTIBindings

// @f4 0x142adb4c0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectACTIBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESObjectACTIBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectACTIBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectACTIBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESObjectACTIBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectACTIBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectACTIBindings

// @f4 0x142bfa430
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESObjectACTIBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectACTIBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESObjectACTIBindings); }

// @f4 0x142bfa440
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectACTIBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESObjectACTIBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectACTIBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESObjectACTIBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectACTIBindings

// @f4 0x142bfa450
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectACTIBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESObjectACTIBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectACTIBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESObjectACTIBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectACTIBindings

// @f4 0x142bfa460
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectACTIBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESObjectACTIBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectACTIBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESObjectACTIBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectACTIBindings

// @f4 0x142bfa470
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESObjectACTIBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectACTIBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESObjectACTIBindings); }
