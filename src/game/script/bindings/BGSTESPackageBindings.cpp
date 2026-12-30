// Functions of game/script/bindings/BGSTESPackageBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <cstdint>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "shared/Collector.h"
#include "shared/EntryFilter.h"
#include "shared/EntryManager.h"
#include "shared/FixedString.h"
#include "shared/HandlePolicy.h"
#include "shared/ScriptObjectRef.h"
#include "shared/Sink.h"
#include "shared/Form.h"
#include "types/TESPackage.h"
#include "types/TESCustomPackageData.h"
#include "enums/BSContainer.h"

// @f4 0x141447bc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTESPackageBindings_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSTESPackageBindings_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSTESPackageBindings_lambda_3917b636_operator_call

// @f4 0x141447c10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESPackageBindings_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSTESPackageBindings_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSTESPackageBindings_lambda_4b841932_operator_call

// @f4 0x141447c70  game/ai/AIProcess.h:1380
namespace ns_BGSTESPackageBindings_lambda_d0d92363_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSTESPackageBindings_lambda_d0d92363_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSTESPackageBindings_lambda_d0d92363_operator_call

// @f4 0x141447ca0  game/ai/AIProcess.h:1395
namespace ns_BGSTESPackageBindings_lambda_2e5344d4_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSTESPackageBindings_lambda_2e5344d4_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSTESPackageBindings_lambda_2e5344d4_operator_call

// @f4 0x141447cc0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSTESPackageBindings_lambda_6446c955_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x141447cf0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSTESPackageBindings_lambda_6446c955_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x141447d20  game/script/bindings/BGSTESPackageBindings.cpp:27
// src: reasoned layout: the looked-up record keeps a pointer at +0x30

TESCustomPackageData* TESPackage_GetCustomPackageData(void* key);

// src: reasoned; looks up the third argument and returns the record's +0x30 pointer, or null. Name unknown.
void* GameScript_mem_Package_GetTemplate(void* unused0, void* unused1, void* key)
{
    TESCustomPackageData* record = TESPackage_GetCustomPackageData(key);
    return record ? record->pTemplateParent : 0;
}

// @f4 0x141447d50  game/script/bindings/BGSTESPackageBindings.cpp:41
struct Holder {
    Sink* sink;
};

// Reports entry 82 as "Package".  src: STRING "Package"
void GameScript_BindTESPackageTypeToScript(Holder* holder)
{
    holder->sink->Report(82, "Package");
}

// @f4 0x141447f40  game/script/bindings/BGSTESPackageBindings.cpp:50
struct Record
{
    unsigned char unknown[0x70];
    unsigned __int64 value;
};

unsigned __int64 GameScript_BindTESPackageToScript_mem_Package_GetOwningQuest_Package_GetOwningQuest(void*, void*, const Record* self)
{
    return self->value;
}

// @f4 0x1414483f0  game/ai/AIProcess.h:1441
namespace ns_BGSTESPackageBindings_lambda_e533509d_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int BGSTESPackageBindings_lambda_e533509d_operator_call(const EntryFilter* self, const void* const* arEquippedItem)
{
    const void* incoming = *arEquippedItem;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSTESPackageBindings_lambda_e533509d_operator_call

// @f4 0x141448430  game/ai/AIProcess.h:1453
namespace ns_BGSTESPackageBindings_lambda_76b393aa_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSTESPackageBindings_lambda_76b393aa_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSTESPackageBindings_lambda_76b393aa_operator_call

// @f4 0x141448520  bsscript/bsscripttypetraitsobject.inl:21
struct RefCounted
{
    virtual ~RefCounted();
    long refCount;
    uint32_t pad0C;
    uint64_t key10;
};

struct RefHolder
{
    uint64_t unk00;
    RefCounted* object;
};

struct Owner
{
    RefHolder* holder;
};

class Source
{
public:
    virtual void Unk00();
    virtual bool IsValid(uint32_t id, void* entry);
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* GetDefault();
    virtual void* Lookup(uint32_t type, void* key);
};

class Context
{
public:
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
    virtual bool Resolve(uint64_t* key, uint32_t* id);
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void* GetTarget();
};

void BSScript_ObjectBindPolicy_BindObject(void* target, Owner* owner, void* entry);

void BSScript_Internal_BindCObject_TESPackage_BGSTESPackageBindings(Owner* owner, void* key, Source* source, Context* context)
{
    uint32_t id = 0;
    RefCounted* object = 0;
    if (owner->holder->object)
    {
        object = owner->holder->object;
        _InterlockedIncrement(&object->refCount);
    }

    if (context->Resolve(&object->key10, &id))
    {
        void* entry = source->Lookup(0x52, key);
        if (source->IsValid(id, entry) || entry == source->GetDefault())
            BSScript_ObjectBindPolicy_BindObject(context->GetTarget(), owner, entry);
    }

    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
}

// @f4 0x141448610  game/ai/AIProcess.h:1441
namespace ns_BGSTESPackageBindings_lambda_fcadbb6b_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t BGSTESPackageBindings_lambda_fcadbb6b_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_BGSTESPackageBindings_lambda_fcadbb6b_operator_call

// @f4 0x141448820
namespace ns_BSScript_NativeFunction0_TESPackage_TESQuest_scalar_deleting_dtor {
struct MemoryManager;
struct NativePackageFunction;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);
void BSScript_NF_util_NativeFunctionBase_dtor(NativePackageFunction* function);

struct NativePackageFunction
{
    NativePackageFunction* BSScript_NativeFunction0_TESPackage_TESQuest_scalar_deleting_dtor(uint32_t deleteFlags);
};

NativePackageFunction* NativePackageFunction::BSScript_NativeFunction0_TESPackage_TESQuest_scalar_deleting_dtor(uint32_t deleteFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSScript_NativeFunction0_TESPackage_TESQuest_scalar_deleting_dtor

// @f4 0x141448880
namespace ns_BSScript_NativeFunction0_TESPackage_TESPackage_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESPackage_TESPackage_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_TESPackage_TESPackage_scalar_deleting_dtor

// @f4 0x141448a20  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESPackage_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x52)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x52u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x52u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESPackage_ExtractFromVariable

// @f4 0x141448ae0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESPackage_TESQuest_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESPackage_TESQuest_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESPackage_TESQuest_HasStub

// @f4 0x141448af0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESPackage_TESPackage_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESPackage_TESPackage_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESPackage_TESPackage_HasStub

// @f4 0x141448b00  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_TESPackage_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_TESPackage_IsValid()
{
    return vtable != 0;
}

// @f4 0x141448b10  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESPackage_TESQuest_MarshallAndDispatch {
class TESPackage;
class TESQuest;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_TESPackage_TESQuest(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESPackage, TESQuest*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESPackage_TESQuest(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESPackage, TESQuest*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESPackage_TESQuest_MarshallAndDispatch

// @f4 0x141448b70  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESPackage_TESPackage_MarshallAndDispatch {
class TESPackage;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_TESPackage_0(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESPackage, const TESPackage*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESPackage_0(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESPackage, const TESPackage*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESPackage_TESPackage_MarshallAndDispatch

// @f4 0x141448bd0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESPackage_TypeMatches {
struct ScriptVariable;
struct ScriptObject;

struct IObjectHandlePolicy
{
    virtual ~IObjectHandlePolicy();
    virtual bool IsType(uint32_t formType, uint64_t handle);
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

uint32_t BSScript_TypeInfo_GetRawType(const ScriptVariable* value);
ScriptObject* const* BSScript_Variable_AsObjectReference(const ScriptVariable* value);
uint64_t BSScript_Object_GetHandle(const ScriptObject* object);

inline bool IsScriptObject(const ScriptVariable* value)
{
    return BSScript_TypeInfo_GetRawType(value) == 1 ? true : false;
}

bool BSScript_TypeTraits_TESPackage_TypeMatches(const ScriptVariable* akVar)
{
    const bool isObject = IsScriptObject(akVar);
    if (isObject)
    {
        ScriptObject* object = *BSScript_Variable_AsObjectReference(akVar);
        if (object && BSScript_Object_pHandlePolicy->IsType(0x52, BSScript_Object_GetHandle(object)))
        {
            return true;
        }
        return false;
    }
    return isObject;
}
}   // namespace ns_BSScript_TypeTraits_TESPackage_TypeMatches

// @f4 0x142adc7c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTESPackageBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTESPackageBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTESPackageBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTESPackageBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTESPackageBindings

// @f4 0x142adc7d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTESPackageBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTESPackageBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTESPackageBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTESPackageBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTESPackageBindings

// @f4 0x142adc7e0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSTESPackageBindings {
extern float DEG_1_BGSTESPackageBindings;
extern float DEG_15_BGSTESPackageBindings;

// Derives one global setting from another at startup.
void init_DEG_15_BGSTESPackageBindings()
{
    DEG_15_BGSTESPackageBindings = DEG_1_BGSTESPackageBindings * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSTESPackageBindings

// @f4 0x142adc800  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSTESPackageBindings {
extern float DEG_TO_RAD_BGSTESPackageBindings;
extern float DEG_1_BGSTESPackageBindings;

void init_DEG_1_BGSTESPackageBindings()
{
    DEG_1_BGSTESPackageBindings = DEG_TO_RAD_BGSTESPackageBindings;
}
}   // namespace ns_init_DEG_1_BGSTESPackageBindings

// @f4 0x142adc820  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTESPackageBindings {
extern float DEG_15_BGSTESPackageBindings;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTESPackageBindings;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTESPackageBindings()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTESPackageBindings = DEG_15_BGSTESPackageBindings;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTESPackageBindings

// @f4 0x142adc840  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESPackageBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESPackageBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESPackageBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESPackageBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESPackageBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESPackageBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESPackageBindings

// @f4 0x142adc870  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESPackageBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESPackageBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESPackageBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESPackageBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESPackageBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESPackageBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESPackageBindings

// @f4 0x142adc8a0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESPackageBindings {
extern FixedString sSelfVarNameC_BGSTESPackageBindings;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_BSScript_Constants_sSelfVarNameC_BGSTESPackageBindings();

// Dynamic initializer: interns "self" and registers its release at exit.
void init_BSScript_Constants_sSelfVarNameC_BGSTESPackageBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESPackageBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESPackageBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESPackageBindings

// @f4 0x142adc8d0  bsscript/bsscriptconstants.h:44
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESPackageBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESPackageBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESPackageBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESPackageBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESPackageBindings);
}

// @f4 0x142adc900  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESPackageBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESPackageBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESPackageBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESPackageBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESPackageBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESPackageBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESPackageBindings

// @f4 0x142bfae30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTESPackageBindings {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTESPackageBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTESPackageBindings

// @f4 0x142bfae40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTESPackageBindings {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTESPackageBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTESPackageBindings

// @f4 0x142bfae50
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESPackageBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESPackageBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESPackageBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESPackageBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESPackageBindings

// @f4 0x142bfae60
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESPackageBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESPackageBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESPackageBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESPackageBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESPackageBindings

// @f4 0x142bfae70
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESPackageBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESPackageBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESPackageBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESPackageBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESPackageBindings

// @f4 0x142bfae80
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESPackageBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESPackageBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESPackageBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESPackageBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESPackageBindings

// @f4 0x142bfae90
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESPackageBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESPackageBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESPackageBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESPackageBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESPackageBindings
