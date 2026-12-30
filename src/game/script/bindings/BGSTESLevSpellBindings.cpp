// Functions of game/script/bindings/BGSTESLevSpellBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "shared/HandlePolicy.h"
#include "shared/ScriptObjectRef.h"
#include "shared/TESLeveledList.h"
#include "TESForm.h"

// @f4 0x1413f3660  game/script/bindings/BGSTESLevSpellBindings.cpp:28
namespace ns_GameScript_mem_LeveledSpell_AddForm {
namespace BSScript
{
struct IVirtualMachine;
}


struct TESLeveledList
{
    virtual void Slot00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot05();
    virtual void Slot06();
    virtual void GetChanceNone();
    virtual void GetMultCalc();
    virtual void GetMaxLevelDifference();
    virtual void GetOverrideName();
    virtual bool AcceptsFormType(uint8_t formType);
};

struct TESLevSpell
{
    char pad00[0x68];
    TESLeveledList leveledList;
};

namespace BSScript
{
struct ICachedErrorMessage
{
    void* vtable;
    const char* message;
    BSFixedString name;
};
}

extern "C" void TESLeveledList_AddScriptAddedLeveledObject(TESLeveledList* list, TESLevSpell* spell, uint16_t level, int flag, TESForm* form);
extern "C" void GameScript_LogFormError_TESForm(const TESForm* form, const char* message, BSScript::IVirtualMachine* vm, unsigned int stackId, int severity);
extern "C" void BSFixedString_ctor(BSFixedString* str);
extern "C" void BSFixedString_dtor(BSFixedString* str);
extern "C" void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage* message);
extern "C" void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage* message);

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern char str_Cannot_add_form_None_to_leveled_list;
extern char str_Cannot_add_invalid_form_to_leveled_spell;

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 0x1413f3660
void mem_LeveledSpell_AddForm(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESLevSpell* apSelf, TESForm* arg1, unsigned int arg2)
{
    if (arg1 != nullptr) {
        if (apSelf->leveledList.AcceptsFormType(arg1->cFormType)) {
            TESLeveledList_AddScriptAddedLeveledObject(&apSelf->leveledList, apSelf, static_cast<uint16_t>(arg2), 1, arg1);
        } else {
            GameScript_LogFormError_TESForm(arg1, &str_Cannot_add_invalid_form_to_leveled_spell, apVM, auiStackID, 2);
        }
    } else {
        BSScript::ICachedErrorMessage errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        errorMessage.message = &str_Cannot_add_form_None_to_leveled_list;
        BSFixedString_ctor(&errorMessage.name);
        void** vtable = *reinterpret_cast<void***>(apVM);
        reinterpret_cast<void (__fastcall *)(BSScript::IVirtualMachine*, BSScript::ICachedErrorMessage*, unsigned int, unsigned int)>(vtable[0x1e0 / 8])(apVM, &errorMessage, auiStackID, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}
}
}   // namespace ns_GameScript_mem_LeveledSpell_AddForm

// @f4 0x1413f3760  game/script/bindings/BGSTESLevSpellBindings.cpp:44
// Registers form type 0x55 under the name "LeveledSpell" with the captured registry.

class TypeRegistry
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Register(uint32_t a_formType, const char* a_name);  // slot 7
};

struct RegisterLeveledSpell
{
	void GameScript_BindTESLevSpellTypeToScript();

	TypeRegistry* registry;  // 00
};

void RegisterLeveledSpell::GameScript_BindTESLevSpellTypeToScript()
{
	registry->Register(0x55, "LeveledSpell");
}

// @f4 0x1413f38f0  game/script/bindings/BGSTESLevSpellBindings.cpp:54
#pragma push_macro("F4_LEVELED_LIST_DECL")
#ifndef F4_LEVELED_LIST_DECL
#define F4_LEVELED_LIST_DECL
#endif
struct ListOwner { unsigned char unknown[0x68]; TESLeveledList list; };

void GameScript_BindTESLevSpellToScript_mem_LeveledSpell_Revert_LeveledSpell_Revert(void*, void*, ListOwner* owner)
{
    owner->list.RemoveAllScriptAddedLeveledObjects();
}
#pragma pop_macro("F4_LEVELED_LIST_DECL")

// @f4 0x1413f3900  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESLevSpell_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_TESLevSpell_void_vftable[];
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

NativeFunction* BSScript_NativeFunction0_TESLevSpell_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_TESLevSpell_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_TESLevSpell_void_ctor

// @f4 0x1413f3ac0
namespace ns_BSScript_NativeFunction0_TESLevSpell_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESLevSpell_void_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_TESLevSpell_void_scalar_deleting_dtor

// @f4 0x1413f3b20
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESLevSpell {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESLevSpell(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESLevSpell

// @f4 0x1413f3b80  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESLevSpell {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction0_StubHandler_CallStub_TESLevSpell: looks up the item for a context and hands it to a callback; then the script result is reset to a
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

Item* BSScript_TypeTraits_TESLevSpell_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction0_StubHandler_CallStub_TESLevSpell(ItemSource* arSelf, ItemCallback apStub, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESLevSpell_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESLevSpell

// @f4 0x1413f3c60  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESLevSpell {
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

Item* BSScript_TypeTraits_TESLevSpell_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_TESLevSpell(ItemSource* arSelf, ItemCallback apStub, void* p1, uint32_t p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESLevSpell_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESLevSpell

// @f4 0x1413f3d60  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESLevSpell_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x55)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x55u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x55u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESLevSpell_ExtractFromVariable

// @f4 0x1413f3e20  bsscript/bsscriptnativefunctionimpl.inl:160
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESLevSpell_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}

// @f4 0x1413f3e30  bsscript/bsscriptnativefunctionimpl.inl:160
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction2_TESLevSpell_void_TESForm_unsigned_int_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction2_TESLevSpell_void_TESForm_unsigned_int_HasStub()
{
    return handle != 0;
}

// @f4 0x1413f3e40  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_TESLevSpell_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_TESLevSpell_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413f3e50  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESLevSpell_void_MarshallAndDispatch {
class TESLevSpell;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_TESLevSpell(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESLevSpell, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESLevSpell(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESLevSpell, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESLevSpell_void_MarshallAndDispatch

// @f4 0x1413f3eb0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESLevSpell {
class TESForm;
class TESLevSpell;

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
bool BSScript_NativeFunction2_StubHandler_CallStub_TESLevSpell(BSScript::Variable& baseValue, void* callback, TESForm* arg1, unsigned int arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction2<TESLevSpell, void, TESForm*, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    TESForm* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    uint32_t arg2 = 1 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : 0u;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESLevSpell(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESLevSpell

// @f4 0x1413f3fa0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESLevSpell_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x55, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESLevSpell_TypeMatches

// @f4 0x142adb020  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESLevSpellBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESLevSpellBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESLevSpellBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESLevSpellBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESLevSpellBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESLevSpellBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESLevSpellBindings

// @f4 0x142adb050  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESLevSpellBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESLevSpellBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevSpellBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESLevSpellBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESLevSpellBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevSpellBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESLevSpellBindings

// @f4 0x142adb080  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESLevSpellBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESLevSpellBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevSpellBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESLevSpellBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESLevSpellBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevSpellBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESLevSpellBindings

// @f4 0x142adb0b0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESLevSpellBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESLevSpellBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESLevSpellBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESLevSpellBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESLevSpellBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESLevSpellBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESLevSpellBindings

// @f4 0x142adb0e0  bsscript/bsscriptconstants.h:43
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESLevSpellBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevSpellBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevSpellBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESLevSpellBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevSpellBindings);
}

// @f4 0x142adb110  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESLevSpellBindings {
class BSFixedString;

extern BSFixedString sUserFlagConditional_BGSTESLevSpellBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_BGSTESLevSpellBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSTESLevSpellBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSTESLevSpellBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSTESLevSpellBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESLevSpellBindings

// @f4 0x142bfa2e0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESLevSpellBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESLevSpellBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESLevSpellBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESLevSpellBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESLevSpellBindings

// @f4 0x142bfa2f0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevSpellBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESLevSpellBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevSpellBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESLevSpellBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevSpellBindings

// @f4 0x142bfa300
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevSpellBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESLevSpellBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevSpellBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESLevSpellBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevSpellBindings

// @f4 0x142bfa310
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESLevSpellBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESLevSpellBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESLevSpellBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESLevSpellBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESLevSpellBindings

// @f4 0x142bfa320
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevSpellBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESLevSpellBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevSpellBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESLevSpellBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevSpellBindings

// @f4 0x142bfa330
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSTESLevSpellBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSTESLevSpellBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSTESLevSpellBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSTESLevSpellBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSTESLevSpellBindings
