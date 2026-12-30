// Functions of lib/TheGame/BGSLOSGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"

// @f4 0x1407fe0a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSLOSGenerator_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSLOSGenerator_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSLOSGenerator_lambda_3917b636_operator_call

// @f4 0x1407fe0f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLOSGenerator_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSLOSGenerator_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_BGSLOSGenerator_lambda_4b841932_operator_call

// @f4 0x1407fe150  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSLOSGenerator_lambda_368e9aa6_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSLOSGenerator_lambda_368e9aa6_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSLOSGenerator_lambda_368e9aa6_operator_call

// @f4 0x1407fe1d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSLOSGenerator_lambda_f997f06e_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSLOSGenerator_lambda_f997f06e_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSLOSGenerator_lambda_f997f06e_operator_call

// @f4 0x1407fe2a0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSLOSGenerator_lambda_5ee890d6_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x1407fe2c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLOSGenerator_lambda_5ee890d6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSLOSGenerator_lambda_5ee890d6_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSLOSGenerator_lambda_5ee890d6_helper_func_cdecl

// @f4 0x1407fe310  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLOSGenerator_lambda_3c9d86aa_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSLOSGenerator_lambda_3c9d86aa_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_BGSLOSGenerator_lambda_3c9d86aa_operator_call

// @f4 0x1407fe360  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLOSGenerator_lambda_3c9d86aa_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSLOSGenerator_lambda_3c9d86aa_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSLOSGenerator_lambda_3c9d86aa_helper_func_cdecl

// @f4 0x142a6b660  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLOSGenerator {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLOSGenerator();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLOSGenerator() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLOSGenerator);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLOSGenerator

// @f4 0x142a6b690  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSLOSGenerator(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a6b6a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLOSGenerator {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLOSGenerator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLOSGenerator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLOSGenerator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLOSGenerator

// @f4 0x142a6b6b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenerator {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenerator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenerator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenerator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenerator

// @f4 0x142a6b6c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLOSGenerator {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLOSGenerator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLOSGenerator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLOSGenerator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLOSGenerator

// @f4 0x142a6b6d0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenerator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenerator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenerator);
}

// @f4 0x142a6b6e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLOSGenerator {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLOSGenerator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLOSGenerator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLOSGenerator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLOSGenerator

// @f4 0x142a6b6f0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSLOSGenerator {
extern float DEG_1_BGSLOSGenerator;
extern float DEG_15_BGSLOSGenerator;

// Derives one global setting from another at startup.
void init_DEG_15_BGSLOSGenerator()
{
    DEG_15_BGSLOSGenerator = DEG_1_BGSLOSGenerator * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSLOSGenerator

// @f4 0x142a6b710  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSLOSGenerator {
extern float DEG_TO_RAD_BGSLOSGenerator;
extern float DEG_1_BGSLOSGenerator;

void init_DEG_1_BGSLOSGenerator()
{
    DEG_1_BGSLOSGenerator = DEG_TO_RAD_BGSLOSGenerator;
}
}   // namespace ns_init_DEG_1_BGSLOSGenerator

// @f4 0x142a6b730  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSLOSGenerator[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSLOSGenerator()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSLOSGenerator, 0);
}

// @f4 0x142a6b740  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSLOSGenerator {
extern float fHk2BSScaleSC_BGSLOSGenerator;
extern float fBS2HkScaleSC_BGSLOSGenerator;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSLOSGenerator()
{
    fBS2HkScaleSC_BGSLOSGenerator = 1.0f / fHk2BSScaleSC_BGSLOSGenerator;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSLOSGenerator

// @f4 0x142a6b760  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSLOSGenerator {
extern float DEG_15_BGSLOSGenerator;
extern float fMaxAngleToConsiderForwardC_BGSLOSGenerator;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSLOSGenerator()
{
    fMaxAngleToConsiderForwardC_BGSLOSGenerator = DEG_15_BGSLOSGenerator;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSLOSGenerator

// @f4 0x142a6b780  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSLOSGenerator {
extern float DEG_1_BGSLOSGenerator;
extern float fSmallAngleS_BGSLOSGenerator;

void init_Movement_Constants_fSmallAngleS_BGSLOSGenerator()
{
    fSmallAngleS_BGSLOSGenerator = DEG_1_BGSLOSGenerator;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSLOSGenerator

// @f4 0x142a6b7a0  bspathfinding/MovementDefines.h:208
extern float DEG_1_BGSLOSGenerator;
extern float fSmallAngleSpeedS_BGSLOSGenerator;

void init_Movement_Constants_fSmallAngleSpeedS_BGSLOSGenerator()
{
    fSmallAngleSpeedS_BGSLOSGenerator = DEG_1_BGSLOSGenerator;
}

// @f4 0x142a6b7c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSLOSGenerator {
extern float fBS2HkScaleSC_BGSLOSGenerator;
extern float vBS2HkScaleSC_BGSLOSGenerator;
extern float vBS2HkScaleSC_m128_f32_1_BGSLOSGenerator;
extern float vBS2HkScaleSC_m128_f32_2_BGSLOSGenerator;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSLOSGenerator()
{
    vBS2HkScaleSC_BGSLOSGenerator = fBS2HkScaleSC_BGSLOSGenerator;
    vBS2HkScaleSC_m128_f32_1_BGSLOSGenerator = fBS2HkScaleSC_BGSLOSGenerator;
    vBS2HkScaleSC_m128_f32_2_BGSLOSGenerator = fBS2HkScaleSC_BGSLOSGenerator;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSLOSGenerator

// @f4 0x142a6b7f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSLOSGenerator {
extern float fHk2BSScaleSC_BGSLOSGenerator;
extern float vHk2BSScaleSC_BGSLOSGenerator;
extern float vHk2BSScaleSC_m128_f32_1_BGSLOSGenerator;
extern float vHk2BSScaleSC_m128_f32_2_BGSLOSGenerator;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSLOSGenerator()
{
    vHk2BSScaleSC_BGSLOSGenerator = fHk2BSScaleSC_BGSLOSGenerator;
    vHk2BSScaleSC_m128_f32_1_BGSLOSGenerator = fHk2BSScaleSC_BGSLOSGenerator;
    vHk2BSScaleSC_m128_f32_2_BGSLOSGenerator = fHk2BSScaleSC_BGSLOSGenerator;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSLOSGenerator

// @f4 0x142bc2250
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

// @f4 0x142bc22b0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLOSGenerator()
{
}

// @f4 0x142bc22c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenerator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenerator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenerator

// @f4 0x142bc22d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLOSGenerator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLOSGenerator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLOSGenerator

// @f4 0x142bc22e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenerator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenerator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenerator

// @f4 0x142bc22f0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLOSGenerator()
{
}
