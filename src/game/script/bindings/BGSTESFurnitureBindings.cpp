// Functions of game/script/bindings/BGSTESFurnitureBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "shared/HandlePolicy.h"
#include "shared/ScriptObjectRef.h"
#include "shared/Sink.h"
#include "BSFixedString.h"

// @f4 0x1413f0220  game/script/bindings/BGSTESFurnitureBindings.cpp:20
struct Holder {
    Sink* sink;
};

// Reports entry 42 as "Furniture".  src: STRING "Furniture"
void GameScript_BindTESFurnitureTypeToScript(Holder* holder)
{
    holder->sink->Report(42, "Furniture");
}

// @f4 0x1413f0390  game/script/bindings/BGSTESFurnitureBindings.cpp:29
struct Record
{
    unsigned char unknown[0x180];
    unsigned __int64 value;
};

unsigned __int64 GameScript_BindTESFurnitureToScript_mem_Furniture_GetAssociatedForm_Furniture_GetAssociatedForm(void*, void*, const Record* self)
{
    return self->value;
}

// @f4 0x1413f05d0  bsscript/bsscripttypetraitsobject.inl:21

struct NiRefObject {
    virtual ~NiRefObject();
    volatile long refCount;  // 08
};

struct NiObjectNET : NiRefObject {
    BSFixedString name;  // 10
};

struct OwnerData {
    void* unk00;          // 00
    NiObjectNET* object;  // 08
};

struct Owner {
    OwnerData* data;  // 00
};

struct Container {
    virtual void Unk00();
    virtual bool IsValidIndex(uint32_t index, void* item);  // 08
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* GetEnd();                       // 30
    virtual void* Find(void* key, void* value);   // 38
};

struct Registry {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual bool Lookup(BSFixedString* name, uint32_t* index);  // 60
};

struct RegistryEx : Registry {
    virtual void Unk68(); virtual void Unk70(); virtual void Unk78(); virtual void Unk80();
    virtual void Unk88(); virtual void Unk90(); virtual void Unk98(); virtual void UnkA0();
    virtual void UnkA8(); virtual void UnkB0(); virtual void UnkB8(); virtual void UnkC0();
    virtual void UnkC8(); virtual void UnkD0(); virtual void UnkD8(); virtual void UnkE0();
    virtual void UnkE8(); virtual void UnkF0(); virtual void UnkF8(); virtual void Unk100();
    virtual void Unk108(); virtual void Unk110(); virtual void Unk118(); virtual void Unk120();
    virtual void Unk128(); virtual void Unk130(); virtual void Unk138(); virtual void Unk140();
    virtual void Unk148(); virtual void Unk150(); virtual void Unk158(); virtual void Unk160();
    virtual void Unk168(); virtual void Unk170(); virtual void Unk178(); virtual void Unk180();
    virtual void Unk188(); virtual void Unk190(); virtual void Unk198(); virtual void Unk1A0();
    virtual void* GetManager();  // 1A8
};

void BSScript_ObjectBindPolicy_BindObject(void* manager, Owner* owner, void* item);

void BSScript_Internal_BindCObject_TESForm_BGSTESFurnitureBindings(Owner* owner, void* key, Container* container, RegistryEx* registry)
{
    uint32_t index = 0;
    NiObjectNET* object = 0;
    if (owner->data->object) {
        object = owner->data->object;
        _InterlockedIncrement(&object->refCount);
    }
    if (registry->Lookup(&object->name, &index)) {
        void* item = container->Find(0, key);
        if (container->IsValidIndex(index, item) || item == container->GetEnd()) {
            BSScript_ObjectBindPolicy_BindObject(registry->GetManager(), owner, item);
        }
    }
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
}

// @f4 0x1413f0790
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESFurniture_TESForm_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x1413f0890  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESFurniture_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x2a)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x2au, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x2au, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESFurniture_ExtractFromVariable

// @f4 0x1413f0950  bsscript/bsscriptnativefunctionimpl.inl:160
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESFurniture_TESForm_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}

// @f4 0x1413f0960  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_TESFurniture_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_TESFurniture_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413f0970  bsscript/bsscriptnativefunctionimpl.inl:149
class TESForm;
class TESFurniture;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_TESFurniture(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESFurniture, TESForm*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESFurniture(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESFurniture, TESForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript

// @f4 0x1413f09d0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESFurniture_TypeMatches {
struct Variable;
struct Object;
struct TypeInfo;

int BSScript_TypeInfo_GetRawType(const Variable* value);
Object** BSScript_Variable_AsObjectReference(Variable* value);
TypeInfo* BSScript_Object_GetHandle(Object* object);

struct IObjectHandlePolicy
{
    virtual ~IObjectHandlePolicy();
    virtual bool IsType(uint32_t typeId, TypeInfo* info);
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// True when the value holds an object (raw type 1).
inline bool IsObject(const Variable* value)
{
    bool result = false;
    if (&value)
        result = BSScript_TypeInfo_GetRawType(value) == 1;
    return result;
}

// True when the value holds a non-null object whose type the registry
// accepts as type 0x2a.
bool BSScript_TypeTraits_TESFurniture_TypeMatches(Variable* akVar)
{
    if (IsObject(akVar))
    {
        Object* object = *BSScript_Variable_AsObjectReference(akVar);
        if (object && BSScript_Object_pHandlePolicy->IsType(0x2a, BSScript_Object_GetHandle(object)))
            return true;
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESFurniture_TypeMatches

// @f4 0x142ada930  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESFurnitureBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSTESFurnitureBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESFurnitureBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESFurnitureBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESFurnitureBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESFurnitureBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESFurnitureBindings

// @f4 0x142ada960  bsscript/bsscriptconstants.h:42
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESFurnitureBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESFurnitureBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESFurnitureBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESFurnitureBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESFurnitureBindings);
}

// @f4 0x142ada990  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESFurnitureBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSTESFurnitureBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSTESFurnitureBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESFurnitureBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESFurnitureBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESFurnitureBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESFurnitureBindings

// @f4 0x142ada9c0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESFurnitureBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSTESFurnitureBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSTESFurnitureBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESFurnitureBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESFurnitureBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESFurnitureBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESFurnitureBindings

// @f4 0x142ada9f0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFurnitureBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESFurnitureBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFurnitureBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFurnitureBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESFurnitureBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFurnitureBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFurnitureBindings

// @f4 0x142bfa090
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESFurnitureBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESFurnitureBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESFurnitureBindings); }

// @f4 0x142bfa0a0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESFurnitureBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESFurnitureBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESFurnitureBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESFurnitureBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESFurnitureBindings

// @f4 0x142bfa0b0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESFurnitureBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESFurnitureBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESFurnitureBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESFurnitureBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESFurnitureBindings

// @f4 0x142bfa0c0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESFurnitureBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESFurnitureBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESFurnitureBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESFurnitureBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESFurnitureBindings

// @f4 0x142bfa0d0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESFurnitureBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFurnitureBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESFurnitureBindings); }
