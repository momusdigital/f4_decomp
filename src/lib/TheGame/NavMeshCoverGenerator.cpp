// Functions of lib/TheGame/NavMeshCoverGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "shared/ManagedObject.h"

// @f4 0x140286540  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NavMeshCoverGenerator_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool NavMeshCoverGenerator_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_NavMeshCoverGenerator_lambda_3917b636_operator_call

// @f4 0x140286590  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshCoverGenerator_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NavMeshCoverGenerator_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_NavMeshCoverGenerator_lambda_4b841932_operator_call

// @f4 0x1402865f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NavMeshCoverGenerator_lambda_54f4aa33_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool NavMeshCoverGenerator_lambda_54f4aa33_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_NavMeshCoverGenerator_lambda_54f4aa33_operator_call

// @f4 0x140286670  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NavMeshCoverGenerator_lambda_1c05a36c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool NavMeshCoverGenerator_lambda_1c05a36c_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_NavMeshCoverGenerator_lambda_1c05a36c_operator_call

// @f4 0x140286720  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshCoverGenerator_lambda_6e341358_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NavMeshCoverGenerator_lambda_6e341358_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_NavMeshCoverGenerator_lambda_6e341358_operator_call

// @f4 0x140286770  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshCoverGenerator_lambda_6e341358_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NavMeshCoverGenerator_lambda_6e341358_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_NavMeshCoverGenerator_lambda_6e341358_helper_func_cdecl

// @f4 0x1402867f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshCoverGenerator_lambda_a517cd24_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool NavMeshCoverGenerator_lambda_a517cd24_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NavMeshCoverGenerator_lambda_a517cd24_operator_call

// @f4 0x140286810  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool NavMeshCoverGenerator_lambda_a517cd24_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x1429bf230  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshCoverGenerator {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshCoverGenerator();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshCoverGenerator() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshCoverGenerator);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshCoverGenerator

// @f4 0x1429bf260  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NavMeshCoverGenerator(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429bf270  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshCoverGenerator {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshCoverGenerator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshCoverGenerator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshCoverGenerator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshCoverGenerator

// @f4 0x1429bf280  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshCoverGenerator {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshCoverGenerator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshCoverGenerator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshCoverGenerator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshCoverGenerator

// @f4 0x1429bf290  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshCoverGenerator {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshCoverGenerator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshCoverGenerator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshCoverGenerator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshCoverGenerator

// @f4 0x1429bf2a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshCoverGenerator {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshCoverGenerator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshCoverGenerator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshCoverGenerator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshCoverGenerator

// @f4 0x1429bf2b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshCoverGenerator {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshCoverGenerator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshCoverGenerator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshCoverGenerator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshCoverGenerator

// @f4 0x1429bf2c0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NavMeshCoverGenerator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NavMeshCoverGenerator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NavMeshCoverGenerator);
}

// @f4 0x1429bf2d0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_NavMeshCoverGenerator {
extern float DEG_1_NavMeshCoverGenerator;
extern float real_41700000;
extern float DEG_15_NavMeshCoverGenerator;

void init_DEG_15_NavMeshCoverGenerator()
{
	DEG_15_NavMeshCoverGenerator = real_41700000 * DEG_1_NavMeshCoverGenerator;
}
}   // namespace ns_init_DEG_15_NavMeshCoverGenerator

// @f4 0x1429bf2f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_NavMeshCoverGenerator {
extern float DEG_TO_RAD_NavMeshCoverGenerator;
extern float DEG_1_NavMeshCoverGenerator;

void init_DEG_1_NavMeshCoverGenerator()
{
    DEG_1_NavMeshCoverGenerator = DEG_TO_RAD_NavMeshCoverGenerator;
}
}   // namespace ns_init_DEG_1_NavMeshCoverGenerator

// @f4 0x1429bf310  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_NavMeshCoverGenerator[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_NavMeshCoverGenerator()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_NavMeshCoverGenerator, 0);
}

// @f4 0x1429bf320  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_NavMeshCoverGenerator {
extern float fHk2BSScaleSC_NavMeshCoverGenerator;
extern float fBS2HkScaleSC_NavMeshCoverGenerator;

float init_bhkConvert_fBS2HkScaleSC_NavMeshCoverGenerator()
{
    fBS2HkScaleSC_NavMeshCoverGenerator = 1.0f / fHk2BSScaleSC_NavMeshCoverGenerator;
    return 1.0f / fHk2BSScaleSC_NavMeshCoverGenerator;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_NavMeshCoverGenerator

// @f4 0x1429bf340  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_NavMeshCoverGenerator {
extern float DEG_15_NavMeshCoverGenerator;
extern float fMaxAngleToConsiderForwardC_NavMeshCoverGenerator;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_NavMeshCoverGenerator()
{
    fMaxAngleToConsiderForwardC_NavMeshCoverGenerator = DEG_15_NavMeshCoverGenerator;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_NavMeshCoverGenerator

// @f4 0x1429bf360  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_NavMeshCoverGenerator {
extern float DEG_1_NavMeshCoverGenerator;
extern float fSmallAngleS_NavMeshCoverGenerator;

void init_Movement_Constants_fSmallAngleS_NavMeshCoverGenerator()
{
    fSmallAngleS_NavMeshCoverGenerator = DEG_1_NavMeshCoverGenerator;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_NavMeshCoverGenerator

// @f4 0x1429bf380  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_NavMeshCoverGenerator {
extern float DEG_1_NavMeshCoverGenerator;
extern float fSmallAngleSpeedS_NavMeshCoverGenerator;

void init_Movement_Constants_fSmallAngleSpeedS_NavMeshCoverGenerator()
{
    fSmallAngleSpeedS_NavMeshCoverGenerator = DEG_1_NavMeshCoverGenerator;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_NavMeshCoverGenerator

// @f4 0x1429bf3a0  bshavok/bhkconvert.h:61
extern "C" float fBS2HkScaleSC_NavMeshCoverGenerator;
extern "C" float vBS2HkScaleSC_NavMeshCoverGenerator;
extern "C" float vBS2HkScaleSC_m128_f32_1_NavMeshCoverGenerator;
extern "C" float vBS2HkScaleSC_m128_f32_2_NavMeshCoverGenerator;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_NavMeshCoverGenerator()
{
    float v = fBS2HkScaleSC_NavMeshCoverGenerator;
    vBS2HkScaleSC_NavMeshCoverGenerator = v;
    vBS2HkScaleSC_m128_f32_1_NavMeshCoverGenerator = v;
    vBS2HkScaleSC_m128_f32_2_NavMeshCoverGenerator = v;
}

// @f4 0x1429bf3d0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_NavMeshCoverGenerator {
extern "C" float fHk2BSScaleSC_NavMeshCoverGenerator;
extern "C" float vHk2BSScaleSC_NavMeshCoverGenerator;
extern "C" float vHk2BSScaleSC_m128_f32_1_NavMeshCoverGenerator;
extern "C" float vHk2BSScaleSC_m128_f32_2_NavMeshCoverGenerator;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_NavMeshCoverGenerator()
{
    float v = fHk2BSScaleSC_NavMeshCoverGenerator;
    vHk2BSScaleSC_NavMeshCoverGenerator = v;
    vHk2BSScaleSC_m128_f32_1_NavMeshCoverGenerator = v;
    vHk2BSScaleSC_m128_f32_2_NavMeshCoverGenerator = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_NavMeshCoverGenerator

// @f4 0x142b61b20
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshCoverGenerator {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshCoverGenerator

// @f4 0x142b61b80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshCoverGenerator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshCoverGenerator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshCoverGenerator

// @f4 0x142b61b90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshCoverGenerator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshCoverGenerator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshCoverGenerator

// @f4 0x142b61ba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshCoverGenerator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshCoverGenerator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshCoverGenerator

// @f4 0x142b61bb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshCoverGenerator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshCoverGenerator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshCoverGenerator

// @f4 0x142b61bc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshCoverGenerator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshCoverGenerator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshCoverGenerator

// @f4 0x142b61bd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NavMeshCoverGenerator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NavMeshCoverGenerator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NavMeshCoverGenerator
