// Functions of game/script/bindings/BGSTESLevCharacterBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <new>
#include "shared/HandlePolicy.h"
#include "shared/ScriptObjectRef.h"
#include "shared/Sink.h"
#include "shared/TESLeveledList.h"

// @f4 0x1413f2200  shared/formcomponents/TESLeveledList.h:263
void* BGSTESLevCharacterBindings_lambda_e192f167_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1413f2210  shared/formcomponents/TESLeveledList.h:263
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSTESLevCharacterBindings_lambda_e192f167_operator_call(char* self, char* apForm)
{
    char* value1 = *reinterpret_cast<char**>(self);
    uint32_t value2 = *reinterpret_cast<uint32_t*>(value1);
    uint32_t value3 = *reinterpret_cast<uint32_t*>((apForm + 0x14));
    bool value4 = value3 != value2;
    return value4;
}

// @f4 0x1413f2230  game/script/bindings/BGSTESLevCharacterBindings.cpp:27
namespace ns_GameScript_mem_LeveledActor_AddForm {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct IVirtualMachine {
    virtual void Slot00() {}
    virtual void SetLoader() {}
    virtual void SetLinkedCallback() {}
    virtual void Update() {}
    virtual void UpdateTasklets() {}
    virtual void SetOverstressed() {}
    virtual void IsCompletelyFrozen() {}
    virtual void RegisterObjectType() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void GetTypeIDForScriptObject() {}
    virtual void GetScriptObjectsWithATypeID() {}
    virtual void GetParentNativeType() {}
    virtual void TypeIsValid() {}
    virtual void ReloadType() {}
    virtual void TasksToJobs() {}
    virtual void CalculateFullReloadList() {}
    virtual void GetScriptStructType() {}
    virtual void GetScriptStructTypeNoLoad() {}
    virtual void GetChildStructTypes() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void CreateStruct() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void BindNativeMethod() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void ForEachBoundObject() {}
    virtual void FindBoundObject() {}
    virtual void MoveBoundObjects() {}
    virtual void ResetAllBoundObjects() {}
    virtual void CastObject() {}
    virtual void SetPropertyValue() {}
    virtual void GetPropertyValue() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void HandleImplementsEvent() {}
    virtual void AddEventRelay() {}
    virtual void RemoveEventRelay() {}
    virtual void RemoveAllEventRelays() {}
    virtual void SendEvent() {}
    virtual void DispatchStaticCall() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void DispatchUnboundMethodCall() {}
    virtual void IsWaitingOnLatent() {}
    virtual void ReturnFromLatent() {}
    virtual void GetErrorLogger() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void GetSavePatcherInterface() {}
    virtual void RegisterForLogEvent() {}
    virtual void UnregisterForLogEvent() {}
    virtual void RegisterForStatsEvent() {}
    virtual void UnregisterForStatsEvent() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct TESLeveledList {
    virtual void Slot00() {}
    virtual void GetFormComponentType() {}
    virtual void InitializeDataComponent() {}
    virtual void ClearDataComponent() {}
    virtual void InitComponent() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void GetChanceNone() {}
    virtual void GetMultCalc() {}
    virtual void GetMaxLevelDifference() {}
    virtual void GetOverrideName() {}
    virtual bool AcceptsFormType(unsigned char formType) { return false; }
};

struct TESLevCharacter {
    unsigned char field_00[0x68];
    TESLeveledList leveledList;
};

struct TESForm {
    unsigned char field_00[0x1a];
    unsigned char formType;
};

struct ICachedErrorMessage {
    void* vtable;
};

struct CachedErrorMessageImpl : ICachedErrorMessage {
    const char* message;
    BSFixedString name;
};

void TESLeveledList_AddScriptAddedLeveledObject(TESLeveledList* list, TESLevCharacter* leveledActor, uint16_t level, int flag, TESForm* form);
void GameScript_LogFormError_TESForm(TESForm* form, const char* message, IVirtualMachine* vm, unsigned int stackId, int severity);
void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* object);
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

// Papyrus native: adds a form to a leveled actor at the given level.
void GameScript_mem_LeveledActor_AddForm(IVirtualMachine* apVM, unsigned int auiStackID, TESLevCharacter* apSelf, TESForm* arg1, uint16_t arg2)
{
    if (arg1 != 0) {
        if (apSelf->leveledList.AcceptsFormType(arg1->formType)) {
            TESLeveledList_AddScriptAddedLeveledObject(&apSelf->leveledList, apSelf, arg2, 1, arg1);
        } else {
            GameScript_LogFormError_TESForm(arg1, "Cannot add invalid form to leveled actor", apVM, auiStackID, 2);
        }
    } else {
        CachedErrorMessageImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        errorMessage.message = "Cannot add form None to leveled list";
        BSFixedString_ctor(&errorMessage.name);
        apVM->LogError(&errorMessage, auiStackID, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}   // namespace ns_GameScript_mem_LeveledActor_AddForm

// @f4 0x1413f2330  game/script/bindings/BGSTESLevCharacterBindings.cpp:43
struct Holder {
    Sink* sink;
};

// Reports entry 46 as "LeveledActor".  src: STRING "LeveledActor"
void GameScript_BindTESLevCharacterTypeToScript(Holder* holder)
{
    holder->sink->Report(46, "LeveledActor");
}

// @f4 0x1413f24c0  game/script/bindings/BGSTESLevCharacterBindings.cpp:53
#pragma push_macro("F4_LEVELED_LIST_DECL")
#ifndef F4_LEVELED_LIST_DECL
#define F4_LEVELED_LIST_DECL
#endif
struct ListOwner { unsigned char unknown[0x68]; TESLeveledList list; };

void GameScript_BindTESLevCharacterToScript_mem_LeveledActor_Revert_LeveledActor_Revert(void*, void*, ListOwner* owner)
{
    owner->list.RemoveAllScriptAddedLeveledObjects();
}
#pragma pop_macro("F4_LEVELED_LIST_DECL")

// @f4 0x1413f24d0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESLevCharacter_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_TESLevCharacter_void_vftable[];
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

NativeFunction* BSScript_NativeFunction0_TESLevCharacter_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_TESLevCharacter_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_TESLevCharacter_void_ctor

// @f4 0x1413f2690
namespace ns_BSScript_NativeFunction0_TESLevCharacter_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESLevCharacter_void_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_TESLevCharacter_void_scalar_deleting_dtor

// @f4 0x1413f26f0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESLevCharacter(void* apArg1, int apArg2)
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

// @f4 0x1413f2750  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESLevCharacter {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction0_StubHandler_CallStub_TESLevCharacter: looks up the item for a context and hands it to a callback; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item);

Item* BSScript_TypeTraits_TESLevCharacter_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction0_StubHandler_CallStub_TESLevCharacter(ItemSource* arSelf, ItemCallback apStub, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESLevCharacter_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESLevCharacter

// @f4 0x1413f2830  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESLevCharacter {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, uint32_t secondExtra);

Item* BSScript_TypeTraits_TESLevCharacter_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_TESLevCharacter(ItemSource* arSelf, ItemCallback apStub, void* p1, uint32_t p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESLevCharacter_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESLevCharacter

// @f4 0x1413f2930  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESLevCharacter_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x2e)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x2eu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x2eu, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESLevCharacter_ExtractFromVariable

// @f4 0x1413f29f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESLevCharacter_void_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_TESLevCharacter_void_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_TESLevCharacter_void_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESLevCharacter_void_HasStub

// @f4 0x1413f2a00  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_TESLevCharacter {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction2_HasStub_TESLevCharacter();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction2_HasStub_TESLevCharacter()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_TESLevCharacter

// @f4 0x1413f2a10  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_TESLevCharacter_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_TESLevCharacter_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413f2a20  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESLevCharacter_void_MarshallAndDispatch {
class TESLevCharacter;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_TESLevCharacter(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESLevCharacter, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESLevCharacter(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESLevCharacter, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESLevCharacter_void_MarshallAndDispatch

// @f4 0x1413f2a80  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESLevCharacter {
class TESForm;
class TESLevCharacter;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
TESForm* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESLevCharacter(BSScript::Variable& baseValue, void* callback, TESForm* arg1, unsigned int arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESLevCharacter, void, TESForm*, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    TESForm* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    uint32_t arg2 = 1 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : 0u;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESLevCharacter(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESLevCharacter

// @f4 0x1413f2b70  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESLevCharacter_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x2e, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESLevCharacter_TypeMatches

// @f4 0x142adade0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESLevCharacterBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESLevCharacterBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESLevCharacterBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESLevCharacterBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESLevCharacterBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESLevCharacterBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESLevCharacterBindings

// @f4 0x142adae10  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESLevCharacterBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESLevCharacterBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevCharacterBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESLevCharacterBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESLevCharacterBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevCharacterBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESLevCharacterBindings

// @f4 0x142adae40  bsscript/bsscriptconstants.h:45
extern const char str_self[];       // "self"
extern unsigned char sSelfVarNameC_BGSTESLevCharacterBindings[];    // sSelfVarNameC

void BSFixedString_ctor_char(unsigned char* self, const char* text);   // BSFixedString::BSFixedString
__int64 atexit_atonexit(void (*func)());                        // atexit
void atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevCharacterBindings();                                         // dynamic atexit destructor for sSelfVarNameC

void init_BSScript_Constants_sSelfVarNameC_BGSTESLevCharacterBindings()   // src: PDB 1.10.155 - BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''
{
    BSFixedString_ctor_char(sSelfVarNameC_BGSTESLevCharacterBindings, str_self);
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevCharacterBindings);
}

// @f4 0x142adae70  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESLevCharacterBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESLevCharacterBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESLevCharacterBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESLevCharacterBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESLevCharacterBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESLevCharacterBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESLevCharacterBindings

// @f4 0x142adaea0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings

// @f4 0x142adaed0  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESLevCharacterBindings {
class BSFixedString;

extern BSFixedString sUserFlagConditional_BGSTESLevCharacterBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_BGSTESLevCharacterBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSTESLevCharacterBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSTESLevCharacterBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSTESLevCharacterBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESLevCharacterBindings

// @f4 0x142bfa220
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESLevCharacterBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESLevCharacterBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESLevCharacterBindings); }

// @f4 0x142bfa230
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevCharacterBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESLevCharacterBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevCharacterBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESLevCharacterBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevCharacterBindings

// @f4 0x142bfa240
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevCharacterBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESLevCharacterBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevCharacterBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESLevCharacterBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevCharacterBindings

// @f4 0x142bfa250
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESLevCharacterBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESLevCharacterBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESLevCharacterBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESLevCharacterBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESLevCharacterBindings

// @f4 0x142bfa260
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings); }

// @f4 0x142bfa270
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSTESLevCharacterBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSTESLevCharacterBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSTESLevCharacterBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSTESLevCharacterBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSTESLevCharacterBindings
