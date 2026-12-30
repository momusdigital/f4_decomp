// Functions of game/savegame/BGSReconstructFormsInAllFilesMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"

// @f4 0x140cd7ae0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSReconstructFormsInAllFilesMap_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSReconstructFormsInAllFilesMap_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSReconstructFormsInAllFilesMap_lambda_3917b636_operator_call

// @f4 0x140cd7b30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSReconstructFormsInAllFilesMap_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSReconstructFormsInAllFilesMap_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSReconstructFormsInAllFilesMap_lambda_4b841932_operator_call

// @f4 0x140cd7b80  game/savegame/BGSReconstructFormsInAllFilesMap.cpp:20
void BGSConstructFormsInAllFilesMap_ctor(void* apThis);

void* BGSReconstructFormsInAllFilesMap_ctor(void* apThis)
{
	BGSConstructFormsInAllFilesMap_ctor(apThis);
	return apThis;
}

// @f4 0x140cd7ba0  game/savegame/BGSReconstructFormsInAllFilesMap.cpp:24
void BGSConstructFormsInAllFilesMap_dtor();

void BGSReconstructFormsInAllFilesMap_dtor(void)
{
    BGSConstructFormsInAllFilesMap_dtor();
    return;
}

// @f4 0x140cd7bb0  game/savegame/BGSReconstructFormsInAllFilesMap.cpp:30
extern __declspec(thread) uint32_t BGSSaveLoadGame_iThreadSpecificFlags;   // thread flags

struct ScopedThreadFlag
{
    ScopedThreadFlag() throw() { BGSSaveLoadGame_iThreadSpecificFlags |= 4; }
    ~ScopedThreadFlag() throw() { BGSSaveLoadGame_iThreadSpecificFlags &= ~4u; }
};

struct Owner
{
    void BGSReconstructFormsInAllFilesMap_ReconstructForms(void* arg) throw();
    char pad00[0x30];
    char member[1];     // 0x30
};

void BGSConstructFormsInAllFilesMap_ConstructForms(Owner* owner, void* arg) throw();
void BGSConstructedForms_ForEach(void* member, void (*callback)()) throw();
void BGSReconstructFormsInAllFilesMap_InitReconstructedForm() throw();

void Owner::BGSReconstructFormsInAllFilesMap_ReconstructForms(void* arg) throw()
{
    ScopedThreadFlag scope;
    BGSConstructFormsInAllFilesMap_ConstructForms(this, arg);
    BGSConstructedForms_ForEach(member, BGSReconstructFormsInAllFilesMap_InitReconstructedForm);
}

// @f4 0x140cd7c10  game/savegame/BGSReconstructFormsInAllFilesMap.cpp:47
class Actor;
class TESForm;
class TESObjectREFR;
struct FormMethods {
    void* baseSlots[51];
    TESObjectREFR* (*getReference)(TESForm*);
    void* refSlots[88];
    void* (*getEquipment)(TESObjectREFR*);
};
class TESForm { public: FormMethods* methods; char formData[18]; unsigned char formType; };
class TESObjectREFR : public TESForm { public: void InitDefaultWorn(bool, bool); };
class Actor : public TESObjectREFR {};
class BGSReconstructFormsInAllFilesMap;
class BGSSaveLoadGame { friend class BGSReconstructFormsInAllFilesMap; protected: void QueueInitPackageLocations(Actor*); };
extern BGSSaveLoadGame* pSaveLoadGame;
struct ConstructFormData { TESForm* pForm; unsigned lowFlags : 16; unsigned initializeWorn : 1; unsigned highFlags : 15; };
namespace BSContainer { enum ForEachResult { Stop, Continue }; }
class BGSReconstructFormsInAllFilesMap { public: static BSContainer::ForEachResult InitReconstructedForm(const ConstructFormData&); };
// src: PC_PDB_2019 0x140cd7c10
BSContainer::ForEachResult BGSReconstructFormsInAllFilesMap::InitReconstructedForm(const ConstructFormData& data) {
    TESObjectREFR* ref = data.pForm->methods->getReference(data.pForm);
    if (ref) {
        Actor* actor = ref->formType == 0x41 ? static_cast<Actor*>(ref) : 0;
        if (actor) {
            pSaveLoadGame->QueueInitPackageLocations(actor);
            if (data.initializeWorn && actor->methods->getEquipment(actor))
                actor->InitDefaultWorn(true, true);
        }
    }
    return BSContainer::Continue;
}

// @f4 0x140cd7cb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSReconstructFormsInAllFilesMap_lambda_692d05bb_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSReconstructFormsInAllFilesMap_lambda_692d05bb_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSReconstructFormsInAllFilesMap_lambda_692d05bb_operator_call

// @f4 0x140cd7d30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSReconstructFormsInAllFilesMap_lambda_b66ae4f9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSReconstructFormsInAllFilesMap_lambda_b66ae4f9_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSReconstructFormsInAllFilesMap_lambda_b66ae4f9_operator_call

// @f4 0x140cd7dc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSReconstructFormsInAllFilesMap_lambda_124a8dfe_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSReconstructFormsInAllFilesMap_lambda_124a8dfe_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSReconstructFormsInAllFilesMap_lambda_124a8dfe_operator_call

// @f4 0x140cd7de0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSReconstructFormsInAllFilesMap_lambda_124a8dfe_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x140cd7e30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSReconstructFormsInAllFilesMap_lambda_64796073_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSReconstructFormsInAllFilesMap_lambda_64796073_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_BGSReconstructFormsInAllFilesMap_lambda_64796073_operator_call

// @f4 0x140cd7e80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSReconstructFormsInAllFilesMap_lambda_64796073_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSReconstructFormsInAllFilesMap_lambda_64796073_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSReconstructFormsInAllFilesMap_lambda_64796073_helper_func_cdecl

// @f4 0x142a9c150  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSReconstructFormsInAllFilesMap {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSReconstructFormsInAllFilesMap();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSReconstructFormsInAllFilesMap() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSReconstructFormsInAllFilesMap);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSReconstructFormsInAllFilesMap

// @f4 0x142a9c180  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSReconstructFormsInAllFilesMap()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a9c190  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSReconstructFormsInAllFilesMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSReconstructFormsInAllFilesMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSReconstructFormsInAllFilesMap);
}

// @f4 0x142a9c1a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSReconstructFormsInAllFilesMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSReconstructFormsInAllFilesMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSReconstructFormsInAllFilesMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSReconstructFormsInAllFilesMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSReconstructFormsInAllFilesMap

// @f4 0x142a9c1b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSReconstructFormsInAllFilesMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSReconstructFormsInAllFilesMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSReconstructFormsInAllFilesMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSReconstructFormsInAllFilesMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSReconstructFormsInAllFilesMap

// @f4 0x142a9c1c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSReconstructFormsInAllFilesMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSReconstructFormsInAllFilesMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSReconstructFormsInAllFilesMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSReconstructFormsInAllFilesMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSReconstructFormsInAllFilesMap

// @f4 0x142a9c1d0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSReconstructFormsInAllFilesMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSReconstructFormsInAllFilesMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSReconstructFormsInAllFilesMap);
}

// @f4 0x142a9c1e0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSReconstructFormsInAllFilesMap {
extern float DEG_1_BGSReconstructFormsInAllFilesMap;
extern float real_41700000;
extern float DEG_15_BGSReconstructFormsInAllFilesMap;

void init_DEG_15_BGSReconstructFormsInAllFilesMap()
{
	DEG_15_BGSReconstructFormsInAllFilesMap = real_41700000 * DEG_1_BGSReconstructFormsInAllFilesMap;
}
}   // namespace ns_init_DEG_15_BGSReconstructFormsInAllFilesMap

// @f4 0x142a9c200  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSReconstructFormsInAllFilesMap {
extern float DEG_TO_RAD_BGSReconstructFormsInAllFilesMap;
extern float DEG_1_BGSReconstructFormsInAllFilesMap;

void init_DEG_1_BGSReconstructFormsInAllFilesMap()
{
    DEG_1_BGSReconstructFormsInAllFilesMap = DEG_TO_RAD_BGSReconstructFormsInAllFilesMap;
}
}   // namespace ns_init_DEG_1_BGSReconstructFormsInAllFilesMap

// @f4 0x142a9c220  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSReconstructFormsInAllFilesMap[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSReconstructFormsInAllFilesMap()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSReconstructFormsInAllFilesMap, 0);
}

// @f4 0x142a9c230  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BGSReconstructFormsInAllFilesMap; // the divisor setting
extern float fBS2HkScaleSC_BGSReconstructFormsInAllFilesMap;

// Static initialiser: the reciprocal of the setting.
void init_bhkConvert_fBS2HkScaleSC_BGSReconstructFormsInAllFilesMap()
{
    fBS2HkScaleSC_BGSReconstructFormsInAllFilesMap = 1.0f / fHk2BSScaleSC_BGSReconstructFormsInAllFilesMap;
}

// @f4 0x142a9c250  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSReconstructFormsInAllFilesMap {
extern float DEG_15_BGSReconstructFormsInAllFilesMap;
extern float fMaxAngleToConsiderForwardC_BGSReconstructFormsInAllFilesMap;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSReconstructFormsInAllFilesMap()
{
    fMaxAngleToConsiderForwardC_BGSReconstructFormsInAllFilesMap = DEG_15_BGSReconstructFormsInAllFilesMap;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSReconstructFormsInAllFilesMap

// @f4 0x142a9c270  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSReconstructFormsInAllFilesMap {
extern float DEG_1_BGSReconstructFormsInAllFilesMap;
extern float fSmallAngleS_BGSReconstructFormsInAllFilesMap;

void init_Movement_Constants_fSmallAngleS_BGSReconstructFormsInAllFilesMap()
{
    fSmallAngleS_BGSReconstructFormsInAllFilesMap = DEG_1_BGSReconstructFormsInAllFilesMap;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSReconstructFormsInAllFilesMap

// @f4 0x142a9c290  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSReconstructFormsInAllFilesMap {
extern float DEG_1_BGSReconstructFormsInAllFilesMap;
extern float fSmallAngleSpeedS_BGSReconstructFormsInAllFilesMap;

void init_Movement_Constants_fSmallAngleSpeedS_BGSReconstructFormsInAllFilesMap()
{
    fSmallAngleSpeedS_BGSReconstructFormsInAllFilesMap = DEG_1_BGSReconstructFormsInAllFilesMap;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSReconstructFormsInAllFilesMap

// @f4 0x142a9c2b0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BGSReconstructFormsInAllFilesMap;
extern float vBS2HkScaleSC_BGSReconstructFormsInAllFilesMap;
extern float vBS2HkScaleSC_m128_f32_1_BGSReconstructFormsInAllFilesMap;
extern float vBS2HkScaleSC_m128_f32_2_BGSReconstructFormsInAllFilesMap;

void init_bhkConvert_vBS2HkScaleSC_BGSReconstructFormsInAllFilesMap()
{
	vBS2HkScaleSC_BGSReconstructFormsInAllFilesMap = fBS2HkScaleSC_BGSReconstructFormsInAllFilesMap;
	vBS2HkScaleSC_m128_f32_1_BGSReconstructFormsInAllFilesMap = fBS2HkScaleSC_BGSReconstructFormsInAllFilesMap;
	vBS2HkScaleSC_m128_f32_2_BGSReconstructFormsInAllFilesMap = fBS2HkScaleSC_BGSReconstructFormsInAllFilesMap;
}

// @f4 0x142a9c2e0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSReconstructFormsInAllFilesMap {
extern float fHk2BSScaleSC_BGSReconstructFormsInAllFilesMap;
extern float vHk2BSScaleSC_BGSReconstructFormsInAllFilesMap;
extern float vHk2BSScaleSC_m128_f32_1_BGSReconstructFormsInAllFilesMap;
extern float vHk2BSScaleSC_m128_f32_2_BGSReconstructFormsInAllFilesMap;

void init_bhkConvert_vHk2BSScaleSC_BGSReconstructFormsInAllFilesMap()
{
	vHk2BSScaleSC_BGSReconstructFormsInAllFilesMap = fHk2BSScaleSC_BGSReconstructFormsInAllFilesMap;
	vHk2BSScaleSC_m128_f32_1_BGSReconstructFormsInAllFilesMap = fHk2BSScaleSC_BGSReconstructFormsInAllFilesMap;
	vHk2BSScaleSC_m128_f32_2_BGSReconstructFormsInAllFilesMap = fHk2BSScaleSC_BGSReconstructFormsInAllFilesMap;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSReconstructFormsInAllFilesMap

// @f4 0x142bd7e10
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

// @f4 0x142bd7e70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSReconstructFormsInAllFilesMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSReconstructFormsInAllFilesMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSReconstructFormsInAllFilesMap

// @f4 0x142bd7e80
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSReconstructFormsInAllFilesMap()
{
}

// @f4 0x142bd7e90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSReconstructFormsInAllFilesMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSReconstructFormsInAllFilesMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSReconstructFormsInAllFilesMap

// @f4 0x142bd7ea0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSReconstructFormsInAllFilesMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSReconstructFormsInAllFilesMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSReconstructFormsInAllFilesMap

// @f4 0x142bd7eb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSReconstructFormsInAllFilesMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSReconstructFormsInAllFilesMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSReconstructFormsInAllFilesMap
