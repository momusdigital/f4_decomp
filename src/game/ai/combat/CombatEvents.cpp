// Functions of game/ai/combat/CombatEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"

// @f4 0x1408bf390  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatEvents_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1408bf3b0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatEvents_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatEvents_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1408bf3f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatEvents_lambda_3917b636_ctor {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& CombatEvents_lambda_3917b636_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::CombatEvents_lambda_3917b636_ctor(const Handle32& _AeNewPriority)
{
    value = _AeNewPriority.value;
    return *this;
}
}   // namespace ns_CombatEvents_lambda_3917b636_ctor

// @f4 0x1408bf400  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatEvents_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatEvents_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatEvents_lambda_3917b636_operator_call

// @f4 0x1408bf450  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatEvents_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatEvents_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatEvents_lambda_4b841932_operator_call

// @f4 0x1408bf4a0  game/ai/combat/CombatEvents.cpp:20
// src: reasoned name. An object with a reference count at +0.
struct CountedAtZero {
    long refCount;  // 00
};

// src: reasoned name. A pair: an owner and a counted object it keeps a reference to.
struct OwnerAndCounted {
    void* owner;              // 00
    CountedAtZero* counted;   // 08
};

// src: reasoned name (a constructor, written out). Stores the owner and the counted object, taking a reference;
// returns the pair.
OwnerAndCounted* CombatPathStartedEvent_ctor(OwnerAndCounted* pair, void* owner, CountedAtZero* const* counted)
{
    pair->owner = owner;
    pair->counted = *counted;
    if (*counted) {
        _InterlockedIncrement(&(*counted)->refCount);
    }
    return pair;
}

// @f4 0x1408bf4c0  game/ai/combat/CombatEvents.cpp:26
void *CombatMovementRequestEvent_ctor(void *object, void *value) {
  *reinterpret_cast<void **>(object) = value;
  void *result = object;
  if (value) {
    _InterlockedIncrement(
        reinterpret_cast<long *>(static_cast<char *>(value) + 8));
  }
  return result;
}

// @f4 0x1408bf4e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatEvents_lambda_8e494194_ctor {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& CombatEvents_lambda_8e494194_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::CombatEvents_lambda_8e494194_ctor(const Handle32& _AeNewPriority)
{
    value = _AeNewPriority.value;
    return *this;
}
}   // namespace ns_CombatEvents_lambda_8e494194_ctor

// @f4 0x1408bf4f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatEvents_lambda_8e494194_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatEvents_lambda_8e494194_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatEvents_lambda_8e494194_operator_call

// @f4 0x1408bf570  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatEvents_lambda_a36ecb80_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatEvents_lambda_a36ecb80_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatEvents_lambda_a36ecb80_operator_call

// @f4 0x1408bf600  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatEvents_lambda_4d0af5a4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CombatEvents_lambda_4d0af5a4_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatEvents_lambda_4d0af5a4_operator_call

// @f4 0x1408bf620  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatEvents_lambda_4d0af5a4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool CombatEvents_lambda_4d0af5a4_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatEvents_lambda_4d0af5a4_helper_func_cdecl

// @f4 0x1408bf670  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatEvents_lambda_851a0a45_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatEvents_lambda_851a0a45_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatEvents_lambda_851a0a45_operator_call

// @f4 0x1408bf6c0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatEvents_lambda_851a0a45_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x142a72650  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatEvents {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatEvents();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatEvents() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatEvents);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatEvents

// @f4 0x142a72680  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatEvents()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a72690  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatEvents {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatEvents;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatEvents()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatEvents);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatEvents

// @f4 0x142a726a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatEvents {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatEvents;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatEvents()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatEvents);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatEvents

// @f4 0x142a726b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatEvents {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatEvents;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatEvents()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatEvents);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatEvents

// @f4 0x142a726c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatEvents {
extern float DEG_1_CombatEvents;
extern float real_41700000;
extern float DEG_15_CombatEvents;

void init_DEG_15_CombatEvents()
{
	DEG_15_CombatEvents = real_41700000 * DEG_1_CombatEvents;
}
}   // namespace ns_init_DEG_15_CombatEvents

// @f4 0x142a726e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatEvents {
extern float DEG_TO_RAD_CombatEvents;
extern float DEG_1_CombatEvents;

void init_DEG_1_CombatEvents()
{
    DEG_1_CombatEvents = DEG_TO_RAD_CombatEvents;
}
}   // namespace ns_init_DEG_1_CombatEvents

// @f4 0x142a72700  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatEvents[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatEvents()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatEvents, 0);
}

// @f4 0x142a72710  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatEvents {
extern float fHk2BSScaleSC_CombatEvents;
extern float fBS2HkScaleSC_CombatEvents;

float init_bhkConvert_fBS2HkScaleSC_CombatEvents()
{
    fBS2HkScaleSC_CombatEvents = 1.0f / fHk2BSScaleSC_CombatEvents;
    return 1.0f / fHk2BSScaleSC_CombatEvents;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatEvents

// @f4 0x142a72730  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatEvents {
extern float DEG_15_CombatEvents;
extern float fMaxAngleToConsiderForwardC_CombatEvents;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatEvents()
{
    fMaxAngleToConsiderForwardC_CombatEvents = DEG_15_CombatEvents;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatEvents

// @f4 0x142a72750  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatEvents {
extern float DEG_1_CombatEvents;
extern float fSmallAngleS_CombatEvents;

void init_Movement_Constants_fSmallAngleS_CombatEvents()
{
    fSmallAngleS_CombatEvents = DEG_1_CombatEvents;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatEvents

// @f4 0x142a72770  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatEvents {
extern float DEG_1_CombatEvents;
extern float fSmallAngleSpeedS_CombatEvents;

void init_Movement_Constants_fSmallAngleSpeedS_CombatEvents()
{
    fSmallAngleSpeedS_CombatEvents = DEG_1_CombatEvents;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatEvents

// @f4 0x142a72790  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatEvents {
extern float fBS2HkScaleSC_CombatEvents;
extern float vBS2HkScaleSC_CombatEvents;
extern float vBS2HkScaleSC_m128_f32_1_CombatEvents;
extern float vBS2HkScaleSC_m128_f32_2_CombatEvents;

void init_bhkConvert_vBS2HkScaleSC_CombatEvents()
{
	vBS2HkScaleSC_CombatEvents = fBS2HkScaleSC_CombatEvents;
	vBS2HkScaleSC_m128_f32_1_CombatEvents = fBS2HkScaleSC_CombatEvents;
	vBS2HkScaleSC_m128_f32_2_CombatEvents = fBS2HkScaleSC_CombatEvents;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatEvents

// @f4 0x142a727c0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatEvents {
extern float fHk2BSScaleSC_CombatEvents;
extern float vHk2BSScaleSC_CombatEvents;
extern float vHk2BSScaleSC_m128_f32_1_CombatEvents;
extern float vHk2BSScaleSC_m128_f32_2_CombatEvents;

void init_bhkConvert_vHk2BSScaleSC_CombatEvents()
{
	vHk2BSScaleSC_CombatEvents = fHk2BSScaleSC_CombatEvents;
	vHk2BSScaleSC_m128_f32_1_CombatEvents = fHk2BSScaleSC_CombatEvents;
	vHk2BSScaleSC_m128_f32_2_CombatEvents = fHk2BSScaleSC_CombatEvents;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatEvents

// @f4 0x142bc5aa0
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

// @f4 0x142bc5b00
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatEvents()
{
}

// @f4 0x142bc5b10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatEvents {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatEvents()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatEvents

// @f4 0x142bc5b20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatEvents {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatEvents()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatEvents
