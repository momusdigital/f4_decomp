// Functions of game/script/bindings/BGSTESObjectWEAPBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <cstdint>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "shared/BSScriptStackFrame.h"
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/HandlePolicy.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/ScriptObjectRef.h"
#include "shared/Sink.h"
#include "BSFixedString.h"

// @f4 0x1414467f0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSTESObjectWEAPBindings_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x141446810  bsmain/BSModelDB.h:365
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool BGSTESObjectWEAPBindings_lambda_3763db3e_operator_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}

// @f4 0x141446850  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSTESObjectWEAPBindings_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x141446860  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTESObjectWEAPBindings_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSTESObjectWEAPBindings_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSTESObjectWEAPBindings_lambda_3917b636_operator_call

// @f4 0x1414468b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESObjectWEAPBindings_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTESObjectWEAPBindings_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSTESObjectWEAPBindings_lambda_4b841932_operator_call

// @f4 0x141446a70  game/script/bindings/BGSTESObjectWEAPBindings.cpp:53
struct Record
{
    unsigned char unknown[0x200];
    unsigned __int64 value;
};

unsigned __int64 GameScript_mem_Weapon_GetAmmo(void*, void*, const Record* self)
{
    return self->value;
}

// @f4 0x141446a80  game/script/bindings/BGSTESObjectWEAPBindings.cpp:63
struct Holder {
    Sink* sink;
};

// Reports entry 43 as "Weapon".  src: STRING "Weapon"
void GameScript_BindTESObjectWEAPTypeToScript(Holder* holder)
{
    holder->sink->Report(43, "Weapon");
}

// @f4 0x141446c70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTESObjectWEAPBindings_lambda_dd5dc028_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSTESObjectWEAPBindings_lambda_dd5dc028_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSTESObjectWEAPBindings_lambda_dd5dc028_operator_call

// @f4 0x141446cf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTESObjectWEAPBindings_lambda_ba59cb37_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSTESObjectWEAPBindings_lambda_ba59cb37_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSTESObjectWEAPBindings_lambda_ba59cb37_operator_call

// @f4 0x141446d80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESObjectWEAPBindings_lambda_8bd7a934_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSTESObjectWEAPBindings_lambda_8bd7a934_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSTESObjectWEAPBindings_lambda_8bd7a934_operator_call

// @f4 0x141446dd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESObjectWEAPBindings_lambda_8bd7a934_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTESObjectWEAPBindings_lambda_8bd7a934_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSTESObjectWEAPBindings_lambda_8bd7a934_helper_func_cdecl

// @f4 0x141446e50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESObjectWEAPBindings_lambda_1c55dcef_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSTESObjectWEAPBindings_lambda_1c55dcef_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTESObjectWEAPBindings_lambda_1c55dcef_operator_call

// @f4 0x141446e70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESObjectWEAPBindings_lambda_1c55dcef_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BGSTESObjectWEAPBindings_lambda_1c55dcef_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTESObjectWEAPBindings_lambda_1c55dcef_helper_func_cdecl

// @f4 0x141446ea0  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESAmmo {

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void CreateStruct();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void BindNativeMethod();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void ForEachBoundObject();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Unk128();
    virtual void Unk130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Unk168();
    virtual void Unk170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_TESAmmo(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x2c: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_TESAmmo(const void* form, IVirtualMachine* arVM)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (arVM->GetScriptObjectType(0x2c, typeInfo))
                source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer pnewObj;
        pnewObj.pointer = NULL;
        uint64_t handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0x2c, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!arVM->FindBoundObject(handle, className, false, pnewObj, false)
            && arVM->CreateObject(typeInfo->name, pnewObj) && pnewObj.pointer)
        {
            BSScript_Internal_BindCObject_TESAmmo(&pnewObj, form, arVM->GetObjectHandlePolicy(), arVM);
        }

        if (pnewObj.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &pnewObj);
        }
        pnewObj.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESAmmo

// @f4 0x1414470d0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESAmmo {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;   // +0x08
    int pad0c;
    void* sName;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    ObjectTypeInfo* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct IObjectHandlePolicy {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct IVirtualMachine {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_TESAmmo(PayloadLink** self, void* akCObj, IObjectHandlePolicy* akHandlePolicy,
                   IVirtualMachine* arVM)
{
    int id = 0;
    ObjectTypeInfo* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (arVM->vm12(&held->sName, &id)) {
        void* handle = akHandlePolicy->vm07(0x2c, akCObj);
        if (akHandlePolicy->vm01(id, handle) || handle == akHandlePolicy->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESAmmo

// @f4 0x141447430
namespace ns_BSScript_NativeFunction0_TESObjectWEAP_TESAmmo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESObjectWEAP_TESAmmo_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_TESObjectWEAP_TESAmmo_scalar_deleting_dtor

// @f4 0x141447490
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectWEAP {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct ScriptObject
{
    void BSScript_NF_util_NativeFunctionBase_dtor();
    ScriptObject* BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectWEAP(uint32_t deleteFlags);
};

ScriptObject* ScriptObject::BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectWEAP(uint32_t deleteFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor();
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectWEAP

// @f4 0x141447590  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectWEAP {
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

Item* BSScript_TypeTraits_TESObjectWEAP_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectWEAP(ItemSource* arSelf, ItemCallback apStub, void* p1, void* p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectWEAP_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectWEAP

// @f4 0x141447690  bsscript/bsscripttypetraitsobject.inl:349
namespace ns_BSScript_TypeTraits_TESAmmo_CreateVarFromValue {
void BSScript_Internal_CreateVarFromValue_TESAmmo(void* apThis);

void* BSScript_TypeTraits_TESAmmo_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESAmmo(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_TESAmmo_CreateVarFromValue

// @f4 0x1414476b0  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESAmmo_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x2c)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x2cu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x2cu, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESAmmo_ExtractFromVariable

// @f4 0x141447770  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESObjectWEAP_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x2b)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x2bu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x2bu, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectWEAP_ExtractFromVariable

// @f4 0x141447830  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_TESAmmo_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_TESAmmo_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_TESAmmo_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_TESAmmo_GetFromStackFrame

// @f4 0x141447870  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectWEAP_TESAmmo_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESObjectWEAP_TESAmmo_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectWEAP_TESAmmo_HasStub

// @f4 0x141447880  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_TESObjectWEAP {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_TESObjectWEAP(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_TESObjectWEAP

// @f4 0x141447890  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_TESObjectWEAP_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_TESObjectWEAP_IsValid()
{
    return vtable != 0;
}

// @f4 0x1414478a0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectWEAP_TESAmmo_MarshallAndDispatch {
class TESAmmo;
class TESObjectWEAP;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectWEAP(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectWEAP, TESAmmo*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectWEAP(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESObjectWEAP, TESAmmo*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESObjectWEAP_TESAmmo_MarshallAndDispatch

// @f4 0x141447900  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectWEAP {
class TESAmmo;
class TESObjectREFR;
class TESObjectWEAP;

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
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESAmmo* BSScript_TypeTraits_TESAmmo_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectWEAP(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, TESAmmo* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction2<TESObjectWEAP, void, TESObjectREFR*, TESAmmo*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    TESObjectREFR* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    TESAmmo* arg2 = 1 < arStackFrame.size ? BSScript_TypeTraits_TESAmmo_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESObjectWEAP(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectWEAP

// @f4 0x1414479e0  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_TESAmmo_QTypeInfo_BGSTESObjectWEAPBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESAmmo_QTypeInfo_BGSTESObjectWEAPBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 44, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_TESAmmo_QTypeInfo_BGSTESObjectWEAPBindings

// @f4 0x141447a60  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_TESAmmo_QTypeInfo_BGSTESObjectWEAPBindings_2 {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESAmmo_QTypeInfo_BGSTESObjectWEAPBindings_2(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 44, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_TESAmmo_QTypeInfo_BGSTESObjectWEAPBindings_2

// @f4 0x141447ae0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESAmmo_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x2c, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESAmmo_TypeMatches

// @f4 0x141447b40  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESObjectWEAP_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x2b, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectWEAP_TypeMatches

// @f4 0x142adc5a0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSTESObjectWEAPBindings {
extern float DEG_1_BGSTESObjectWEAPBindings;
extern float DEG_15_BGSTESObjectWEAPBindings;

// Derives one global setting from another at startup.
void init_DEG_15_BGSTESObjectWEAPBindings()
{
    DEG_15_BGSTESObjectWEAPBindings = DEG_1_BGSTESObjectWEAPBindings * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSTESObjectWEAPBindings

// @f4 0x142adc5c0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSTESObjectWEAPBindings {
extern float DEG_TO_RAD_BGSTESObjectWEAPBindings;
extern float DEG_1_BGSTESObjectWEAPBindings;

void init_DEG_1_BGSTESObjectWEAPBindings()
{
    DEG_1_BGSTESObjectWEAPBindings = DEG_TO_RAD_BGSTESObjectWEAPBindings;
}
}   // namespace ns_init_DEG_1_BGSTESObjectWEAPBindings

// @f4 0x142adc5e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSTESObjectWEAPBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSTESObjectWEAPBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSTESObjectWEAPBindings, 0);
}

// @f4 0x142adc5f0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSTESObjectWEAPBindings {
extern float fHk2BSScaleSC_BGSTESObjectWEAPBindings;
extern float fBS2HkScaleSC_BGSTESObjectWEAPBindings;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSTESObjectWEAPBindings()
{
    fBS2HkScaleSC_BGSTESObjectWEAPBindings = 1.0f / fHk2BSScaleSC_BGSTESObjectWEAPBindings;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSTESObjectWEAPBindings

// @f4 0x142adc610  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTESObjectWEAPBindings {
extern float DEG_15_BGSTESObjectWEAPBindings;
extern float fMaxAngleToConsiderForwardC_BGSTESObjectWEAPBindings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTESObjectWEAPBindings()
{
    fMaxAngleToConsiderForwardC_BGSTESObjectWEAPBindings = DEG_15_BGSTESObjectWEAPBindings;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTESObjectWEAPBindings

// @f4 0x142adc630  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSTESObjectWEAPBindings {
extern float DEG_1_BGSTESObjectWEAPBindings;
extern float fSmallAngleS_BGSTESObjectWEAPBindings;

void init_Movement_Constants_fSmallAngleS_BGSTESObjectWEAPBindings()
{
    fSmallAngleS_BGSTESObjectWEAPBindings = DEG_1_BGSTESObjectWEAPBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSTESObjectWEAPBindings

// @f4 0x142adc650  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTESObjectWEAPBindings {
extern float DEG_1_BGSTESObjectWEAPBindings;
extern float fSmallAngleSpeedS_BGSTESObjectWEAPBindings;

void init_Movement_Constants_fSmallAngleSpeedS_BGSTESObjectWEAPBindings()
{
    fSmallAngleSpeedS_BGSTESObjectWEAPBindings = DEG_1_BGSTESObjectWEAPBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTESObjectWEAPBindings

// @f4 0x142adc670  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectWEAPBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESObjectWEAPBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectWEAPBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectWEAPBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESObjectWEAPBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectWEAPBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectWEAPBindings

// @f4 0x142adc6a0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectWEAPBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESObjectWEAPBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectWEAPBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectWEAPBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESObjectWEAPBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectWEAPBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectWEAPBindings

// @f4 0x142adc6d0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectWEAPBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESObjectWEAPBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectWEAPBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESObjectWEAPBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESObjectWEAPBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectWEAPBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectWEAPBindings

// @f4 0x142adc700  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectWEAPBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESObjectWEAPBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectWEAPBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESObjectWEAPBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESObjectWEAPBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectWEAPBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectWEAPBindings

// @f4 0x142adc730  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectWEAPBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESObjectWEAPBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectWEAPBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectWEAPBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESObjectWEAPBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectWEAPBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectWEAPBindings

// @f4 0x142adc760  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSTESObjectWEAPBindings {
extern float fBS2HkScaleSC_BGSTESObjectWEAPBindings;
extern float vBS2HkScaleSC_BGSTESObjectWEAPBindings;
extern float vBS2HkScaleSC_m128_f32_1_BGSTESObjectWEAPBindings;
extern float vBS2HkScaleSC_m128_f32_2_BGSTESObjectWEAPBindings;

void init_bhkConvert_vBS2HkScaleSC_BGSTESObjectWEAPBindings()
{
	vBS2HkScaleSC_BGSTESObjectWEAPBindings = fBS2HkScaleSC_BGSTESObjectWEAPBindings;
	vBS2HkScaleSC_m128_f32_1_BGSTESObjectWEAPBindings = fBS2HkScaleSC_BGSTESObjectWEAPBindings;
	vBS2HkScaleSC_m128_f32_2_BGSTESObjectWEAPBindings = fBS2HkScaleSC_BGSTESObjectWEAPBindings;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSTESObjectWEAPBindings

// @f4 0x142adc790  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSTESObjectWEAPBindings {
extern float fHk2BSScaleSC_BGSTESObjectWEAPBindings;
extern float vHk2BSScaleSC_BGSTESObjectWEAPBindings;
extern float vHk2BSScaleSC_m128_f32_1_BGSTESObjectWEAPBindings;
extern float vHk2BSScaleSC_m128_f32_2_BGSTESObjectWEAPBindings;

void init_bhkConvert_vHk2BSScaleSC_BGSTESObjectWEAPBindings()
{
	vHk2BSScaleSC_BGSTESObjectWEAPBindings = fHk2BSScaleSC_BGSTESObjectWEAPBindings;
	vHk2BSScaleSC_m128_f32_1_BGSTESObjectWEAPBindings = fHk2BSScaleSC_BGSTESObjectWEAPBindings;
	vHk2BSScaleSC_m128_f32_2_BGSTESObjectWEAPBindings = fHk2BSScaleSC_BGSTESObjectWEAPBindings;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSTESObjectWEAPBindings

// @f4 0x142bfad50
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bfade0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectWEAPBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESObjectWEAPBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectWEAPBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESObjectWEAPBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectWEAPBindings

// @f4 0x142bfadf0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectWEAPBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESObjectWEAPBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectWEAPBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESObjectWEAPBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectWEAPBindings

// @f4 0x142bfae00
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectWEAPBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESObjectWEAPBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectWEAPBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESObjectWEAPBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectWEAPBindings

// @f4 0x142bfae10
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESObjectWEAPBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectWEAPBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESObjectWEAPBindings); }

// @f4 0x142bfae20
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectWEAPBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESObjectWEAPBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectWEAPBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESObjectWEAPBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectWEAPBindings
