// Functions of shared/tesforms/gameplay/TESConditionFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <cstdint>
#include "MemoryManager.h"
#include <windows.h>
#include <stdlib.h>
#include "shared/ArrayCount.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/Member8_Object.h"
#include "shared/PointerList.h"
#include "shared/PolymorphicObject.h"
#include "shared/ReadWriteLock.h"
#include "shared/RefStub.h"
#include "shared/SearchValue.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "shared/TargetStruct.h"
#include "fields/PlayerCamera.h"
#include "types/ScrapHeap.h"
#include "TESForm.h"
#include "types/EquippedItemData.h"
#include "types/BGSKeyword.h"
#include "types/PipboyRadioController.h"
#include "enums/BSContainer.h"

// @f4 0x1404da680  game/ai/AIProcess.h:1395
namespace ns_TESConditionFunctions_lambda_151a48a7_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESConditionFunctions_lambda_151a48a7_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESConditionFunctions_lambda_151a48a7_operator_call

// @f4 0x1404da6a0  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_TESConditionFunctions_lambda_2fbf3144_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int TESConditionFunctions_lambda_2fbf3144_operator_call(void* self, BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->close();
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESConditionFunctions_lambda_2fbf3144_operator_call

// @f4 0x1404da6d0  shared/tesforms/character/BGSBaseAlias.h:166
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
int TESConditionFunctions_lambda_2fbf3144_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1404da760  shared/tesforms/gameplay/TESConditionFunctions.cpp:170
namespace ns_ScriptIsOrExtends {
struct ObjectTypeInfo
{
    virtual void* Dtor(unsigned int flags);
    volatile long refCount;
    uint32_t pad;
    uint64_t sName;
    ObjectTypeInfo* pParentTypeInfo;
};

struct List
{
    ObjectTypeInfo* head;
};

static inline void Release(ObjectTypeInfo* p)
{
    if (p)
    {
        if (_InterlockedDecrement(&p->refCount) == 0)
            p->Dtor(1);
    }
}

bool ScriptIsOrExtends(List* apObjType, uint64_t* asParentScript)
{
    bool found = false;
    ObjectTypeInfo* node = apObjType->head;
    if (node)
        _InterlockedIncrement(&node->refCount);
    bool done = false;
    while (!done)
    {
        if (!node)
        {
            done = true;
        }
        else
        {
            found = node->sName == *asParentScript;
            ObjectTypeInfo* next = node->pParentTypeInfo;
            if (next != node)
            {
                ObjectTypeInfo* old = node;
                node = next;
                if (next)
                    _InterlockedIncrement(&next->refCount);
                Release(old);
            }
            if (found)
            {
                Release(node);
                done = true;
            }
        }
    }
    return found;
}
}   // namespace ns_ScriptIsOrExtends

// @f4 0x1404dada0  shared/tesforms/gameplay/TESConditionFunctions.cpp:334
namespace ns_ExtractFloatFromCFParam {
// src: copies the low four bytes of a machine word into a float.
float UnpackFloatFromWord(uintptr_t apParam)
{
    float retval = 0.0f;
    memcpy_s(&retval, sizeof(retval), &apParam, sizeof(retval));
    return retval;
}
}   // namespace ns_ExtractFloatFromCFParam

// @f4 0x1404daef0  shared/tesforms/gameplay/TESConditionFunctions.cpp:3540
namespace ns_TESConditionFunctions_lambda_4e813d3c_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0;
    void** m8;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    float m0;
};

extern float real_3f800000;
extern "C" int BGSListForm_GetItemIndex(void*, void*);

unsigned int TESConditionFunctions_lambda_4e813d3c_operator_call(Object* apArg1, Object2* arEquippedWeapon)
{
    void** list = apArg1->m8;
    void* form = arEquippedWeapon->m0;
    void* item = *list;
    float value;
    if (BGSListForm_GetItemIndex(item, form) >= 0)
    {
        value = real_3f800000;
    }
    else
    {
        value = 0.0f;
    }
    apArg1->m0->m0 = value;
    return !(value > 0.0f);
}
}   // namespace ns_TESConditionFunctions_lambda_4e813d3c_operator_call

// @f4 0x1404db040  shared/tesforms/gameplay/TESConditionFunctions.cpp:7902
namespace ns_CompareRefFilteredEditorLocations {
struct TESObjectREFR;
struct BGSKeyword;
struct BGSLocation;

struct TESObjectREFR_Vtbl {
    uint8_t pad00[0x260];
    BGSLocation* (*GetEditorLocation)(TESObjectREFR* ref);
};

struct LocalTESObjectREFR {
    TESObjectREFR_Vtbl* vtable;
};

extern "C" BGSLocation* BGSLocation_FindLocationWithKeyword(BGSLocation* location, const BGSKeyword* filter);

namespace {

// src: PC_PDB_2019 0x1404db040
bool CompareRefFilteredEditorLocations(TESObjectREFR* apRef, TESObjectREFR* apCompRef, BGSKeyword* apFilter)
{
    bool result = false;
    if (apRef && apCompRef) {
        LocalTESObjectREFR* ref = (LocalTESObjectREFR*)apRef;
        BGSLocation* refLocation = ref->vtable->GetEditorLocation(apRef);
        if (refLocation) {
            BGSLocation* refFound = BGSLocation_FindLocationWithKeyword(refLocation, apFilter);
            if (refFound) {
                LocalTESObjectREFR* compRef = (LocalTESObjectREFR*)apCompRef;
                BGSLocation* compLocation = compRef->vtable->GetEditorLocation(apCompRef);
                if (compLocation) {
                    BGSLocation* compFound = BGSLocation_FindLocationWithKeyword(compLocation, apFilter);
                    result = refFound == compFound;
                }
            }
        }
    }
    return result;
}

}
}   // namespace ns_CompareRefFilteredEditorLocations

// @f4 0x1404db0e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:7936
namespace ns_CompareRefFilteredCurrentLocations {
struct ActorBase;
struct ActorData;
struct Group;

ActorData* TESObjectREFR_GetCurrentLocation(ActorBase* a_actor);           // the actor's data
Group* BGSLocation_FindLocationWithKeyword(ActorData* a_data, void* a_key);   // the group for a key

// src: reasoned - true when both actors resolve to the same group for a_key.
bool CompareRefFilteredCurrentLocations(ActorBase* apRef, ActorBase* apCompRef, void* apFilter)
{
	if (apRef && apCompRef) {
		ActorData* firstData = TESObjectREFR_GetCurrentLocation(apRef);
		if (firstData) {
			Group* group = BGSLocation_FindLocationWithKeyword(firstData, apFilter);
			if (group) {
				ActorData* secondData = TESObjectREFR_GetCurrentLocation(apCompRef);
				if (secondData)
					return group == BGSLocation_FindLocationWithKeyword(secondData, apFilter);
			}
			return false;
		}
	}
	return false;
}
}   // namespace ns_CompareRefFilteredCurrentLocations

// @f4 0x1404db240  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESConditionFunctions_lambda_090969b7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESConditionFunctions_lambda_090969b7_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESConditionFunctions_lambda_090969b7_operator_call

// @f4 0x1404db2c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESConditionFunctions_lambda_cef0939b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESConditionFunctions_lambda_cef0939b_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESConditionFunctions_lambda_cef0939b_operator_call

// @f4 0x1404db340  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESConditionFunctions_lambda_2f551e8f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESConditionFunctions_lambda_2f551e8f_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESConditionFunctions_lambda_2f551e8f_operator_call

// @f4 0x1404db3c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESConditionFunctions_lambda_de7c09b8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESConditionFunctions_lambda_de7c09b8_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiTexture(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSTextureDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESConditionFunctions_lambda_de7c09b8_operator_call

// @f4 0x1404db440  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESConditionFunctions_lambda_2fbe083c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_Streamer_RescheduleEntry_BSShaderData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESConditionFunctions_lambda_2fbe083c_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSMaterialDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESConditionFunctions_lambda_2fbe083c_operator_call

// @f4 0x1404db4d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESConditionFunctions_lambda_569aee97_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESConditionFunctions_lambda_569aee97_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESConditionFunctions_lambda_569aee97_operator_call

// @f4 0x1404db4f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESConditionFunctions_lambda_569aee97_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESConditionFunctions_lambda_569aee97_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESConditionFunctions_lambda_569aee97_helper_func_cdecl

// @f4 0x1404db540  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESConditionFunctions_lambda_97e0830f_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESConditionFunctions_lambda_97e0830f_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESConditionFunctions_lambda_97e0830f_operator_call

// @f4 0x1404db590  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESConditionFunctions_lambda_97e0830f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESConditionFunctions_lambda_97e0830f_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESConditionFunctions_lambda_97e0830f_helper_func_cdecl

// @f4 0x1404db650  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESConditionFunctions_lambda_e6c5c329_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESConditionFunctions_lambda_e6c5c329_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESConditionFunctions_lambda_e6c5c329_operator_call

// @f4 0x1404db6a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESConditionFunctions_lambda_e6c5c329_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESConditionFunctions_lambda_e6c5c329_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESConditionFunctions_lambda_e6c5c329_helper_func_cdecl

// @f4 0x1404db700  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESConditionFunctions_lambda_15608b03_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool TESConditionFunctions_lambda_15608b03_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_TESConditionFunctions_lambda_15608b03_operator_call

// @f4 0x1404db720  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESConditionFunctions_lambda_15608b03_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool TESConditionFunctions_lambda_15608b03_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_TESConditionFunctions_lambda_15608b03_helper_func_cdecl

// @f4 0x1404db750  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESConditionFunctions_lambda_705c8d2c_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool TESConditionFunctions_lambda_705c8d2c_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_TESConditionFunctions_lambda_705c8d2c_operator_call

// @f4 0x1404db770  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool TESConditionFunctions_lambda_705c8d2c_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, object);
    return true;
}

// @f4 0x1404db810  game/ai/AIProcess.h:1441
namespace ns_TESConditionFunctions_lambda_a3bf751a_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESConditionFunctions_lambda_a3bf751a_operator_call

// @f4 0x1404db850  game/ai/AIProcess.h:1453
namespace ns_TESConditionFunctions_lambda_b214b5ef_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESConditionFunctions_lambda_b214b5ef_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_TESConditionFunctions_lambda_b214b5ef_operator_call

// @f4 0x1404db890  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_TESConditionFunctions_lambda_e89c6a3b_operator_call {
extern "C" int BGSInventoryItem_SumStackCounts(__int64, int, int, __int64);

bool Cond_1(unsigned int v1011, unsigned int v1012)
{
    return v1011 < v1012;
}

static __forceinline void Help_1(__int64& v1009, __int64& a0, unsigned int& v1011)
{
    v1009 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1011 = (unsigned int)((int)(-1));
}

static __forceinline void Help_2(unsigned int& v1011, __int64& v1006, __int64& v1015, __int64& v1013, unsigned int& v1014)
{
    v1011 = (unsigned int)(((__int64)*(__int64*)((char*)(v1006) + v1015) == v1013) ? v1014 : v1011);
    v1014 = (unsigned int)(v1014 + (unsigned int)1);
}

static __forceinline int Body(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned int v1011;
    unsigned int v1012;
    unsigned int v1014;
    __int64 v1013;
    __int64 v1015;
    unsigned int v1021;
    v1004 = (__int64)(*(__int64*)((unsigned char*)((__int64)(a0))));
    auto t1 = *(__int64*)((char*)((__int64)(a1)) + 8);
    v1005 = (__int64)(t1);
    v1006 = (unsigned int)(*(int*)((char*)((__int64)(a1))));
    *(__int64*)((char*)(v1004)) = (__int64)(v1005);
    {
      v1007 = (__int64)((*(__int64*)((char*)(v1004) + 8)));
    }
    v1008 = (unsigned int)((int)1);
    if (v1007 != (__int64)0) {
        v1006 = (unsigned int)(((unsigned int)(v1006) < v1008) ? v1008 : (unsigned int)(v1006));
        *(int*)((char*)(v1007) + 32) = (int)((unsigned int)(v1006));
    }
    v1010 = (__int64)(*(__int64*)((unsigned char*)((__int64)(a0))));
    Help_1(v1009, a0, v1011);
    v1012 = (unsigned int)(*(int*)((char*)(v1009) + 24));
    v1013 = (__int64)(*(__int64*)((char*)(v1010)));
    v1014 = (unsigned int)((unsigned int)0);
    if (v1012 != (unsigned int)0) {
        v1006 = (unsigned int)(v1014);
        LocalL:;
        if (v1011 == (unsigned int)(-1)) {
            v1015 = (__int64)(*(__int64*)((char*)(v1009) + 8));
            Help_2(v1011, v1006, v1015, v1013, v1014);
            v1006 = (__int64)(v1006 + (__int64)8);
            if (v1014 < v1012) goto LocalL;
        }
    }
    if (Cond_1(v1011, v1012)) {
        v1021 = (int)BGSInventoryItem_SumStackCounts((__int64)(v1010), (int)((int)(v1011)), (unsigned int)((int)(v1014)), (__int64)(v1006));
        *(int*)((char*)(v1009) + 32) += (int)(v1021);
    }
    return (int)v1008;
}

int TESConditionFunctions_lambda_e89c6a3b_operator_call(__int64 self, __int64 apContObj)
{
    int ret_p2;
    if ((__int64)(apContObj) != (__int64)0) {
        ret_p2 = Body(self, apContObj);
    } else {
        ret_p2 = 1;
    }
    return ret_p2;
}
}   // namespace ns_TESConditionFunctions_lambda_e89c6a3b_operator_call

// @f4 0x1404db950  game/ai/AIProcess.h:1453
namespace ns_TESConditionFunctions_lambda_b1f4adc9_operator_call {
extern "C" int BGSListForm_GetItemIndex(void* a1, void* a2);

struct Inner
{
    float* m_pValue;
    void* m_pKey;
};

struct Self
{
    Inner* m_p0;
};

int TESConditionFunctions_lambda_b1f4adc9_operator_call(Self* self, void** arEquippedItem)
{
    Inner* p = self->m_p0;
    void* key = *(void**)p->m_pKey;
    int r = BGSListForm_GetItemIndex(key, *arEquippedItem);
    float v = (r >= 0) ? 1.0f : 0.0f;
    *p->m_pValue = v;
    return !(v > 0.0f);
}
}   // namespace ns_TESConditionFunctions_lambda_b1f4adc9_operator_call

// @f4 0x1404dbaf0  game/ai/AIProcess.h:1441
namespace ns_TESConditionFunctions_lambda_5ccdec56_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESConditionFunctions_lambda_5ccdec56_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TESConditionFunctions_lambda_5ccdec56_operator_call

// @f4 0x1404dbd60  bscore/bstscrapfunction.h:74
void BSCore_CreateThreadScrapFunction_lambda_f95be250(void* apThis);

void* BSTThreadScrapFunction_ctor_lambda_f95be250(void* apThis)
{
	BSCore_CreateThreadScrapFunction_lambda_f95be250(apThis);
	return apThis;
}

// @f4 0x1404dbdb0  VC/functional:618
namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_f95be250 {
void std_Func_class_Do_alloc_lambda_f95be250(void* object, uint64_t source, uint64_t* result);

void* std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_f95be250(void* object, uint64_t context, uint64_t _Ax, uint64_t _Func)
{
    uint64_t result;
    std_Func_class_Do_alloc_lambda_f95be250(object, _Func, &result);
    return object;
}
}   // namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_f95be250

// @f4 0x1404dbec0  bscore/bstarrayalg.h:197
struct SearchArray
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    void* data;
    uint8_t unknown010[0x60];
    uint32_t count;
};

int Find_TESConditionFunctions(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        void** entries;
        if (object->unknown000 & 0x80000000)
            entries = (void**)&object->data;
        else
            entries = (void**)object->data;
        if (entries[startIndex] == target->value)
            result = startIndex;
    }
    return result;
}

// @f4 0x1404dbf20  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_25c4f3a6 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_b389c64a_lambda_c8ef73ce(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_25c4f3a6(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_b389c64a_lambda_c8ef73ce(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_25c4f3a6

// @f4 0x1404dc040  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a3bf751a {
struct Record
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct Element
{
    Record* record;
    uint8_t unknown008[0x20];
};

struct ElementArray
{
    Element* begin() const { return count == 0 ? 0 : data; }
    Element* end() const { return count == 0 ? 0 : data + count; }

    Element* data;
    uint8_t unknown008[8];
    uint32_t count;
};

struct Context
{
    const uint8_t* key;
    void** receiver;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, Element& element);

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a3bf751a(ElementArray* array, Context* functor)
{
    for (Element& element : *array)
    {
        if (element.record->unknown01a == *functor->key)
            BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*functor->receiver, element);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a3bf751a

// @f4 0x1404dc290  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_d6a1dcb5 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_d6a1dcb5(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_d6a1dcb5(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_d6a1dcb5

// @f4 0x1404dc2e0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_GetItemCountFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::SumStackCounts  // src: modding community (Buffout 4 PDB)
    int32_t BGSInventoryItem_SumStackCounts();

    TESBoundObject* object;
    void* stacks;
};

namespace {
// Counts the items whose object is in a list.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct GetItemCountFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        TESBoundObject* object = item.object;
        uint32_t index = 0xFFFFFFFF;
        for (int32_t i = 0; static_cast<uint32_t>(i) < objects.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<TESBoundObject**>(objects.data)[i] == object) {
                index = i;
            }
        }
        if (index < objects.size) {
            count += item.BGSInventoryItem_SumStackCounts();
        }
        return BSContainer::kContinue;
    }

    uint8_t pad00[0x8];
    BSTArray<TESBoundObject*, BSTArrayHeapAllocator> objects;  // src: reasoned (+0x8)
    int32_t count;                                             // src: reasoned (+0x20)
};
}

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<GetItemCountFunctor>(GetItemCountFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GetItemCountFunctor

// @f4 0x1404dc380  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_GetItemCountFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_GetItemCountFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_GetItemCountFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_GetItemCountFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_GetItemCountFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_GetItemCountFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_GetItemCountFunctor

// @f4 0x1404dc3d0  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_b389c64a_lambda_c8ef73ce {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_b389c64a_lambda_c8ef73ce(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_b389c64a_lambda_c8ef73ce(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_b389c64a_lambda_c8ef73ce

// @f4 0x1404dc4a0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_e89c6a3b {
struct Stack
{
    char pad00[0x20];
    uint32_t uiCount;               // 0x20
};

class TESBoundObject;
struct BGSInventoryItem
{
    TESBoundObject* head;                     // 0x00
    Stack* spStackData;             // 0x08
};

struct GetItemCountFunctor
{
    char pad00[8];
    void** data;                    // 0x08
    char pad10[8];
    uint32_t count;                 // 0x18
    char pad1c[4];
    uint32_t uiCount;                 // 0x20
};

struct Context
{
    BGSInventoryItem* entry;         // 0x00
    GetItemCountFunctor* list;           // 0x08
};

struct ContainerObject
{
    uint32_t i_count;                 // 0x00
    char pad04[4];
    TESBoundObject* head;                     // 0x08
};

struct TESContainer
{
    char pad00[8];
    ContainerObject** data;          // 0x08
    uint32_t count;                 // 0x10

    int TESContainer_ForEachContainerObject_lambda_e89c6a3b(Context* context);
};

uint32_t BGSInventoryItem_SumStackCounts(BGSInventoryItem* entry);

int TESContainer::TESContainer_ForEachContainerObject_lambda_e89c6a3b(Context* arFunc)
{
    for (uint32_t i = 0; i < count; ++i)
    {
        ContainerObject* item = data[i];
        if (!item)
            continue;
        uint32_t level = item->i_count;
        BGSInventoryItem* entry = arFunc->entry;
        entry->head = item->head;
        if (entry->spStackData)
            entry->spStackData->uiCount = level < 1 ? 1 : level;
        GetItemCountFunctor* list = arFunc->list;
        entry = arFunc->entry;
        void* head = entry->head;
        uint32_t found = 0xffffffff;
        uint32_t listCount = list->count;
        for (uint32_t j = 0; j < listCount && found == 0xffffffff; ++j)
        {
            if (list->data[j] == head)
                found = j;
        }
        if (found < listCount)
            list->uiCount += BGSInventoryItem_SumStackCounts(entry);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_e89c6a3b

// @f4 0x1404dc670  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_82386431 {
struct EntryTarget {
    char field_00[0x1a];
    uint8_t kind;
};

struct ListEntry {
    EntryTarget* target;
    char field_08[0x20];
};

// A BSTArray<ListEntry> laid out as the engine's arrays are.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListEntry* begin() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data);
    }
    ListEntry* end() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data) + base.size;
    }
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* container);
EntryArray* AIProcess_GetEquippedItemArray(void* container);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target, ListEntry* entry);

int AIProcess_ForEachEquippedItem_lambda_82386431(void* container, uint8_t aeFormType, void* const* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(container);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    EntryArray* entries = AIProcess_GetEquippedItemArray(container);
    if (entries) {
        for (ListEntry& entry : *entries) {
            if (entry.target->kind == aeFormType) {
                BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*arFunctor, &entry);
            }
        }
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        uint32_t newCount = lockCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            return newCount + 1;
        }
        _InterlockedDecrement((long*)&lock->lockCount);
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_82386431

// @f4 0x1404dc750  shared/tesforms/world/TESObjectREFR.h:1068
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_b0a38f99 {
// TESObjectREFR_ForEachEquippedItem_lambda_b0a38f99: when the owner has its shared data, adds a_item to the data's list under the
// data's lock.


void BSReadWriteLock_LockForRead(ReadWriteLock* a_lock) throw();
void BSReadWriteLock_UnlockRead(ReadWriteLock* a_lock) throw();

struct ScopedLock
{
    explicit ScopedLock(ReadWriteLock* a_lock) throw() : lock(a_lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedLock() throw()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    ReadWriteLock* lock;
};

struct ItemList
{
    void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5(void** a_item) throw();
};

struct BGSInventoryList
{
    unsigned char pad00[0x58];
    ItemList DataA;
    unsigned char pad59[0x1f];
    ReadWriteLock lock;
};

struct TESObjectREFR
{
    void TESObjectREFR_ForEachEquippedItem_lambda_b0a38f99(void* a_item);

    unsigned char pad000[0xf8];
    BGSInventoryList* pInventoryList;
};

void TESObjectREFR::TESObjectREFR_ForEachEquippedItem_lambda_b0a38f99(void* arFunctor)
{
    BGSInventoryList* shared = pInventoryList;
    if (shared) {
        void* item = arFunctor;
        ScopedLock locker(&shared->lock);
        shared->DataA.BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5(&item);
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_b0a38f99

// @f4 0x1404dc7a0  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_b1f4adc9 {
struct EntryOwner;
struct EntryArray;
struct ConditionContext;

struct EntryCondition
{
    const uint8_t& formType;
    ConditionContext& context;
};

struct EntryLock
{
    uint32_t ownerThread;
    long recursionCount;

    void Leave()
    {
        const long count = recursionCount;
        if (count - 1 == 0)
        {
            ownerThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&recursionCount, 0, count);
        }
        else
        {
            _InterlockedDecrement(&recursionCount);
        }
    }
};

EntryLock* AIProcess_GetEquippedItemArrayLock(EntryOwner* owner);
EntryArray* AIProcess_GetEquippedItemArray(EntryOwner* owner);
void BSSpinLock_Lock(EntryLock* lock, uint32_t spinCount);
int32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b85d3c7a(EntryArray* entries, const EntryCondition& condition);

int32_t AIProcess_ForEachEquippedItem_lambda_b1f4adc9(EntryOwner* owner, uint8_t aeFormType, ConditionContext& arFunctor)
{
    EntryLock* lock = AIProcess_GetEquippedItemArrayLock(owner);
    if (lock)
        BSSpinLock_Lock(lock, 0);

    EntryArray* entries = AIProcess_GetEquippedItemArray(owner);
    int32_t result;
    if (entries)
    {
        const EntryCondition condition = { aeFormType, arFunctor };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b85d3c7a(entries, condition);
    }

    else
    {
        result = 1;
    }

    if (lock)
        lock->Leave();
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_b1f4adc9

// @f4 0x1404dc850  game/ai/AIProcess.h:1452
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_1d513bb3(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_092a8db5(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_1d513bb3(process, 0x2b, &slot);
}

// @f4 0x1404dc870  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_4e813d3c {
// Stand-in (Q5 flagged until include/ has the class).
class AIProcess {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
public:
    int ForEachEquippedWeapon(void* arFunctor);
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b85d3c7a(void*, void**);

int AIProcess::ForEachEquippedWeapon(void* arFunctor)
{
    void* q = arFunctor;
    char c = '+';
    AIProcess* obj = (AIProcess*)AIProcess_GetEquippedItemArrayLock(this);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(this);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b85d3c7a(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_4e813d3c

// @f4 0x1404dc970  shared/tesforms/gameplay/BGSListForm.h:64
namespace ns_BGSListForm_ForEachInList_CheckIfItemIsEquippedFunctor {
struct TESForm {
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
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
    virtual bool Test();
};

struct CheckIfItemIsEquippedFunctor {
    float fReturn;
    uint32_t pad;
    void* rRef;
};

struct BGSListForm {
    char pad[0x20];
    TESForm** ArrayOfForms_pBuffer;
    uint32_t ArrayOfForms_iAllocSize;
    uint32_t pad3;
    uint32_t ArrayOfForms_iSize;

    TESForm** begin() { return ArrayOfForms_iSize == 0 ? 0 : ArrayOfForms_pBuffer; }
    TESForm** end() { return ArrayOfForms_iSize == 0 ? 0 : ArrayOfForms_pBuffer + ArrayOfForms_iSize; }
    void ForEachInList(CheckIfItemIsEquippedFunctor* ctx);
};

bool TESObjectREFR_WearingObject(void* target, TESForm* e, int flag);

void BGSListForm::ForEachInList(CheckIfItemIsEquippedFunctor* arFunc)
{
    TESForm** it = begin();
    TESForm** last = end();
    for (; it != last; ++it) {
        TESForm* e = *it;
        if (e->Test() && TESObjectREFR_WearingObject(arFunc->rRef, e, 0)) {
            arFunc->fReturn = 1.0f;
            break;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_CheckIfItemIsEquippedFunctor

// @f4 0x1404dca00  shared/tesforms/gameplay/BGSListForm.h:64
namespace ns_BGSListForm_ForEachInList_IsRefAtLocationFunctor {
// A form; formType is the byte at +0x1a.
struct FormEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;

    bool BGSLocation_IsRefAtLocation(void* target, bool useVirtualLookup);
};

// The array of forms checked against the query.
struct FormEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// The query: the object to look for and the result weight set when it is found.
struct IsRefAtLocationFunctor
{
    void* pRefObject;
    float fReturn;
};

struct BGSListForm
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    FormEntryArray entries;

    void BGSListForm_ForEachInList_IsRefAtLocationFunctor(IsRefAtLocationFunctor* query);
};

// Sets the query's weight to 1.0 when one of the type 0x6b entries matches its target.
void BGSListForm::BGSListForm_ForEachInList_IsRefAtLocationFunctor(IsRefAtLocationFunctor* arFunc)
{
    FormEntry** it = NULL;
    if (entries.size)
        it = static_cast<FormEntry**>(entries.data);
    FormEntry** end = NULL;
    if (entries.size)
        end = static_cast<FormEntry**>(entries.data) + entries.size;
    for (; it != end; ++it) {
        FormEntry* entry = *it;
        if (entry->formType == 0x6b && entry->BGSLocation_IsRefAtLocation(arFunc->pRefObject, false)) {
            arFunc->fReturn = 1.0f;
            return;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_IsRefAtLocationFunctor

// @f4 0x1404dcb10  shared/tesforms/gameplay/BGSListForm.h:64
namespace ns_BGSListForm_ForEachInList_GetItemCountFunctor {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown_ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};


// The forms a container holds that the condition counts.  src: PC_PDB_2019 (anonymous namespace)::GetItemCountFunctor
struct GetItemCountFunctor {
    void operator()(TESForm* apForm)
    {
        if (apForm && apForm->IsBoundObject()) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = &kForms;
            uint32_t index = kFormsBase.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), kForms.uiAllocSize, sizeof(TESForm*));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            TESForm** slot = static_cast<TESForm**>(kForms.pBuffer) + index;
            if (slot) {
                *slot = apForm;
            }
        }
    }

    Unknown_ScrapAllocator kForms;
    BSTArrayBase kFormsBase;
};

// A position in a BSTArray.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(TESForm** item) : item(item) {}
    TESForm**& Get() { return item; }
    TESForm*& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    TESForm** item;
};

// A BSTArray<TESForm*> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        TESForm** first = nullptr;
        if (size) {
            first = static_cast<TESForm**>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown_Iterator(last);
    }
};

// A list of forms.  src: PC_PDB_2019 (class BGSListForm: TESForm, then ArrayOfForms at 0x20)
class BGSListForm : public TESForm {
public:
    // Calls arFunc on every form of the list.  src: PC_PDB_2019 0x1404dcb10 (BGSListForm::ForEachInList<GetItemCountFunctor>)
    void ForEachInList(GetItemCountFunctor& arFunc);

    Unknown_Array ArrayOfForms;
};

void BGSListForm::ForEachInList(GetItemCountFunctor& arFunc)
{
    for (auto& pForm : ArrayOfForms) {
        arFunc(pForm);
    }
}
}   // namespace ns_BGSListForm_ForEachInList_GetItemCountFunctor

// @f4 0x1404dcc70  bscore/bstarrayalg.h:305
bool IsInArray_BSTSmartPointer_TESCameraState_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor_TESConditionFunctions(uint8_t* arr, const uint64_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}

// @f4 0x1404dcce0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_TESConditionFunctions {
bool IsInArray_TESConditionFunctions(uint8_t* arArray, const uint64_t* arValue)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arArray + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arArray) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arArray + 8)
            : *reinterpret_cast<const uint64_t* const*>(arArray + 8);
        if (buf[i] == *arValue) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace ns_IsInArray_TESConditionFunctions

// @f4 0x1404dce80  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_EquippedItem_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_EquippedItem_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_EquippedItem_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_EquippedItem_ctor

// @f4 0x1404dceb0  bscore/BSTArray.inl:43
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_EquippedItem_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_EquippedItem_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ctor

// @f4 0x1404dd010  shared/tesforms/gameplay/TESConditionFunctions.cpp:241
namespace ns_FindAliasWithScript_ctor {
class TESQuest;
struct FindAliasWithScript;
struct Object2;
struct ObjectTypeInfo;
struct Object4;
struct IVirtualMachine;

struct FindAliasWithScript
{
    void* m0;
    void* pScopeQuest;
    void* pScriptType;
    unsigned char m18;
    uint8_t pad19[0x7];
    void* pVM;
    int fFoundValue;
    unsigned char bFoundAlias;
};

struct Object2
{
    ObjectTypeInfo* m0;
};

struct ObjectTypeInfo
{
    uint8_t pad0[0x8];
    int uiRefCount;
};

struct Object4
{
    IVirtualMachine* m0;
};

struct IVirtualMachine
{
    uint8_t pad0[0x8];
    int uiRefCount;
};

extern unsigned char FindAliasWithScript_vftable[];
void BSFixedString_ctor_2(void*, void*, Object2*, void*);

FindAliasWithScript* FindAliasWithScript_ctor(FindAliasWithScript* apArg1, void* apScopeQuest, Object2* apScriptType, void* asVarName, Object4* apVM)
{
    apArg1->pScopeQuest = apScopeQuest;
    (&apArg1->m0)[0] = &FindAliasWithScript_vftable;
    apArg1->pScriptType = apScriptType->m0;
    if (apScriptType->m0 != 0)
    {
        _InterlockedIncrement((long*)&apScriptType->m0->uiRefCount);
    }
    BSFixedString_ctor_2(&apArg1->m18, asVarName, apScriptType, asVarName);
    apArg1->pVM = apVM->m0;
    if (apVM->m0 != 0)
    {
        _InterlockedIncrement((long*)&apVM->m0->uiRefCount);
    }
    apArg1->fFoundValue = 0;
    apArg1->bFoundAlias = 0;
    return apArg1;
}
}   // namespace ns_FindAliasWithScript_ctor

// @f4 0x1404dd080  shared/misc/MiscStats.h:68
namespace ns_MiscStatManager_FindStatByCRC_ctor {
struct FindStatByCRC;

struct FindStatByCRC
{
	void** pVtable;
	Member8_Object k8;
	unsigned int uiTargetCRC;
};

extern void* MiscStatManager_FindStatByCRC_vftable[];
void BSFixedString_ctor(void*);

FindStatByCRC* MiscStatManager_FindStatByCRC_ctor(FindStatByCRC* apThis, unsigned int auiTargetCRC)
{
	apThis->pVtable = MiscStatManager_FindStatByCRC_vftable;
	BSFixedString_ctor(&apThis->k8);
	apThis->uiTargetCRC = (unsigned int)auiTargetCRC;
	return apThis;
}
}   // namespace ns_MiscStatManager_FindStatByCRC_ctor

// @f4 0x1404dd0c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:1430
namespace ns_GetItemCountFunctor_ctor {

// BSTArrayBase constructor (not declared in BSTArray.h yet).
void BSTArrayBase_ctor(BSTArrayBase* array);

// A form; slot 46 says whether it stands for itself (else a form list, type 0x5e, is expanded).
struct TESForm {
    virtual void Slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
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
    virtual bool IsSingleForm();  // 46
    char pad08[0x12];
    uint8_t cFormType;             // 1A
};

// A BSScrapArray of forms.
struct GetItemCountFunctor {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
    char pad1c[4];
    uint32_t uiCount;                   // 20

    GetItemCountFunctor* GetItemCountFunctor_ctor(TESForm* form);
};
// Append every form of a form list.
void BGSListForm_ForEachInList_GetItemCountFunctor(TESForm* list, GetItemCountFunctor* array);

// Constructor: the forms `form` stands for (itself, or the contents of a form list).
GetItemCountFunctor* GetItemCountFunctor::GetItemCountFunctor_ctor(TESForm* apForm)
{
    allocator.heap = NULL;
    allocator.data = NULL;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    uiCount = 0;
    if (apForm != NULL)
    {
        if (apForm->IsSingleForm())
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
            uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(TESForm*));
            new (static_cast<TESForm**>(allocator.data) + index) TESForm*(apForm);
        }
        else if (apForm->cFormType == 0x5e)
        {
            BGSListForm_ForEachInList_GetItemCountFunctor(apForm, this);
        }
    }
    return this;
}
}   // namespace ns_GetItemCountFunctor_ctor

// @f4 0x1404dd1d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_dtor {
// src: PC_PDB_2019 0x1404dd1d0
// BSTArray<EquippedItem, BSScrapArrayAllocator>::~BSTArray<EquippedItem, BSScrapArrayAllocator>
// Original source file: Shared/TESForms/Gameplay/TESConditionFunctions.cpp
//
// Releases the two handles every entry owns, frees the block through the scrap allocator, clears the
// count, then runs the shared base destructor. The deallocator and the base destructor are bound to
// their own addresses in the shared symbols, so they are called by their placeholder names as free
// functions taking the object pointer, as the shared header convention allows.

// The reference-counted head of every referred object: its own vtable pointer, the destroy routine at
// vtable slot 1, the deleting destructor at slot 0, and the reference count at 8.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void Destroy();

	unsigned int m_uiRefCount;
};

class SettingStub : public NiRefObject
{
};

class TESForm : public NiRefObject
{
};

// What the player has equipped in one slot: the equipped form and the game setting that owns the slot.
class EquippedItem
{
public:
	TESForm* pForm;
	void* pPad0[2];
	SettingStub* pGameSetting;
	EquippedItemData* pPad1;
};

// The scrap allocator keeps an eight-byte block header in front of the entries.
class BSScrapBlock
{
public:
	void* pBlockHeader;
	EquippedItem items[1];
};

class BSScrapArrayAllocator
{
public:
	ScrapHeap* pAllocated;
	BSScrapBlock* pBlock;
	void* pPad;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	~BSTArray();
};

extern "C" void BSScrapArrayAllocator_Deallocate(void* pAllocator);   // BSScrapArrayAllocator::Deallocate
extern "C" void BSTArrayBase_dtor(void* pBase);        // BSTArrayBase::~BSTArrayBase

template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
	if (this->pBlock) {
		if (this->size) {
			EquippedItem* pItem = this->pBlock->items;
			size_t uiRemaining = this->size;
			do {
				SettingStub* pSetting = pItem->pGameSetting;
				if (pSetting) {
					long lCount = _InterlockedDecrement((long*)&pSetting->m_uiRefCount);
					if (lCount == 0) {
						pSetting->Destroy();
					}
				}
				TESForm* pForm = pItem->pForm;
				if (pForm) {
					long lFormCount = _InterlockedDecrement((long*)&pForm->m_uiRefCount);
					if (lFormCount == 0) {
						delete pForm;
					}
				}
				++pItem;
			} while (--uiRemaining > 0);
		}
		BSScrapArrayAllocator_Deallocate(this);
		this->size = 0;
	}
	BSTArrayBase_dtor(&this->size);
}

template class BSTArray<EquippedItem, BSScrapArrayAllocator>;
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_dtor

// @f4 0x1404dd260  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

struct Resource;

int32_t BSScript_Object_DecRef(Resource* resource);
void BSScript_Object_dtor(Resource* resource);

// Destroys and frees the held resource once it reports it is no longer in use.
void BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_dtor(Resource** holder)
{
    Resource* resource = *holder;
    if (resource && BSScript_Object_DecRef(resource) == 0) {
        BSScript_Object_dtor(resource);
        MemoryManager_Deallocate(GetMemoryManager(), resource, false);
    }
}
}   // namespace ns_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x1404dd300  bscore/bstscrapfunction.h:95
namespace ns_BSTThreadScrapFunction_dtor_BSContainer_ForEachResult {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSTThreadScrapFunction_dtor_BSContainer_ForEachResult();
};

void ObjectStub::BSTThreadScrapFunction_dtor_BSContainer_ForEachResult()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_BSTThreadScrapFunction_dtor_BSContainer_ForEachResult

// @f4 0x1404dd370  VC/functional:515
namespace ns_std_Func_class_dtor_BSContainer_ForEachResult {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSContainer_ForEachResult(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSContainer_ForEachResult

// @f4 0x1404dd3b0  VC/functional:637
namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_dtor();
};

void ObjectStub::std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_dtor

// @f4 0x1404dd410
namespace ns_FindAliasWithScript_dtor {
struct FindAliasWithScript_dtor_RefObject {
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;
};

struct FindAliasWithScript {
    void** vtable;
    void* pScopeQuest;
    FindAliasWithScript_dtor_RefObject* pScriptType;
    void* sVarName;
    FindAliasWithScript_dtor_RefObject* pVM;
};

void BSFixedString_dtor(void* name);

extern void* TESObjectREFRDef_IAliasFunctor_vftable[];

// Destructor: releases the two reference-counted members and the name, then resets the vtable.
void FindAliasWithScript_dtor(FindAliasWithScript* object)
{
    FindAliasWithScript_dtor_RefObject* second = object->pVM;
    if (second && _InterlockedDecrement(&second->refCount) == 0) {
        second->Destroy(1);
    }
    BSFixedString_dtor(&object->sVarName);
    FindAliasWithScript_dtor_RefObject* first = object->pScriptType;
    if (first && _InterlockedDecrement(&first->refCount) == 0) {
        first->Destroy(1);
    }
    object->vtable = TESObjectREFRDef_IAliasFunctor_vftable;
}
}   // namespace ns_FindAliasWithScript_dtor

// @f4 0x1404dd480
namespace ns_GetItemCountFunctor_dtor {
struct GetItemCountFunctor {
    void* DataA_pScrapHeap;
    void* DataA_pBuffer;
    uint32_t DataA_uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void GetItemCountFunctor_dtor();
};

void BSScrapArrayAllocator_Deallocate(GetItemCountFunctor* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void GetItemCountFunctor::GetItemCountFunctor_dtor()
{
    if (DataA_pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_GetItemCountFunctor_dtor

// @f4 0x1404dd4d0  bsscript/BSScriptObject.h:60
namespace ns_BSScript_Object_operator_delete {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* counter);

void BSScript_Object_operator_delete(void* apMem)
{
    if (apMem == NULL)
        return;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(apMem, false);
}
}   // namespace ns_BSScript_Object_operator_delete

// @f4 0x1404dd520  bssystem/BSTSmartPointer.h:194
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* object;

    SmartPointer* BSTSmartPointer_operator_assign_TESConditionFunctions(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_TESConditionFunctions(const SmartPointer& other)
{
    RefCounted* newObject = other.object;
    RefCounted* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}

// @f4 0x1404dd700  shared/tesforms/gameplay/TESConditionFunctions.cpp:1570
namespace ns_CheckIfItemIsEquippedFunctor_operator_call {
class TESForm;
struct Object;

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
	virtual unsigned char IsBoundObject();
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

unsigned char TESObjectREFR_WearingObject(unsigned __int64, TESForm*, unsigned int);

unsigned int CheckIfItemIsEquippedFunctor_operator_call(Object* apThis, TESForm* apForm)
{
	unsigned char r0 = apForm->IsBoundObject();
	if ((unsigned char)r0)
	{
	unsigned char wearingObject = TESObjectREFR_WearingObject(apThis->u8, apForm, 0);
	unsigned __int64 v0 = wearingObject;
	if ((unsigned char)v0)
	{
	apThis->u0 = 0x3f800000;
	return BSContainer::Stop;
	}
	}
	return BSContainer::Continue;
}
}   // namespace ns_CheckIfItemIsEquippedFunctor_operator_call

// @f4 0x1404dd760  shared/tesforms/gameplay/TESConditionFunctions.cpp:252
namespace ns_FindAliasWithScript_operator_call {
class MemoryManager;
namespace BSScript {
class Object;
}
int FindAliasWithScript_operator_call(int64_t a1,int64_t a2);
namespace BSScript {
class Object {
public:
    unsigned int DecRef();
};
}
class MemoryManager {
    friend int FindAliasWithScript_operator_call(int64_t a1,int64_t a2);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
uint8_t FindAndConvertPapyrusVariableValue(uint64_t, int64_t, int64_t, uint64_t, int64_t);

void BSScript_Object_dtor(uint8_t *);

int FindAliasWithScript_operator_call(int64_t a1,int64_t arRefAlias)
{
    uint8_t *self;
    uint8_t v1;
    char v2;
    uint32_t v3;
    int64_t *v4;
    uint64_t v5;
    char *v6;
    uint8_t *home_8;

    if (*(int64_t *)(arRefAlias + 0x10) == *(int64_t *)(a1 + 8)) {
        v4 = (int64_t *)(*(uint64_t (**)(int64_t *))(**(int64_t **)(a1 + 0x20) + 0x198))(*(int64_t **)(a1 + 0x20));
        v5 = (*(uint64_t (**)(int64_t *, uint64_t, int64_t))(*v4 + 0x38))(v4,0xa1,arRefAlias);
        v3 = ((BSFixedString *)((uint8_t *)(a1 + 0x18)))->QLength();
        if (v3 != 0) {
            v1 = FindAndConvertPapyrusVariableValue(v5,a1 + 0x10,a1 + 0x18,*(uint64_t *)(a1 + 0x20), a1 + 0x28);
            *(uint8_t *)(a1 + 0x2c) = v1;
        }
        else {
            v4 = *(int64_t **)(a1 + 0x20);
            home_8 = (uint8_t *)0x0;
            v6 = ((char *)(((BSFixedString *)((uint8_t *)(*(int64_t *)(a1 + 0x10) + 0x10)))->QString()));
            v2 = (*(char (**)(int64_t *, uint64_t, char *, bool, uint8_t * *, uint8_t))(*v4 + 0xf8))(v4,v5,v6,true,&home_8,0);
            self = home_8;
            *(uint8_t *)(a1 + 0x2c) = ((v2 == '\0') || (v1 = 1, home_8 == (uint8_t *)0x0) ? 0 : v1);
            if ((home_8 != (uint8_t *)0x0) && (v3 = ((BSScript::Object *)(home_8))->DecRef(), v3 == 0)) {
                BSScript_Object_dtor(self);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
                }
                ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(self), false);
            }
        }
    }
    return *(char *)(a1 + 0x2c) == '\0';
}
}   // namespace ns_FindAliasWithScript_operator_call

// @f4 0x1404dd8a0  shared/tesforms/gameplay/TESConditionFunctions.cpp:1452
namespace ns_GetItemCountFunctor_operator_call_BGSInventoryItem {
struct TrackedObject;

// BSTArray<TrackedObject*>: the shared heap block followed by the element count.
struct ObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TrackedObject** items() const { return static_cast<TrackedObject**>(data); }

    // Index of the first slot holding object, or 0xffffffff.
    uint32_t IndexOf(TrackedObject* const& object) const
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
        {
            if (items()[i] == object)
                index = i;
        }
        return index;
    }
};

// Keeps a running total over a set of tracked objects.
struct ObjectTally
{
    void* vtable;
    ObjectArray objects;  // 0x08
    uint32_t total;       // 0x20

    int GetItemCountFunctor_operator_call_BGSInventoryItem(TrackedObject* const& object);
};

int BGSInventoryItem_SumStackCounts(TrackedObject* const& object);

// Adds the object's amount to the total when it is one of the tracked objects.
int ObjectTally::GetItemCountFunctor_operator_call_BGSInventoryItem(TrackedObject* const& arItem)
{
    TrackedObject* key = arItem;
    ObjectArray& list = objects;
    if (list.IndexOf(key) < list.size)
        total += BGSInventoryItem_SumStackCounts(arItem);
    return BSContainer::Continue;
}
}   // namespace ns_GetItemCountFunctor_operator_call_BGSInventoryItem

// @f4 0x1404dd900  shared/tesforms/gameplay/TESConditionFunctions.cpp:1443
namespace ns_GetItemCountFunctor_operator_call_TESForm {

struct Item {
    void* vtbl;
};

struct Container {
    void* owner;
    void* data;
    uint32_t capacity;
    uint32_t reserved;
    BSTArrayBase base;
};

typedef bool (*ItemFn)(Item*);

int GetItemCountFunctor_operator_call_TESForm(Container* self, Item* apFormListForm)
{
    if (apFormListForm)
    {
        if ((*(ItemFn**)apFormListForm)[0x170 / 8](apFormListForm))
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
            uint32_t idx = self->base.AddUninitialized(functor, self->capacity, 8);
            void** slot = (void**)((uint8_t*)self->data + (uint64_t)idx * 8);
            if (slot)
                *slot = apFormListForm;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_GetItemCountFunctor_operator_call_TESForm

// @f4 0x1404dd980  shared/tesforms/gameplay/TESConditionFunctions.cpp:7705
namespace ns_IsRefAtLocationFunctor_operator_call {
extern "C" bool BGSLocation_IsRefAtLocation(void* self, void* a, uint32_t b);

struct Obj {
    uint64_t unk00;
    uint32_t unk08;
};

struct Arg {
    uint8_t unk00[0x1A];
    uint8_t unk1A;
};

extern "C" uint32_t IsRefAtLocationFunctor_operator_call(Obj* self, Arg* apForm)
{
    if (apForm->unk1A == 0x6B) {
        if (BGSLocation_IsRefAtLocation(apForm, reinterpret_cast<void*>(self->unk00), 0)) {
            self->unk08 = 0x3F800000;
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_IsRefAtLocationFunctor_operator_call

// @f4 0x1404dd9c0
namespace ns_std_Func_base_scalar_deleting_dtor_BSContainer_ForEachResult_Object {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSContainer_ForEachResult;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_base_scalar_deleting_dtor_BSContainer_ForEachResult_Object(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSContainer_ForEachResult;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSContainer_ForEachResult_Object

// @f4 0x1404dda10
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_f95be250 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSContainer_ForEachResult;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_f95be250(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSContainer_ForEachResult;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_f95be250

// @f4 0x1404dda60
namespace ns_EquippedItem_scalar_deleting_dtor {
struct EquippedItem;
struct EquippedItemData;
struct TBO_InstanceData;

struct EquippedItem
{
    uint8_t pad0[0x8];
    TBO_InstanceData* Item_spInstanceData_pPtr; // +0x8
    uint8_t pad10[0x10];
    EquippedItemData* spData_m_pObject; // +0x20
};

struct EquippedItemData
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct TBO_InstanceData
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* EquippedItem_scalar_deleting_dtor(EquippedItem* apArg1, int apArg2)
{
    if (apArg1->spData_m_pObject != 0)
    {
        EquippedItemData* value = apArg1->spData_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apArg1->spData_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->Item_spInstanceData_pPtr != 0)
    {
        TBO_InstanceData* value2 = apArg1->Item_spInstanceData_pPtr;
        if (_InterlockedDecrement((long*)&apArg1->Item_spInstanceData_pPtr->uiRefCount) == 0)
        {
            value2->vf0(1);
        }
    }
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
}   // namespace ns_EquippedItem_scalar_deleting_dtor

// @f4 0x1404ddaf0
namespace ns_FindAliasWithScript_scalar_deleting_dtor {
struct FindAliasWithScript;
struct IVirtualMachine;
struct ObjectTypeInfo;

struct FindAliasWithScript
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    ObjectTypeInfo* pScriptType; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    IVirtualMachine* pVM; // +0x20
};

struct IVirtualMachine
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};

struct ObjectTypeInfo
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char TESObjectREFRDef_IAliasFunctor_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* FindAliasWithScript_scalar_deleting_dtor(FindAliasWithScript* apArg1, int apArg2)
{
    if (apArg1->pVM != 0)
    {
        IVirtualMachine* value = apArg1->pVM;
        if (_InterlockedDecrement((long*)&apArg1->pVM->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    BSFixedString_dtor(&apArg1->m18);
    if (apArg1->pScriptType != 0)
    {
        ObjectTypeInfo* value4 = apArg1->pScriptType;
        if (_InterlockedDecrement((long*)&apArg1->pScriptType->uiRefCount) == 0)
        {
            value4->vf0(1);
        }
    }
    apArg1->m0 = TESObjectREFRDef_IAliasFunctor_vftable;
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
}   // namespace ns_FindAliasWithScript_scalar_deleting_dtor

// @f4 0x1404ddb90
namespace ns_IVisitProcedures_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IVisitProcedures_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IVisitProcedures_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IVisitProcedures_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_IVisitProcedures_scalar_deleting_dtor

// @f4 0x1404ddbe0
namespace ns_BSScript_Object_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Object_dtor(void*, int);

void* BSScript_Object_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_Object_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
        }
    }
    return apArg1;
}
}   // namespace ns_BSScript_Object_scalar_deleting_dtor

// @f4 0x1404ddc50  bsscript/BSScriptVariable.h:171
namespace ns_BSScript_Variable_AsBool {
struct Variable {
    void* unk00;
    uint64_t target;
    bool AsBool();
};

int BSScript_TypeInfo_GetRawType(Variable* object);

bool Variable::AsBool()
{
    bool result = false;
    if (BSScript_TypeInfo_GetRawType(this) == 5)
        result = target != 0;
    return result;
}
}   // namespace ns_BSScript_Variable_AsBool

// @f4 0x1404ddc80  bsscript/BSScriptVariable.h:132
namespace ns_BSScript_Variable_AsFloat {
extern "C" {
    int32_t BSScript_TypeInfo_GetRawType(void* self);
}

struct Variable {
    uint64_t VarType;
    float unk_field_8;
    float AsFloat();
};

float Variable::AsFloat() {
    if (BSScript_TypeInfo_GetRawType(this) == 4) {
        return unk_field_8;
    }
    return 0.0f;
}
}   // namespace ns_BSScript_Variable_AsFloat

// @f4 0x1404ddcb0  bsscript/BSScriptVariable.h:93
namespace ns_BSScript_Variable_AsInt {
extern "C" {
    int32_t BSScript_TypeInfo_GetRawType(void* self);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
    uint32_t unk_field_4;
    uint32_t unk_field_5;
    uint32_t unk_field_6;
    uint32_t unk_field_7;
    uint32_t unk_field_8;
};

int32_t BSScript_Variable_AsInt(TargetObject* self) {
    if (BSScript_TypeInfo_GetRawType(self) == 3) {
        return (int32_t)self->unk_field_2;
    }
    return 0;
}
}   // namespace ns_BSScript_Variable_AsInt

// @f4 0x1404ddce0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_Clear {
struct Object;
struct Object2;
struct Object3;
struct NiRefObject;
struct TBO_InstanceData;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    TBO_InstanceData* m0; // +0x0
    uint8_t pad8[0x10];
    NiRefObject* m18; // +0x18
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct TBO_InstanceData
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};


void BSScrapArrayAllocator_Deallocate(Object*);

void BSTArray_EquippedItem_BSScrapArrayAllocator_Clear(Object* apArg1, unsigned char abFreeMemory)
{
    Object3* value8 = (Object3*)apArg1->m8;
    if (apArg1->m8 != 0)
    {
        Object3* value7 = (Object3*)apArg1->m8;
        if (apArg1->m18 != 0)
        {
            void* value = &apArg1->m8->m8;
            int value2 = apArg1->m18;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m18 != 0)
                {
                    NiRefObject* value5 = cur->m18;
                    long count0 = _InterlockedDecrement((long*)&cur->m18->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value5->DeleteThis();
                    }
                }
                if (cur->m0 != 0)
                {
                    TBO_InstanceData* value6 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->uiRefCount) == 0)
                    {
                        value6->vf0(1);
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x28);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (abFreeMemory != 0)
        {
            BSScrapArrayAllocator_Deallocate(apArg1);
        }
        apArg1->m18 = 0;
        value8 = value7;
    }
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_Clear

// @f4 0x1404ddd70  bscore/BSTArray.inl:1452
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_DestructItems {
struct TBO_InstanceData
{
    virtual void* Delete(uint32_t flags);
    volatile long refCount;         // 0x08
};

struct NiRefObject
{
    virtual void Dummy0();
    virtual void Destroy();
    volatile long refCount;         // 0x08
};

struct Element
{
    uint8_t pad00[8];
    TBO_InstanceData* first;          // 0x08
    uint8_t pad10[0x10];
    NiRefObject* second;         // 0x20

    ~Element() throw()
    {
        NiRefObject* b = second;
        if (b && _InterlockedDecrement(&b->refCount) == 0)
            b->Destroy();
        TBO_InstanceData* a = first;
        if (a && _InterlockedDecrement(&a->refCount) == 0)
            a->Delete(1);
    }
};

struct Array
{
    uint8_t pad00[8];
    Element* data;        // 0x08

    void BSTArray_EquippedItem_BSScrapArrayAllocator_DestructItems(uint32_t first, uint32_t count);
};

void Array::BSTArray_EquippedItem_BSScrapArrayAllocator_DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    Element* e = &data[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
        e[i].~Element();
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_DestructItems

// @f4 0x1404dddf0  bsscript/bsscripttypetraitsint.inl:31
namespace ns_BSScript_TypeTraits_int_ExtractFromVariable {
extern "C" {
    int32_t BSScript_TypeInfo_GetRawType(void* self);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
    uint32_t unk_field_4;
    uint32_t unk_field_5;
    uint32_t unk_field_6;
    uint32_t unk_field_7;
    uint32_t unk_field_8;
};

int32_t BSScript_TypeTraits_int_ExtractFromVariable(TargetObject* akVar) {
    if (BSScript_TypeInfo_GetRawType(akVar) == 3) {
        return (int32_t)akVar->unk_field_2;
    }
    return 0;
}
}   // namespace ns_BSScript_TypeTraits_int_ExtractFromVariable

// @f4 0x1404dde20  bsscript/bsscripttypetraitsfloat.inl:31
namespace ns_BSScript_TypeTraits_float_ExtractFromVariable {
extern "C" {
    int32_t BSScript_TypeInfo_GetRawType(void* self);
}

struct Variable {
    uint64_t unk_field_0;
    float unk_field_8;
};

float BSScript_TypeTraits_float_ExtractFromVariable(Variable* akVar) {
    if (BSScript_TypeInfo_GetRawType(akVar) == 4) {
        return akVar->unk_field_8;
    }
    return 0.0f;
}
}   // namespace ns_BSScript_TypeTraits_float_ExtractFromVariable

// @f4 0x1404dde50  bsscript/bsscripttypetraitsbool.inl:31
namespace ns_BSScript_TypeTraits_bool_ExtractFromVariable {
namespace BSScript {

// The type of a script value.  src: modding community (Buffout 4 PDB)
class TypeInfo {
public:
    // The raw type codes.  src: reasoned (int 3 and bool 5, read from the code)
    enum RawType { kNone = 0, kObject = 1, kString = 2, kInt = 3, kFloat = 4, kBool = 5 };

    // BSScript::TypeInfo::GetRawType  // src: modding community (Buffout 4 PDB)
    RawType BSScript_TypeInfo_GetRawType() const;

    uint64_t data;
};

// A script value: its type and the value.  src: modding community (Buffout 4 PDB)
class Variable {
public:
    TypeInfo varType;
    union {
        int i;
        uint32_t u;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

// src: RTTI (class key)
class IVirtualMachine;

// Moves values between C++ and scripts.  src: modding community (Buffout 4 PDB)
template <class T>
struct TypeTraits {
    static T ExtractFromVariable(Variable& var, IVirtualMachine& vm);
};

// The script value as a bool; false when it is not one.  src: modding community (Buffout 4 PDB)
template <>
bool TypeTraits<bool>::ExtractFromVariable(Variable& akVar, IVirtualMachine& vm)
{
    bool result = false;
    if (akVar.varType.BSScript_TypeInfo_GetRawType() == TypeInfo::kBool) {
        result = akVar.value.p != 0;
    }
    return result;
}

}
}   // namespace ns_BSScript_TypeTraits_bool_ExtractFromVariable

// @f4 0x1404ddf60  game/ai/AIProcess.h:1379
namespace ns_AIProcess_GetEquippedItems_uchar {
uint64_t AIProcess_ForEachEquippedItem_lambda_82386431(uint64_t, uint64_t, uint64_t);

uint32_t AIProcess_GetEquippedItems_uchar(uint64_t self, uint64_t aeFormType, uint64_t arEquippedItemArray)
{
    uint64_t outputValue1;
    outputValue1 = arEquippedItemArray;
    AIProcess_ForEachEquippedItem_lambda_82386431(self, aeFormType, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arEquippedItemArray + 0x18);
    return value3;
}
}   // namespace ns_AIProcess_GetEquippedItems_uchar

// @f4 0x1404ddf90  game/ai/ActorState.h:44
namespace ns_ActorState_GetFlyState {
struct ActorState
{
    unsigned char unknown[8];
    unsigned value;
    unsigned GetFlyState() const;
};

unsigned ActorState::GetFlyState() const
{
    return (value >> 0xe) & 7;
}
}   // namespace ns_ActorState_GetFlyState

// @f4 0x1404ddfa0  game/ai/ActorState.h:45
namespace ns_ActorState_GetFlying {
// Same code as 0x140dc3af0 (matched). Original name unknown.


extern "C" bool ActorState_GetFlying(TargetStruct* self)
{
    uint32_t val = self->unk08;
    uint32_t extracted = (val >> 14) & 7;

    if (extracted != 0 && extracted != 5)
    {
        return true;
    }

    return false;
}
}   // namespace ns_ActorState_GetFlying

// @f4 0x1404de1a0  bsscript/BSScriptTypeInfo.h:227
namespace ns_BSScript_TypeInfo_GetRawType {
struct IComplexType {
    virtual void s0();
    virtual int s1(__int64, int);
};

static __forceinline bool Cond_1(unsigned int v1003)
{
    return v1003 > (unsigned int)6u;
}

static __forceinline void Help_1(unsigned char& v1023, int& v1008, int& v1025, unsigned int& v1014)
{
    v1023 = (unsigned char)(-(unsigned char)(v1008));
    v1025 = (unsigned int)(v1014);
}

static __forceinline void Help_2(unsigned int& v1026, int v1008, unsigned int& v1027, unsigned int& v1028, int v1025)
{
    v1026 = (unsigned int)(((unsigned char)(v1008) != (unsigned char)0) ? (unsigned int)(-1) : (unsigned int)0);
    v1027 = (unsigned int)(v1026 & (int)10);
    v1028 = (int)(v1027 + v1025);
}

static __forceinline bool Cond_2(unsigned int v1007)
{
    return v1007 > (unsigned int)6u;
}

unsigned int BSScript_TypeInfo_GetRawType(__int64 self)
{
    unsigned int v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    int v1008;
    __int64 v1009;
    unsigned int v1007;
    unsigned int v1014;
    unsigned char v1023;
    unsigned int v1026;
    int v1025;
    unsigned int v1028;
    unsigned char t6;
    unsigned int v1029;
    unsigned int v1002 = (int)(*(int*)((char*)((__int64)(self))));
    unsigned char t3;
    if (v1002 >= (unsigned int)18) {
        unsigned int v1027;
        v1003 = (unsigned int)(v1002 + (int)(-11));
        if (Cond_1(v1003)) {
            v1004 = (__int64)(*(__int64*)((char*)((__int64)(self))));
            t3 = (unsigned char)((unsigned char)(v1004) & (unsigned char)1);
            if (t3 == (unsigned char)0) {
                v1005 = (__int64)(v1004);
                goto LocalL;
            }
        }
        v1004 = (*(__int64*)((char*)((__int64)(self))));
        v1006 = (__int64)(v1004);
        v1005 = (__int64)(v1006 & (__int64)(-2));
        LocalL:;
        v1007 = (unsigned int)(*(int*)((char*)((__int64)(self))) + (int)(-11));
        if (Cond_2(v1007)) {
            t6 = (unsigned char)((unsigned char)(v1004) & (bool)1u);
            if (t6 == (unsigned char)0) {
                v1008 = (unsigned int)((unsigned int)0);
                goto LCopy;
            }
        }
        v1008 = (unsigned int)((int)1);
        LCopy:;
        v1009 = (__int64)(*(__int64*)((char*)(v1005)));
        v1014 = (int)((IComplexType*)(v1005))->s1((__int64)(v1004), (int)((unsigned int)(v1002)));
        {
            unsigned char& v1023_in1 = v1023;
            int& v1008_in1 = v1008;
            int& v1025_in1 = v1025;
            unsigned int& v1014_in1 = v1014;
            v1023_in1 = (unsigned char)(-(unsigned char)(v1008_in1));
            v1025_in1 = (unsigned int)(v1014_in1);
            Help_2(v1026, v1008, v1027, v1028, v1025);
        }
        return ((int)(v1028));
    } else {
        v1029 = (unsigned int)(v1002);
        return (int)((int)(v1029));
    }
}
}   // namespace ns_BSScript_TypeInfo_GetRawType

// @f4 0x1404de270  game/ai/PlayerCharacter.h:964
namespace ns_PlayerCharacter_GetTotalPlayingTime {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

struct PlayerCharacter {
    uint8_t unk00[0xc08];
    uint64_t iLastPlayingTimeUpdate;
    uint64_t iTotalPlayingTime;
    uint8_t unk0c18[0x1ea];
    uint8_t f0e02;
};

extern "C" uint64_t PlayerCharacter_GetTotalPlayingTime(PlayerCharacter* self)
{
    if ((self->f0e02 & 0x20) == 0) {
        uint64_t now = GetTickCount64();
        self->iTotalPlayingTime += now - self->iLastPlayingTimeUpdate;
    }
    if ((self->f0e02 & 0x20) == 0) {
        self->iLastPlayingTimeUpdate = GetTickCount64();
    }
    return self->iTotalPlayingTime;
}
}   // namespace ns_PlayerCharacter_GetTotalPlayingTime

// @f4 0x1404de2c0  game/ai/camera/PlayerCamera.h:154
unsigned char PlayerCamera_QCameraEquals(void*, int);
void* PlayerCamera_QCameraState(void*, int);

unsigned char PlayerCamera_GetVATSReturnsTo1stPerson(void* self)
{
    uint32_t ret_p2;
    if (PlayerCamera_QCameraEquals(self, 2) != 0)
    {
        void* state = PlayerCamera_QCameraState(self, 0);
        uint32_t count = ((fields::PlayerCamera *)self)->TempReturnStatesA_iSize;
        int32_t found = -1;
        uint32_t index = 0;
        if (count != 0)
        {
            uint64_t offset = 0;
            do
            {
                if (((found) != -0x1))
                    break;
                uint64_t* base;
                if ((*(uint32_t*)((uint8_t*)self + 0x68) & 0x80000000u) != 0)
                    base = (uint64_t*)((uint8_t*)self + 0x70);
                else
                    base = *(uint64_t**)((uint8_t*)self + 0x70);
                if (*(base + offset) == (uint64_t)state)
                    found = (int32_t)index;
                ++offset;
                ++index;

            } while (index < count);
        }
        if (found != -1)
            { ret_p2 = 1; goto exit_p2;
    }

}
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}

// @f4 0x1404de4b0  shared/tesforms/world/TESObjectREFR.h:2054
namespace ns_TESObjectREFR_IsInWater {
class TESObjectREFR;
extern "C" {
    float TESObjectREFR_GetRelevantWaterHeight(void* self);
}

struct TargetObject {
    uint8_t unk00[0xd8];
    float threshold;
};

bool TESObjectREFR_IsInWater(void* self) {
    float val = TESObjectREFR_GetRelevantWaterHeight(self);
    return val > ((TargetObject*)self)->threshold;
}
}   // namespace ns_TESObjectREFR_IsInWater

// @f4 0x1404de5d0  game/ai/ActorState.h:77
// src: REASONED tests whether any selected bits of the field are set.
bool ByteAtCHasMaskBitsWithC0(const uint8_t* fields) {
    return (fields[12] & 0xc0) != 0;
}

// @f4 0x1404de5e0  game/ai/Actor.h:2413
namespace ns_Actor_IsSeatedOnMount {
// The object owning the block pointer at +0x100.  src: reasoned name
class ExtraDataList;
struct Actor {
    char pad00[0x100];
    ExtraDataList* spExtraList;        // +0x100
    char pad108[0x2c];
    uint32_t flags;     // +0x134
    bool IsSeatedOnMount();
};

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
bool BaseExtraList_HasExtra(void* table, uint8_t type);

// Holds a lock that is acquired on construction.  src: reasoned name
struct LockGuard {
    void* lock;

    explicit LockGuard(void* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    void Release()
    {
        if (lock != NULL)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// Checks the flag and runs the guarded lookup.  src: reasoned name
bool Actor::IsSeatedOnMount()
{
    if ((flags & 0xc0000) == 0x80000) {
        char* block = (char*)spExtraList;
        LockGuard guard(block + 0x20);

        bool found = BaseExtraList_HasExtra(block + 8, 0xa9);
        guard.Release();

        if (found)
            return true;
    }

    return false;
}
}   // namespace ns_Actor_IsSeatedOnMount

// @f4 0x1404de6f0  game/ai/ActorState.h:73
namespace ns_ActorState_IsStaggered {
struct ActorState
{
    uint32_t ActorState_IsStaggered() const;

    uint8_t unk00[0xC];
    uint32_t unkBits : 9; // 0x0C
    uint32_t flag : 1;    // bit 9
};

// Returns flag bit 9.
uint32_t ActorState::ActorState_IsStaggered() const
{
    return flag;
}
}   // namespace ns_ActorState_IsStaggered

// @f4 0x1404de700  shared/tesforms/objects/TESObjectWEAP.h:764
namespace ns_TESObjectWEAP_IsTwoHandedWeapon_TESConditionFunctions {
// The object whose signed state byte sits at +0x2cf.  src: reasoned name
struct TESObjectWEAP {
    char unknown000[0x2cf];
    signed char WeaponData_eType;

    bool TESObjectWEAP_IsTwoHandedWeapon_TESConditionFunctions();
};

// True while the state is 5, 6 or 7.
bool TESObjectWEAP::TESObjectWEAP_IsTwoHandedWeapon_TESConditionFunctions()
{
    int s = WeaponData_eType;
    bool result = false;
    switch (s) {
    case 5: case 6: case 7:
        result = true;
        break;
    }
    return result;
}
}   // namespace ns_TESObjectWEAP_IsTwoHandedWeapon_TESConditionFunctions

// @f4 0x1404de720  shared/tesforms/objects/TESObjectWEAP.h:766
// Reasoned: whether a value is in 5..7.
bool TESObjectWEAP_IsTwoHandedWeapon_WEAPON_TYPE(int32_t value)
{
    bool result = false;
    if (value >= 5 && value <= 7)
        result = true;
    return result;
}

// @f4 0x1404de740  bsscript/BSScriptTypeInfo.h:116
namespace ns_BSScript_TypeInfo_MakeNone {
// 8-byte zero-initializer: two stores of the same zero to the same offset,
// one 64-bit wide and one 32-bit wide.
void BSScript_TypeInfo_MakeNone(uint64_t* p)
{
    *p = 0;
    *(uint32_t*)p = 0;
}
}   // namespace ns_BSScript_TypeInfo_MakeNone

// @f4 0x1404de780  shared/misc/BGSActionData.h:78
struct ActionInput {
    uint64_t unk00;
    uint64_t spRef;
    uint64_t spTargetRef;
    uint64_t pAction;
    uint32_t ePriority;
    uint8_t unk24;
    void* QActionData();
};

void* ActionInput::QActionData() {
    return &unk24;
}

// @f4 0x1404de790  shared/tesforms/character/BGSRelationship.h:91
namespace ns_BGSRelationship_QAssociationType {
class BGSAssociationType;
struct BGSRelationship {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pNPC1;
    uint64_t pNPC2;
    BGSAssociationType* pAssocType;
    const BGSAssociationType* QAssociationType();
};

const BGSAssociationType* BGSRelationship::QAssociationType() {
    return pAssocType;
}
}   // namespace ns_BGSRelationship_QAssociationType

// @f4 0x1404de7a0  shared/ai/BGSAttackData.h:74
struct BGSAttackData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t Event;
    uint64_t unk18;
    uint64_t Data_pAttackSpell;
    uint64_t unk28;
    uint64_t unk30;
    BGSKeyword* Data_pAttackType;
    BGSKeyword* QAttackType();
};

BGSKeyword* BGSAttackData::QAttackType() {
    return Data_pAttackType;
}

// @f4 0x1404de7b0  shared/misc/GlobalFunc.h:523
// src: reasoned name

extern unsigned char FixedStrings_strBip01Spine[];

void* FixedStrings_QBip01Spine()
{
    return FixedStrings_strBip01Spine;
}

// @f4 0x1404de7c0  bscore/BSTSmallArray.inl:77
namespace ns_BSTSmallArrayHeapAllocator_104_QBuffer {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_104_QBuffer();
};

void* Cls::BSTSmallArrayHeapAllocator_104_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_104_QBuffer

// @f4 0x1404de7e0  game/ai/Actor.h:2578
namespace ns_Actor_QCheckAddEffectDualCast {
struct Actor
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 pParentCell;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 data_pObjectReference;
    unsigned __int64 unke8;
    unsigned __int64 pLoadedData;
    unsigned __int64 pInventoryList;
    unsigned __int64 spExtraList;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 pPostUpdateDispelList;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 mLock;
    unsigned __int64 pSinksA_pBuffer;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 pPendingRegistersA_pBuffer;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 pPendingUnregistersA_pBuffer;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 pEditorLocForm;
    unsigned __int64 pEditorLocation;
    unsigned __int64 pCurrentProcess;
    unsigned __int64 pActorMover;
    unsigned __int64 pSpeakingAnimArchType;
    unsigned __int64 spMovementController;
    unsigned __int64 pInitialPackage;
    unsigned __int64 pCombatController;
    unsigned __int64 pVendorFaction;
    unsigned __int64 AVStorage_BaseValuesA_pBuffer;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 AVStorage_ModifiersA_pBuffer;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 AVStorage_AVLock;
    unsigned __int64 pExclusiveBranch;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    unsigned __int64 unk3a0;
    unsigned __int64 unk3a8;
    unsigned __int64 unk3b0;
    unsigned __int64 AddedSpellsA_ExtendedBuffer_Core_Buffer;
    unsigned __int64 unk3c0;
    unsigned __int64 unk3c8;
    unsigned __int64 unk3d0;
    unsigned __int64 unk3d8;
    unsigned __int64 unk3e0;
    unsigned __int64 unk3e8;
    unsigned __int64 unk3f0;
    unsigned __int64 unk3f8;
    unsigned __int64 unk400;
    unsigned __int64 pCastPowerItems;
    unsigned __int64 pSelectedPower;
    unsigned __int64 pRace;
    unsigned __int64 pPerks;
    unsigned __int64 spBiped;
    unsigned __int64 unk430;
    unsigned int PerkArrayLock_uiLock;
    unsigned int uiFlags;
    unsigned char QCheckAddEffectDualCast() const;
};
unsigned char Actor::QCheckAddEffectDualCast() const
{
    unsigned char bits = static_cast<unsigned char>(uiFlags >> 30);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_Actor_QCheckAddEffectDualCast

// @f4 0x1404de7f0  game/ai/PlayerCharacter.h:1195
namespace ns_PlayerCharacter_QCommandWaitMarker {
// PlayerCharacter_QCommandWaitMarker: returns the 32-bit handle at +0x6C4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct PlayerCharacter {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    uint64_t spExtraList;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t pPostUpdateDispelList;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t pEditorLocForm;  // 2F0
    uint64_t pEditorLocation;  // 2F8
    uint64_t pCurrentProcess;  // 300
    uint64_t pActorMover;  // 308
    uint64_t pSpeakingAnimArchType;  // 310
    uint64_t spMovementController;  // 318
    uint64_t pInitialPackage;  // 320
    uint64_t pCombatController;  // 328
    uint64_t pVendorFaction;  // 330
    uint64_t AVStorage_BaseValuesA_pBuffer;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t AVStorage_ModifiersA_pBuffer;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t AVStorage_AVLock;  // 368
    uint64_t pExclusiveBranch;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t AddedSpellsA_ExtendedBuffer_Core_Buffer;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t pCastPowerItems;  // 408
    uint64_t pSelectedPower;  // 410
    uint64_t pRace;  // 418
    uint64_t pPerks;  // 420
    uint64_t spBiped;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t mLock;  // 5D0
    uint64_t pSinksA_pBuffer;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t pPendingRegistersA_pBuffer;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t pPendingUnregistersA_pBuffer;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t ActorToDisplayOnHUDLock;  // 628
    uint64_t QuestTargetLock;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t CrimeGoldMap_pTerminator;  // 650
    uint64_t unk658;  // 658
    uint64_t CrimeGoldMap_pTable;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t StolenItemValueMap_pTerminator;  // 680
    uint64_t unk688;  // 688
    uint64_t StolenItemValueMap_pTable;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint32_t unk6C0;  // 6C0
    uint32_t hCommandWaitMarker;  // 6C4

    Handle PlayerCharacter_QCommandWaitMarker();
};

Handle PlayerCharacter::PlayerCharacter_QCommandWaitMarker()
{
    return Handle(hCommandWaitMarker);
}
}   // namespace ns_PlayerCharacter_QCommandWaitMarker

// @f4 0x1404de800  bsscript/BSScriptTypeInfo.h:198
namespace ns_BSScript_TypeInfo_QComplexTypePtr {
// BSScript::TypeInfo::QComplexTypePtr  // src: PDB 1.10.155

namespace BSScript
{
	class IComplexType;

	// Array type codes; ARRAY_TYPE_MAX is the first code that stores a complex type pointer.  // src: PDB 1.10.155
	enum
	{
		ARRAY_TYPE_FIRST = 11,
		ARRAY_TYPE_LAST = 17,
		ARRAY_TYPE_MAX = 18,
	};

	// A type code below ARRAY_TYPE_MAX names a plain value type, which has no complex type behind it.
	class TypeInfo
	{
	public:
		union TypeData
		{
			uint32_t eRawType;
			uintptr_t pComplexTypeInfo;
		};

		IComplexType* QComplexTypePtr();  // src: PDB 1.10.155

		TypeData uData;
	};

	IComplexType* TypeInfo::QComplexTypePtr()
	{
		if (uData.eRawType >= ARRAY_TYPE_MAX)
		{
			// An array code, or a pointer whose low bit marks it as a value type to be cleared.
			if (uData.eRawType - ARRAY_TYPE_FIRST <= ARRAY_TYPE_LAST - ARRAY_TYPE_FIRST ||
			    (uData.pComplexTypeInfo & 1) != 0)
				return (IComplexType*)(uData.pComplexTypeInfo & ~(uintptr_t)1);

			return (IComplexType*)uData.pComplexTypeInfo;
		}
		return nullptr;
	}
}
}   // namespace ns_BSScript_TypeInfo_QComplexTypePtr

// @f4 0x1404de830  shared/tesforms/gameplay/TESConditionFunctions.cpp:1459
namespace ns_GetItemCountFunctor_QCount {
// Stand-in for the pointed-to type until include/ defines it.
struct GetItemCountFunctor {
    uint8_t unknown0[32];
    int uiCount;
    int QCount();
};

// Reads the value through argument 1.
int GetItemCountFunctor::QCount() { return uiCount; }
}   // namespace ns_GetItemCountFunctor_QCount

// @f4 0x1404de840  shared/tesforms/character/TESIdleManager.h:193
namespace ns_TESIdleManager_QCurrentActionData {
class BGSActionData;
// The per-thread pointer at .tls offset 0x8a0.  src: reasoned name
extern "C" __declspec(thread) void* TESIdleManager_pCurrentActionData;

// Returns the thread's current value.
// src: reasoned name
void* TESIdleManager_QCurrentActionData()
{
    return TESIdleManager_pCurrentActionData;
}
}   // namespace ns_TESIdleManager_QCurrentActionData

// @f4 0x1404de860  game/ai/PlayerCharacter.h:637
namespace ns_PlayerCharacter_QCurrentAlchemyEffect {
class EffectSetting;
struct PlayerCharacter {
    char m_pad_0x0[0xd18];
    EffectSetting* pCurrentAlchemyEffect;
    EffectSetting* QCurrentAlchemyEffect();
};

EffectSetting* PlayerCharacter::QCurrentAlchemyEffect() { return pCurrentAlchemyEffect; }
}   // namespace ns_PlayerCharacter_QCurrentAlchemyEffect

// @f4 0x1404de870  game/ai/PlayerCharacter.h:634
namespace ns_PlayerCharacter_QCurrentAlchemyIsPoison {
struct PlayerCharacter
{
	char pad00[0xdff];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
    bool QCurrentAlchemyIsPoison() const;
};

bool PlayerCharacter::QCurrentAlchemyIsPoison() const
{
	return ucField;
}
}   // namespace ns_PlayerCharacter_QCurrentAlchemyIsPoison

// @f4 0x1404de880  game/ai/combat/HitData.h:111
namespace ns_HitData_QDamageLimb {
struct HitData {
    char m_pad[0xd0];
    int eDamageLimb;
    int QDamageLimb();
};

int HitData::QDamageLimb() { return eDamageLimb; }
}   // namespace ns_HitData_QDamageLimb

// @f4 0x1404de890  game/ai/ActorState.h:139
// Reasoned: whether the 4-bit mode in bits 14-17 of the flags at 0x0c is 6 or 8.
struct ActorState_QGunSighted_Object
{
    bool ActorState_QGunSighted() const;

    uint8_t  unk00[0xc];
    uint32_t unkLow : 14; // 0x0c
    uint32_t mode : 4;    // bits 14-17
    uint32_t unkHigh : 14;
};

bool ActorState_QGunSighted_Object::ActorState_QGunSighted() const
{
    return mode == 6 || mode == 8;
}

// @f4 0x1404de8b0  game/ai/ActorState.h:134
namespace ns_ActorState_QGunState {
// An object with packed flags at +0xc.  src: reasoned name
struct ActorState {
    char unknown000[0xc];
    uint32_t bits;

    uint32_t ActorState_QGunState() const;
};

// The 4-bit field at bit 14.
uint32_t ActorState::ActorState_QGunState() const
{
    return (bits >> 14) & 15;
}
}   // namespace ns_ActorState_QGunState

// @f4 0x1404de8c0  shared/tesforms/objects/TESObjectWEAP.h:1014
namespace ns_TESObjectWEAP_QHoldInputToPower {
struct InstanceData
{
    bool IsSet() const { return flag ? true : false; }
    uint8_t  unk00[0x110];
    uint32_t unkLow : 11;
    uint32_t flag   : 1;
    uint32_t unkHigh : 20;
};

// Reasoned: the flag of the given object (bit 11 at 0x110), or this object's own (bit 11 at 0x2a8).
struct TESObjectWEAP
{
    bool TESObjectWEAP_QHoldInputToPower(const InstanceData* other) const;
    bool IsSet() const { return flag ? true : false; }

    uint8_t  unk00[0x2a8];
    uint32_t unkLow : 11;
    uint32_t flag   : 1;
    uint32_t unkHigh : 20;
};

bool TESObjectWEAP::TESObjectWEAP_QHoldInputToPower(const InstanceData* apData) const
{
    if (apData)
        return apData->IsSet();
    return IsSet();
}
}   // namespace ns_TESObjectWEAP_QHoldInputToPower

// @f4 0x1404de8e0  shared/camera/TESCameraState.h:47
// Stand-in for the pointed-to type until include/ defines it.
struct TESCameraState {
    uint8_t unknown0[32];
    int uiID;
    int QID();
};

// Reads the value through argument 1.
int TESCameraState::QID() { return uiID; }

// @f4 0x1404de8f0  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_QInstance {
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;

void* BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_CombatManager;
}
}   // namespace ns_BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x1404de900  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_PipboyManager_BSTSingletonSDMOpStaticBuffer_QInstance {
extern void* BSTSingletonSDMBase_pinstanceS_PipboyManager;

void* BSTSingletonSDM_PipboyManager_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_PipboyManager;
}
}   // namespace ns_BSTSingletonSDM_PipboyManager_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x1404de910  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_CombatManager {
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;

void* BSTSingletonSDMBase_QInstance_CombatManager()
{
    return BSTSingletonSDMBase_pinstanceS_CombatManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_CombatManager

// @f4 0x1404de920  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_PipboyManager {
extern void* BSTSingletonSDMBase_pinstanceS_PipboyManager;

void* BSTSingletonSDMBase_QInstance_PipboyManager()
{
    return BSTSingletonSDMBase_pinstanceS_PipboyManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_PipboyManager

// @f4 0x1404de930  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_CombatManager {
// src: reasoned name

extern unsigned char BSTSingletonSDMBase_pinstanceS_CombatManager[];

void* BSTSingletonSDMBase_QInstancePtr_CombatManager()
{
    return BSTSingletonSDMBase_pinstanceS_CombatManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_CombatManager

// @f4 0x1404de940  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_PipboyManager {
// src: reasoned name

extern unsigned char BSTSingletonSDMBase_pinstanceS_PipboyManager[];

void* BSTSingletonSDMBase_QInstancePtr_PipboyManager()
{
    return BSTSingletonSDMBase_pinstanceS_PipboyManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_PipboyManager

// @f4 0x1404de950  bsscript/BSScriptTypeInfo.h:130
// Reasoned: whether a kind is 11-17, or an odd kind from 18 on.
struct BSScript_TypeInfo_QIsArrayType_Object
{
    bool BSScript_TypeInfo_QIsArrayType() const;
    uint32_t kind; // 0x00
};

bool BSScript_TypeInfo_QIsArrayType_Object::BSScript_TypeInfo_QIsArrayType() const
{
    uint32_t k = kind;
    if (k - 11 <= 6 || (k >= 18 && (k & 1)))
        return true;
    return false;
}

// @f4 0x1404de970  bsscript/BSScriptTypeInfo.h:191
namespace ns_BSScript_TypeInfo_QIsTypePtr {
bool BSScript_TypeInfo_QIsTypePtr(const unsigned int* value)
{
    return *value >= 0x12u;
}
}   // namespace ns_BSScript_TypeInfo_QIsTypePtr

// @f4 0x1404de980  shared/formcomponents/BGSMod_Template.h:255
namespace ns_BGSMod_Template_Item_QKeywordCount {
struct Item {
    uint64_t unk00;
    uint64_t strFullName;
    uint64_t pBuffer;
    uint64_t unk18;
    uint64_t pParentTemplate;
    uint64_t pNameKeywordA;
    uint32_t unk30;
    uint8_t cKeywords;
    unsigned int QKeywordCount();
};

unsigned int Item::QKeywordCount() {
    return cKeywords;
}
}   // namespace ns_BGSMod_Template_Item_QKeywordCount

// @f4 0x1404de990  shared/tesforms/world/BGSLocation.h:304
// Reasoned: whether the count at 0x108 is positive.
struct BGSLocation_QLoaded_Object
{
    bool BGSLocation_QLoaded() const;

    uint8_t          unk000[0x108];
    volatile int32_t count; // 0x108, updated by other threads
};

bool BGSLocation_QLoaded_Object::BGSLocation_QLoaded() const
{
    return count > 0;
}

// @f4 0x1404de9a0  bsscript/BSScriptObjectTypeInfo.h:105
namespace ns_BSScript_ObjectTypeInfo_QName {
struct ObjectTypeInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    void* QName();
};

void* ObjectTypeInfo::QName() {
    return &unk10;
}
}   // namespace ns_BSScript_ObjectTypeInfo_QName

// @f4 0x1404de9b0  game/ai/Actor.h:738
namespace ns_Actor_QNoBleedoutRecovery {
struct Actor
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 pParentCell;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 data_pObjectReference;
    unsigned __int64 unke8;
    unsigned __int64 pLoadedData;
    unsigned __int64 pInventoryList;
    unsigned __int64 spExtraList;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 pPostUpdateDispelList;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 mLock;
    unsigned __int64 pSinksA_pBuffer;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 pPendingRegistersA_pBuffer;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 pPendingUnregistersA_pBuffer;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 pEditorLocForm;
    unsigned __int64 pEditorLocation;
    unsigned __int64 pCurrentProcess;
    unsigned __int64 pActorMover;
    unsigned __int64 pSpeakingAnimArchType;
    unsigned __int64 spMovementController;
    unsigned __int64 pInitialPackage;
    unsigned __int64 pCombatController;
    unsigned __int64 pVendorFaction;
    unsigned __int64 AVStorage_BaseValuesA_pBuffer;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 AVStorage_ModifiersA_pBuffer;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 AVStorage_AVLock;
    unsigned __int64 pExclusiveBranch;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    unsigned __int64 unk3a0;
    unsigned __int64 unk3a8;
    unsigned __int64 unk3b0;
    unsigned __int64 AddedSpellsA_ExtendedBuffer_Core_Buffer;
    unsigned __int64 unk3c0;
    unsigned __int64 unk3c8;
    unsigned __int64 unk3d0;
    unsigned __int64 unk3d8;
    unsigned __int64 unk3e0;
    unsigned __int64 unk3e8;
    unsigned __int64 unk3f0;
    unsigned __int64 unk3f8;
    unsigned __int64 unk400;
    unsigned __int64 pCastPowerItems;
    unsigned __int64 pSelectedPower;
    unsigned __int64 pRace;
    unsigned __int64 pPerks;
    unsigned __int64 spBiped;
    unsigned __int64 unk430;
    unsigned int PerkArrayLock_uiLock;
    unsigned int uiFlags;
    unsigned char QNoBleedoutRecovery() const;
};
unsigned char Actor::QNoBleedoutRecovery() const
{
    unsigned char bits = static_cast<unsigned char>(uiFlags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_Actor_QNoBleedoutRecovery

// @f4 0x1404de9c0  bsscript/BSScriptObject.h:83
namespace ns_BSScript_Object_QObjectType {
class NiRefObject {
public:
  virtual ~NiRefObject();
  long refCount;
};
struct CapturedNiPointer {
  uint64_t unknown00;
  NiRefObject *value;
};
// src: reasoned assignment of a captured intrusive reference.
void AssignCapturedNiPointer(const CapturedNiPointer *capture,
                             NiRefObject **arType) {
  NiRefObject *value = capture->value;
  NiRefObject *previous = *arType;
  if (value != previous) {
    if (value)
      _InterlockedIncrement(&value->refCount);
    *arType = value;
    if (previous && !_InterlockedDecrement(&previous->refCount))
      delete previous;
  }
}
}   // namespace ns_BSScript_Object_QObjectType

// @f4 0x1404de9f0  bshavok/bhkCharacterController.h:592
void* bhkCharacterController_QOutVelocity(void* a)
{
    return (uint8_t*)a + 0x160;
}

// @f4 0x1404dea00  bsscript/BSScriptObjectTypeInfo.h:109
namespace ns_BSScript_ObjectTypeInfo_QParent {
struct ObjectTypeInfo {
    virtual void* Destroy(unsigned int flags);

    volatile long refCount;
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            Destroy(1);
    }
};

struct Source {
    char pad[0x18];
    ObjectTypeInfo* target;
};

void BSScript_ObjectTypeInfo_QParent(Source* self, ObjectTypeInfo** apParent) {
    ObjectTypeInfo* incoming = self->target;
    ObjectTypeInfo* old = *apParent;
    if (incoming != old) {
        if (incoming)
            incoming->IncRef();
        *apParent = incoming;
        if (old)
            old->DecRef();
    }
}

float GetValue(Source* self) {
    return *(float*)((char*)self + 0xc0);
}
}   // namespace ns_BSScript_ObjectTypeInfo_QParent

// @f4 0x1404dea30  game/ai/combat/VATS.h:137
namespace ns_VATS_QPlaybackTimer {
struct VATS {
    char m_pad_0x0[0xc0];
    float fVATSPlaybackTimer;
    float QPlaybackTimer();
};

float VATS::QPlaybackTimer() { return fVATSPlaybackTimer; }
}   // namespace ns_VATS_QPlaybackTimer

// @f4 0x1404dea40  game/ai/Actor.h:1831
namespace ns_Actor_QProtected {
struct Actor
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 pParentCell;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 data_pObjectReference;
    unsigned __int64 unke8;
    unsigned __int64 pLoadedData;
    unsigned __int64 pInventoryList;
    unsigned __int64 spExtraList;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 pPostUpdateDispelList;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 mLock;
    unsigned __int64 pSinksA_pBuffer;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 pPendingRegistersA_pBuffer;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 pPendingUnregistersA_pBuffer;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 pEditorLocForm;
    unsigned __int64 pEditorLocation;
    unsigned __int64 pCurrentProcess;
    unsigned __int64 pActorMover;
    unsigned __int64 pSpeakingAnimArchType;
    unsigned __int64 spMovementController;
    unsigned __int64 pInitialPackage;
    unsigned __int64 pCombatController;
    unsigned __int64 pVendorFaction;
    unsigned __int64 AVStorage_BaseValuesA_pBuffer;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 AVStorage_ModifiersA_pBuffer;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 AVStorage_AVLock;
    unsigned __int64 pExclusiveBranch;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    unsigned __int64 unk3a0;
    unsigned __int64 unk3a8;
    unsigned __int64 unk3b0;
    unsigned __int64 AddedSpellsA_ExtendedBuffer_Core_Buffer;
    unsigned __int64 unk3c0;
    unsigned __int64 unk3c8;
    unsigned __int64 unk3d0;
    unsigned __int64 unk3d8;
    unsigned __int64 unk3e0;
    unsigned __int64 unk3e8;
    unsigned __int64 unk3f0;
    unsigned __int64 unk3f8;
    unsigned __int64 unk400;
    unsigned __int64 pCastPowerItems;
    unsigned __int64 pSelectedPower;
    unsigned __int64 pRace;
    unsigned __int64 pPerks;
    unsigned __int64 spBiped;
    unsigned __int64 unk430;
    unsigned int PerkArrayLock_uiLock;
    unsigned int uiFlags;
    unsigned char QProtected() const;
};
unsigned char Actor::QProtected() const
{
    unsigned char bits = static_cast<unsigned char>(uiFlags >> 19);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_Actor_QProtected

// @f4 0x1404dea50  game/interface/PipboyManager.h:84
    struct PipboyManager { char m_pad[1];
    PipboyManager* QRadioController();
};
PipboyManager* PipboyManager::QRadioController() { return (PipboyManager*)((char*)this + 0x1ac); }

// @f4 0x1404dea60  game/interface/PipboyRadioController.h:26

float PipboyRadioController::QRadioTargetFreq() {
    return fChaseStation;
}

// @f4 0x1404dea70  shared/ai/BGSProcessContext.h:143
namespace ns_BGSVisitProceduresCheckGuardWarnTarget_QResult {
struct BGSVisitProceduresCheckGuardWarnTarget {
    uint64_t unk00;
    uint64_t rFormList;
    uint8_t bResult;
    unsigned int QResult();
};

unsigned int BGSVisitProceduresCheckGuardWarnTarget::QResult() {
    return bResult;
}
}   // namespace ns_BGSVisitProceduresCheckGuardWarnTarget_QResult

// @f4 0x1404dea80  shared/misc/MiscStats.h:70
namespace ns_MiscStatManager_FindStatByCRC_QResult {
struct FindStatByCRC {
    uint64_t unk00;
    uint8_t unk08;
    void* QResult();
};

void* FindStatByCRC::QResult() {
    return &unk08;
}
}   // namespace ns_MiscStatManager_FindStatByCRC_QResult

// @f4 0x1404dea90  game/ai/Actor.h:734
namespace ns_Actor_QRunningScenePackage {
struct Actor
{
    bool Actor_QRunningScenePackage() const;

    uint8_t unk00[0x43C];
    bool flag : 1; // 0x43C, bit 0
};

// Whether flag bit 0 is set.
bool Actor::Actor_QRunningScenePackage() const
{
    return flag;
}
}   // namespace ns_Actor_QRunningScenePackage

// @f4 0x1404deaa0  game/ai/detection/DetectionDefs.h:83
struct DetectionLevels {
    uint16_t sVisualLevel;
    int16_t sSoundLevel;
    int QSoundDetectionLevel();
};

int DetectionLevels::QSoundDetectionLevel() {
    return sSoundLevel;
}

// @f4 0x1404deab0  game/ai/detection/DetectionState.h:36
namespace ns_DetectionState_QSoundDetectionLevel {
struct DetectionState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t fDetectionRunTimeStamp;
    uint16_t DetectionLevel_sVisualLevel;
    int16_t DetectionLevel_sSoundLevel;
    int QSoundDetectionLevel();
};

int DetectionState::QSoundDetectionLevel() {
    return DetectionLevel_sSoundLevel;
}
}   // namespace ns_DetectionState_QSoundDetectionLevel

// @f4 0x1404deac0  shared/ai/PackageDataCustom.h:76
namespace ns_TESCustomPackageData_QTemplateParent {
class TESPackage;
struct TESCustomPackageData {
    uint64_t unk00;
    uint64_t Data_pDataA;
    uint64_t Data_pUIDsA;
    uint64_t unk18;
    uint64_t pProcedureTree;
    uint64_t spNameMap;
    TESPackage* pTemplateParent;
    const TESPackage* QTemplateParent();
};

const TESPackage* TESCustomPackageData::QTemplateParent() {
    return pTemplateParent;
}
}   // namespace ns_TESCustomPackageData_QTemplateParent

// @f4 0x1404dead0  bsscript/BSScriptVariable.h:88
// Returns the object itself.
void* BSScript_Variable_QType(void* self) { return self; }

// @f4 0x1404deae0  game/ai/Actor.h:1183
namespace ns_Actor_QUnderWater {
struct Actor
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 pParentCell;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 data_pObjectReference;
    unsigned __int64 unke8;
    unsigned __int64 pLoadedData;
    unsigned __int64 pInventoryList;
    unsigned __int64 spExtraList;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 pPostUpdateDispelList;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 mLock;
    unsigned __int64 pSinksA_pBuffer;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 pPendingRegistersA_pBuffer;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 pPendingUnregistersA_pBuffer;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 pEditorLocForm;
    unsigned __int64 pEditorLocation;
    unsigned __int64 pCurrentProcess;
    unsigned __int64 pActorMover;
    unsigned __int64 pSpeakingAnimArchType;
    unsigned __int64 spMovementController;
    unsigned __int64 pInitialPackage;
    unsigned __int64 pCombatController;
    unsigned __int64 pVendorFaction;
    unsigned __int64 AVStorage_BaseValuesA_pBuffer;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 AVStorage_ModifiersA_pBuffer;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 AVStorage_AVLock;
    unsigned __int64 pExclusiveBranch;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    unsigned __int64 unk3a0;
    unsigned __int64 unk3a8;
    unsigned __int64 unk3b0;
    unsigned __int64 AddedSpellsA_ExtendedBuffer_Core_Buffer;
    unsigned __int64 unk3c0;
    unsigned __int64 unk3c8;
    unsigned __int64 unk3d0;
    unsigned __int64 unk3d8;
    unsigned __int64 unk3e0;
    unsigned __int64 unk3e8;
    unsigned __int64 unk3f0;
    unsigned __int64 unk3f8;
    unsigned __int64 unk400;
    unsigned __int64 pCastPowerItems;
    unsigned __int64 pSelectedPower;
    unsigned __int64 pRace;
    unsigned __int64 pPerks;
    unsigned __int64 spBiped;
    unsigned __int64 unk430;
    unsigned int PerkArrayLock_uiLock;
    unsigned int uiFlags;
    unsigned char QUnderWater() const;
};
unsigned char Actor::QUnderWater() const
{
    unsigned char bits = static_cast<unsigned char>(uiFlags >> 31);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_Actor_QUnderWater

// @f4 0x1404deaf0  shared/formcomponents/TESActorBaseData.h:263
struct TESActorBaseData
{
    unsigned __int64 unk00;
    unsigned int actorData_iActorBaseFlags;
    unsigned char QUnique() const;
};
unsigned char TESActorBaseData::QUnique() const
{
    unsigned char bits = static_cast<unsigned char>(actorData_iActorBaseFlags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}

// @f4 0x1404deb00  game/ai/detection/DetectionDefs.h:82
namespace ns_DetectionLevels_QVisualDetectionLevel {
// Stand-in for the owner class until include/ defines it.
struct DetectionLevels {
    int16_t sVisualLevel;
    int QVisualDetectionLevel();
};

// Reads the object's signed 16-bit field.
int DetectionLevels::QVisualDetectionLevel()
{
    return sVisualLevel;
}
}   // namespace ns_DetectionLevels_QVisualDetectionLevel

// @f4 0x1404deb10  game/ai/detection/DetectionState.h:35
namespace ns_DetectionState_QVisualDetectionLevel {
struct DetectionState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t fDetectionRunTimeStamp;
    int16_t DetectionLevel_sVisualLevel;
    int QVisualDetectionLevel();
};

int DetectionState::QVisualDetectionLevel() {
    return DetectionLevel_sVisualLevel;
}
}   // namespace ns_DetectionState_QVisualDetectionLevel

// @f4 0x1404deb20  game/ai/Actor.h:938
namespace ns_Actor_QVoiceTimer {
float Actor_QVoiceTimer(const Actor* self)
{
    return self->fVoiceTimer;
}
}   // namespace ns_Actor_QVoiceTimer

// @f4 0x1404deb30  shared/ai/ActorValue.h:308
namespace ns_ActorValue_QWORKSHOP_PLAYER_OWNED {
// ActorValue_QWORKSHOP_PLAYER_OWNED: the pointer at +0x3A0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    void*    value;  // 3A0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QWORKSHOP_PLAYER_OWNED()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QWORKSHOP_PLAYER_OWNED

// @f4 0x1404deb70  bssystem/BSTSmartPointer.h:428
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Object_dtor(void*);
uint32_t BSScript_Object_DecRef(void*);

void BSTSmartPointerIntrusiveRefCount_BSScript_Object_Release(void* object)
{
    if (object != 0) {
        if (BSScript_Object_DecRef(object) == 0) {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
        }
    }
}

// @f4 0x1404debf0  game/ai/PlayerCharacter.h:950
void PlayerCharacter_ResetLastPlayingTimeUpdate(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0xe02);
    if ((value1 & 0x20) != 0) {
        return;
    }
    const uint64_t callResult1 = GetTickCount64();
    *reinterpret_cast<uint64_t*>(self + 0xc08) = callResult1;
    return;
}

// @f4 0x1404dec20  game/ai/PlayerCharacter.h:957
namespace ns_PlayerCharacter_UpdateTotalPlayingTime {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64(void);

struct PlayerCharacter {
    uint8_t unk0000[0xc08];
    uint64_t iLastPlayingTimeUpdate;
    uint64_t iTotalPlayingTime;
    uint8_t unk0c18[0x1ea];
    uint8_t unk0e02;
};

extern "C" void PlayerCharacter_UpdateTotalPlayingTime(PlayerCharacter* self)
{
    if ((self->unk0e02 & 0x20) == 0) {
        unsigned long long now = GetTickCount64();
        self->iTotalPlayingTime += now - self->iLastPlayingTimeUpdate;
    }
    if ((self->unk0e02 & 0x20) == 0) {
        self->iLastPlayingTimeUpdate = GetTickCount64();
    }
}
}   // namespace ns_PlayerCharacter_UpdateTotalPlayingTime

// @f4 0x1404dec70  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_f95be250 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_f95be250;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_f95be250e8271d8ad375030edbfb2dd7>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_f95be250_Copy(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_f95be250;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_f95be250

// @f4 0x1404ded10  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_f95be250 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_f95be250...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaf95be250FuncImpl
{
    virtual Lambdaf95be250FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaf95be250FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaf95be250FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaf95be250FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_f95be250

// @f4 0x1404ded70  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_f95be250 {
void TESConditionFunctions_lambda_f95be250_operator_call(void*, void*);

void std_Func_impl_Do_call_lambda_f95be250(void* rcx, void* _V0)
{
    _V0 = *(void**)_V0;
    rcx = (void*)((uintptr_t)rcx + 8);
    TESConditionFunctions_lambda_f95be250_operator_call(rcx, _V0);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_f95be250

// @f4 0x1404ded80  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_f95be250_0_Get_TESConditionFunctions(void* self) { return self; }

// @f4 0x1404ded90  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_f95be250_0_Get_TESConditionFunctions_2(void* self) { return self; }

// @f4 0x1404deda0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_f95be250 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_f95be250(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_f95be250

// @f4 0x1404dedb0  VC/functional:515
struct ObjectWithPointer18 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *pointer18;
};

bool std_Func_class_Local_BSContainer_ForEachResult(ObjectWithPointer18 *object) {
  return object->pointer18 == static_cast<void *>(object);
}

// @f4 0x1404dedc0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_f95be250 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_f95be250;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_f95be250e8271d8ad375030edbfb2dd7>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_f95be250_Move(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_f95be250;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_f95be250

// @f4 0x1404dee70  VC/functional:239
namespace ns_std_Func_impl_Target_type_lambda_f95be250 {
// src: reasoned name

extern unsigned char lambda_f95be250_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_f95be250()
{
    return lambda_f95be250_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_f95be250

// @f4 0x1404dee80  VC/functional:515
namespace ns_std_Func_class_Tidy_BSContainer_ForEachResult {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSContainer_ForEachResult(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSContainer_ForEachResult

// @f4 0x1404deec0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_f95be250 {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
class ScrapHeap;
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t alignment);

// src: thread scrap heap allocation with a 56-byte element stride and 8-byte alignment.
void* AllocateScrapRecords(void*, size_t aiCount)
{
    const size_t recordSize = 56;
    const size_t bytes = aiCount * recordSize;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_f95be250

// @f4 0x1404def10  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_f95be250 {
class MemoryManager;
class ScrapHeap;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* allocation);

// src: thread scrap heap lookup followed by deallocation through the returned heap.
void FreeScrapRecords(void*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_f95be250

// @f4 0x1429d0dd0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions

// @f4 0x1429d0e00  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESConditionFunctions()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d0e10  bscore/bstsingleton.h:138
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESConditionFunctions {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESConditionFunctions

// @f4 0x1429d0e60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionFunctions

// @f4 0x1429d0e70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionFunctions

// @f4 0x1429d0e80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionFunctions

// @f4 0x1429d0e90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESConditionFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESConditionFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESConditionFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESConditionFunctions

// @f4 0x1429d0ea0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionFunctions

// @f4 0x1429d0eb0  bsresource/bsresourcestreamer.h:162
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionFunctions);
}

// @f4 0x1429d0ec0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESConditionFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESConditionFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESConditionFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESConditionFunctions

// @f4 0x1429d0ed0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESConditionFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESConditionFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESConditionFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESConditionFunctions

// @f4 0x1429d0ee0  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions();

void init_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions

// @f4 0x1429d0ef0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float real_41700000;
extern float DEG_15_TESConditionFunctions;

void init_DEG_15_TESConditionFunctions()
{
	DEG_15_TESConditionFunctions = real_41700000 * DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_DEG_15_TESConditionFunctions

// @f4 0x1429d0f10  bscore/bscoremath.h:56
namespace ns_init_DEG_180_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float real_43340000;
extern float DEG_180_TESConditionFunctions;

void init_DEG_180_TESConditionFunctions()
{
	DEG_180_TESConditionFunctions = real_43340000 * DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_DEG_180_TESConditionFunctions

// @f4 0x1429d0f30  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESConditionFunctions {
extern float DEG_TO_RAD_TESConditionFunctions;
extern float DEG_1_TESConditionFunctions;

void init_DEG_1_TESConditionFunctions()
{
    DEG_1_TESConditionFunctions = DEG_TO_RAD_TESConditionFunctions;
}
}   // namespace ns_init_DEG_1_TESConditionFunctions

// @f4 0x1429d0f50  bscore/bscoremath.h:57
namespace ns_init_DEG_270_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float real_43870000;
extern float DEG_270_TESConditionFunctions;

void init_DEG_270_TESConditionFunctions()
{
	DEG_270_TESConditionFunctions = real_43870000 * DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_DEG_270_TESConditionFunctions

// @f4 0x1429d0f70  bscore/bscoremath.h:58
namespace ns_init_DEG_360_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float real_43b40000;
extern float DEG_360_TESConditionFunctions;

void init_DEG_360_TESConditionFunctions()
{
	DEG_360_TESConditionFunctions = real_43b40000 * DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_DEG_360_TESConditionFunctions

// @f4 0x1429d0f90  bscore/bscoremath.h:49
namespace ns_init_DEG_45_TESConditionFunctions {
// dynamic initializer for DEG_45  // src: PDB 1.10.155
extern const float real_42340000;
extern float DEG_1_TESConditionFunctions;
extern float DEG_45_TESConditionFunctions;

void init_DEG_45_TESConditionFunctions()
{
    DEG_45_TESConditionFunctions = real_42340000 * DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_DEG_45_TESConditionFunctions

// @f4 0x1429d0fb0  bscore/bscoremath.h:52
namespace ns_init_DEG_90_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float real_42b40000;
extern float DEG_90_TESConditionFunctions;

void init_DEG_90_TESConditionFunctions()
{
	DEG_90_TESConditionFunctions = real_42b40000 * DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_DEG_90_TESConditionFunctions

// @f4 0x1429d0fd0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESConditionFunctions[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESConditionFunctions()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESConditionFunctions, 0);
}

// @f4 0x1429d1040  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESConditionFunctions {
extern float fHk2BSScaleSC_TESConditionFunctions;
extern float fBS2HkScaleSC_TESConditionFunctions;

float init_bhkConvert_fBS2HkScaleSC_TESConditionFunctions()
{
    fBS2HkScaleSC_TESConditionFunctions = 1.0f / fHk2BSScaleSC_TESConditionFunctions;
    return 1.0f / fHk2BSScaleSC_TESConditionFunctions;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESConditionFunctions

// @f4 0x1429d1060  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESConditionFunctions {
extern float DEG_15_TESConditionFunctions;
extern float fMaxAngleToConsiderForwardC_TESConditionFunctions;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESConditionFunctions()
{
    fMaxAngleToConsiderForwardC_TESConditionFunctions = DEG_15_TESConditionFunctions;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESConditionFunctions

// @f4 0x1429d1080  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionFunctions {
extern float DEG_15_TESConditionFunctions;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionFunctions;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionFunctions()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionFunctions = DEG_15_TESConditionFunctions;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionFunctions

// @f4 0x1429d10a0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float fSmallAngleS_TESConditionFunctions;

void init_Movement_Constants_fSmallAngleS_TESConditionFunctions()
{
    fSmallAngleS_TESConditionFunctions = DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESConditionFunctions

// @f4 0x1429d10c0  bspathfinding/MovementDefines.h:208
extern float DEG_1_TESConditionFunctions;
extern float fSmallAngleSpeedS_TESConditionFunctions;

void init_Movement_Constants_fSmallAngleSpeedS_TESConditionFunctions()
{
    fSmallAngleSpeedS_TESConditionFunctions = DEG_1_TESConditionFunctions;
}

// @f4 0x1429d10e0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_TESConditionFunctions;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_TESConditionFunctions, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions

// @f4 0x1429d1110  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_TESConditionFunctions[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions();

void init_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions()
{
    BSFixedString_ctor_char(sEmptyStateNameC_TESConditionFunctions, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions

// @f4 0x1429d1140  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_TESConditionFunctions {
class BSFixedString;

extern BSFixedString sSelfVarNameC_TESConditionFunctions;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_TESConditionFunctions();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_TESConditionFunctions()
{
    BSFixedString_ctor_char(&sSelfVarNameC_TESConditionFunctions, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_TESConditionFunctions);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_TESConditionFunctions

// @f4 0x1429d1170  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_TESConditionFunctions {
class BSFixedString;

extern BSFixedString sStateVarNameC_TESConditionFunctions;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_TESConditionFunctions();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_TESConditionFunctions()
{
    BSFixedString_ctor_char(&sStateVarNameC_TESConditionFunctions, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_TESConditionFunctions);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_TESConditionFunctions

// @f4 0x1429d11a0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_TESConditionFunctions[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_TESConditionFunctions, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions

// @f4 0x1429d11d0  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_TESConditionFunctions {
class BSFixedString;

extern BSFixedString sUserFlagConditional_TESConditionFunctions;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_TESConditionFunctions();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_TESConditionFunctions()
{
    BSFixedString_ctor_char(&sUserFlagConditional_TESConditionFunctions, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_TESConditionFunctions);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_TESConditionFunctions

// @f4 0x1429d1200  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESConditionFunctions {
extern "C" float fBS2HkScaleSC_TESConditionFunctions;
extern "C" float vBS2HkScaleSC_TESConditionFunctions;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESConditionFunctions;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESConditionFunctions;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESConditionFunctions()
{
    float v = fBS2HkScaleSC_TESConditionFunctions;
    vBS2HkScaleSC_TESConditionFunctions = v;
    vBS2HkScaleSC_m128_f32_1_TESConditionFunctions = v;
    vBS2HkScaleSC_m128_f32_2_TESConditionFunctions = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESConditionFunctions

// @f4 0x1429d1230  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESConditionFunctions {
extern "C" float fHk2BSScaleSC_TESConditionFunctions;
extern "C" float vHk2BSScaleSC_TESConditionFunctions;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESConditionFunctions;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESConditionFunctions;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESConditionFunctions()
{
    float v = fHk2BSScaleSC_TESConditionFunctions;
    vHk2BSScaleSC_TESConditionFunctions = v;
    vHk2BSScaleSC_m128_f32_1_TESConditionFunctions = v;
    vHk2BSScaleSC_m128_f32_2_TESConditionFunctions = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESConditionFunctions

// @f4 0x142b6c1c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions

// @f4 0x142b6c220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionFunctions

// @f4 0x142b6c230
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionFunctions

// @f4 0x142b6c240
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionFunctions

// @f4 0x142b6c250
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESConditionFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESConditionFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESConditionFunctions

// @f4 0x142b6c260
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionFunctions

// @f4 0x142b6c270
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionFunctions

// @f4 0x142b6c280
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESConditionFunctions()
{
}

// @f4 0x142b6c290
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESConditionFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESConditionFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESConditionFunctions

// @f4 0x142b6c2a0
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_TESConditionFunctions;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_TESConditionFunctions); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions

// @f4 0x142b6c2f0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_TESConditionFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions() { BSFixedString_dtor(&sBaseObjectNameC_TESConditionFunctions); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions

// @f4 0x142b6c300
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_TESConditionFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions() { BSFixedString_dtor(&sEmptyStateNameC_TESConditionFunctions); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions

// @f4 0x142b6c310
namespace ns_atexit_anonymous_namespace_FindPapyrusObjectOnRef_sObjRefTypeC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sObjRefTypeC;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_FindPapyrusObjectOnRef_sObjRefTypeC() { BSFixedString_dtor(&sObjRefTypeC); }
}   // namespace ns_atexit_anonymous_namespace_FindPapyrusObjectOnRef_sObjRefTypeC

// @f4 0x142b6c320
namespace ns_atexit_anonymous_namespace_FindPapyrusObjectOnRef_sRefAliasTypeC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sRefAliasTypeC;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_FindPapyrusObjectOnRef_sRefAliasTypeC() { BSFixedString_dtor(&sRefAliasTypeC); }
}   // namespace ns_atexit_anonymous_namespace_FindPapyrusObjectOnRef_sRefAliasTypeC

// @f4 0x142b6c330
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_TESConditionFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_TESConditionFunctions() { BSFixedString_dtor(&sSelfVarNameC_TESConditionFunctions); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_TESConditionFunctions

// @f4 0x142b6c340
namespace ns_atexit_BSScript_Constants_sStateVarNameC_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_TESConditionFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_TESConditionFunctions() { BSFixedString_dtor(&sStateVarNameC_TESConditionFunctions); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_TESConditionFunctions

// @f4 0x142b6c350
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_TESConditionFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_TESConditionFunctions); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions

// @f4 0x142b6c360
namespace ns_atexit_ScriptShared_sUserFlagConditional_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_TESConditionFunctions;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_TESConditionFunctions() { BSFixedString_dtor(&sUserFlagConditional_TESConditionFunctions); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_TESConditionFunctions
