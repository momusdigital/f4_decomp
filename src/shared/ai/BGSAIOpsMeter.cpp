// Functions of shared/ai/BGSAIOpsMeter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "types/BGSAIOperationsMeter.h"

// @f4 0x1406a2c70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAIOpsMeter_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSAIOpsMeter_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSAIOpsMeter_lambda_3917b636_operator_call

// @f4 0x1406a2cc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIOpsMeter_lambda_4b841932_operator_call {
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

bool BGSAIOpsMeter_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSAIOpsMeter_lambda_4b841932_operator_call

// @f4 0x1406a2d10  shared/ai/BGSAIOpsMeter.cpp:43
extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
extern uint32_t iPathRequestsAllowedPerFrame_uValue_str;
extern uint32_t iEnumRefsAllowedPerFrame_uValue_str;
extern uint32_t iUpdateDetectionsAllowedPerFrame_uValue_str;

uint64_t BGSAIOperationsMeter_ctor(uint64_t self)
{
    BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter = self;
    *reinterpret_cast<uint32_t*>(self + 0x4) = 0;
    const uint32_t value3 = iPathRequestsAllowedPerFrame_uValue_str;
    *reinterpret_cast<uint64_t*>(self + 0x14) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x8) = value3;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    *reinterpret_cast<uint32_t*>(self + 0x1c) = 0;
    const uint32_t value8 = iEnumRefsAllowedPerFrame_uValue_str;
    *reinterpret_cast<uint64_t*>(self + 0x24) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x20) = value8;
    const uint32_t value11 = iUpdateDetectionsAllowedPerFrame_uValue_str;
    *reinterpret_cast<uint32_t*>(self + 0x2c) = 0;
    *reinterpret_cast<uint32_t*>(self + 0x30) = value11;
    *reinterpret_cast<uint64_t*>(self + 0x34) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x3c) = static_cast<uint64_t>(0);
    return self;
}

// @f4 0x1406a2d60  shared/ai/BGSAIOpsMeter.cpp:70
extern uint32_t iPathRequestsAllowedPerFrame_uValue_str;


void BGSAIOperationsMeter::NewFrame()
{
    uint32_t high = uiPathRequestsAllowedThisFrame;
    if (uiMaxPathRequestsAllowed > high)
        high = uiMaxPathRequestsAllowed;
    uiMaxPathRequestsAllowed = high;

    if (uiPathRequestsDeniedThisFrame > 0)
        ++uiPathRequestsAllowedPerFrame;
    else
        uiPathRequestsAllowedPerFrame = iPathRequestsAllowedPerFrame_uValue_str;

    uiPathRequestsAllowedThisFrame = 0;
    uiPathRequestsDeniedThisFrame = 0;
    uiEnumRefsAllowedThisFrame = 0;
    uiEnumRefsDeniedThisFrame = 0;
    uiUpdateDetectionsAllowedThisFrame = 0;
}

// @f4 0x1406a2db0  shared/ai/BGSAIOpsMeter.cpp:137
extern "C" void* pPlayer_2;
extern "C" bool PlayerCharacter_IsSleepingorResting(void* self);

struct BGSAIOperationsMeter_CheckPermissionForPathing_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" bool BGSAIOperationsMeter_CheckPermissionForPathing(BGSAIOperationsMeter_CheckPermissionForPathing_Struct* self)
{
    uint32_t value = self->unk08;
    if (self->unk04 >= value) {
        if (!PlayerCharacter_IsSleepingorResting(pPlayer_2)) {
            ++self->unk0c;
            ++self->unk14;
            return false;
        }
    }
    return true;
}

// @f4 0x1406a2df0  shared/ai/BGSAIOpsMeter.cpp:157

// Updates the object's field in place.
void BGSAIOperationsMeter::LogPathing() { uiPathRequestsAllowedThisFrame++; }

// @f4 0x1406a2e00  shared/ai/BGSAIOpsMeter.cpp:167

bool BGSAIOperationsMeter::CheckAndLogPermissionForPathing()
{
    uint32_t cur = uiPathRequestsAllowedThisFrame;
    bool ok = cur < uiPathRequestsAllowedPerFrame;
    if (ok) {
        uiPathRequestsAllowedThisFrame = cur + 1;
    } else {
        uiPathRequestsDeniedThisFrame++;
        uiPathRequestsDeniedTotal++;
    }
    return ok;
}

// @f4 0x1406a2e20  shared/ai/BGSAIOpsMeter.cpp:205

bool BGSAIOperationsMeter::CheckPermissionForEnumRefs()
{
    bool limitExceeded = uiEnumRefsAllowedThisFrame < uiEnumRefsAllowedPerFrame;
    if (!limitExceeded)
    {
        ++uiEnumRefsDeniedThisFrame;
        ++uiEnumRefsDeniedTotal;
    }
    return limitExceeded;
}

// @f4 0x1406a2e40  shared/ai/BGSAIOpsMeter.cpp:222

// Updates the object's field in place.
void BGSAIOperationsMeter::LogEnumRefs() { uiEnumRefsAllowedThisFrame++; }

// @f4 0x1406a2e50  shared/ai/BGSAIOpsMeter.cpp:186
struct Obj
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    unsigned int a1C;
    unsigned int a20;
    int a24;
    int a28;
};

bool BGSAIOperationsMeter_CheckAndLogPermissionForEnumRefs(Obj* self)
{
    bool less = self->a1C < self->a20;
    if (less)
        self->a1C++;
    else
    {
        self->a24++;
        self->a28++;
    }
    return less;
}

// @f4 0x1406a2e70  shared/ai/BGSAIOpsMeter.cpp:240

// Updates the object's field in place.
void BGSAIOperationsMeter::LogUpdateDetection() { uiUpdateDetectionsAllowedThisFrame++; }

// @f4 0x1406a2e80  shared/ai/BGSAIOpsMeter.cpp:231
bool BGSAIOperationsMeter_CheckPermissionForUpdateDetection(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  uint32_t value = *reinterpret_cast<const uint32_t *>(bytes + 0x30);
  return *reinterpret_cast<const uint32_t *>(bytes + 0x2c) < value;
}

// @f4 0x1406a2e90  shared/ai/BGSAIOpsMeter.cpp:248
struct TargetStruct {
    uint8_t unk00[0x34];
    uint32_t count;
    uint32_t unk38;
    uint32_t sum;
    uint32_t max_val;
};

extern "C" void BGSAIOperationsMeter_LogWanderPointsTried(TargetStruct* self, uint32_t val) {
    self->count++;
    self->sum += val;

    if (val > self->max_val) {
        self->max_val = val;
    }

    if (val * 2 > self->max_val) {
        self->unk38++;
    }
}

// @f4 0x1406a2ec0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSAIOpsMeter_lambda_bb91451c_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1406a2ed0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAIOpsMeter_lambda_bb91451c_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSAIOpsMeter_lambda_bb91451c_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSAIOpsMeter_lambda_bb91451c_operator_call

// @f4 0x1406a2f50  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSAIOpsMeter_lambda_9b016173_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x1406a2fe0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIOpsMeter_lambda_5a2ac30a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSAIOpsMeter_lambda_5a2ac30a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAIOpsMeter_lambda_5a2ac30a_operator_call

// @f4 0x1406a3000  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSAIOpsMeter_lambda_5a2ac30a_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1406a3050  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIOpsMeter_lambda_8d8294c7_operator_call {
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

bool BGSAIOpsMeter_lambda_8d8294c7_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSAIOpsMeter_lambda_8d8294c7_operator_call

// @f4 0x1406a30a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIOpsMeter_lambda_8d8294c7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAIOpsMeter_lambda_8d8294c7_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSAIOpsMeter_lambda_8d8294c7_helper_func_cdecl

// @f4 0x142a55c40  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIOpsMeter();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIOpsMeter() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIOpsMeter);
}

// @f4 0x142a55c70  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAIOpsMeter(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a55c80  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIOpsMeter;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIOpsMeter(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIOpsMeter);
}

// @f4 0x142a55c90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIOpsMeter {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIOpsMeter;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIOpsMeter(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIOpsMeter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIOpsMeter

// @f4 0x142a55ca0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIOpsMeter;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIOpsMeter(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIOpsMeter);
}

// @f4 0x142a55cb0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSAIOpsMeter {
extern float DEG_1_BGSAIOpsMeter;
extern float real_41700000;
extern float DEG_15_BGSAIOpsMeter;

void init_DEG_15_BGSAIOpsMeter()
{
	DEG_15_BGSAIOpsMeter = real_41700000 * DEG_1_BGSAIOpsMeter;
}
}   // namespace ns_init_DEG_15_BGSAIOpsMeter

// @f4 0x142a55cd0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSAIOpsMeter;
extern float DEG_1_BGSAIOpsMeter;

void init_DEG_1_BGSAIOpsMeter()
{
    DEG_1_BGSAIOpsMeter = DEG_TO_RAD_BGSAIOpsMeter;
}

// @f4 0x142a55cf0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSAIOpsMeter[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIOpsMeter()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSAIOpsMeter, 0);
}

// @f4 0x142a55d00  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BGSAIOpsMeter;
extern float fBS2HkScaleSC_BGSAIOpsMeter;

float init_bhkConvert_fBS2HkScaleSC_BGSAIOpsMeter()
{
    fBS2HkScaleSC_BGSAIOpsMeter = 1.0f / fHk2BSScaleSC_BGSAIOpsMeter;
    return 1.0f / fHk2BSScaleSC_BGSAIOpsMeter;
}

// @f4 0x142a55d20  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAIOpsMeter {
extern float DEG_15_BGSAIOpsMeter;
extern float fMaxAngleToConsiderForwardC_BGSAIOpsMeter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAIOpsMeter()
{
    fMaxAngleToConsiderForwardC_BGSAIOpsMeter = DEG_15_BGSAIOpsMeter;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAIOpsMeter

// @f4 0x142a55d40  bspathfinding/MovementDefines.h:205
extern float DEG_1_BGSAIOpsMeter;
extern float fSmallAngleS_BGSAIOpsMeter;

void init_Movement_Constants_fSmallAngleS_BGSAIOpsMeter()
{
    fSmallAngleS_BGSAIOpsMeter = DEG_1_BGSAIOpsMeter;
}

// @f4 0x142a55d60  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSAIOpsMeter {
extern float DEG_1_BGSAIOpsMeter;
extern float fSmallAngleSpeedS_BGSAIOpsMeter;

void init_Movement_Constants_fSmallAngleSpeedS_BGSAIOpsMeter()
{
    fSmallAngleSpeedS_BGSAIOpsMeter = DEG_1_BGSAIOpsMeter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSAIOpsMeter

// @f4 0x142a55f00  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BGSAIOpsMeter;
extern float vBS2HkScaleSC_BGSAIOpsMeter;
extern float vBS2HkScaleSC_m128_f32_1_BGSAIOpsMeter;
extern float vBS2HkScaleSC_m128_f32_2_BGSAIOpsMeter;

void init_bhkConvert_vBS2HkScaleSC_BGSAIOpsMeter()
{
	vBS2HkScaleSC_BGSAIOpsMeter = fBS2HkScaleSC_BGSAIOpsMeter;
	vBS2HkScaleSC_m128_f32_1_BGSAIOpsMeter = fBS2HkScaleSC_BGSAIOpsMeter;
	vBS2HkScaleSC_m128_f32_2_BGSAIOpsMeter = fBS2HkScaleSC_BGSAIOpsMeter;
}

// @f4 0x142a55f30  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSAIOpsMeter {
extern float fHk2BSScaleSC_BGSAIOpsMeter;
extern float vHk2BSScaleSC_BGSAIOpsMeter;
extern float vHk2BSScaleSC_m128_f32_1_BGSAIOpsMeter;
extern float vHk2BSScaleSC_m128_f32_2_BGSAIOpsMeter;

void init_bhkConvert_vHk2BSScaleSC_BGSAIOpsMeter()
{
	vHk2BSScaleSC_BGSAIOpsMeter = fHk2BSScaleSC_BGSAIOpsMeter;
	vHk2BSScaleSC_m128_f32_1_BGSAIOpsMeter = fHk2BSScaleSC_BGSAIOpsMeter;
	vHk2BSScaleSC_m128_f32_2_BGSAIOpsMeter = fHk2BSScaleSC_BGSAIOpsMeter;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSAIOpsMeter

// @f4 0x142bb8200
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

// @f4 0x142bb8260
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIOpsMeter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIOpsMeter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIOpsMeter

// @f4 0x142bb8270
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIOpsMeter()
{
}

// @f4 0x142bb8280
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIOpsMeter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIOpsMeter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIOpsMeter
