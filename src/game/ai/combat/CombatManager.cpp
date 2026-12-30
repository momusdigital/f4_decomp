// Functions of game/ai/combat/CombatManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "MemoryManager.h"
#include <type_traits>
#include <stdint.h>
#include <new>
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "shared/Collector.h"
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/Member10_Object.h"
#include "shared/NiTMallocInterface.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSTSingletonSDM.h"
#include "shared/ScatterEntry.h"
#include "shared/HashEntry.h"
#include "shared/HashTable.h"
#include "BSReadWriteLock.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/Form.h"
#include "fields/Actor.h"
#include "fields/CombatController.h"
#include "types/CombatBlackboard.h"
#include "types/CombatGroup.h"
#include "enums/BSContainer.h"
#include "enums/DETECTION_PRIORITY.h"

// @f4 0x141083fd0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatManager_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x141083ff0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatManager_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatManager_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x141084030  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatManager_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x141084040  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatManager_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatManager_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatManager_lambda_3917b636_operator_call

// @f4 0x141084090  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatManager_lambda_4b841932_operator_call {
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

bool CombatManager_lambda_4b841932_operator_call(const void*, Asset* const& aHandle)
{
    Asset* asset = aHandle;
    AssetManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    const uint32_t kindMask = 0x70000000u;
    const uint32_t kind = asset->referenceState & kindMask;
    // The first two reference states can be registered.
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace ns_CombatManager_lambda_4b841932_operator_call

// @f4 0x141084190  game/ai/combat/CombatManager.cpp:95
namespace ns_CombatManager_dtor {
uint64_t CombatManager_ClearData();
uint64_t CombatMathUtilities_Shutdown();
uint64_t NiFree_NiMemoryDefines(uint64_t);

extern unsigned char NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_CombatManager;

uint64_t CombatManager_dtor(uint64_t self)
{
    CombatManager_ClearData();
    CombatMathUtilities_Shutdown();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_vftable);
    const uint64_t callResult3 = NiFree_NiMemoryDefines(value3);
    BSTSingletonSDMBase_pinstanceS_CombatManager = 0;
    return callResult3;
}
}   // namespace ns_CombatManager_dtor

// @f4 0x1410841d0  game/ai/combat/CombatManager.cpp:102
namespace ns_CombatManager_InitializeData {
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence) throw();
extern void *MemoryManager_Allocate(MemoryManager *self, size_t aSize,
                           unsigned auiAlignment, bool abAlignmentRequired) throw();
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
inline MemoryManager *GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}
extern __declspec(thread) unsigned etMemContextS;
struct MemoryScope {
  unsigned previous;
  MemoryScope() : previous(etMemContextS) { etMemContextS = 0x71; }
  ~MemoryScope() { etMemContextS = previous; }
};
class BSReadWriteLock {
public:
  unsigned threadId;
  volatile unsigned lockValue;
  BSReadWriteLock() throw();
};
class CombatCoverMap {
public:
  CombatCoverMap() throw();
};
class CombatThreatMap {
public:
  CombatThreatMap() throw();
};
class CombatTargetMap {
public:
  CombatTargetMap() throw();
};
class CombatPositionMap {
public:
  CombatPositionMap() throw();
};
class CombatMagicEffectDataManager {
public:
  CombatMagicEffectDataManager() throw();
};
class CombatPathManager {
public:
  CombatPathManager() throw();
};
class CombatBlackboard {
public:
  CombatBlackboard() throw();
  static void *operator new(size_t size) throw() {
    return MemoryManager_Allocate(GetMemoryManager(), size, 0, false);
  }
  char data[0x50];
};
extern CombatCoverMap *BSTSingletonSDMBase_pinstanceS_CombatCoverMap;
extern char BSTSingletonSDMOpStaticBuffer_CombatCoverMap_QBuffer_cBuffer[];
extern CombatThreatMap *BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
extern char BSTSingletonSDMOpStaticBuffer_CombatThreatMap_QBuffer_cBuffer[];
extern CombatTargetMap *BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
extern char BSTSingletonSDMOpStaticBuffer_CombatTargetMap_QBuffer_cBuffer[];
extern CombatPositionMap *BSTSingletonSDMBase_pinstanceS_CombatPositionMap;
extern char BSTSingletonSDMOpStaticBuffer_CombatPositionMap_QBuffer_cBuffer[];
struct CombatLockedData;
extern CombatLockedData *BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;
extern char BSTSingletonSDMOpStaticBuffer_CombatDialogueManager_QBuffer_cBuffer[];
struct CombatLockedDataSingleton {
  CombatLockedDataSingleton() throw() {
    BSTSingletonSDMBase_pinstanceS_CombatDialogueManager = reinterpret_cast<CombatLockedData *>(this);
  }
};
struct CombatLockedData : CombatLockedDataSingleton {
  unsigned value;
  BSReadWriteLock Lock;
  CombatLockedData() throw() {}
};
extern CombatMagicEffectDataManager *BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_CombatMagicEffectDataManager[];
extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern char BSTSingletonSDMOpStaticBuffer_CombatPathManager_QBuffer_cBuffer[];
extern bool bDebugCombat_uValue_str;
extern void *BSTSingletonSDMBase_pinstanceS_CombatDebugManager;
extern char BSTSingletonSDMOpStaticBuffer_CombatDebugManager_QBuffer_cBuffer[];
struct ActorTargetEntry;
extern ActorTargetEntry BSTScatterTableKernel_deadbeef_int64;
struct LocalActorTargetingMap {
  unsigned __int64 pad00;
  unsigned pad08, capacity, freeCount, goodCount;
  ActorTargetEntry *sentinel;
  unsigned __int64 pad20;
  ActorTargetEntry *entries;
  LocalActorTargetingMap()
      : capacity(0), freeCount(0), goodCount(0), sentinel(&BSTScatterTableKernel_deadbeef_int64),
        entries(0) {}
  static void *operator new(size_t size) throw() {
    return MemoryManager_Allocate(GetMemoryManager(), size, 0, false);
  }
};
class CombatManager {
public:
  char singletonData[0x20];
  LocalActorTargetingMap *pLocalActorTargetingMap;
  CombatBlackboard *pCombatBlackboard;
  void InitializeData();
};
// src: PC_PDB_2019 0x1410841d0
void CombatManager::InitializeData() {
  MemoryScope context;
  if (!BSTSingletonSDMBase_pinstanceS_CombatCoverMap)
    BSTSingletonSDMBase_pinstanceS_CombatCoverMap = new (BSTSingletonSDMOpStaticBuffer_CombatCoverMap_QBuffer_cBuffer) CombatCoverMap;
  if (!BSTSingletonSDMBase_pinstanceS_CombatThreatMap)
    BSTSingletonSDMBase_pinstanceS_CombatThreatMap = new (BSTSingletonSDMOpStaticBuffer_CombatThreatMap_QBuffer_cBuffer) CombatThreatMap;
  if (!BSTSingletonSDMBase_pinstanceS_CombatTargetMap)
    BSTSingletonSDMBase_pinstanceS_CombatTargetMap = new (BSTSingletonSDMOpStaticBuffer_CombatTargetMap_QBuffer_cBuffer) CombatTargetMap;
  if (!BSTSingletonSDMBase_pinstanceS_CombatPositionMap)
    BSTSingletonSDMBase_pinstanceS_CombatPositionMap = new (BSTSingletonSDMOpStaticBuffer_CombatPositionMap_QBuffer_cBuffer) CombatPositionMap;
  if (!BSTSingletonSDMBase_pinstanceS_CombatDialogueManager)
    BSTSingletonSDMBase_pinstanceS_CombatDialogueManager = new (BSTSingletonSDMOpStaticBuffer_CombatDialogueManager_QBuffer_cBuffer) CombatLockedData;
  if (!BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager)
    BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager = new (BSTSingletonSDMOpStaticBuffer_cBuffer_CombatMagicEffectDataManager) CombatMagicEffectDataManager;
  if (!BSTSingletonSDMBase_pinstanceS_CombatPathManager)
    BSTSingletonSDMBase_pinstanceS_CombatPathManager = new (BSTSingletonSDMOpStaticBuffer_CombatPathManager_QBuffer_cBuffer) CombatPathManager;
  if (bDebugCombat_uValue_str)
  {
    void *pbuffer = BSTSingletonSDMOpStaticBuffer_CombatDebugManager_QBuffer_cBuffer;
    if (BSTSingletonSDMBase_pinstanceS_CombatDebugManager)
      pbuffer = BSTSingletonSDMBase_pinstanceS_CombatDebugManager;
    BSTSingletonSDMBase_pinstanceS_CombatDebugManager = pbuffer;
  }
  pLocalActorTargetingMap = new LocalActorTargetingMap;
  pCombatBlackboard = new CombatBlackboard;
}
}   // namespace ns_CombatManager_InitializeData

// @f4 0x141084740  game/ai/combat/CombatManager.cpp:175
namespace ns_CombatManager_UpdateMainThread {

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();  // MemoryManager::UpdateInitState
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();  // MemoryManager::Deallocate


class BSAutoWriteLock {
public:
  explicit BSAutoWriteLock(BSReadWriteLock *apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
  ~BSAutoWriteLock() throw() { if (pLock) pLock->UnlockWrite(); }
  BSReadWriteLock *pLock;
};

class CombatGroup {
public:
  ~CombatGroup() throw();
  bool IsEmpty() const throw();
  static void operator delete(void *apMem) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), apMem, false);
  }
};


template <class T, class TAlloc> class NiTArray {
public:
  virtual ~NiTArray() throw();
  unsigned short GetSize() const throw() { return m_usSize; }
  unsigned short GetEffectiveSize() const throw() { return m_usESize; }
  T GetAt(unsigned int uiIndex) const throw() { return m_pBase[uiIndex]; }
  void SetAt(unsigned int uiIndex, const T &element) throw() {
    if (uiIndex >= m_usSize) {
      m_usSize = (unsigned short)(uiIndex + 1);
      if (element != T(0))
        m_usESize++;
    } else {
      if (element != T(0)) {
        if (m_pBase[uiIndex] == T(0))
          m_usESize++;
      } else {
        if (m_pBase[uiIndex] != T(0))
          m_usESize--;
      }
    }
    m_pBase[uiIndex] = element;
  }
  void Compact() throw();

  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
};

template <class T> class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {};

template <unsigned int B, unsigned int A> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern void BSTScatterTableKernel_NoOpFunctor_int64(const ActorHandle &arKey, const __int64 &arValue) throw();  // BSTScatterTableKernel<...>::NoOpFunctor

struct LocalActorTargetingMap {
  struct Entry {
    ActorHandle key;
    __int64 value;
    Entry *next;
  };
  unsigned __int64 pad00;
  unsigned int pad08, capacity, free, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  __forceinline void Clear() throw() {
    if (entries) {
      Entry *e = entries;
      unsigned int n = capacity;
      while (n) {
        --n;
        if (e->next) {
          BSTScatterTableKernel_NoOpFunctor_int64(ActorHandle(e->key), e->value);
          e->next = 0;
        }
        ++e;
      }
    } else {
      capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
  }
};


class CombatManager {
public:
  void UpdateMainThread(bool abTimeStopped);
  void UpdateLowMovement() throw();
  void UpdateCombatMusic() throw();

  void *pSingletonPad;                                // +0x00
  NiTPrimitiveArray<CombatGroup *> CombatGroups;      // +0x08
  LocalActorTargetingMap *pLocalActorTargetingMap;    // +0x20
  CombatBlackboard *pCombatBlackboard;                // +0x28
  BSReadWriteLock CombatGroupLock;                    // +0x30
  BSReadWriteLock LocalActorLock;                     // +0x38
  AITimeStamp fCombatMusicStartedTimeStamp;           // +0x40
  AITimer CombatMusicStopTimer;                       // +0x44
  AITimer CombatMusicUpdateTimer;                     // +0x4c
  unsigned int uiCombatantCount;                      // +0x54
  unsigned int uiNextGroupID;                         // +0x58
};

// src: PC_PDB_2019 0x141084740
void CombatManager::UpdateMainThread(bool abTimeStopped) {
  unsigned int uiSize = CombatGroups.GetSize();
  if (uiSize) {
    BSAutoWriteLock lock(&CombatGroupLock);
    for (unsigned int i = 0; i < uiSize; ++i) {
      CombatGroup *pGroup = CombatGroups.GetAt(i);
      if (pGroup && pGroup->IsEmpty()) {
        delete pGroup;
        CombatGroups.SetAt(i, 0);
      }
    }
    if (!CombatGroups.GetEffectiveSize()) {
      CombatGroups.Compact();
      pLocalActorTargetingMap->Clear();
    }
  }
  if (!abTimeStopped)
    UpdateLowMovement();
  UpdateCombatMusic();
}
}   // namespace ns_CombatManager_UpdateMainThread

// @f4 0x1410848e0  game/ai/combat/CombatManager.cpp:216
namespace ns_CombatManager_UpdateLowMovement {
// src: RTTI
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void AddReference() { _InterlockedIncrement(&referenceCount); }

    void ReleaseReference()
    {
        if (((_InterlockedExchangeAdd(&referenceCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long referenceCount;
};

// src: reasoned name for the combat state reached from each actor
struct CombatController {
    std::aligned_storage<0x90, 8>::type combatState;
    float updateDelay;
};

// src: RTTI
struct Actor : TESForm, BSHandleRefObject {
    std::aligned_storage<0x2f8, 8>::type actorState;
    CombatController* combatController;
};

// src: reasoned name for a combat group record keyed by an actor handle
struct CombatGroupMember {
    uint32_t actorHandle;

    uint32_t GetActorHandle() const { return actorHandle; }
    std::aligned_storage<0x10, 8>::type memberState;
};

// src: RTTI
struct CombatGroup {
    std::aligned_storage<0x20, 8>::type groupState;
    BSTArrayHeapAllocator members;
    BSTArrayBase memberCount;
};

// src: RTTI
struct NiCombatGroupArray {
    virtual ~NiCombatGroupArray();

    CombatGroup** groups;
    uint16_t capacity;
    uint16_t firstFreeEntry;
    uint16_t size;
    uint16_t growBy;
};

// src: reasoned name for the combat group owner
struct CombatGroupManager {
    void* managerState;
    NiCombatGroupArray combatGroups;

    void UpdateDelayedActors();
};

// src: reasoned names for the pending actor collection and its insertion value
struct PendingActors {
    // src: reasoned name for the packed capacity and storage mode
    struct StorageHeader {
        unsigned capacity : 31;
        unsigned inlineStorage : 1;

        StorageHeader() : capacity(0) {}
    };

    StorageHeader header;
    union {
        Actor** heapActors;
        Actor* localActors[128];
    };
    BSTArrayBase count;

    PendingActors() { header.inlineStorage = 1; }

    Actor** Data() { return header.inlineStorage ? localActors : heapActors; }

    Actor*& operator[](uint32_t index) { return Data()[index]; }
};

// src: reasoned name for the actor and reference passed to the insertion routine
struct PendingActor {
    Actor* actor;
    Actor* reference;
};

// src: reasoned name for the handle resolution and its retained actor
struct ActorLookup {
    Actor* resolved;
    Actor* retained;

    Actor*& ResetOutput()
    {
        resolved = nullptr;
        return resolved;
    }
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t& handle, Actor*& actor);
void BSTArray_Add_1024_CombatHandlePtr(PendingActors* actors, const PendingActor& actor);
bool Actor_IsPathing(Actor* actor);
void Actor_UpdateLowMovement(Actor* actor, float delay);
void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTSmallArrayHeapAllocatorCore_Deallocate(PendingActors* array);

// src: reasoned name from clearing and reapplying positive combat update delays
void CombatGroupManager::UpdateDelayedActors()
{
    PendingActors actorArray;
    BSTArrayBase_ctor(&actorArray.count);

    const auto collectActor = [&actorArray](const CombatGroupMember& member) {
        ActorLookup lookup;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(member.GetActorHandle(), lookup.ResetOutput());
        lookup.retained = lookup.resolved;
        Actor* reference = lookup.retained;
        if (reference) {
            CombatController* controller = reference->combatController;
            if (controller && !(controller->updateDelay <= 0.0f)) {
                reference->AddReference();
                reference = lookup.resolved;
                PendingActor pending = {reference, reference};
                BSTArray_Add_1024_CombatHandlePtr(&actorArray, pending);
            }
            reference->ReleaseReference();
        }
    };

    for (uint32_t groupIndex = 0; groupIndex < combatGroups.firstFreeEntry; ++groupIndex) {
        CombatGroup* group = combatGroups.groups[groupIndex];
        if (!group)
            continue;

        const uint32_t memberCount = group->memberCount.size;
        for (uint32_t memberIndex = 0; memberIndex < memberCount; ++memberIndex) {
            const CombatGroupMember* members = static_cast<const CombatGroupMember*>(group->members.data);
            collectActor(members[memberIndex]);
        }
    }

    uint32_t index = 0;
    uint32_t pendingCount = actorArray.count.size;
    if (pendingCount) {
        do {
            CombatController* controller = actorArray[index]->combatController;
            if (controller) {
                const float delay = controller->updateDelay;
                controller->updateDelay = 0.0f;
                if (Actor_IsPathing(actorArray[index]))
                    Actor_UpdateLowMovement(actorArray[index], delay);
                pendingCount = actorArray.count.size;
            }
        } while (++index < pendingCount);
    }

    if (actorArray.header.inlineStorage || actorArray.heapActors) {
        Actor** actor = actorArray.Data();
        if (pendingCount != 0) {
            size_t remaining = pendingCount;
            do {
                if (*actor)
                    (*actor)->ReleaseReference();
                ++actor;
            } while (--remaining);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(&actorArray);
        actorArray.count.size = 0;
    }
    BSTArrayBase_dtor(&actorArray.count);
}
}   // namespace ns_CombatManager_UpdateLowMovement

// @f4 0x141084b70  game/ai/combat/CombatManager.cpp:263
namespace ns_CombatManager_QueueCombatJobs {
uint64_t CombatManager_ForEachCombatant_lambda_0170166f(uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_CombatManager;

uint64_t CombatManager_QueueCombatJobs(uint64_t self, uint64_t arJobList)
{
    uint64_t outputValue1;
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_CombatManager;
    outputValue1 = arJobList;
    const uint64_t callResult1 = CombatManager_ForEachCombatant_lambda_0170166f(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace ns_CombatManager_QueueCombatJobs

// @f4 0x141084db0  game/ai/combat/CombatManager.cpp:451
// Does nothing (an empty override or callback).
void CombatManager_RemoveCombatant()
{
}

// @f4 0x141084dc0  game/ai/combat/CombatManager.cpp:462
void CombatGroup_RemoveTarget_Actor(void* item, void* arg);

struct ItemTable {
    uint8_t unk00[0x10];
    void** items;
    uint8_t unk18[0x2];
    uint16_t count;
};

void CombatManager_StopCombatWithActor(ItemTable* table, void* arg)
{
    uint32_t i = 0;
    while (i < table->count) {
        void* item = table->items[i];
        if (item != 0)
            CombatGroup_RemoveTarget_Actor(item, arg);
        i++;
    }
}

// @f4 0x141084ef0  game/ai/combat/CombatManager.cpp:1218
struct Reference;
struct RegisteredGroup
{
    const void* vtable;
    void* registrations;
    uint32_t registrationCapacity;
    uint32_t registrationAllocatorFlags;
    uint32_t registrationCount;
    uint32_t groupFlags;
    void* groupOwner;
    void* groupData;
    uint32_t memberCount;
};

struct GroupArray
{
    const void* vtable;
    RegisteredGroup** entries;
    uint16_t capacity;
    uint16_t extent;
    uint16_t count;
    uint16_t growBy;
};

struct RegisteredGroups
{
    const void* vtable;
    GroupArray groups;
};

bool CombatGroup_IsTarget(RegisteredGroup* group, const Reference* reference);

uint32_t CombatManager_CountCombatants(const RegisteredGroups* registry, const Reference* reference)
{
    uint32_t total = 0;
    if (reference)
    {
        for (uint32_t index = 0; index < registry->groups.extent; ++index)
        {
            RegisteredGroup* group = registry->groups.entries[index];
            if (group && CombatGroup_IsTarget(group, reference))
                total += group->memberCount;
        }
    }
    return total;
}

// @f4 0x141084f90  game/ai/combat/CombatManager.cpp:1241
namespace ns_CombatManager_GetTargetLostPercentage {


extern float real_7f7fffff;
extern float real_3f800000;
extern float fCombatDetectionLostTimeLimit_uValue_str;

class CombatManager
{
public:
    float GetTargetLostPercentage(Actor* apTarget) const;

    char pad00[0x10];
    CombatGroup** pCombatGroups;    // 0x10
    uint16_t usMaxSize;             // 0x18
    uint16_t usSize;                // 0x1a
};

// src: PC_PDB_2019 0x141084f90
float CombatManager::GetTargetLostPercentage(Actor* apTarget) const
{
    float fLowest = real_7f7fffff;
    for (uint32_t i = 0; i < usSize; i++)
    {
        CombatGroup* pGroup = pCombatGroups[i];
        if (pGroup && !pGroup->GetTargetLost(apTarget))
        {
            float fTime = pGroup->GetTargetLastKnownTime(apTarget);
            if (fLowest >= fTime)
                fLowest = fTime;
        }
    }
    float fResult = fLowest / fCombatDetectionLostTimeLimit_uValue_str;
    return fResult >= real_3f800000 ? real_3f800000 : fResult;
}
}   // namespace ns_CombatManager_GetTargetLostPercentage

// @f4 0x141085040  game/ai/combat/CombatManager.cpp:1264
namespace ns_CombatManager_GetStealthPoints {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern float fCombatStealthPointMax_uValue_str;



struct CombatManager
{
    uint8_t unknown000[0x10];
    CombatGroup** groups;
    uint8_t unknown018[0x2];
    uint16_t groupCount;
    float GetStealthPoints(Actor* target);
};

float CombatManager::GetStealthPoints(Actor* apTarget)
{
    float result = fCombatStealthPointMax_uValue_str;
    for (uint32_t index = 0; index < groupCount; ++index)
    {
        CombatGroup* group = groups[index];
        if (group != nullptr)
        {
            float points = group->GetTargetStealthPoints(apTarget);
            if (result >= points)
                result = points;
        }
    }
    return result;
}
}   // namespace ns_CombatManager_GetStealthPoints

// @f4 0x1410850c0  game/ai/combat/CombatManager.cpp:499
namespace ns_CombatManager_AddSpectatorForCombatGroup {
void Actor_InitiateSpectator(uint64_t, uint64_t);
void SpectatorPackage_AddThreatFromActorToCombatTarget(uint64_t, uint64_t);
void CombatManager_AddLocalActor(uint64_t, uint64_t);

void CombatManager_AddSpectatorForCombatGroup(uint64_t self,int64_t apSpectator,int64_t apCombatant)

{

  int64_t pCurrentProcess2;

  int64_t value2;

  if (apSpectator != apCombatant) {

    pCurrentProcess2 = *(int64_t *)&((fields::Actor *)apSpectator)->pCurrentProcess;

    value2 = *(int64_t *)(pCurrentProcess2 + 0x20);

    if ((value2 == 0) || (*(char *)(value2 + 0x24) != '\x18')) {

      Actor_InitiateSpectator((uint64_t)(apSpectator),(uint64_t)(apCombatant));

      value2 = *(int64_t *)(pCurrentProcess2 + 0x20);

    }

    if ((value2 != 0) && (*(char *)(value2 + 0x24) == '\x18')) {

      SpectatorPackage_AddThreatFromActorToCombatTarget((uint64_t)(value2),(uint64_t)(apCombatant));

    }

    CombatManager_AddLocalActor((uint64_t)(self),(uint64_t)(apSpectator));

  }

  return;

}
}   // namespace ns_CombatManager_AddSpectatorForCombatGroup

// @f4 0x141085320  game/ai/combat/CombatManager.cpp:563
namespace ns_CombatManager_GetWantToHelpTarget {
typedef uint64_t code_t(...);

struct PairHolder
{
  int64_t found;
  int64_t copy;
};

uint64_t BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t*, int64_t*);
uint8_t CombatManager_GetWanttoHelpGroup(uint64_t, int64_t, int64_t *a3);

static inline int64_t GetSmartPointer(uint32_t handle)
{
  PairHolder holder;
  holder.found = 0;
  BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &holder.found);
  int64_t sptarget = holder.found;
  holder.copy = sptarget;
  return sptarget;
}

bool CombatManager_GetWantToHelpTarget(uint64_t self, uint64_t apActor, int64_t *apAttacker)
{
  uint32_t u3;
  int64_t l4;
  char c5;
  int64_t l6;
  int64_t index;
  uint32_t u8;

  l6 = (**(code_t **)(*apAttacker + 0x790))(apAttacker);
  if (l6 == 0) {
    return 0;
  }
  u3 = *(uint32_t *)(l6 + 0x18);
  u8 = 0;
  if (u3 != 0) {
    index = 0;
    do {
      l4 = GetSmartPointer(*(uint32_t *)(index + *(int64_t *)(l6 + 8)));
      c5 = CombatManager_GetWanttoHelpGroup(self, apActor, (int64_t *)(l4));
      if (c5 != '\0') {
        if (l4 != 0) {
          int64_t *sub90 = (int64_t *)(l4 + 0x20);
          if ((_InterlockedDecrement((long *)(sub90 + 1)) & 0x3ff) == 0) {
            (**(code_t **)(*sub90 + 8))(sub90);
          }
        }
        return 1;
      }
      if (l4 != 0) {
        int64_t *sub91 = (int64_t *)(l4 + 0x20);
        if ((_InterlockedDecrement((long *)(sub91 + 1)) & 0x3ff) == 0) {
          (**(code_t **)(*sub91 + 8))(sub91);
        }
      }
      u8 = u8 + 1;
      index = index + 0xd0;
    } while (u8 < u3);
  }
  return 0;
}
}   // namespace ns_CombatManager_GetWantToHelpTarget

// @f4 0x141085440  game/ai/combat/CombatManager.cpp:586
namespace ns_CombatManager_GetHostileToActorsTargets {
// src: PC_PDB_2019 0x141085440

class Actor;
struct TargetArray;

template <int A, int B> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : bits(other.bits) {}
    unsigned int bits;
};


struct HandleRefObject {
    void** vptr;
    volatile long refCount;
};

class Actor {
public:
    virtual void unusedSlot000() = 0;
    virtual void unusedSlot001() = 0;
    virtual void unusedSlot002() = 0;
    virtual void unusedSlot003() = 0;
    virtual void unusedSlot004() = 0;
    virtual void unusedSlot005() = 0;
    virtual void unusedSlot006() = 0;
    virtual void unusedSlot007() = 0;
    virtual void unusedSlot008() = 0;
    virtual void unusedSlot009() = 0;
    virtual void unusedSlot010() = 0;
    virtual void unusedSlot011() = 0;
    virtual void unusedSlot012() = 0;
    virtual void unusedSlot013() = 0;
    virtual void unusedSlot014() = 0;
    virtual void unusedSlot015() = 0;
    virtual void unusedSlot016() = 0;
    virtual void unusedSlot017() = 0;
    virtual void unusedSlot018() = 0;
    virtual void unusedSlot019() = 0;
    virtual void unusedSlot020() = 0;
    virtual void unusedSlot021() = 0;
    virtual void unusedSlot022() = 0;
    virtual void unusedSlot023() = 0;
    virtual void unusedSlot024() = 0;
    virtual void unusedSlot025() = 0;
    virtual void unusedSlot026() = 0;
    virtual void unusedSlot027() = 0;
    virtual void unusedSlot028() = 0;
    virtual void unusedSlot029() = 0;
    virtual void unusedSlot030() = 0;
    virtual void unusedSlot031() = 0;
    virtual void unusedSlot032() = 0;
    virtual void unusedSlot033() = 0;
    virtual void unusedSlot034() = 0;
    virtual void unusedSlot035() = 0;
    virtual void unusedSlot036() = 0;
    virtual void unusedSlot037() = 0;
    virtual void unusedSlot038() = 0;
    virtual void unusedSlot039() = 0;
    virtual void unusedSlot040() = 0;
    virtual void unusedSlot041() = 0;
    virtual void unusedSlot042() = 0;
    virtual void unusedSlot043() = 0;
    virtual void unusedSlot044() = 0;
    virtual void unusedSlot045() = 0;
    virtual void unusedSlot046() = 0;
    virtual void unusedSlot047() = 0;
    virtual void unusedSlot048() = 0;
    virtual void unusedSlot049() = 0;
    virtual void unusedSlot050() = 0;
    virtual void unusedSlot051() = 0;
    virtual void unusedSlot052() = 0;
    virtual void unusedSlot053() = 0;
    virtual void unusedSlot054() = 0;
    virtual void unusedSlot055() = 0;
    virtual void unusedSlot056() = 0;
    virtual void unusedSlot057() = 0;
    virtual void unusedSlot058() = 0;
    virtual void unusedSlot059() = 0;
    virtual void unusedSlot060() = 0;
    virtual void unusedSlot061() = 0;
    virtual void unusedSlot062() = 0;
    virtual void unusedSlot063() = 0;
    virtual void unusedSlot064() = 0;
    virtual void unusedSlot065() = 0;
    virtual void unusedSlot066() = 0;
    virtual void unusedSlot067() = 0;
    virtual void unusedSlot068() = 0;
    virtual void unusedSlot069() = 0;
    virtual void unusedSlot070() = 0;
    virtual void unusedSlot071() = 0;
    virtual void unusedSlot072() = 0;
    virtual void unusedSlot073() = 0;
    virtual void unusedSlot074() = 0;
    virtual void unusedSlot075() = 0;
    virtual void unusedSlot076() = 0;
    virtual void unusedSlot077() = 0;
    virtual void unusedSlot078() = 0;
    virtual void unusedSlot079() = 0;
    virtual void unusedSlot080() = 0;
    virtual void unusedSlot081() = 0;
    virtual void unusedSlot082() = 0;
    virtual void unusedSlot083() = 0;
    virtual void unusedSlot084() = 0;
    virtual void unusedSlot085() = 0;
    virtual void unusedSlot086() = 0;
    virtual void unusedSlot087() = 0;
    virtual void unusedSlot088() = 0;
    virtual void unusedSlot089() = 0;
    virtual void unusedSlot090() = 0;
    virtual void unusedSlot091() = 0;
    virtual void unusedSlot092() = 0;
    virtual void unusedSlot093() = 0;
    virtual void unusedSlot094() = 0;
    virtual void unusedSlot095() = 0;
    virtual void unusedSlot096() = 0;
    virtual void unusedSlot097() = 0;
    virtual void unusedSlot098() = 0;
    virtual void unusedSlot099() = 0;
    virtual void unusedSlot100() = 0;
    virtual void unusedSlot101() = 0;
    virtual void unusedSlot102() = 0;
    virtual void unusedSlot103() = 0;
    virtual void unusedSlot104() = 0;
    virtual void unusedSlot105() = 0;
    virtual void unusedSlot106() = 0;
    virtual void unusedSlot107() = 0;
    virtual void unusedSlot108() = 0;
    virtual void unusedSlot109() = 0;
    virtual void unusedSlot110() = 0;
    virtual void unusedSlot111() = 0;
    virtual void unusedSlot112() = 0;
    virtual void unusedSlot113() = 0;
    virtual void unusedSlot114() = 0;
    virtual void unusedSlot115() = 0;
    virtual void unusedSlot116() = 0;
    virtual void unusedSlot117() = 0;
    virtual void unusedSlot118() = 0;
    virtual void unusedSlot119() = 0;
    virtual void unusedSlot120() = 0;
    virtual void unusedSlot121() = 0;
    virtual void unusedSlot122() = 0;
    virtual void unusedSlot123() = 0;
    virtual void unusedSlot124() = 0;
    virtual void unusedSlot125() = 0;
    virtual void unusedSlot126() = 0;
    virtual void unusedSlot127() = 0;
    virtual void unusedSlot128() = 0;
    virtual void unusedSlot129() = 0;
    virtual void unusedSlot130() = 0;
    virtual void unusedSlot131() = 0;
    virtual void unusedSlot132() = 0;
    virtual void unusedSlot133() = 0;
    virtual void unusedSlot134() = 0;
    virtual void unusedSlot135() = 0;
    virtual void unusedSlot136() = 0;
    virtual void unusedSlot137() = 0;
    virtual void unusedSlot138() = 0;
    virtual void unusedSlot139() = 0;
    virtual void unusedSlot140() = 0;
    virtual void unusedSlot141() = 0;
    virtual void unusedSlot142() = 0;
    virtual void unusedSlot143() = 0;
    virtual void unusedSlot144() = 0;
    virtual void unusedSlot145() = 0;
    virtual void unusedSlot146() = 0;
    virtual void unusedSlot147() = 0;
    virtual void unusedSlot148() = 0;
    virtual void unusedSlot149() = 0;
    virtual void unusedSlot150() = 0;
    virtual void unusedSlot151() = 0;
    virtual void unusedSlot152() = 0;
    virtual void unusedSlot153() = 0;
    virtual void unusedSlot154() = 0;
    virtual void unusedSlot155() = 0;
    virtual void unusedSlot156() = 0;
    virtual void unusedSlot157() = 0;
    virtual void unusedSlot158() = 0;
    virtual void unusedSlot159() = 0;
    virtual void unusedSlot160() = 0;
    virtual void unusedSlot161() = 0;
    virtual void unusedSlot162() = 0;
    virtual void unusedSlot163() = 0;
    virtual void unusedSlot164() = 0;
    virtual void unusedSlot165() = 0;
    virtual void unusedSlot166() = 0;
    virtual void unusedSlot167() = 0;
    virtual void unusedSlot168() = 0;
    virtual void unusedSlot169() = 0;
    virtual void unusedSlot170() = 0;
    virtual void unusedSlot171() = 0;
    virtual void unusedSlot172() = 0;
    virtual void unusedSlot173() = 0;
    virtual void unusedSlot174() = 0;
    virtual void unusedSlot175() = 0;
    virtual void unusedSlot176() = 0;
    virtual void unusedSlot177() = 0;
    virtual void unusedSlot178() = 0;
    virtual void unusedSlot179() = 0;
    virtual void unusedSlot180() = 0;
    virtual void unusedSlot181() = 0;
    virtual void unusedSlot182() = 0;
    virtual void unusedSlot183() = 0;
    virtual void unusedSlot184() = 0;
    virtual void unusedSlot185() = 0;
    virtual void unusedSlot186() = 0;
    virtual void unusedSlot187() = 0;
    virtual void unusedSlot188() = 0;
    virtual void unusedSlot189() = 0;
    virtual void unusedSlot190() = 0;
    virtual void unusedSlot191() = 0;
    virtual void unusedSlot192() = 0;
    virtual void unusedSlot193() = 0;
    virtual void unusedSlot194() = 0;
    virtual void unusedSlot195() = 0;
    virtual void unusedSlot196() = 0;
    virtual void unusedSlot197() = 0;
    virtual void unusedSlot198() = 0;
    virtual void unusedSlot199() = 0;
    virtual void unusedSlot200() = 0;
    virtual void unusedSlot201() = 0;
    virtual void unusedSlot202() = 0;
    virtual void unusedSlot203() = 0;
    virtual void unusedSlot204() = 0;
    virtual void unusedSlot205() = 0;
    virtual void unusedSlot206() = 0;
    virtual void unusedSlot207() = 0;
    virtual void unusedSlot208() = 0;
    virtual void unusedSlot209() = 0;
    virtual void unusedSlot210() = 0;
    virtual void unusedSlot211() = 0;
    virtual void unusedSlot212() = 0;
    virtual void unusedSlot213() = 0;
    virtual void unusedSlot214() = 0;
    virtual void unusedSlot215() = 0;
    virtual void unusedSlot216() = 0;
    virtual void unusedSlot217() = 0;
    virtual void unusedSlot218() = 0;
    virtual void unusedSlot219() = 0;
    virtual void unusedSlot220() = 0;
    virtual void unusedSlot221() = 0;
    virtual void unusedSlot222() = 0;
    virtual void unusedSlot223() = 0;
    virtual void unusedSlot224() = 0;
    virtual void unusedSlot225() = 0;
    virtual void unusedSlot226() = 0;
    virtual void unusedSlot227() = 0;
    virtual void unusedSlot228() = 0;
    virtual void unusedSlot229() = 0;
    virtual void unusedSlot230() = 0;
    virtual void unusedSlot231() = 0;
    virtual void unusedSlot232() = 0;
    virtual void unusedSlot233() = 0;
    virtual void unusedSlot234() = 0;
    virtual void unusedSlot235() = 0;
    virtual void unusedSlot236() = 0;
    virtual void unusedSlot237() = 0;
    virtual void unusedSlot238() = 0;
    virtual void unusedSlot239() = 0;
    virtual void unusedSlot240() = 0;
    virtual void unusedSlot241() = 0;
    virtual TargetArray* GetHostileTargets() = 0;
    char padToHandleRef[0x18];
    HandleRefObject ref;
    bool GetHostileToActor(Actor* other);
};

template <class T> class NiPointer {
public:
    NiPointer() : ptr(0)  {}
    T* ptr;
    T* mirror;
};

inline void ReleaseActor(Actor* pTarget)
{
    HandleRefObject* ref = &pTarget->ref;
    const long previous = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
    if ((previous & 0x3ff) == 0)
        ((void (*)(HandleRefObject*))ref->vptr[1])(ref);
}

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

struct TargetEntry {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle;
    char pad[0xd0 - 4];
};

struct TargetArray {
    char pad0[8];
    TargetEntry* entries;
    char pad1[8];
    uint32_t count;
};

class CombatManager {
public:
    bool GetHostileToActorsTargets(Actor* apActor, Actor* apAttacker);
};

bool CombatManager::GetHostileToActorsTargets(Actor* apActor, Actor* apAttacker)
{
    TargetArray* targets = apAttacker->GetHostileTargets();
    if (!targets || !apActor)
        return false;

    const uint32_t count = targets->count;
    uint32_t i = 0;
    Actor* pTarget = 0;
    uintptr_t offset;
    if (count) {
        offset = 0;
        do {
            BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle = *(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*)((char*)targets->entries + offset);
            NiPointer<Actor> sptarget;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, sptarget);
            pTarget = sptarget.ptr;
            sptarget.mirror = pTarget;
            if (pTarget) {
                if (apActor->GetHostileToActor(pTarget)) {
                    ReleaseActor(pTarget);
                    return true;
                }
                ReleaseActor(pTarget);
            }
            ++i;
            offset += 0xd0;
        } while (i < count);
    }
    return false;
}
}   // namespace ns_CombatManager_GetHostileToActorsTargets

// @f4 0x141085560  game/ai/combat/CombatManager.cpp:608
void CombatManager_TargetLocalActor(void*, void*, void*);

void CombatManager_NotifyCombatGroupAddedTarget(void* apArg1, void* apArg2, void* apArg3)
{
    CombatManager_TargetLocalActor(apArg1, apArg3, apArg2);
}

// @f4 0x141085580  game/ai/combat/CombatManager.cpp:616
void CombatManager_UntargetLocalActor(void*, void*, void*);

void CombatManager_NotifyCombatGroupRemovedTarget(void* apArg1, void* apArg2, void* apArg3)
{
    CombatManager_UntargetLocalActor(apArg1, apArg3, apArg2);
}

// @f4 0x1410855a0  game/ai/combat/CombatManager.cpp:624
namespace ns_CombatManager_NotifyCombatGroupAddedMember {
extern void CombatManager_AddLocalActor(void* object, void* value);

struct CombatManager {
    uint64_t field_0x00;
    uint64_t field_0x08;
    uint64_t CombatGroups_m_pBase;
    uint64_t field_0x18;
    uint64_t pLocalActorTargetingMap;
    uint64_t pCombatBlackboard;
    uint64_t CombatGroupLock;
    uint64_t LocalActorLock;
    uint64_t field_0x40;
    uint64_t field_0x48;
    uint32_t CombatMusicUpdateTimer_fTargetTime;
    uint32_t uiCombatantCount;
    void NotifyCombatGroupAddedMember(CombatGroup* context, Actor* value);
};

// Forwards the value to the dispatch helper, then counts the call on the object.
void CombatManager::NotifyCombatGroupAddedMember(CombatGroup* context, Actor* apMember)
{
    CombatManager_AddLocalActor(this, apMember);
    ++uiCombatantCount;
}
}   // namespace ns_CombatManager_NotifyCombatGroupAddedMember

// @f4 0x1410855c0  game/ai/combat/CombatManager.cpp:633
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
};
void CombatManager_NotifyCombatGroupRemovedMember(UnknownRecord* record)
{
    --record->unk54;
}

// @f4 0x141086d90  game/ai/combat/CombatManager.cpp:1421
namespace ns_CombatManager_EndLoadGame {
extern void* BSTSingletonSDMBase_pinstanceS_CombatCoverMap;
void CombatCoverMap_ValidateCoverEdges(void*);

void CombatManager_EndLoadGame()
{
    CombatCoverMap_ValidateCoverEdges(BSTSingletonSDMBase_pinstanceS_CombatCoverMap);
}
}   // namespace ns_CombatManager_EndLoadGame

// @f4 0x141086f10  game/ai/combat/CombatManager.cpp:298
namespace ns_CombatManager_CreateCombatGroup {
// src: PC_PDB_2019 0x141086f10
// CombatGroup* CombatManager::CreateCombatGroup() (Game/AI/Combat/CombatManager.cpp): in the combat memory context and
// under the manager's write lock, builds a new combat group with the next group id and stores it in the first free
// slot of the group array.

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSReadWriteLock, reduced to what this function uses)
class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t uiWriterThread;   // 00
    uint32_t uiLockCount;      // 04
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (CombatGroup, reduced)
class CombatGroup
{
public:
    CombatGroup(uint32_t auiGroupID) throw();

    void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    uint32_t uiGroupID;      // 00
    uint32_t uiGroupIndex;   // 04
    char unk08[0x128 - 0x08];
};

// NiTArray<CombatGroup*>::AddFirstEmpty (shared symbol map name)
struct SlotTable;
int SlotTable_Insert(SlotTable* apTable, void* const& arItem) throw();

// src: PC_PDB_2019 (CombatManager, reduced)
class CombatManager
{
public:
    CombatGroup* CreateCombatGroup();

    void* vtable;                    // 00
    char CombatGroupArray[0x28];     // 08 NiTArray<CombatGroup*>
    BSReadWriteLock GroupLock;       // 30
    char unk38[0x58 - 0x38];
    uint32_t uiNextGroupID;          // 58
};

CombatGroup* CombatManager::CreateCombatGroup()
{
    MemoryContextScope context(0x71);
    BSAutoWriteLock lock(&GroupLock);
    void* pgroup = new CombatGroup(uiNextGroupID++);
    CombatGroup* pGroup = (CombatGroup*)pgroup;
    pGroup->uiGroupIndex = SlotTable_Insert((SlotTable*)CombatGroupArray, pgroup);
    return pGroup;
}
}   // namespace ns_CombatManager_CreateCombatGroup

// @f4 0x1410871c0  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatManager_lambda_8be06e80_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatManager_lambda_8be06e80_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatManager_lambda_8be06e80_operator_call

// @f4 0x141087230  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatManager_lambda_21fb3a70_operator_call {
struct ConditionOperand
{
    uint16_t identifier;
    uint8_t type;
    uint8_t flags;
};

struct ConditionContext
{
    const ConditionOperand* operand;
};

typedef bool (*ConditionTest)(const ConditionOperand* condition, const ConditionOperand* operand);
extern const ConditionTest* const* CombatMathUtilities_pCheckIntersectionFunctionArray;

int32_t CombatManager_lambda_21fb3a70_operator_call(const ConditionContext* context, const ConditionOperand* arShape)
{
    if (!(arShape->flags & 0x80))
    {
        const ConditionOperand* operand = context->operand;
        const bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][operand->type](arShape, operand);
        const bool expected = (arShape->flags & 1) != 0;
        if (result == expected)
        {
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatManager_lambda_21fb3a70_operator_call

// @f4 0x1410872a0  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatManager_lambda_b82d9378_operator_call {
typedef bool (*CombatManager_lambda_b82d9378_operator_call_Test)(unsigned char* item, unsigned char* other);

extern CombatManager_lambda_b82d9378_operator_call_Test** CombatMathUtilities_pCheckIntersectionFunctionArray;

int CombatManager_lambda_b82d9378_operator_call(unsigned char** owner, unsigned char* arShape)
{
    if (arShape[3] & 0x80)
    {
        unsigned char* other = *owner;
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[arShape[2]][other[2]](arShape, other);
        if (result != (unsigned char)(arShape[3] & 1))
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatManager_lambda_b82d9378_operator_call

// @f4 0x141087310  game/ai/AIProcess.h:1380
namespace ns_CombatManager_lambda_886dc150_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t CombatManager_lambda_886dc150_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_CombatManager_lambda_886dc150_operator_call

// @f4 0x141087340  game/ai/AIProcess.h:1395
namespace ns_CombatManager_lambda_ff79ab10_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t CombatManager_lambda_ff79ab10_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_CombatManager_lambda_ff79ab10_operator_call

// @f4 0x1410873e0  game/ai/combat/CombatManager.cpp:271
namespace ns_CombatManager_lambda_0170166f_operator_call {
struct Local8;
struct Object;
struct Result0;

struct Local8
{
	char pad00[0x8];
};

struct Object
{
	unsigned __int64 u0;
};

struct Result0
{
	unsigned int u0;
};

Result0* Actor_GetActorHandle(unsigned __int64, void*);
void CombatUpdateJob();
void BSJobs_JobList_AddJob(unsigned __int64, void*, unsigned int, unsigned int);

unsigned int CombatManager_lambda_0170166f_operator_call(Object* apThis, unsigned __int64 arCombatant)
{
	Local8 kLocal8;
	Result0* actorHandle = Actor_GetActorHandle(arCombatant, &kLocal8);
	BSJobs_JobList_AddJob(apThis->u0, CombatUpdateJob, actorHandle->u0, 0);
	return BSContainer::Continue;
}
}   // namespace ns_CombatManager_lambda_0170166f_operator_call

// @f4 0x141087420  game/ai/combat/CombatManager.cpp:643
namespace ns_CalculatePlayerCombatStrength {
class CombatGroup {
};

struct MemberStrengthCapture {
    const bool& rbDetectedOnly;
    float& rfTotalMemberHealth;
    float& rfGroupCombatStrength;
    float& rfPlayerCombatStrength;

    MemberStrengthCapture(const bool& arbDetectedOnly,
                          float& arfTotalMemberHealth,
                          float& arfGroupCombatStrength,
                          float& arfPlayerCombatStrength)
        : rbDetectedOnly(arbDetectedOnly),
          rfTotalMemberHealth(arfTotalMemberHealth),
          rfGroupCombatStrength(arfGroupCombatStrength),
          rfPlayerCombatStrength(arfPlayerCombatStrength) {}
};

extern void CombatGroup_ForEachMemberT_lambda_f5130914(CombatGroup* apCombatGroup,
                          const MemberStrengthCapture& arFunctor,
                          bool abFlag);

// src: PC_PDB_2019 0x141087420
void CalculatePlayerCombatStrength(CombatGroup* apCombatGroup,
                                   float& arfPlayerCombatStrength,
                                   float& arfGroupCombatStrength,
                                   bool abDetectedOnly) {
    float ftotalMemberHealth = 0.0f;
    CombatGroup_ForEachMemberT_lambda_f5130914(apCombatGroup,
                  MemberStrengthCapture(abDetectedOnly,
                                        ftotalMemberHealth,
                                        arfGroupCombatStrength,
                                        arfPlayerCombatStrength),
                  false);
    arfPlayerCombatStrength =
        (ftotalMemberHealth > 0.0f) ? (arfPlayerCombatStrength / ftotalMemberHealth) : 0.0f;
}
}   // namespace ns_CalculatePlayerCombatStrength

// @f4 0x1410874c0  game/ai/combat/CombatManager.cpp:647
namespace ns_CombatManager_lambda_f5130914_operator_call {
struct Object;
struct Type1_0;
struct Type2_8;
struct Type3_10;
struct Type4_18;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
	Type3_10* p10;
	Type4_18* p18;
};

struct Type1_0
{
	unsigned char u0;
};

struct Type2_8
{
	float f0;
};

struct Type3_10
{
	float f0;
};

struct Type4_18
{
	float f0;
};

extern unsigned __int64 pPlayer_2;
unsigned char Actor_IsFleeing(unsigned __int64);
unsigned int Actor_RequestDetectionLevel(unsigned __int64, unsigned __int64, unsigned int);
float TESObjectREFR_GetHealth(unsigned __int64);
float Actor_CalculateCombatStrength(unsigned __int64, unsigned __int64);

unsigned int CombatManager_lambda_f5130914_operator_call(Object* apThis, unsigned __int64 apMember)
{
	unsigned char fleeing = Actor_IsFleeing(apMember);
	if ((unsigned char)fleeing)
	{
	return BSContainer::Continue;
	}
	if (apThis->p0->u0)
	{
	unsigned int requestDetectionLevel = Actor_RequestDetectionLevel(pPlayer_2, apMember, DETECTION_PRIORITY_NORMAL);
	if ((int)((unsigned int)requestDetectionLevel) <= 0)
	{
	return BSContainer::Continue;
	}
	}
	float health = TESObjectREFR_GetHealth(apMember);
	Type3_10* p102 = apThis->p10;
	float v1 = health + apThis->p8->f0;
	apThis->p8->f0 = v1;
	float calculateCombatStrength = Actor_CalculateCombatStrength(apMember, pPlayer_2);
	float v2 = calculateCombatStrength + p102->f0;
	p102->f0 = v2;
	Type4_18* p182 = apThis->p18;
	float calculateCombatStrength2 = Actor_CalculateCombatStrength(pPlayer_2, apMember);
	float v4 = (calculateCombatStrength2 * health) + p182->f0;
	p182->f0 = v4;
	return BSContainer::Continue;
}
}   // namespace ns_CombatManager_lambda_f5130914_operator_call

// @f4 0x141087580  game/ai/combat/CombatManager.cpp:1157
namespace ns_CombatManager_lambda_92949aaf_operator_call {
extern "C" int Actor_RequestDetectionLevel(void* manager, void* arg, uint32_t kind);
extern "C" uint8_t pPlayer_2[];

// src: reasoned name
int CombatManager_lambda_92949aaf_operator_call(void* unused, void* apMember)
{
    return Actor_RequestDetectionLevel(*(void**)pPlayer_2, apMember, DETECTION_PRIORITY_NORMAL) <= 0;
}
}   // namespace ns_CombatManager_lambda_92949aaf_operator_call

// @f4 0x1410875b0  game/ai/combat/CombatManager.cpp:1157
namespace ns_CombatManager_lambda_92949aaf_helper_func_cdecl {
// The engine's global player object.  src: reasoned name
extern "C" void* pPlayer_2;

// Queries the player for the argument.  src: reasoned name
extern "C" int Actor_RequestDetectionLevel(void* aPlayer, void* aArg, int aMode);

// Reports whether the query result is non-positive.
// src: reasoned name
int CombatManager_lambda_92949aaf_helper_func_cdecl(void* apMember)
{
    int result = Actor_RequestDetectionLevel(pPlayer_2, apMember, DETECTION_PRIORITY_NORMAL);
    return result <= 0;
}
}   // namespace ns_CombatManager_lambda_92949aaf_helper_func_cdecl

// @f4 0x1410876b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatManager_lambda_b2916fbf_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatManager_lambda_b2916fbf_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatManager_lambda_b2916fbf_operator_call

// @f4 0x141087730  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatManager_lambda_a5668fb5_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatManager_lambda_a5668fb5_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatManager_lambda_a5668fb5_operator_call

// @f4 0x1410877c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatManager_lambda_339f74dd_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatManager_lambda_339f74dd_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatManager_lambda_339f74dd_operator_call

// @f4 0x141087810  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatManager_lambda_339f74dd_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x141087890  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatManager_lambda_df1d3b13_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatManager_lambda_df1d3b13_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatManager_lambda_df1d3b13_operator_call

// @f4 0x1410878b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatManager_lambda_df1d3b13_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool CombatManager_lambda_df1d3b13_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatManager_lambda_df1d3b13_helper_func_cdecl

// @f4 0x141087920  game/ai/AIProcess.h:1441
namespace ns_CombatManager_lambda_800a92e0_operator_call {
// src: modding community (TESForm, formType at 0x1A)
struct TESForm
{
    uint64_t vtable;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, TESForm* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t CombatManager_lambda_800a92e0_operator_call(const FormTypeFilter* filter, TESForm* const& arEquippedItem)
{
    if (arEquippedItem->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatManager_lambda_800a92e0_operator_call

// @f4 0x141087960  game/ai/AIProcess.h:1453
namespace ns_CombatManager_lambda_36575a21_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CombatManager_lambda_36575a21_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_CombatManager_lambda_36575a21_operator_call

// @f4 0x1410879a0  game/ai/AIProcess.h:1441
namespace ns_CombatManager_lambda_7c2ea3d2_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t CombatManager_lambda_7c2ea3d2_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_CombatManager_lambda_7c2ea3d2_operator_call

// @f4 0x141087b00  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_int64 {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_int64

// @f4 0x141087c50  game/ai/combat/CombatManager.h:158
namespace ns_CombatManager_ForEachCombatant_lambda_0170166f {
struct NiRefObject {
    virtual void s0();
    virtual void s1();
};

struct PairHolder
{
    __int64 found;
    __int64 copy;
};

extern void CombatUpdateJob(void*);
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(__int64, __int64);
__int64 Actor_GetActorHandle(__int64, __int64);
int BSJobs_JobList_AddJob(__int64, void (*)(void*), int, int);

static inline int64_t GetSmartPointer(uint32_t handle)
{
    PairHolder holder;
    holder.found = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((__int64)&handle, (__int64)&holder.found);
    int64_t spmember = holder.found;
    holder.copy = spmember;
    return spmember;
}

int CombatManager_ForEachCombatant_lambda_0170166f(__int64 self, __int64 arFunctor)
{
    __int64 v1008;
    unsigned int v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    unsigned int v1015;
    __int64 v1016;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1020;
    int v_lh0;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 actorHandle;
    __int64 v1051;
    unsigned int v1053;
    unsigned int v1054;
    __int64 v1068;
    unsigned int interlockedDecrement;
    unsigned int v1086;
    unsigned int v1090;
    __int64 v_lh2;
    __int64 t4;
    __int64 t14;
    unsigned int t16;
    v1008 = (unsigned int)((unsigned int)0);
    v1011 = (unsigned int)((unsigned int)(v1008));
    if ((unsigned short)(v1008) < (unsigned short)*(unsigned short*)((char*)((__int64)(self)) + 26)) {
        do {
            v1012 = (__int64)(*(__int64*)((char*)(self) + 16));
            v1013 = (unsigned int)(v1011);
            v1014 = (__int64)(*(__int64*)((char*)(v1012) + (v1013)*8));
            if (v1014 != (__int64)0) {
                v1015 = (unsigned int)((unsigned int)(v1008));
                if ((unsigned int)*(int*)((char*)(v1014) + 48) > v1015) {
                    do {
                        v1016 = (unsigned int)(v1015);
                        t4 = (__int64)(v1016 << (int)1);
                        v1018 = (__int64)(v1016 + t4);
                        v1019 = (__int64)(*(__int64*)((char*)(v1014) + 32));
                        v1020 = (unsigned int)(*(int*)((char*)(v1019) + (v1018)*8));
                        v_lh0 = (int)(v1020);
                        v1035 = GetSmartPointer((uint32_t)v_lh0);
                        if (v1035 != (__int64)0) {
                            v1036 = (__int64)((__int64)&v_lh2);
                            v1037 = (__int64)(v1035);
                            actorHandle = (__int64)Actor_GetActorHandle((__int64)(v1037), (__int64)(v1036));
                            v1051 = (__int64)(*(__int64*)((char*)(arFunctor)));
                            v1053 = (unsigned int)(*(int*)((char*)(actorHandle)));
                            v1054 = (unsigned int)((unsigned int)0);
                            BSJobs_JobList_AddJob((__int64)(v1051), CombatUpdateJob, (int)((int)(v1053)), (int)((int)(v1054)));
                            v1068 = (__int64)(v1035 + (__int64)32);
                            t14 = (__int64)((__int64)&*(int*)((char*)(v1068) + 8));
                            interlockedDecrement = (int)_InterlockedDecrement((long*)(t14));
                            t16 = (unsigned int)(interlockedDecrement & (unsigned int)1023);
                            if (t16 == (unsigned int)0) {
                                (*(__int64*)((char*)(v1068)));
                                ((NiRefObject*)(v1068))->s1();
                            }
                        }
                        v1015 = (unsigned int)(v1015 + (unsigned int)1);
                    } while (v1015 < (unsigned int)*(int*)((char*)(v1014) + 48));
                }
            }
            v1086 = (unsigned int)(*(unsigned short*)((char*)(self) + 26));
            v1011 = (unsigned int)(v1011 + (unsigned int)1);
        } while (v1011 < v1086);
    }
    v1090 = (unsigned int)((int)1);
    return (int)((int)(v1090));
}
}   // namespace ns_CombatManager_ForEachCombatant_lambda_0170166f

// @f4 0x141087d60  game/ai/combat/CombatManager.h:158
namespace ns_CombatManager_ForEachCombatant_lambda_9b696e3c {
struct NiRefObject {
    virtual void s0();
    virtual void s1();
};

struct PairHolder
{
    __int64 found; // +0x0
    __int64 copy; // +0x8
};

int BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(__int64, __int64);

static inline int64_t GetSmartPointer(uint32_t handle)
{
    PairHolder holder;
    holder.found = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((__int64)&handle, (__int64)&holder.found);
    int64_t spmember = holder.found;
    holder.copy = spmember;
    return spmember;
}

int CombatManager_ForEachCombatant_lambda_9b696e3c(__int64 self)
{
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned int v1013;
    __int64 v1014;
    __int64 v1016;
    __int64 v1017;
    unsigned int v1018;
    int v_lh0;
    __int64 v1024;
    __int64 v1033;
    __int64 v1034;
    unsigned int v1035;
    unsigned int interlockedDecrement;
    __int64 v1038;
    unsigned int v1052;
    unsigned int v1055;
    __int64 t4;
    __int64 t8;
    unsigned int t10;
    v1007 = (unsigned int)((unsigned int)0);
    v1008 = (__int64)((__int64)(self));
    v1009 = (unsigned int)((unsigned int)(v1007));
    if ((unsigned short)(v1007) < (unsigned short)*(unsigned short*)((char*)((__int64)(self)) + 26)) {
        do {
            v1010 = (__int64)(*(__int64*)((char*)(v1008) + 16));
            v1011 = (unsigned int)(v1009);
            v1012 = (__int64)(*(__int64*)((char*)(v1010) + (v1011)*8));
            if (v1012 != (__int64)0) {
                v1013 = (unsigned int)((unsigned int)(v1007));
                if ((unsigned int)*(int*)((char*)(v1012) + 48) > v1013) {
                    do {
                        v1014 = (unsigned int)(v1013);
                        t4 = (__int64)(v1014 << (int)1);
                        v1016 = (__int64)(v1014 + t4);
                        v1017 = (__int64)(*(__int64*)((char*)(v1012) + 32));
                        v1018 = (unsigned int)(*(int*)((char*)(v1017) + (v1016)*8));
                        v_lh0 = (int)(v1018);
                        v1024 = GetSmartPointer((uint32_t)v_lh0);
                        v1033 = v1024;
                        if (v1033 != (__int64)0) {
                            v1034 = (__int64)(v1033 + (__int64)32);
                            v1035 = (unsigned int)((int)(-1));
                            t8 = (__int64)((__int64)&*(int*)((char*)(v1034) + 8));
                            interlockedDecrement = (int)_InterlockedDecrement((long*)(t8));
                            t10 = (unsigned int)(interlockedDecrement & (unsigned int)1023);
                            if (t10 == (unsigned int)0) {
                                v1038 = (__int64)(*(__int64*)((char*)(v1034)));
                                ((NiRefObject*)(v1034))->s1();
                            }
                        }
                        v1013 = (unsigned int)(v1013 + (unsigned int)1);
                    } while (v1013 < (unsigned int)*(int*)((char*)(v1012) + 48));
                }
            }
            v1052 = (unsigned int)(*(unsigned short*)((char*)(v1008) + 26));
            v1009 = (unsigned int)(v1009 + (unsigned int)1);
        } while (v1009 < v1052);
    }
    v1055 = (unsigned int)((int)1);
    return (int)((int)(v1055));
}
}   // namespace ns_CombatManager_ForEachCombatant_lambda_9b696e3c

// @f4 0x141087f40  game/ai/combat/CombatGroup.h:596
namespace ns_CombatGroup_ForEachMemberT_lambda_92949aaf {
// src: PC_PDB_2019 0x141087f40

class Actor;
enum DETECTION_PRIORITY { DETECTION_HIGH = 3 };
struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject m_refObject;
    uint8_t pad1[0x60];
    float m_f0x90;
    float m_f0x94;
    int RequestDetectionLevel(Actor* aIgnore, DETECTION_PRIORITY ePriority);
};

template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    T* m_pSecond;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

static inline void releaseActor(Actor* p) {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

struct BSPointerHandle { unsigned int m_bits; };
extern "C" {
    bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(BSPointerHandle& aHandle, NiPointer<Actor>& aOut);
    int Actor_RequestDetectionLevel(Actor* aThis, Actor* aIgnore, unsigned int ePriority);
}
struct CombatMember { BSPointerHandle m_handle; uint8_t pad[0x14]; };
struct MemberArray { CombatMember* m_pData; uint8_t pad[8]; uint32_t m_uiCount; };
    struct CombatGroup { uint8_t pad0[0x20]; MemberArray m_Members;
    unsigned int ForEachMemberT(void const* arFunctor, Actor* apIgnoreMember) const;
};

extern "C" { extern Actor* pPlayer_2; }

struct ActorRef { Actor* p; };
struct ResultRef { unsigned int v; };
struct IndexRef { unsigned int v; };
struct W2 { unsigned int a; unsigned int b; };

// src: PC_PDB_2019 0x141087f40
unsigned int CombatGroup::ForEachMemberT(void const* arFunctor, Actor* apIgnoreMember) const
{
    W2 result = { 1, 0 };
    unsigned int i = 0;
    for (; i < m_Members.m_uiCount; ++i)
    {
        if (result.a != 1) break;
        BSPointerHandle handle = m_Members.m_pData[i].m_handle;
        {
            NiPointer<Actor> spmember;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, spmember);
            spmember.m_pSecond = spmember.m_pObject;
            ActorRef ar = { spmember.m_pObject };
            if (ar.p)
            {
                if (ar.p != apIgnoreMember)
                {
                    int level = pPlayer_2->RequestDetectionLevel(ar.p, DETECTION_HIGH);
                    result.a = (level <= 0) ? 1 : 0;
                }
                releaseActor(ar.p);
            }
        }
    }
    return result.a;
}
}   // namespace ns_CombatGroup_ForEachMemberT_lambda_92949aaf

// @f4 0x141088010  game/ai/combat/CombatGroup.h:596
namespace ns_CombatGroup_ForEachMemberT_lambda_f5130914 {
// src: PC_PDB_2019 0x141088010

class Actor;
struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject m_refObject;
    uint8_t pad1[0x60];
    float m_f0x90;
    float m_f0x94;
};
template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    T* m_pSecond;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};
static inline void releaseActor(Actor* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}
struct BSPointerHandle { unsigned int m_bits; };
extern "C" {
    bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(BSPointerHandle& aHandle, NiPointer<Actor>& aOut);
    int  CombatManager_lambda_f5130914_operator_call(void const* aFunctor, Actor* aMember);
}
struct CombatMember {
    BSPointerHandle m_handle;
    uint8_t pad[0x14];
};
struct MemberArray {
    CombatMember* m_pData;
    uint8_t pad[8];
    uint32_t m_uiCount;
};
struct CombatGroup {
    uint8_t pad0[0x20];
    MemberArray m_Members;
};

struct ActorRef { Actor* p; };

// src: PC_PDB_2019 0x141088010
int CombatGroup_ForEachMemberT_lambda_f5130914(CombatGroup const* aGroup, void const* arFunctor, Actor* apIgnoreMember)
{
    int result = 1;
    unsigned int i = 0;
    for (; i < aGroup->m_Members.m_uiCount; ++i)
    {
        if (result != 1)
            break;
        BSPointerHandle handle = aGroup->m_Members.m_pData[i].m_handle;
        {
            NiPointer<Actor> spmember;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, spmember);
            spmember.m_pSecond = spmember.m_pObject;
            ActorRef ar = { spmember.m_pObject };
            if (ar.p)
            {
                if (ar.p != apIgnoreMember)
                    result = CombatManager_lambda_f5130914_operator_call(arFunctor, ar.p);
                releaseActor(ar.p);
            }
        }
    }
    return result;
}
}   // namespace ns_CombatGroup_ForEachMemberT_lambda_f5130914

// @f4 0x1410880e0  bscore/BSTScatterTable.h:342
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}

// @f4 0x141088150  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_int64 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_int64(Table* table, void (*aFunctor)(uint32_t* key, void* value), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    aFunctor(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_int64

// @f4 0x141088210  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_int64(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_int64(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager

// @f4 0x141088380  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_int64(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_int64(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager

// @f4 0x141088420  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_Actor_BSTSmallArrayHeapAllocator_1024_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_NiPointer_Actor_BSTSmallArrayHeapAllocator_1024_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace ns_BSTArray_NiPointer_Actor_BSTSmallArrayHeapAllocator_1024_ctor

// @f4 0x1410885b0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_NiPointer_Actor_128_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_NiPointer_Actor_128_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_NiPointer_Actor_128_ctor

// @f4 0x1410885e0  gamebryo/corelibs/nimain/NiTArray.inl:19
namespace ns_NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_ctor {
// NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>> (Gamebryo array of 8-byte CombatGroup* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_CombatGroup {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>> (src: RTTI)
extern const void* const NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>>(maxSize, growBy)
NiTArray_CombatGroup* ConstructNiTArray_CombatGroup(NiTArray_CombatGroup* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_vftable;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_ctor

// @f4 0x141088630  gamebryo/corelibs/nimain/NiTArray.inl:471
namespace ns_NiTPrimitiveArray_CombatGroup_ctor {
class CombatGroup;

void* NiMalloc_uint64(size_t size);


template <class T, class Allocator>
class NiTArray {
public:
    virtual void Destroy();

    NiTArray(uint16_t initialCapacity, uint16_t growth)
        : capacity(initialCapacity), firstFree(0), size(0), growBy(growth)
    {
        if (initialCapacity)
            entries = static_cast<T*>(NiMalloc_uint64(size_t(initialCapacity) * sizeof(T)));
        else
            entries = 0;
    }

    T* entries;
    uint16_t capacity;
    uint16_t firstFree;
    uint16_t size;
    uint16_t growBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    virtual void Destroy();

    NiTPrimitiveArray(uint16_t capacity, uint16_t growBy)
        : NiTArray<T, NiTMallocInterface<T> >(capacity, growBy) {}

    NiTPrimitiveArray* NiTPrimitiveArray_CombatGroup_ctor(uint16_t capacity, uint16_t growBy);
};

template <>
NiTPrimitiveArray<CombatGroup*>*
NiTPrimitiveArray<CombatGroup*>::NiTPrimitiveArray_CombatGroup_ctor(uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    this->NiTPrimitiveArray::NiTPrimitiveArray(uiMaxSize, uiGrowBy);
    return this;
}
}   // namespace ns_NiTPrimitiveArray_CombatGroup_ctor

// @f4 0x141088690
namespace ns_CombatDialogueManager_ctor {
// src: PC_PDB_2019 0x141088690
class BSReadWriteLock {
public:
	BSReadWriteLock();

	unsigned int uiWriterThread;
	volatile unsigned int uiLock;
};

class CombatDialogueManager;

// Singleton instance pointer (pack: pinstanceS).
extern CombatDialogueManager* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager_global;

// Singleton base stores the instance before member ctors run.  src: PC_PDB_2019 0x141088690
template <class T>
class BSTSingletonSDM {
public:
	BSTSingletonSDM();

	unsigned int pad00;
};

template <>
inline BSTSingletonSDM<CombatDialogueManager>::BSTSingletonSDM()
{
	BSTSingletonSDMBase_pinstanceS_CombatDialogueManager_global = reinterpret_cast<CombatDialogueManager*>(this);
}

// src: PC_PDB_2019 0x141088690
class CombatDialogueManager : public BSTSingletonSDM<CombatDialogueManager> {
public:
	CombatDialogueManager();

	BSReadWriteLock Lock;
};

CombatDialogueManager::CombatDialogueManager()
{
}
}   // namespace ns_CombatDialogueManager_ctor

// @f4 0x1410886f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_Actor_BSTSmallArrayHeapAllocator_1024_dtor {
// src: PC_PDB_2019 0x1410886f0
// BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024> >::~BSTArray() (Game/AI/Combat/CombatManager.cpp):
// releases the actors, frees the storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);



// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024> >;
}   // namespace ns_BSTArray_NiPointer_Actor_BSTSmallArrayHeapAllocator_1024_dtor

// @f4 0x1410887d0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_int64 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_int64(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_int64(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_int64(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_int64

// @f4 0x1410889b0
namespace ns_CombatMagicEffectDataManager_dtor {
struct CombatMagicEffectDataManager;

struct CombatMagicEffectDataManager
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager;
unsigned __int64 BSTScatterTableBase_dtor_CombatMagicEffectData(void*);

void CombatMagicEffectDataManager_dtor(CombatMagicEffectDataManager* apThis)
{
	unsigned __int64 k102 = BSTScatterTableBase_dtor_CombatMagicEffectData(&apThis->k10);
	unsigned __int64 v0 = k102;
	BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager = 0;
}
}   // namespace ns_CombatMagicEffectDataManager_dtor

// @f4 0x141088a80
namespace ns_BSTHashMap_scalar_deleting_dtor_Actor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_int64(void*, int);

void* BSTHashMap_scalar_deleting_dtor_Actor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_int64((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSTHashMap_scalar_deleting_dtor_Actor

// @f4 0x141088ae0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_int64 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, __int64>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215Int64Entry {
    uint32_t key;
    uint64_t value;
    BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* BSTScatterTableEntry_scalar_deleting_dtor_int64(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* BSPointerHandleActorBSUntypedPointerHandle215Int64Entry::BSTScatterTableEntry_scalar_deleting_dtor_int64(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_int64

// @f4 0x141088b30
namespace ns_NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_vftable;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiFree_NiMemoryDefines(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_scalar_deleting_dtor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_vftable;
    NiFree_NiMemoryDefines(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_scalar_deleting_dtor

// @f4 0x141088ba0
namespace ns_NiTPrimitiveArray_CombatGroup_scalar_deleting_dtor {
// src: RTTI (the vftable ??_7?$NiTArray@PEAVCombatGroup@@V?$NiTMallocInterface@PEAVCombatGroup@@@@@@6B@).
// NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>> teardown entry point (virtual slot 0).


template <class T, class Allocator>
class NiTArray {
public:
    NiTArray(unsigned int destroy);
    virtual ~NiTArray() {}

    void* m_pBase;
};

// The array's block is released with the engine's global allocator.
void NiFree(void* p);

// A lazily initialized, shared bookkeeping object and its initialization guard.
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];

extern "C" void MemoryManager_UpdateInitState(void* object, void* guard);
extern "C" void MemoryManager_Deallocate(void* object, void* array, int count);

// src: RTTI — NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>>.
template <class T, class Allocator>
NiTArray<T, Allocator>::NiTArray(unsigned int destroy) {
    // Release the element block first; the low bit of the flag selects the
    // additional bookkeeping pass over the array.
    NiFree(m_pBase);
    if (destroy & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}

template class NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*> >;
}   // namespace ns_NiTPrimitiveArray_CombatGroup_scalar_deleting_dtor

// @f4 0x141088c10
namespace ns_CombatCoverMap_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatCoverMap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatCoverMap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatCoverMap_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatCoverMap_scalar_deleting_dtor

// @f4 0x141088c70
namespace ns_CombatDebugManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_CombatDebugManager;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatDebugManager_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    BSTSingletonSDMBase_pinstanceS_CombatDebugManager = 0;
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
}   // namespace ns_CombatDebugManager_scalar_deleting_dtor

// @f4 0x141088cc0
namespace ns_CombatDialogueManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatDialogueManager_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    BSTSingletonSDMBase_pinstanceS_CombatDialogueManager = 0;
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
}   // namespace ns_CombatDialogueManager_scalar_deleting_dtor

// @f4 0x141088d10
namespace ns_CombatGroup_scalar_deleting_dtor {
struct CombatObject;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatGroup_dtor(CombatObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CombatObject* CombatGroup_scalar_deleting_dtor(CombatObject* object, unsigned flags)
{
    CombatGroup_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CombatGroup_scalar_deleting_dtor

// @f4 0x141088d70
namespace ns_CombatMagicEffectDataManager_scalar_deleting_dtor {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager;

struct CombatMagicEffectDataManager {
    void* vftable;       // 00
    char pad08[8];
    char source[0x50];   // 10

    CombatMagicEffectDataManager* CombatMagicEffectDataManager_scalar_deleting_dtor(uint32_t flags);
};
// Destructor of the member at +0x10.
void BSTScatterTableBase_dtor_CombatMagicEffectData(void* source);

// Scalar deleting destructor of a singleton: destroy the member, clear the singleton pointer, free when asked.
CombatMagicEffectDataManager* CombatMagicEffectDataManager::CombatMagicEffectDataManager_scalar_deleting_dtor(uint32_t flags)
{
    BSTScatterTableBase_dtor_CombatMagicEffectData(source);
    BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_CombatMagicEffectDataManager_scalar_deleting_dtor

// @f4 0x141088de0
namespace ns_CombatPathManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatPathManager_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatPathManager_scalar_deleting_dtor

// @f4 0x141088e40
namespace ns_CombatPositionMap_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPositionMap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPositionMap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatPositionMap_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatPositionMap_scalar_deleting_dtor

// @f4 0x141088ea0
namespace ns_CombatTargetMap_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatTargetMap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatTargetMap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatTargetMap_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatTargetMap_scalar_deleting_dtor

// @f4 0x141088f00
namespace ns_CombatThreatMap_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatThreatMap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatThreatMap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatThreatMap_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatThreatMap_scalar_deleting_dtor

// @f4 0x141088f60  gamebryo/corelibs/nimain/NiTArray.inl:209
namespace ns_NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_AddFirstEmpty {
// A sparse table of pointer slots: dense storage, a used extent, a live count
// and a growth step.  src: reasoned name
struct SlotTable
{
    void* m_pUnknown;       // +0x00
    void** m_pSlots;        // +0x08
    uint16_t m_uiCapacity;  // +0x10
    uint16_t m_uiSize;      // +0x12
    uint16_t m_uiCount;     // +0x14
    uint16_t m_uiGrow;      // +0x16
};

extern "C" void NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_SetSize(SlotTable* self, uint32_t aCount);

// Inserts the pointer into the first free slot, or appends it; returns the
// slot index, or -1 for a null pointer.  src: reasoned name
int SlotTable_Insert(SlotTable* self, void* const& element)
{
    if (!element)
        return -1;

    for (uint16_t i = 0; i < self->m_uiSize; ++i)
    {
        if (!self->m_pSlots[i])
        {
            self->m_pSlots[i] = element;
            ++self->m_uiCount;
            return i;
        }
    }

    uint32_t index = self->m_uiSize;
    if (index >= self->m_uiCapacity)
        NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_SetSize(self, index + self->m_uiGrow);

    if (index >= self->m_uiSize)
    {
        self->m_uiSize = index + 1;
        if (element)
            ++self->m_uiCount;
    }
    else
    {
        if (element)
        {
            if (!self->m_pSlots[index])
                ++self->m_uiCount;
        }
        else
        {
            if (self->m_pSlots[index])
                --self->m_uiCount;
        }
    }

    self->m_pSlots[index] = element;
    return index;
}
}   // namespace ns_NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_AddFirstEmpty

// @f4 0x141089050  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_Actor_1024 {
struct NiPointerActor;  // NiPointer<Actor>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024>>
struct NiPointerActorArraySmall1024 : BSTSmallArrayHeapAllocator<1024>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerActorArraySmall1024::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<Actor>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_Actor_1024

// @f4 0x141089090  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_int64 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_int64(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_int64

// @f4 0x1410891b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_Actor_BSTSmallArrayHeapAllocator_1024_Clear {
// src: PC_PDB_2019 0x1410891b0
// void BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024> >::Clear(bool abFreeMemory)
// (Game/AI/Combat/CombatManager.cpp): releases the actors and, when asked, frees the storage.



// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

template void BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024> >::Clear(bool abFreeMemory);
}   // namespace ns_BSTArray_NiPointer_Actor_BSTSmallArrayHeapAllocator_1024_Clear

// @f4 0x141089280  gamebryo/corelibs/nimain/NiTArray.inl:400
namespace ns_NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_Compact {
void NiFree(void* p);
void* NiMalloc_uint64(size_t bytes);      // NiAlloc

// Gamebryo NiTArray (src: Gamebryo SDK layout): sizes are 16-bit.
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray() {}

    void Compact()
    {
        if (usedSize == size)
            return;

        if (usedSize != 0)
        {
            for (uint16_t i = 0, newIndex = 0; i < size; ++i)
            {
                if (base[i] != T(0))
                {
                    if (base[newIndex] != base[i])
                        base[newIndex] = base[i];
                    ++newIndex;
                }
            }
        }
        SetSize(usedSize);
    }

    void SetSize(uint16_t newSize)
    {
        T* saved = base;
        size = newSize;
        maxSize = newSize;
        if (newSize != 0)
        {
            base = (T*)NiMalloc_uint64(newSize * sizeof(T));
            for (uint16_t i = 0; i < size; ++i)
                base[i] = saved[i];
        }
        else
        {
            base = 0;
        }
        NiFree(saved);
    }

    T* base;            // 0x08
    uint16_t maxSize;   // 0x10
    uint16_t size;      // 0x12
    uint16_t usedSize;  // 0x14
    uint16_t growBy;    // 0x16
};

class Item;

typedef NiTArray<Item*> LocalNiTArray;
template class NiTArray<Item*>;
}   // namespace ns_NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_Compact

// @f4 0x141089390  bscore/bstsingleton.h:217
namespace ns_BSTSingletonSDMOpStaticBuffer_CombatDialogueManager_Create {
// src: PC_PDB_2019 0x141b10910
class BSReadWriteLock {
public:
    BSReadWriteLock() throw();

private:
    uint32_t owningThread; // src: reasoned from the lock's thread ownership
    volatile uint32_t lockCount;    // src: reasoned from the lock's count
};

// src: PC_PDB_2019 0x141089390
template <class T>
struct BSTSingletonSDMOpStaticBuffer {
    static T* Create();
};


class CombatDialogueManager
    : public BSTSingletonSDM<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer> {
public:
    CombatDialogueManager() : Lock(BSReadWriteLock()) {}

    BSReadWriteLock Lock; // src: PC_PDB_2019 0x141089390
};

static_assert(offsetof(CombatDialogueManager, Lock) == 4, "Lock layout");

extern std::aligned_storage<sizeof(CombatDialogueManager), __alignof(CombatDialogueManager)>::type
    BSTSingletonSDMOpStaticBuffer_CombatDialogueManager_QBuffer_cBuffer; // src: PC_PDB_2019 0x141089390, cBuffer
extern CombatDialogueManager* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager; // src: PC_PDB_2019 0x141089390, pinstanceS

// src: PC_PDB_2019 0x141089390
template <>
CombatDialogueManager* BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>::Create() {
    CombatDialogueManager* instance = reinterpret_cast<CombatDialogueManager*>(&BSTSingletonSDMOpStaticBuffer_CombatDialogueManager_QBuffer_cBuffer);
    BSTSingletonSDMBase_pinstanceS_CombatDialogueManager = instance;
    new (instance) CombatDialogueManager;
    return instance;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CombatDialogueManager_Create

// @f4 0x141089410  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_int64(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x141089490  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_CombatMagicEffectDataManager_Destroy {
struct CombatMagicEffectDataManager;

struct CombatMagicEffectDataManager
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager;
unsigned __int64 BSTScatterTableBase_dtor_CombatMagicEffectData(void*);

void BSTSingletonSDMOpStaticBuffer_CombatMagicEffectDataManager_Destroy(CombatMagicEffectDataManager* apPtr)
{
	unsigned __int64 k102 = BSTScatterTableBase_dtor_CombatMagicEffectData(&apPtr->k10);
	unsigned __int64 v0 = k102;
	BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CombatMagicEffectDataManager_Destroy

// @f4 0x141089500  bscore/BSTArray.inl:1452
struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

class ElementBase
{
public:
    virtual ~ElementBase();
    uint8_t unknown008[0x18];
};

class RefCounter
{
public:
    virtual ~RefCounter();
    virtual void unknown008();

    void release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            unknown008();
    }

    long refCount;
};

class Element : public ElementBase, public RefCounter
{
};

void BSTArray_NiPointer_Actor_BSTSmallArrayHeapAllocator_1024_DestructItems(ElementArray* object, uint32_t index, uint32_t count)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        Element* element = (Element*)*current;
        if (element)
            element->release();
        ++current;
    }
}

// @f4 0x141089630  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager_2 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager_2(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager_2(Entry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    Entry* result = NULL;
    if (apTable != NULL)
    {
        Entry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager_2

// @f4 0x1410896b0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_int64 {
void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t key, uint32_t seed);

struct ScatterEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t unk0c;
    ScatterEntry* sentinel;
    void* unk18;
    ScatterEntry* entries;

    bool BSTScatterTableBase_GetAtImpl_int64(const uint32_t& key, void*& out);
};

// Looks the key up by its hash and copies the stored value out when found.
bool ScatterTable::BSTScatterTableBase_GetAtImpl_int64(const uint32_t& aKey, void*& aValue)
{
    uint32_t crc;
    BSCRC32_GenerateCRC_2(crc, aKey, 0);
    ScatterEntry* found = 0;
    if (entries) {
        ScatterEntry* entry = &entries[crc & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool ok = found != 0;
    if (ok)
        aValue = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_int64

// @f4 0x141089760  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_int64 {
// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, __int64>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215Int64Entry {
    uint32_t key;
    uint64_t value;
    BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>> and values __int64: the counts of a hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215Int64EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* GetNewEntry(BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* BSPointerHandleActorBSUntypedPointerHandle215Int64EntryKernel::GetNewEntry(BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* apTable)
{
    BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_int64

// @f4 0x141089830  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_CombatCoverMap_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_CombatCoverMap_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_CombatCoverMap;
void* CombatCoverMap_ctor(void*);

void BSTSingletonSDM_CombatCoverMap_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatCoverMap == 0)
    {
        BSTSingletonSDMBase_pinstanceS_CombatCoverMap = CombatCoverMap_ctor(BSTSingletonSDMOpStaticBuffer_CombatCoverMap_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_CombatCoverMap_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x141089860  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_CombatDialogueManager {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// The singleton guard.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;

// The object the guard points at.  src: reasoned name
extern "C" char BSTSingletonSDMOpStaticBuffer_CombatDialogueManager_QBuffer_cBuffer[];

// The object's pointer field.  src: reasoned name
extern "C" char cBuffer_4_CombatManager[];

// The field's default constructor.  src: traced callee
extern "C" void* BSReadWriteLock_ctor(void* p);

// Builds the object on first use and returns its field.  src: reasoned name
#pragma warning(push)
#pragma warning(disable: 4715)
// BSTSingletonSDM<CombatDialogueManager,BSTSingletonSDMOpStaticBuffer>::InitSDM in the 2019 PC symbols; placeholder name kept (template: BSTSingletonSDM<CombatDialogueManager,BSTSingletonSDMOpStaticBuffer>::InitSDM)
void* BSTSingletonSDM_InitSDM_CombatDialogueManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_CombatDialogueManager)
    {
        BSTSingletonSDMBase_pinstanceS_CombatDialogueManager = BSTSingletonSDMOpStaticBuffer_CombatDialogueManager_QBuffer_cBuffer;
        void* p = *(void**)BSReadWriteLock_ctor(cBuffer_4_CombatManager);
        BSTSingletonSDMBase_pinstanceS_CombatDialogueManager = BSTSingletonSDMOpStaticBuffer_CombatDialogueManager_QBuffer_cBuffer;
        return p;
    }
}
#pragma warning(pop)
}   // namespace ns_BSTSingletonSDM_InitSDM_CombatDialogueManager

// @f4 0x1410898b0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_CombatMagicEffectDataManager {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_CombatMagicEffectDataManager[];
extern void* BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager;
void* CombatMagicEffectDataManager_ctor(void*);

void BSTSingletonSDM_InitSDM_CombatMagicEffectDataManager()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager == 0)
    {
        BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager = CombatMagicEffectDataManager_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_CombatMagicEffectDataManager);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_CombatMagicEffectDataManager

// @f4 0x1410898e0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_CombatPathManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_CombatPathManager_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
void* CombatPathManager_ctor(void*);

void BSTSingletonSDM_CombatPathManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatPathManager == 0)
    {
        BSTSingletonSDMBase_pinstanceS_CombatPathManager = CombatPathManager_ctor(BSTSingletonSDMOpStaticBuffer_CombatPathManager_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_CombatPathManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x141089910  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_CombatPositionMap_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_CombatPositionMap_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_CombatPositionMap;
void* CombatPositionMap_ctor(void*);

void BSTSingletonSDM_CombatPositionMap_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatPositionMap == 0)
    {
        BSTSingletonSDMBase_pinstanceS_CombatPositionMap = CombatPositionMap_ctor(BSTSingletonSDMOpStaticBuffer_CombatPositionMap_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_CombatPositionMap_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x141089940  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_CombatTargetMap_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_CombatTargetMap_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
void* CombatTargetMap_ctor(void*);

void BSTSingletonSDM_CombatTargetMap_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatTargetMap == 0)
    {
        BSTSingletonSDMBase_pinstanceS_CombatTargetMap = CombatTargetMap_ctor(BSTSingletonSDMOpStaticBuffer_CombatTargetMap_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_CombatTargetMap_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x141089970  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_CombatThreatMap_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_CombatThreatMap_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
void* CombatThreatMap_ctor(void*);

void BSTSingletonSDM_CombatThreatMap_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatThreatMap == 0)
    {
        BSTSingletonSDMBase_pinstanceS_CombatThreatMap = CombatThreatMap_ctor(BSTSingletonSDMOpStaticBuffer_CombatThreatMap_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_CombatThreatMap_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x1410899a0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_CombatCoverMap {
extern unsigned char BSTSingletonSDMOpStaticBuffer_CombatCoverMap_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_CombatCoverMap;
void* CombatCoverMap_ctor(void*);

void BSTSingletonSDMBase_InitSDM_CombatCoverMap()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatCoverMap == 0)
    {
        BSTSingletonSDMBase_pinstanceS_CombatCoverMap = CombatCoverMap_ctor(BSTSingletonSDMOpStaticBuffer_CombatCoverMap_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_CombatCoverMap

// @f4 0x1410899d0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_CombatDialogueManager {
// The singleton guard.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;

// The object the guard points at.  src: reasoned name
extern "C" char BSTSingletonSDMOpStaticBuffer_CombatDialogueManager_QBuffer_cBuffer[];

// The object's pointer field.  src: reasoned name
extern "C" char cBuffer_4_CombatManager[];

// The field's default constructor.  src: traced callee
extern "C" void* BSReadWriteLock_ctor(void* p);

// Builds the object on first use and returns its field.  src: reasoned name
#pragma warning(push)
#pragma warning(disable: 4715)
void* BSTSingletonSDMBase_InitSDM_CombatDialogueManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_CombatDialogueManager)
    {
        BSTSingletonSDMBase_pinstanceS_CombatDialogueManager = BSTSingletonSDMOpStaticBuffer_CombatDialogueManager_QBuffer_cBuffer;
        void* p = *(void**)BSReadWriteLock_ctor(cBuffer_4_CombatManager);
        BSTSingletonSDMBase_pinstanceS_CombatDialogueManager = BSTSingletonSDMOpStaticBuffer_CombatDialogueManager_QBuffer_cBuffer;
        return p;
    }
}
#pragma warning(pop)
}   // namespace ns_BSTSingletonSDMBase_InitSDM_CombatDialogueManager

// @f4 0x141089a20  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_CombatMagicEffectDataManager {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_CombatMagicEffectDataManager[];
extern void* BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager;
void* CombatMagicEffectDataManager_ctor(void*);

void BSTSingletonSDMBase_InitSDM_CombatMagicEffectDataManager()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager == 0)
    {
        BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager = CombatMagicEffectDataManager_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_CombatMagicEffectDataManager);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_CombatMagicEffectDataManager

// @f4 0x141089a50  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_CombatPathManager {
extern unsigned char BSTSingletonSDMOpStaticBuffer_CombatPathManager_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
void* CombatPathManager_ctor(void*);

void BSTSingletonSDMBase_InitSDM_CombatPathManager()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatPathManager == 0)
    {
        BSTSingletonSDMBase_pinstanceS_CombatPathManager = CombatPathManager_ctor(BSTSingletonSDMOpStaticBuffer_CombatPathManager_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_CombatPathManager

// @f4 0x141089a80  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_CombatPositionMap {
extern unsigned char BSTSingletonSDMOpStaticBuffer_CombatPositionMap_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_CombatPositionMap;
void* CombatPositionMap_ctor(void*);

void BSTSingletonSDMBase_InitSDM_CombatPositionMap()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatPositionMap == 0)
    {
        BSTSingletonSDMBase_pinstanceS_CombatPositionMap = CombatPositionMap_ctor(BSTSingletonSDMOpStaticBuffer_CombatPositionMap_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_CombatPositionMap

// @f4 0x141089ab0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_CombatTargetMap {
extern unsigned char BSTSingletonSDMOpStaticBuffer_CombatTargetMap_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
void* CombatTargetMap_ctor(void*);

void BSTSingletonSDMBase_InitSDM_CombatTargetMap()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatTargetMap == 0)
    {
        BSTSingletonSDMBase_pinstanceS_CombatTargetMap = CombatTargetMap_ctor(BSTSingletonSDMOpStaticBuffer_CombatTargetMap_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_CombatTargetMap

// @f4 0x141089ae0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_CombatThreatMap {
// CombatThreatMap constructor (CombatThreatMap_ctor) // src: PDB 1.10.155
void * __fastcall CombatThreatMap_ctor(void *buffer);

// Singleton instance pointer // src: PDB 1.10.155
extern void *BSTSingletonSDMBase_pinstanceS_CombatThreatMap;

// Static buffer for CombatThreatMap // src: PDB 1.10.155
extern unsigned char BSTSingletonSDMOpStaticBuffer_CombatThreatMap_QBuffer_cBuffer[];

void __fastcall BSTSingletonSDMBase_InitSDM_CombatThreatMap(void)
{
	if (BSTSingletonSDMBase_pinstanceS_CombatThreatMap == nullptr) {
		BSTSingletonSDMBase_pinstanceS_CombatThreatMap = CombatThreatMap_ctor(BSTSingletonSDMOpStaticBuffer_CombatThreatMap_QBuffer_cBuffer);
	}
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_CombatThreatMap

// @f4 0x141089b30  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_CombatCoverMap_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_CombatCoverMap;
void CombatCoverMap_dtor(void*);

void BSTSingletonSDM_CombatCoverMap_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatCoverMap != 0)
    {
        CombatCoverMap_dtor(BSTSingletonSDMBase_pinstanceS_CombatCoverMap);
        BSTSingletonSDMBase_pinstanceS_CombatCoverMap = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_CombatCoverMap_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x141089b80  bscore/bstsingleton.h:197
extern void* BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager;

void BSTScatterTableBase_dtor_CombatMagicEffectData(void* ptr);

void BSTSingletonSDM_KillSDM_CombatMagicEffectDataManager()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager)
    {
        BSTScatterTableBase_dtor_CombatMagicEffectData((char*)BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager + 0x10);
        BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager = NULL;
    }
}

// @f4 0x141089bb0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_CombatPathManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
void CombatPathManager_dtor(void*);

void BSTSingletonSDM_CombatPathManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatPathManager != 0)
    {
        CombatPathManager_dtor(BSTSingletonSDMBase_pinstanceS_CombatPathManager);
        BSTSingletonSDMBase_pinstanceS_CombatPathManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_CombatPathManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x141089be0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_CombatPositionMap_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPositionMap;
void CombatPositionMap_dtor(void*);

void BSTSingletonSDM_CombatPositionMap_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatPositionMap != 0)
    {
        CombatPositionMap_dtor(BSTSingletonSDMBase_pinstanceS_CombatPositionMap);
        BSTSingletonSDMBase_pinstanceS_CombatPositionMap = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_CombatPositionMap_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x141089c10  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_CombatTargetMap_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
void CombatTargetMap_dtor(void*);

void BSTSingletonSDM_CombatTargetMap_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatTargetMap != 0)
    {
        CombatTargetMap_dtor(BSTSingletonSDMBase_pinstanceS_CombatTargetMap);
        BSTSingletonSDMBase_pinstanceS_CombatTargetMap = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_CombatTargetMap_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x141089c40  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_CombatThreatMap_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
void CombatThreatMap_dtor(void*);

void BSTSingletonSDM_CombatThreatMap_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatThreatMap != 0)
    {
        CombatThreatMap_dtor(BSTSingletonSDMBase_pinstanceS_CombatThreatMap);
        BSTSingletonSDMBase_pinstanceS_CombatThreatMap = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_CombatThreatMap_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x141089c70  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_CombatCoverMap {
// The static instance pointer of the CombatCoverMap singleton manager.
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_CombatCoverMap;

// CombatCoverMap::~CombatCoverMap  // src: PDB 1.10.155
extern void CombatCoverMap_dtor(void* pInstance);

// BSTSingletonSDMBase<BSTSDMTraits<CombatCoverMap,
// BSTSingletonSDMOpStaticBuffer<CombatCoverMap> > >::KillSDM  // src: PDB 1.10.155
void BSTSingletonSDMBase_KillSDM_CombatCoverMap()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatCoverMap != 0)
    {
        CombatCoverMap_dtor((void*)BSTSingletonSDMBase_pinstanceS_CombatCoverMap);
        BSTSingletonSDMBase_pinstanceS_CombatCoverMap = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_CombatCoverMap

// @f4 0x141089cc0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_CombatMagicEffectDataManager {
extern void* BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager;

void BSTScatterTableBase_dtor_CombatMagicEffectData(void* ptr);

void BSTSingletonSDMBase_KillSDM_CombatMagicEffectDataManager()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager)
    {
        BSTScatterTableBase_dtor_CombatMagicEffectData((char*)BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager + 0x10);
        BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager = NULL;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_CombatMagicEffectDataManager

// @f4 0x141089cf0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_CombatPathManager {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
void CombatPathManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_CombatPathManager()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatPathManager != 0)
    {
        CombatPathManager_dtor(BSTSingletonSDMBase_pinstanceS_CombatPathManager);
        BSTSingletonSDMBase_pinstanceS_CombatPathManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_CombatPathManager

// @f4 0x141089d20  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_CombatPositionMap {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPositionMap;
void CombatPositionMap_dtor(void*);

void BSTSingletonSDMBase_KillSDM_CombatPositionMap()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatPositionMap != 0)
    {
        CombatPositionMap_dtor(BSTSingletonSDMBase_pinstanceS_CombatPositionMap);
        BSTSingletonSDMBase_pinstanceS_CombatPositionMap = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_CombatPositionMap

// @f4 0x141089d50  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_CombatTargetMap {
extern void* BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
void CombatTargetMap_dtor(void*);

void BSTSingletonSDMBase_KillSDM_CombatTargetMap()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatTargetMap != 0)
    {
        CombatTargetMap_dtor(BSTSingletonSDMBase_pinstanceS_CombatTargetMap);
        BSTSingletonSDMBase_pinstanceS_CombatTargetMap = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_CombatTargetMap

// @f4 0x141089d80  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_CombatThreatMap {
struct Manager;

void CombatThreatMap_dtor(Manager* manager); // destroys and frees the manager

extern Manager* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;

// Static clean-up: destroys the manager if it exists.
void BSTSingletonSDMBase_KillSDM_CombatThreatMap()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatThreatMap)
    {
        CombatThreatMap_dtor(BSTSingletonSDMBase_pinstanceS_CombatThreatMap);
        BSTSingletonSDMBase_pinstanceS_CombatThreatMap = NULL;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_CombatThreatMap

// @f4 0x141089dc0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_int64 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_int64()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_int64

// @f4 0x141089dd0  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_CombatCoverMap_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_CombatCoverMap_QBuffer_cBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_CombatCoverMap_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_CombatCoverMap_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_CombatCoverMap_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CombatCoverMap_QBuffer

// @f4 0x141089de0  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_CombatDialogueManager_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_CombatDialogueManager_QBuffer_cBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_CombatDialogueManager_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_CombatDialogueManager_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_CombatDialogueManager_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CombatDialogueManager_QBuffer

// @f4 0x141089df0  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_CombatMagicEffectDataManager_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_CombatMagicEffectDataManager;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_CombatMagicEffectDataManager_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_CombatMagicEffectDataManager_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_cBuffer_CombatMagicEffectDataManager;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CombatMagicEffectDataManager_QBuffer

// @f4 0x141089e00  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_CombatPathManager_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_CombatPathManager_QBuffer_cBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_CombatPathManager_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_CombatPathManager_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_CombatPathManager_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CombatPathManager_QBuffer

// @f4 0x141089e10  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_CombatPositionMap_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_CombatPositionMap_QBuffer_cBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_CombatPositionMap_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_CombatPositionMap_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_CombatPositionMap_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CombatPositionMap_QBuffer

// @f4 0x141089e20  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_CombatTargetMap_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_CombatTargetMap_QBuffer_cBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_CombatTargetMap_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_CombatTargetMap_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_CombatTargetMap_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CombatTargetMap_QBuffer

// @f4 0x141089e30  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_CombatThreatMap_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_CombatThreatMap_QBuffer_cBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_CombatThreatMap_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_CombatThreatMap_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_CombatThreatMap_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CombatThreatMap_QBuffer

// @f4 0x141089e60  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_CombatTargetMap {
extern char BSTSingletonSDMBase_pinstanceS_CombatTargetMap;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_CombatTargetMap() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_CombatTargetMap() const
{
    return &BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_CombatTargetMap

// @f4 0x141089e70  shared/misc/handletypes.h:117
// HandleDetail_AsKeyStorage_QKey_int64: copy dword from arg1 to arg2, return arg2.
// src: reasoned â€” load/store/return-second shape (L42 companion).
int* HandleDetail_AsKeyStorage_QKey_int64(int* src, int* out) { *out = *src; return out; }

// @f4 0x141089e80  bscore/BSTScatterTable.h:77
// BSTScatterTableEntry_QKey_int64: copy dword from arg1 to arg2, return arg2.
// src: reasoned â€” load/store/return-second shape (L42 companion).
int* BSTScatterTableEntry_QKey_int64(int* src, int* out) { *out = *src; return out; }

// @f4 0x141089e90  game/ai/combat/CombatController.h:217
// src: reasoned - float at offset 0x90
float CombatController_QLowMovementDelta(void* self)
{
    return ((fields::CombatController *)self)->fLowMovementDelta;
}

// @f4 0x141089ea0  bscore/bsthashmap.h:309
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_int64(Obj* self) { return self->m_a - self->m_b; }

// @f4 0x141089eb0  bscore/BSTScatterTable.h:1243
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_int64(const Record* record)
{
    return record->unk04 - record->unk08;
}

// @f4 0x141089ec0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_int64 {
extern char BSTScatterTableKernel_deadbeef_int64;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_int64() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_int64() const
{
    return &BSTScatterTableKernel_deadbeef_int64;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_int64

// @f4 0x141089ed0  shared/misc/handletypes.h:118
namespace ns_HandleDetail_AsKeyStorage_QValue_int64 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* HandleDetail_AsKeyStorage_QValue_int64(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_HandleDetail_AsKeyStorage_QValue_int64

// @f4 0x141089ee0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_int64 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_int64(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_int64

// @f4 0x141089ef0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_int64 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_int64();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_int64() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_int64

// @f4 0x14108a000  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_int64 {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_int64(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_int64(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_int64(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_int64

// @f4 0x14108a050  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_int64 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_int64(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove_int64(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove_int64(Entry* apTable, uint32_t auiHashValue, const uint32_t& aKey)
{
    Pair functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_int64(apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_int64

// @f4 0x14108a0a0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_int64 {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_int64(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_int64(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_int64(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_int64

// @f4 0x14108a110  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager_2 {


extern HashEntry* BSTScatterTableKernel_GetNewEntry_int64(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_int64(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager_2

// @f4 0x14108a260  gamebryo/corelibs/nimain/NiTArray.inl:151
namespace ns_NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_SetAt {
struct SparsePointerArray
{
    void* allocator;
    void** entries;
    uint16_t capacity;
    uint16_t endIndex;
    uint16_t occupiedCount;
    uint16_t growth;
};

void NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_SetAt(SparsePointerArray* array, uint32_t uiIndex, void* const& element)
{
    if (uiIndex >= array->endIndex)
    {
        array->endIndex = static_cast<uint16_t>(uiIndex + 1);
        if (element)
            ++array->occupiedCount;
    }
    else if (element)
    {
        if (!array->entries[uiIndex])
            ++array->occupiedCount;
    }
    else if (array->entries[uiIndex])
    {
        --array->occupiedCount;
    }
    array->entries[uiIndex] = element;
}
}   // namespace ns_NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_SetAt

// @f4 0x14108a2d0  gamebryo/corelibs/nimain/NiTArray.inl:189
namespace ns_NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_SetAtGrow {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_SetSize(Object* object, uint32_t index);
void NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_SetAt(Object* object, uint32_t index, void* context);

uint32_t NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_SetAtGrow(Object* object, uint32_t uiIndex, void* element)
{
    if (uiIndex >= object->count)
    {
        NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_SetSize(object, object->offset + uiIndex);
    }
    NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_SetAt(object, uiIndex, element);
    return uiIndex;
}
}   // namespace ns_NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_SetAtGrow

// @f4 0x14108a320  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_int64(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager_2(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatManager(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_int64(map);
    }
}

// @f4 0x14108a3f0  gamebryo/corelibs/nimain/NiTArray.inl:77
namespace ns_NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_SetSize {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc_uint64(size_t size);
void NiFree_NiMemoryDefines(void* memory);

void NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_SetSize(PointerArray* array, uint16_t uiMaxSize)
{
    if (uiMaxSize == array->capacity)
        return;

    if (uiMaxSize < array->size)
    {
        for (uint16_t i = uiMaxSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = uiMaxSize;
    }

    void** oldData = array->data;
    array->capacity = uiMaxSize;

    if (uiMaxSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc_uint64(static_cast<size_t>(uiMaxSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree_NiMemoryDefines(oldData);
}
}   // namespace ns_NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_SetSize

// @f4 0x142aba490  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatManager

// @f4 0x142aba4c0  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatManager

// @f4 0x142aba4d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatManager

// @f4 0x142aba4e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatManager

// @f4 0x142aba4f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatManager();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatManager

// @f4 0x142aba500  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatManager();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatManager

// @f4 0x142aba510  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatManager {
extern float DEG_1_CombatManager;
extern float DEG_15_CombatManager;

// Derives one global setting from another at startup.
void init_DEG_15_CombatManager()
{
    DEG_15_CombatManager = DEG_1_CombatManager * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatManager

// @f4 0x142aba530  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatManager {
extern float DEG_TO_RAD_CombatManager;
extern float DEG_1_CombatManager;

void init_DEG_1_CombatManager()
{
    DEG_1_CombatManager = DEG_TO_RAD_CombatManager;
}
}   // namespace ns_init_DEG_1_CombatManager

// @f4 0x142aba550  bscore/bscoremath.h:58
namespace ns_init_DEG_360_CombatManager {
extern float DEG_1_CombatManager;
extern float DEG_360_CombatManager;

// Derives one global setting from another at startup.
void init_DEG_360_CombatManager()
{
    DEG_360_CombatManager = DEG_1_CombatManager * 360.0f;
}
}   // namespace ns_init_DEG_360_CombatManager

// @f4 0x142aba570  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatManager, 0);
}

// @f4 0x142aba640  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatManager {
extern float fHk2BSScaleSC_CombatManager;
extern float fBS2HkScaleSC_CombatManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatManager()
{
    fBS2HkScaleSC_CombatManager = 1.0f / fHk2BSScaleSC_CombatManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatManager

// @f4 0x142aba660  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatManager {
extern float DEG_15_CombatManager;
extern float fMaxAngleToConsiderForwardC_CombatManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatManager()
{
    fMaxAngleToConsiderForwardC_CombatManager = DEG_15_CombatManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatManager

// @f4 0x142aba680  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatManager {
extern float DEG_15_CombatManager;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatManager;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatManager()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatManager = DEG_15_CombatManager;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatManager

// @f4 0x142aba6a0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatManager {
extern float DEG_1_CombatManager;
extern float fSmallAngleS_CombatManager;

void init_Movement_Constants_fSmallAngleS_CombatManager()
{
    fSmallAngleS_CombatManager = DEG_1_CombatManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatManager

// @f4 0x142aba6c0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatManager {
extern float DEG_1_CombatManager;
extern float fSmallAngleSpeedS_CombatManager;

void init_Movement_Constants_fSmallAngleSpeedS_CombatManager()
{
    fSmallAngleSpeedS_CombatManager = DEG_1_CombatManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatManager

// @f4 0x142aba6e0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_CombatManager;
extern float vBS2HkScaleSC_CombatManager;
extern float vBS2HkScaleSC_m128_f32_1_CombatManager;
extern float vBS2HkScaleSC_m128_f32_2_CombatManager;

void init_bhkConvert_vBS2HkScaleSC_CombatManager()
{
	vBS2HkScaleSC_CombatManager = fBS2HkScaleSC_CombatManager;
	vBS2HkScaleSC_m128_f32_1_CombatManager = fBS2HkScaleSC_CombatManager;
	vBS2HkScaleSC_m128_f32_2_CombatManager = fBS2HkScaleSC_CombatManager;
}

// @f4 0x142aba710  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatManager {
extern float fHk2BSScaleSC_CombatManager;
extern float vHk2BSScaleSC_CombatManager;
extern float vHk2BSScaleSC_m128_f32_1_CombatManager;
extern float vHk2BSScaleSC_m128_f32_2_CombatManager;

void init_bhkConvert_vHk2BSScaleSC_CombatManager()
{
	vHk2BSScaleSC_CombatManager = fHk2BSScaleSC_CombatManager;
	vHk2BSScaleSC_m128_f32_1_CombatManager = fHk2BSScaleSC_CombatManager;
	vHk2BSScaleSC_m128_f32_2_CombatManager = fHk2BSScaleSC_CombatManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatManager

// @f4 0x142beaaf0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatManager {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatManager()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatManager

// @f4 0x142beab50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatManager

// @f4 0x142beab60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatManager

// @f4 0x142beab70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatManager

// @f4 0x142beab80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatManager
