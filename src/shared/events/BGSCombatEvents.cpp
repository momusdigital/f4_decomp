// Functions of shared/events/BGSCombatEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "types/BGSLocation.h"

// @f4 0x1407e62e0  shared/events/BGSCombatEvents.cpp:27
namespace ns_BGSKillActorEvent_ctor {
struct LocalReference;


extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*,LocalReference*);


struct BGSKillActorEvent
{
    uint32_t hVictim;
    uint32_t hKiller;
    void* pLocation;
    uint32_t iCrimeStatus;
    uint32_t iRelationshipRanktoKillerBeforeDeath;
};

BGSKillActorEvent* BGSKillActorEvent_ctor(BGSKillActorEvent* out, TESObjectREFR* apVictim,
                                    TESObjectREFR* apKiller, BGSLocation* apLocation,
                                    uint32_t aiCrimeStatus, int aiRelationshipRank)
{
    out->hVictim = 0;
    out->hKiller = 0;
    uint32_t handle;
    if (apVictim && (apVictim->m_uiRefCount & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (LocalReference*)apVictim);
        handle = resolved;
    }
    out->hVictim = handle;
    if (apKiller && (apKiller->m_uiRefCount & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (LocalReference*)apKiller);
        handle = resolved;
    }
    out->hKiller = handle;
    out->pLocation = apLocation;
    out->iCrimeStatus = aiCrimeStatus;
    out->iRelationshipRanktoKillerBeforeDeath = aiRelationshipRank;
    return out;
}
}   // namespace ns_BGSKillActorEvent_ctor

// @f4 0x1407e6380  shared/events/BGSCombatEvents.cpp:46
namespace ns_BGSAssualtActorEvent_ctor {

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* handle, TESObjectREFR* reference);


// A pair of handles with the pointer and flag that travel with them.
struct BGSAssualtActorEvent
{
    uint32_t hVictim;       // 0x00
    uint32_t hAttacker;      // 0x04
    void* pLocation;        // 0x08
    uint8_t bCrime;         // 0x10
};

BGSAssualtActorEvent* BGSAssualtActorEvent_ctor(BGSAssualtActorEvent* out, TESObjectREFR* apVictim,
                                    TESObjectREFR* apAttacker, BGSLocation* apLocation, bool abCrime)
{
    out->hVictim = 0;
    out->hAttacker = 0;
    uint32_t handle;
    if (apVictim && (apVictim->m_uiRefCount & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, apVictim);
        handle = resolved;
    }
    out->hVictim = handle;
    if (apAttacker && (apAttacker->m_uiRefCount & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, apAttacker);
        handle = resolved;
    }
    out->hAttacker = handle;
    out->pLocation = apLocation;
    out->bCrime = abCrime;
    return out;
}
}   // namespace ns_BGSAssualtActorEvent_ctor

// @f4 0x1407e6420  shared/events/BGSCombatEvents.cpp:61
namespace ns_BGSTriggerMineExplosionEvent_ctor {
struct LocalReference;


extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*,LocalReference*);


struct BGSTriggerMineExplosionEvent
{
    uint32_t hVictim;
    uint32_t hMine;
};

BGSTriggerMineExplosionEvent* BGSTriggerMineExplosionEvent_ctor(BGSTriggerMineExplosionEvent* out, TESObjectREFR* apActor,
                                    TESObjectREFR* apMine)
{
    out->hVictim = 0;
    out->hMine = 0;
    uint32_t handle;
    if (apActor && (apActor->m_uiRefCount & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (LocalReference*)apActor);
        handle = resolved;
    }
    out->hVictim = handle;
    if (apMine && (apMine->m_uiRefCount & 0x3ff) == 0)
        out->hMine = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (LocalReference*)apMine);
        out->hMine = resolved;
    }
    return out;
}
}   // namespace ns_BGSTriggerMineExplosionEvent_ctor

// @f4 0x1407e64c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSCombatEvents_lambda_5ee54a06_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSCombatEvents_lambda_5ee54a06_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSCombatEvents_lambda_5ee54a06_operator_call

// @f4 0x1407e6540  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSCombatEvents_lambda_7af5899f_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSCombatEvents_lambda_7af5899f_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSCombatEvents_lambda_7af5899f_operator_call

// @f4 0x1407e65d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCombatEvents_lambda_8c45fc2a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSCombatEvents_lambda_8c45fc2a_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSCombatEvents_lambda_8c45fc2a_operator_call

// @f4 0x1407e6620  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCombatEvents_lambda_8c45fc2a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSCombatEvents_lambda_8c45fc2a_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSCombatEvents_lambda_8c45fc2a_helper_func_cdecl

// @f4 0x1407e66a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCombatEvents_lambda_8e8cd4c2_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSCombatEvents_lambda_8e8cd4c2_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSCombatEvents_lambda_8e8cd4c2_operator_call

// @f4 0x1407e66c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCombatEvents_lambda_8e8cd4c2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSCombatEvents_lambda_8e8cd4c2_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSCombatEvents_lambda_8e8cd4c2_helper_func_cdecl

// @f4 0x1407e66f0  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_BGSStoryEventMember {
struct Functor {
    void* vftable;
    void* alloc;
};

struct Obj {
    char* m_o0;
    uint32_t m_o8;
    uint32_t m_oC;
    uint32_t m_o10;
};

extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* arr, void* functor, uint32_t cap, uint32_t elemSize);
extern void BGSStoryEventMember_ctor(void* slot, uint32_t a2, void* a3, void* a4);

uint32_t BSTArray_Add_BGSStoryEventMember(Obj* self, uint32_t aP0, void* aP1, void* aP2) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.alloc = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(&self->m_o10, &functor, self->m_o8, 0x18);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        char* slot = self->m_o0 + (uint64_t)idx * 0x18;
        if (slot) {
            BGSStoryEventMember_ctor(slot, aP0, aP1, aP2);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_Add_BGSStoryEventMember

// @f4 0x1407e6790  bscore/BSTArray.inl:1380
namespace ns_BSTArray_ConstructItems_BGSStoryEventMember {
struct BSString {
    char* data;
    unsigned short length, capacity;
};

class BGSStoryEventMember {
public:
    enum DATA_TYPE : int {};
    BGSStoryEventMember(DATA_TYPE type, const char* name, const char* tag) {
        BGSStoryEventMember_ctor(type, name, tag);
    }

private:
    DATA_TYPE dataType;
    unsigned tagCode;
    BSString memberName;
    void BGSStoryEventMember_ctor(DATA_TYPE type, const char* name, const char* tag) throw();
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class P0, class P1, class P2>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2);
};

template <class T, class Allocator>
template <class P0, class P1, class P2>
// src: PC_PDB_2019 0x1407e6790
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0, aP1, aP2);
}

template void BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>::ConstructItems(
    unsigned, unsigned, BGSStoryEventMember::DATA_TYPE, const char*, const char*);
}   // namespace ns_BSTArray_ConstructItems_BGSStoryEventMember

// @f4 0x1407e6810  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSAssualtActorEvent_ctor {
extern __declspec(thread) uint32_t etMemContextS;

extern int BGSAssualtActorEvent_uiIndex;
extern char BGSAssualtActorEvent_MemberArray[];
void BGSAssualtActorEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* manager, void* first, void* second, void* descriptor, bool flag);

// src: reasoned name (registers an entry with the manager under thread context 0x6c and keeps its handle)
void* RegisterManagedEntry(void* result, void* apName, void* apID, bool abImmediate)
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x6c;
    BGSAssualtActorEvent_CreateMembers();
    BGSAssualtActorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, BGSAssualtActorEvent_MemberArray, abImmediate);
    etMemContextS = savedContext;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSAssualtActorEvent_ctor

// @f4 0x1407e68b0  shared/events/bgsstoryeventautoregister.h:26
extern __declspec(thread) int etMemContextS;
extern int BGSKillActorEvent_uiIndex;
extern char BGSKillActorEvent_MemberArray;

void BGSKillActorEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSKillActorEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSKillActorEvent_CreateMembers();
    BGSKillActorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSKillActorEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}

// @f4 0x1407e6950  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSTriggerMineExplosionEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSTriggerMineExplosionEvent_uiIndex;
extern char BGSTriggerMineExplosionEvent_MemberArray;

void BGSTriggerMineExplosionEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSTriggerMineExplosionEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSTriggerMineExplosionEvent_CreateMembers();
    BGSTriggerMineExplosionEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSTriggerMineExplosionEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSTriggerMineExplosionEvent_ctor

// @f4 0x1407e69f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSStoryEventMember_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSStoryEventMember_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSStoryEventMember_BSTArrayHeapAllocator_ctor

// @f4 0x1407e6a10  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSStoryEventMember_BSTArrayHeapAllocator_dtor {
void BSTArray_BGSStoryEventMember_BSTArrayHeapAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_BGSStoryEventMember_BSTArrayHeapAllocator_dtor(void* apArg1)
{
    BSTArray_BGSStoryEventMember_BSTArrayHeapAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_BGSStoryEventMember_BSTArrayHeapAllocator_dtor

// @f4 0x1407e6a40
namespace ns_BGSStoryEventMember_dtor {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* once, void* state);

// The block holder.  src: reasoned name
struct BGSStoryEventMember
{
    char pad0[8];
    void* Name_pString;  // +0x08
};

// Releases the held block.  src: reasoned name
void BGSStoryEventMember_dtor(BGSStoryEventMember* self)
{
    void* block = self->Name_pString;
    if (!block)
        return;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(block, false);
    self->Name_pString = NULL;
}
}   // namespace ns_BGSStoryEventMember_dtor

// @f4 0x1407e6aa0
namespace ns_BGSStoryEventMember_scalar_deleting_dtor {
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);

// Returns the block to the engine heap.  src: reasoned name
static inline void FreeBlock(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(block, false);
}

// An object owning one heap block at 0x08.  src: reasoned name
struct BGSStoryEventMember {
    uint8_t m_pad00[0x08];
    void* Name_pString;  // 0x08
};

// Releases the owned block and, when asked, the object itself.
// src: reasoned name (scalar deleting destructor shape)
void* BGSStoryEventMember_scalar_deleting_dtor(BGSStoryEventMember* self, uint32_t flags)
{
    if (self->Name_pString != NULL) {
        FreeBlock(self->Name_pString);
        self->Name_pString = NULL;
    }
    if (flags & 1)
        FreeBlock(self);
    return self;
}
}   // namespace ns_BGSStoryEventMember_scalar_deleting_dtor

// @f4 0x1407e6b40  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSStoryEventMember_BSTArrayHeapAllocator_AddUninitialized {
struct BGSStoryEventMember;  // BGSStoryEventMember

// BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>
struct BGSStoryEventMemberArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSStoryEventMemberArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BGSStoryEventMember) */);
}
}   // namespace ns_BSTArray_BGSStoryEventMember_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407e6b80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSStoryEventMember_BSTArrayHeapAllocator_Clear {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_BGSStoryEventMember_BSTArrayHeapAllocator_Clear(int64_t *self,char abFreeMemory)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;

  if (*self != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      destination2 = (int64_t *)(*self + 8);
      value3 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
          }
          MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 3;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (abFreeMemory != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_BGSStoryEventMember_BSTArrayHeapAllocator_Clear

// @f4 0x1407e6c30  shared/events/BGSCombatEvents.h:66
namespace ns_BGSAssualtActorEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown_Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* value);

extern const char str_R1[];
extern const char str_R2[];
extern const char str_L1[];
extern const char str_V1[];

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* slot = static_cast<Unknown_Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSAssualtActorEvent_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSAssualtActorEvent_CreateMembers()
{
    BGSAssualtActorEvent_MemberArray.Add(0, "Victim", str_R1);
    BGSAssualtActorEvent_MemberArray.Add(0, "Attacker", str_R2);
    BGSAssualtActorEvent_MemberArray.Add(2, "Location", str_L1);
    BGSAssualtActorEvent_MemberArray.Add(3, "Crime", str_V1);
}
}   // namespace ns_BGSAssualtActorEvent_CreateMembers

// @f4 0x1407e70e0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BGSStoryEventMember_BSTArrayHeapAllocator_DestructItems {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, uint32_t options);

inline void ReleaseAllocation(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, 0);
}

struct BufferEntry
{
    uint64_t key;
    void* allocation;
    size_t length;

    void Clear()
    {
        if (allocation)
        {
            ReleaseAllocation(allocation);
            allocation = 0;
        }
    }
};

struct BufferArray
{
    BufferEntry* entries;

    void BSTArray_BGSStoryEventMember_BSTArrayHeapAllocator_DestructItems(uint32_t first, uint32_t count);
};

void BufferArray::BSTArray_BGSStoryEventMember_BSTArrayHeapAllocator_DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BufferEntry* entry = entries + aiStartIndex;
    if (aiCount)
    {
        size_t remaining = aiCount;
        do
        {
            entry->Clear();
            ++entry;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_BGSStoryEventMember_BSTArrayHeapAllocator_DestructItems

// @f4 0x142a69620  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSCombatEvents {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSCombatEvents();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSCombatEvents() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSCombatEvents);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSCombatEvents

// @f4 0x142a69650  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSCombatEvents(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a69660  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSCombatEvents {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSCombatEvents;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSCombatEvents(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSCombatEvents);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSCombatEvents

// @f4 0x142a69670  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSCombatEvents {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSCombatEvents;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSCombatEvents(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSCombatEvents);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSCombatEvents

// @f4 0x142a69680  shared/events/BGSCombatEvents.cpp:38
extern unsigned char BGSAssualtActorEvent_MemberArray[];
extern unsigned char BGSAssualtActorEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSAssualtActorEvent_MemberArray();

void init_BGSAssualtActorEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSAssualtActorEvent_MemberArray);
    BSTArrayBase_ctor(BGSAssualtActorEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSAssualtActorEvent_MemberArray);
}

// @f4 0x142a696b0  shared/events/BGSCombatEvents.cpp:17
namespace ns_init_BGSKillActorEvent_MemberArray {
extern unsigned char BGSKillActorEvent_MemberArray[];
extern unsigned char BGSKillActorEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSKillActorEvent_MemberArray();

void init_BGSKillActorEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSKillActorEvent_MemberArray);
    BSTArrayBase_ctor(BGSKillActorEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSKillActorEvent_MemberArray);
}
}   // namespace ns_init_BGSKillActorEvent_MemberArray

// @f4 0x142a696e0  shared/events/BGSCombatEvents.cpp:55
namespace ns_init_BGSTriggerMineExplosionEvent_MemberArray {
extern unsigned char BGSTriggerMineExplosionEvent_MemberArray[];
extern unsigned char BGSTriggerMineExplosionEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTriggerMineExplosionEvent_MemberArray();

void init_BGSTriggerMineExplosionEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSTriggerMineExplosionEvent_MemberArray);
    BSTArrayBase_ctor(BGSTriggerMineExplosionEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSTriggerMineExplosionEvent_MemberArray);
}
}   // namespace ns_init_BGSTriggerMineExplosionEvent_MemberArray

// @f4 0x142a69710  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSCombatEvents[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSCombatEvents()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSCombatEvents, 0);
}

// @f4 0x142a69720  shared/events/BGSCombatEvents.cpp:38
namespace ns_init_RegisterBGSAssualtActorEvent {
extern const char str_ASSU[];  // "ASSU"
extern const char str_Assualt_Actor_Event[];  // "Assualt Actor Event"
extern unsigned int BGSAssualtActorEvent_uiIndex;
extern unsigned char BGSAssualtActorEvent_MemberArray[];
extern "C" __declspec(thread) int etMemContextS;

void BGSAssualtActorEvent_CreateMembers(); // BGSAssualtActorEvent::CreateMembers  // src: PDB 1.10.155
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance(); // BSTSingletonImplicit<BGSStoryEventManager>::QInstance  // src: PDB 1.10.155
unsigned int BGSStoryEventManager_RegisterEvent(void* manager, const char* eventName, const char* eventCode, void* memberArray, bool flag); // BGSStoryEventManager::RegisterEvent  // src: PDB 1.10.155

// dynamic initializer for 'RegisterBGSAssualtActorEvent'  // src: PDB 1.10.155
unsigned int init_RegisterBGSAssualtActorEvent()
{
    int savedGuard = etMemContextS;
    etMemContextS = 108;

    BGSAssualtActorEvent_CreateMembers();
    void* manager = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    unsigned int result = BGSStoryEventManager_RegisterEvent(manager, str_Assualt_Actor_Event, str_ASSU, BGSAssualtActorEvent_MemberArray, false);

    etMemContextS = savedGuard;
    BGSAssualtActorEvent_uiIndex = result;
    return result;
}
}   // namespace ns_init_RegisterBGSAssualtActorEvent

// @f4 0x142a69790  shared/events/BGSCombatEvents.cpp:17
namespace ns_init_RegisterBGSKillActorEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSKillActorEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSKillActorEvent_uiIndex;

void BGSKillActorEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Kill Actor Event", id "KILL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterKillActorEvent()
{
    MemoryContextScope scope(0x6c);
    BGSKillActorEvent_CreateMembers();
    BGSKillActorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Kill Actor Event", "KILL", BGSKillActorEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSKillActorEvent

// @f4 0x142a69800  shared/events/BGSCombatEvents.cpp:55
namespace ns_init_RegisterBGSTriggerMineExplosionEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSTriggerMineExplosionEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSTriggerMineExplosionEvent_uiIndex;

void BGSTriggerMineExplosionEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Trigger Mine Explosion Event", id "TMEE"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterTriggerMineExplosionEvent()
{
    MemoryContextScope scope(0x6c);
    BGSTriggerMineExplosionEvent_CreateMembers();
    BGSTriggerMineExplosionEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Trigger Mine Explosion Event", "TMEE", BGSTriggerMineExplosionEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSTriggerMineExplosionEvent

// @f4 0x142bc00c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSCombatEvents {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSCombatEvents()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSCombatEvents

// @f4 0x142bc0120
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSCombatEvents {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSCombatEvents()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSCombatEvents

// @f4 0x142bc0130
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSCombatEvents {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSCombatEvents()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSCombatEvents

// @f4 0x142bc0140
namespace ns_atexit_BGSAssualtActorEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSAssualtActorEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSAssualtActorEvent_MemberArray() {
    if (BGSAssualtActorEvent_MemberArray.allocator.data) {
        uint32_t size = BGSAssualtActorEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSAssualtActorEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSAssualtActorEvent_MemberArray.allocator.Deallocate();
        BGSAssualtActorEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSAssualtActorEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSAssualtActorEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSAssualtActorEvent_MemberArray

// @f4 0x142bc0200
namespace ns_atexit_BGSKillActorEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSKillActorEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSKillActorEvent_MemberArray() {
    if (BGSKillActorEvent_MemberArray.allocator.data) {
        uint32_t size = BGSKillActorEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSKillActorEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSKillActorEvent_MemberArray.allocator.Deallocate();
        BGSKillActorEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSKillActorEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSKillActorEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSKillActorEvent_MemberArray

// @f4 0x142bc02c0
namespace ns_atexit_BGSTriggerMineExplosionEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSTriggerMineExplosionEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSTriggerMineExplosionEvent_MemberArray() {
    if (BGSTriggerMineExplosionEvent_MemberArray.allocator.data) {
        uint32_t size = BGSTriggerMineExplosionEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSTriggerMineExplosionEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSTriggerMineExplosionEvent_MemberArray.allocator.Deallocate();
        BGSTriggerMineExplosionEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSTriggerMineExplosionEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSTriggerMineExplosionEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSTriggerMineExplosionEvent_MemberArray
