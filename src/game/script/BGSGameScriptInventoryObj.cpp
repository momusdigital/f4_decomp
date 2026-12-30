// Functions of game/script/BGSGameScriptInventoryObj in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSFixedString.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "TESObjectREFR.h"
#include "shared/HandlePolicy.h"
#include "shared/FixedString.h"

// @f4 0x1412c64a0  game/script/BGSGameScriptInventoryObj.cpp:20
namespace ns_GameScript_FormOrInventoryObj_ctor_BGSGameScriptInventoryObj {
struct FormOrInventoryObj
{
	unsigned __int64 pFormOrContainer;
	unsigned short usUniqueID;
};


FormOrInventoryObj* GameScript_FormOrInventoryObj_ctor_BGSGameScriptInventoryObj(FormOrInventoryObj* apThis)
{
	apThis->pFormOrContainer = 0;
	apThis->usUniqueID = 0;
	return apThis;
}
}   // namespace ns_GameScript_FormOrInventoryObj_ctor_BGSGameScriptInventoryObj

// @f4 0x1412c64c0  game/script/BGSGameScriptInventoryObj.cpp:29
namespace ns_GameScript_FormOrInventoryObj_ctor_uint64 {
uint64_t GameScript_HandlePolicy_GetInventoryObjOrFormFromHandle(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_GameVM;

uint64_t GameScript_FormOrInventoryObj_ctor_uint64(uint64_t self, uint64_t ahObj)
{
    uint64_t outputValue1;
    *reinterpret_cast<uint64_t*>(self) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>(self + 0x8) = static_cast<uint16_t>(0);
    const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_GameVM;
    outputValue1 = static_cast<uint64_t>(0);
    GameScript_HandlePolicy_GetInventoryObjOrFormFromHandle((value3 + 0x1e0), ahObj, reinterpret_cast<uintptr_t>(&outputValue1), self + 0x8, self);
    const uint64_t value6 = outputValue1;
    if (value6 == 0) {
        return self;
    }
    *reinterpret_cast<uint64_t*>(self) = value6;
    return self;
}
}   // namespace ns_GameScript_FormOrInventoryObj_ctor_uint64

// @f4 0x1412c6520  game/script/BGSGameScriptInventoryObj.cpp:40
struct Obj {
    void* m_value;
    unsigned short m_type;
};

void* GameScript_FormOrInventoryObj_GetForm(Obj* self) { return self->m_type == 0 ? self->m_value : 0; }

// @f4 0x1412c6540  game/script/BGSGameScriptInventoryObj.cpp:48
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void* GameScript_FormOrInventoryObj_GetContainer(char* self)
{
    uint16_t value1 = *reinterpret_cast<uint16_t*>((self + 0x8));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(self);
        char* value3 = *reinterpret_cast<char**>(value2);
        return (*reinterpret_cast<void* (***)(char*)>(value2))[51](value2);
    }
    return 0;
}

// @f4 0x1412c6560  game/script/BGSGameScriptInventoryObj.cpp:56
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
};

unsigned int GameScript_FormOrInventoryObj_GetUniqueID(UnkObject* self) {
    return self->unk08;
}

// @f4 0x1412c6570  game/script/BGSGameScriptInventoryObj.cpp:65
struct RefrOrInventoryObj
{
	unsigned __int64 pRef;
	unsigned __int64 pContainer;
	unsigned short usUniqueID;
};


RefrOrInventoryObj* GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(RefrOrInventoryObj* apThis)
{
	apThis->pRef = 0;
	apThis->pContainer = 0;
	apThis->usUniqueID = 0;
	return apThis;
}

// @f4 0x1412c6590  game/script/BGSGameScriptInventoryObj.cpp:75
namespace ns_GameScript_RefrOrInventoryObj_ctor_uint64 {

// What a script object handle refers to: the reference (may be null), its owner and a unique id.  src: modding community (F4SE VMRefHandle)
struct VMRefHandle {
    TESObjectREFR* refr;
    TESObjectREFR* owner;
    uint16_t uniqueId;
};

// The game's script machine: its handle policy object at 0x1e0.  src: modding community (F4SE GameVM)
class GameVM {
public:
    char unk000[0x1e0];
    HandlePolicy handlePolicy;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

void GameScript_HandlePolicy_GetInventoryObjFromHandle(HandlePolicy* policy, uint64_t handle, TESObjectREFR** owner, uint16_t* uniqueId, TESObjectREFR** refr);

// Resolves a script object handle into the reference it stands for (all empty when it resolves to nothing).  src: modding community (F4SE 0.6.23)
VMRefHandle* GetRefFromHandle(VMRefHandle* ref, uint64_t ahObj)
{
    ref->refr = 0;
    ref->owner = 0;
    ref->uniqueId = 0;
    GameScript_HandlePolicy_GetInventoryObjFromHandle(&BSTSingletonSDMBase_pinstanceS_GameVM->handlePolicy, ahObj, &ref->owner, &ref->uniqueId, &ref->refr);
    return ref;
}
}   // namespace ns_GameScript_RefrOrInventoryObj_ctor_uint64

// @f4 0x1412c6d20  game/script/BGSGameScriptInventoryObj.cpp:212
namespace ns_GameScript_IsInContainer_FormOrInventoryObj {
struct FormOrInventoryObj;
class TESForm;

struct FormOrInventoryObj
{
	TESForm* pFormOrContainer;
	unsigned short usUniqueID;
};

class TESForm
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange();
	virtual void RemoveChange();
	virtual void FindInFileFast();
	virtual void CheckSaveGame();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void InitLoadGame();
	virtual void FinishLoadGame();
	virtual void Revert();
	virtual void InitItemImpl();
	virtual void GetRevertFile();
	virtual void GetDescriptionOwnerFile();
	virtual void GetSavedFormType();
	virtual void GetFormDetailedString();
	virtual void GetKnown();
	virtual void GetRandomAnim();
	virtual void GetPlayable();
	virtual void IsHeadingMarker();
	virtual void IsHeadtrackMarker();
	virtual void GetDangerous();
	virtual void QHasCurrents();
	virtual void GetObstacle();
	virtual void QIsLODLandObject();
	virtual void GetOnLocalMap();
	virtual void GetMustUpdate();
	virtual void SetOnLocalMap();
	virtual void GetIgnoredBySandbox();
	virtual void SetDelete();
	virtual void SetAltered();
	virtual void SaveObjectBound();
	virtual void LoadObjectBound();
	virtual void SavePreviewTransform();
	virtual void LoadPreviewTransform();
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void V50();
	virtual unsigned __int64 V51();
};

unsigned char GameScript_IsInContainer_FormOrInventoryObj(FormOrInventoryObj* aValue)
{
	if (aValue->usUniqueID)
	{
	unsigned __int64 r0 = aValue->pFormOrContainer->V51();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	if (aValue->usUniqueID)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_GameScript_IsInContainer_FormOrInventoryObj

// @f4 0x1412c6d60  game/script/BGSGameScriptInventoryObj.cpp:220
// Reasoned: whether there is an object (0x08) and a nonzero count (0x10).
struct GameScript_IsInContainer_RefrOrInventoryObj_Object
{
    bool GameScript_IsInContainer_RefrOrInventoryObj() const;

    uint64_t unk00;
    void*    object; // 0x08
    uint16_t count;  // 0x10
};

bool GameScript_IsInContainer_RefrOrInventoryObj_Object::GameScript_IsInContainer_RefrOrInventoryObj() const
{
    if (object && count)
        return true;
    return false;
}

// @f4 0x1412c6d80  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSGameScriptInventoryObj_lambda_bd0e4167_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1412c6d90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptInventoryObj_lambda_bd0e4167_operator_call {
// The registry the visitor hands items to: a table at 0x200.

struct ItemRegistry
{
    uint8_t unk000[0x200];
    uint8_t table[0x10];  // 0x200
};

extern ItemRegistry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* item, uint32_t key);

// Visitor: registers a present item under its key; always returns false.
bool BGSGameScriptInventoryObj_lambda_bd0e4167_operator_call(const uint32_t* key, void* const* aHandle)
{
    if (*aHandle)
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, *aHandle, *key);
    return false;
}
}   // namespace ns_BGSGameScriptInventoryObj_lambda_bd0e4167_operator_call

// @f4 0x1412c6e10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptInventoryObj_lambda_5e4f498e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptInventoryObj_lambda_5e4f498e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptInventoryObj_lambda_5e4f498e_operator_call

// @f4 0x1412c70b0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESForm_BGSGameScriptInventoryObj {

struct NiRefObject {
    virtual ~NiRefObject();
    volatile long refCount;  // 08
};

struct NiObjectNET : NiRefObject {
    BSFixedString name;  // 10
};

struct Object {
    void* unk00;          // 00
    NiObjectNET* pType;  // 08
};

struct Owner {
    Object* data;  // 00
};

struct IObjectHandlePolicy {
    virtual void Unk00();
    virtual bool IsValidIndex(uint32_t index, void* item);  // 08
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* GetEnd();                       // 30
    virtual void* Find(void* key, void* value);   // 38
};

struct Registry {
    virtual void Unk00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual bool Lookup(BSFixedString* name, uint32_t* index);  // 60
};

struct IVirtualMachine : Registry {
    virtual void GetScriptObjectsWithATypeID(); virtual void GetParentNativeType(); virtual void TypeIsValid(); virtual void ReloadType();
    virtual void TasksToJobs(); virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes(); virtual void UnkB0(); virtual void UnkB8(); virtual void CreateStruct();
    virtual void UnkC8(); virtual void UnkD0(); virtual void BindNativeMethod(); virtual void UnkE0();
    virtual void UnkE8(); virtual void ForEachBoundObject(); virtual void FindBoundObject(); virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue(); virtual void GetPropertyValue();
    virtual void Unk128(); virtual void Unk130(); virtual void HandleImplementsEvent(); virtual void AddEventRelay();
    virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent(); virtual void DispatchStaticCall();
    virtual void Unk168(); virtual void Unk170(); virtual void DispatchUnboundMethodCall(); virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent(); virtual void GetErrorLogger(); virtual void Unk198(); virtual void Unk1A0();
    virtual void* GetManager();  // 1A8
};

void BSScript_ObjectBindPolicy_BindObject(void* manager, Owner* owner, void* item);

void BSScript_Internal_BindCObject_TESForm_BGSGameScriptInventoryObj(Owner* owner, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    uint32_t index = 0;
    NiObjectNET* object = 0;
    if (owner->data->pType) {
        object = owner->data->pType;
        _InterlockedIncrement(&object->refCount);
    }
    if (arVM->Lookup(&object->name, &index)) {
        void* item = akHandlePolicy->Find(0, akCObj);
        if (akHandlePolicy->IsValidIndex(index, item) || item == akHandlePolicy->GetEnd()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetManager(), owner, item);
        }
    }
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESForm_BGSGameScriptInventoryObj

// @f4 0x1412c73b0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryObj {
struct ObjectTypeInfo
{
    virtual void* destroy(uint32_t flags);
    uint32_t uiRefCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Object
{
    void* field_00;
    ObjectTypeInfo* pType;
};

struct Wrapper
{
    Object* node;
};

struct IObjectHandlePolicy
{
    virtual void slot_00();
    virtual bool HandleIsType(uint32_t value, void* item);
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* EmptyHandle();
    virtual void* GetHandleForObject(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct IVirtualMachine
{
    virtual void slot_00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool GetTypeIDForScriptObject(void* key, uint32_t* result);
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void CreateStruct();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void BindNativeMethod();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void slot_128();
    virtual void slot_130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void slot_168();
    virtual void slot_170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryObj(Wrapper* wrapper, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    ObjectTypeInfo* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->pType) {
        shared = wrapper->node->pType;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->uiRefCount));
    }
    if (arVM->GetTypeIDForScriptObject(&shared->field_10, &value)) {
        void* item = akHandlePolicy->GetHandleForObject(0x40, akCObj);
        if (akHandlePolicy->HandleIsType(value, item) || item == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->uiRefCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryObj

// @f4 0x1412c74a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptInventoryObj_lambda_a1d9fca8_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSGameScriptInventoryObj_lambda_a1d9fca8_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_BGSGameScriptInventoryObj_lambda_a1d9fca8_operator_call

// @f4 0x1412c74f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptInventoryObj_lambda_a1d9fca8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptInventoryObj_lambda_a1d9fca8_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptInventoryObj_lambda_a1d9fca8_helper_func_cdecl

// @f4 0x1412c7570  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptInventoryObj_lambda_e1a4e420_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameScriptInventoryObj_lambda_e1a4e420_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptInventoryObj_lambda_e1a4e420_operator_call

// @f4 0x1412c7590  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptInventoryObj_lambda_e1a4e420_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSGameScriptInventoryObj_lambda_e1a4e420_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSGameScriptInventoryObj_lambda_e1a4e420_helper_func_cdecl

// @f4 0x1412c75f0  bsscript/bsscripttypetraitsobject.inl:433
void BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptInventoryObj(void* apThis);

void* BSScript_TypeTraits_TESForm_CreateVarFromValue_BGSGameScriptInventoryObj(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptInventoryObj(apThis);
	return apThis;
}

// @f4 0x1412c7610  bsscript/bsscripttypetraitsobject.inl:433
void BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryObj(void* apThis);

void* BSScript_TypeTraits_TESObjectREFR_CreateVarFromValue_BGSGameScriptInventoryObj(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryObj(apThis);
	return apThis;
}

// @f4 0x1412c7650  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_TESForm_QTypeInfo_BGSGameScriptInventoryObj {
struct ObjectTypeInfo {
    virtual void* Delete(uint32_t flags);
    long uiRefCount;
};
struct IVirtualMachine {
    virtual void v0(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update(); virtual void UpdateTasklets();
    virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType(); virtual void v8();
    virtual bool Get(uint32_t i, ObjectTypeInfo** out);
};
extern uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, ObjectTypeInfo** in, uint32_t flag);

uint64_t* BSScript_TypeTraits_TESForm_QTypeInfo_BGSGameScriptInventoryObj(uint64_t* result, IVirtualMachine* src) {
    ObjectTypeInfo* ref = 0;
    uint64_t out;
    uint64_t tmp;
    uint64_t* pk;
    if (src->Get(0, &ref)) {
        pk = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&out, &ref, 0);
    } else {
        tmp = 0;
        *(uint32_t*)&tmp = 1;
        pk = &tmp;
    }
    *result = *pk;
    ObjectTypeInfo* r = ref;
    if (r && _InterlockedDecrement(&r->uiRefCount) == 0)
        r->Delete(1);
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESForm_QTypeInfo_BGSGameScriptInventoryObj

// @f4 0x1412c7750  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_TESForm_QTypeInfo_BGSGameScriptInventoryObj_2 {
// Script type information: a raw type code, or a complex type pointer with bit 0 marking an array.
class TypeInfo {
public:
    TypeInfo(uint32_t kind) : raw(0) { rawType = kind; }

    union {
        uint64_t raw;
        uint32_t rawType;
    };
};

class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();

    long uiRefCount;  // 08
};

struct ComplexTypePointer {
    ObjectTypeInfo* object;
};

TypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const ComplexTypePointer& type, bool isArray);

class IVirtualMachine {
public:
    virtual void Unk00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk08();
    virtual bool GetComplexType(uint32_t index, ComplexTypePointer& type);
};

// Builds the type information for the source's complex type, or the plain object type when it has none.
TypeInfo BSScript_TypeTraits_TESForm_QTypeInfo_BGSGameScriptInventoryObj_2(IVirtualMachine* arVM)
{
    ComplexTypePointer pobjType = {0};
    TypeInfo result = arVM->GetComplexType(0, pobjType) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(pobjType, false) : TypeInfo(1);
    ObjectTypeInfo* object = pobjType.object;
    if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
        delete object;
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESForm_QTypeInfo_BGSGameScriptInventoryObj_2

// @f4 0x1412c77d0  game/script/BGSGameScriptInventoryObj.h:126
namespace ns_BSScript_TypeTraits_GameScript_FormOrInventoryObj_QTypeInfo {
void BSScript_TypeTraits_TESForm_QTypeInfo_BGSGameScriptInventoryObj(void* apThis);

void* BSScript_TypeTraits_GameScript_FormOrInventoryObj_QTypeInfo(void* apThis)
{
	BSScript_TypeTraits_TESForm_QTypeInfo_BGSGameScriptInventoryObj(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_GameScript_FormOrInventoryObj_QTypeInfo

// @f4 0x1412c77f0  game/script/BGSGameScriptInventoryObj.h:194
namespace ns_BSScript_TypeTraits_GameScript_RefrOrInventoryObj_QTypeInfo {
struct Object;
void BSScript_TypeTraits_TESObjectREFR_QTypeInfo(Object* object);

// Runs the object's set-up function and returns the object.
Object* BSScript_TypeTraits_GameScript_RefrOrInventoryObj_QTypeInfo(Object* object)
{
    BSScript_TypeTraits_TESObjectREFR_QTypeInfo(object);
    return object;
}
}   // namespace ns_BSScript_TypeTraits_GameScript_RefrOrInventoryObj_QTypeInfo

// @f4 0x142ad1ce0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryObj {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryObj();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryObj()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryObj);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryObj

// @f4 0x142ad1cf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryObj {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryObj();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryObj()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryObj);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryObj

// @f4 0x142ad1d00  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSGameScriptInventoryObj[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptInventoryObj()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptInventoryObj, 0);
}

// @f4 0x142ad1d10  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptInventoryObj {
extern float fHk2BSScaleSC_BGSGameScriptInventoryObj;
extern float fBS2HkScaleSC_BGSGameScriptInventoryObj;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptInventoryObj()
{
    fBS2HkScaleSC_BGSGameScriptInventoryObj = 1.0f / fHk2BSScaleSC_BGSGameScriptInventoryObj;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptInventoryObj

// @f4 0x142ad1d30  bsscript/bsscriptconstants.h:46
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptInventoryObj;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryObj();
int atexit_atonexit(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryObj()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptInventoryObj, "ScriptObject");
    return atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryObj);
}

// @f4 0x142ad1d60  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryObj {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptInventoryObj[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryObj();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryObj()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptInventoryObj, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryObj);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryObj

// @f4 0x142ad1d90  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryObj {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptInventoryObj;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryObj();
int atexit_atonexit(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int init_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryObj()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptInventoryObj, "self");
    return atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryObj);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryObj

// @f4 0x142ad1dc0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryObj {
struct BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptInventoryObj;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryObj();
int atexit_atonexit(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int init_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryObj()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptInventoryObj, "::State");
    return atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryObj);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryObj

// @f4 0x142ad1df0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj {

extern FixedString sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj;
extern void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj();

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*cleanup)());

int init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj()
{
    BSFixedString_ctor_char(&sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj, "");
    return atexit_atonexit(&atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj

// @f4 0x142ad1e20  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptInventoryObj {
extern float fBS2HkScaleSC_BGSGameScriptInventoryObj;
extern float vBS2HkScaleSC_BGSGameScriptInventoryObj;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptInventoryObj;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptInventoryObj;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptInventoryObj()
{
	vBS2HkScaleSC_BGSGameScriptInventoryObj = fBS2HkScaleSC_BGSGameScriptInventoryObj;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptInventoryObj = fBS2HkScaleSC_BGSGameScriptInventoryObj;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptInventoryObj = fBS2HkScaleSC_BGSGameScriptInventoryObj;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptInventoryObj

// @f4 0x142ad1e50  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptInventoryObj {
extern float fHk2BSScaleSC_BGSGameScriptInventoryObj;
extern float vHk2BSScaleSC_BGSGameScriptInventoryObj;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptInventoryObj;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptInventoryObj;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptInventoryObj()
{
	vHk2BSScaleSC_BGSGameScriptInventoryObj = fHk2BSScaleSC_BGSGameScriptInventoryObj;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptInventoryObj = fHk2BSScaleSC_BGSGameScriptInventoryObj;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptInventoryObj = fHk2BSScaleSC_BGSGameScriptInventoryObj;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptInventoryObj

// @f4 0x142bf6bf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryObj {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryObj()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryObj

// @f4 0x142bf6c00
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryObj()
{
}

// @f4 0x142bf6c10
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryObj {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptInventoryObj;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryObj() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptInventoryObj); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryObj

// @f4 0x142bf6c20
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryObj {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptInventoryObj;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryObj() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptInventoryObj); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryObj

// @f4 0x142bf6c30
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryObj {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptInventoryObj;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryObj() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptInventoryObj); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryObj

// @f4 0x142bf6c40
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryObj {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptInventoryObj;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryObj() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptInventoryObj); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryObj

// @f4 0x142bf6c50
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj
