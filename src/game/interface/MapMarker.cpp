// Functions of game/interface/MapMarker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <type_traits>
#include <intrin.h>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"

// @f4 0x140af86f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MapMarker_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool MapMarker_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_MapMarker_lambda_3917b636_operator_call

// @f4 0x140af8740  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MapMarker_lambda_4b841932_operator_call {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(AssetRegistry* registry, Asset* asset);

bool MapMarker_lambda_4b841932_operator_call(const void*, Asset* const& aHandle)
{
    Asset* asset = aHandle;
    AssetManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace ns_MapMarker_lambda_4b841932_operator_call

// @f4 0x140af92d0  game/interface/MapMarker.cpp:44
namespace ns_MapMarker_DeletePlayerMarker {
extern uint8_t MapMarker_hPlayerMarkerLoc_S;
void* BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESQuest(void*);

void* MapMarker_DeletePlayerMarker(void) {
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESQuest(&MapMarker_hPlayerMarkerLoc_S);
}
}   // namespace ns_MapMarker_DeletePlayerMarker

// @f4 0x140af92f0  game/interface/MapMarker.cpp:81
void* MapMarker_lambda_4960f988_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x140af93e0  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool MapMarker_lambda_1e5c69da_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x140af9460  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MapMarker_lambda_cb54e77c_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool MapMarker_lambda_cb54e77c_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_MapMarker_lambda_cb54e77c_operator_call

// @f4 0x140af94f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MapMarker_lambda_67283596_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MapMarker_lambda_67283596_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MapMarker_lambda_67283596_operator_call

// @f4 0x140af9510  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MapMarker_lambda_67283596_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool MapMarker_lambda_67283596_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MapMarker_lambda_67283596_helper_func_cdecl

// @f4 0x140af9560  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MapMarker_lambda_cd7c7de6_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool MapMarker_lambda_cd7c7de6_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_MapMarker_lambda_cd7c7de6_operator_call

// @f4 0x140af95b0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MapMarker_lambda_cd7c7de6_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x142a826e0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MapMarker {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MapMarker();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MapMarker() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MapMarker);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MapMarker

// @f4 0x142a82710  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MapMarker()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a82720  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MapMarker {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MapMarker();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MapMarker()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MapMarker);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MapMarker

// @f4 0x142a82730  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MapMarker();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MapMarker()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MapMarker);
}

// @f4 0x142a82740  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MapMarker {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MapMarker();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MapMarker()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MapMarker);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MapMarker

// @f4 0x142a82750  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MapMarker {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MapMarker();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MapMarker()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MapMarker);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MapMarker

// @f4 0x142a82760  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MapMarker {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MapMarker();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MapMarker()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MapMarker);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MapMarker

// @f4 0x142a82770  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MapMarker();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MapMarker()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MapMarker);
}

// @f4 0x142a82780  game/interface/MapMarker.cpp:29
namespace ns_init_MapMarker_hPlayerMarkerLoc_S {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int MapMarker_hPlayerMarkerLoc_S;

void init_MapMarker_hPlayerMarkerLoc_S()
{
	MapMarker_hPlayerMarkerLoc_S = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_MapMarker_hPlayerMarkerLoc_S

// @f4 0x142a82790  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MapMarker {
extern float DEG_1_MapMarker;
extern float DEG_15_MapMarker;

// Derives one global setting from another at startup.
void init_DEG_15_MapMarker()
{
    DEG_15_MapMarker = DEG_1_MapMarker * 15.0f;
}
}   // namespace ns_init_DEG_15_MapMarker

// @f4 0x142a827b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MapMarker {
extern float DEG_TO_RAD_MapMarker;
extern float DEG_1_MapMarker;

void init_DEG_1_MapMarker()
{
    DEG_1_MapMarker = DEG_TO_RAD_MapMarker;
}
}   // namespace ns_init_DEG_1_MapMarker

// @f4 0x142a827d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MapMarker[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MapMarker()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MapMarker, 0);
}

// @f4 0x142a827e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_MapMarker {
extern float fHk2BSScaleSC_MapMarker;
extern float fBS2HkScaleSC_MapMarker;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_MapMarker()
{
    fBS2HkScaleSC_MapMarker = 1.0f / fHk2BSScaleSC_MapMarker;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MapMarker

// @f4 0x142a82800  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MapMarker {
extern float DEG_15_MapMarker;
extern float fMaxAngleToConsiderForwardC_MapMarker;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MapMarker()
{
    fMaxAngleToConsiderForwardC_MapMarker = DEG_15_MapMarker;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MapMarker

// @f4 0x142a82820  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MapMarker {
extern float DEG_1_MapMarker;
extern float fSmallAngleS_MapMarker;

void init_Movement_Constants_fSmallAngleS_MapMarker()
{
    fSmallAngleS_MapMarker = DEG_1_MapMarker;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MapMarker

// @f4 0x142a82840  bspathfinding/MovementDefines.h:208
extern float DEG_1_MapMarker;
extern float fSmallAngleSpeedS_MapMarker;

void init_Movement_Constants_fSmallAngleSpeedS_MapMarker()
{
    fSmallAngleSpeedS_MapMarker = DEG_1_MapMarker;
}

// @f4 0x142a82860  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_MapMarker {
extern float fBS2HkScaleSC_MapMarker;
extern float vBS2HkScaleSC_MapMarker;
extern float vBS2HkScaleSC_m128_f32_1_MapMarker;
extern float vBS2HkScaleSC_m128_f32_2_MapMarker;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_MapMarker()
{
    vBS2HkScaleSC_MapMarker = fBS2HkScaleSC_MapMarker;
    vBS2HkScaleSC_m128_f32_1_MapMarker = fBS2HkScaleSC_MapMarker;
    vBS2HkScaleSC_m128_f32_2_MapMarker = fBS2HkScaleSC_MapMarker;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MapMarker

// @f4 0x142a82890  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_MapMarker {
extern float fHk2BSScaleSC_MapMarker;
extern float vHk2BSScaleSC_MapMarker;
extern float vHk2BSScaleSC_m128_f32_1_MapMarker;
extern float vHk2BSScaleSC_m128_f32_2_MapMarker;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_MapMarker()
{
    vHk2BSScaleSC_MapMarker = fHk2BSScaleSC_MapMarker;
    vHk2BSScaleSC_m128_f32_1_MapMarker = fHk2BSScaleSC_MapMarker;
    vHk2BSScaleSC_m128_f32_2_MapMarker = fHk2BSScaleSC_MapMarker;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MapMarker

// @f4 0x142bcb860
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

// @f4 0x142bcb8c0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MapMarker()
{
}

// @f4 0x142bcb8d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MapMarker {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MapMarker()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MapMarker

// @f4 0x142bcb8e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MapMarker {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MapMarker()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MapMarker

// @f4 0x142bcb8f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MapMarker {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MapMarker()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MapMarker

// @f4 0x142bcb900
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MapMarker()
{
}

// @f4 0x142bcb910
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MapMarker {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MapMarker()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MapMarker
