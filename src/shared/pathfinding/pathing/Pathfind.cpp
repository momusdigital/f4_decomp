// Functions of shared/pathfinding/pathing/Pathfind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSPathingLocation.h"
#include "BaseFormComponent.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <atomic>
#include <float.h>
#include <new>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <string.h>
#include <stddef.h>
#include <windows.h>
#include <cstdint>
#include "shared/AlwaysMatch.h"
#include "shared/Area.h"
#include "shared/ArrayCount.h"
#include "shared/ArrayQuickSortFunctor.h"
#include "shared/BSPathfindingTemporary.h"
#include "shared/BlockPool.h"
#include "shared/EntryManager.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/LookupKey.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/Point3.h"
#include "shared/PolymorphicObject.h"
#include "shared/PoolBlock.h"
#include "shared/RefCountedObject.h"
#include "shared/RefObject.h"
#include "shared/RemovedEntry.h"
#include "shared/ScatterEntry.h"
#include "shared/TESChildCell.h"
#include "BSTSingletonSDM.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "shared/PathingCellInfo.h"
#include "shared/BSTArrayIterator.h"
#include "shared/CombatState.h"
#include "shared/RefCounted.h"
#include "BSHandleRefObject.h"
#include "shared/SmartPtr.h"
#include "TESObjectREFR.h"
#include "types/ScrapHeap.h"
#include "types/CellAttachDetachEvent.h"
#include "types/PathingCell.h"
#include "types/BSPathingCell.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSNavmesh.h"
#include "types/BSPathingDoor.h"
#include "types/BSCompressedNavmeshBounds.h"
#include "shared/RefObj.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "shared/BSTArrayConstIterator.h"
#include "types/ParentSpaceNode.h"
#include "NiPoint3A.h"
#include "AIProcess.h"
#include "types/TESObjectCELL.h"
#include "shared/CreatedObject.h"
#include "enums/BSContainer.h"
#include "types/BSPathingAvoidNode.h"
#include "types/IValidateGoalFunctor.h"

// @f4 0x140767ed0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Pathfind_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool Pathfind_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_Pathfind_lambda_3917b636_operator_call

// @f4 0x140767f20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Pathfind_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool Pathfind_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_Pathfind_lambda_4b841932_operator_call

// @f4 0x140767f70  shared/pathfinding/pathing/Pathfind.cpp:88
namespace ns_Pathing_ctor {
class Pathing;
class BSPathingCellManager;
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
extern BSPathingCellManager *BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern char BSTScatterTableKernel_deadbeef_PathingCellInfo;
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
extern void *MemoryManager_Allocate(MemoryManager *, unsigned __int64, unsigned, bool) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, const BSTArrayBase::IAllocatorFunctor &arFunctor, unsigned auiReserveSize, unsigned auiElemSize) throw();
extern void BSPathingRequest_InitSDM() throw();

template <class T> struct SingletonSlot;
template <> struct SingletonSlot<Pathing> {
  static Pathing *&Get() throw() { return BSTSingletonSDMBase_pinstanceS_Pathing; }
};
template <> struct SingletonSlot<BSPathingCellManager> {
  static BSPathingCellManager *&Get() throw() { return BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS; }
};

template <class T, class Storage> struct BSTSDMTraits {
  typedef T Value;
};
template <class Traits>
struct BSTSingletonSDMBase : Traits, BSTSingletonSDMOpStaticBuffer<typename Traits::Value> {};
template <class T, class Buffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Buffer> > {
  BSTSingletonSDM() throw() { SingletonSlot<T>::Get() = static_cast<T *>(this); }
};
template <class T> struct BSTSingletonExplicit {
  BSTSingletonExplicit() throw() { SingletonSlot<T>::Get() = static_cast<T *>(this); }
};

class BSPathing {
public:
  BSPathing() throw();
  virtual ~BSPathing();
  char pathingData[0x30];
};

class BSPathingCellManager : public BSTSingletonExplicit<BSPathingCellManager> {
public:
  virtual ~BSPathingCellManager() {}
};

class MovementManager {
public:
  MovementManager() throw();
  void *movementData[7];
};


template <class T> struct BSTSmartPointer {
  T *pointer;
};

template <class K, class V> class BSTHashMap {
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  char hashPolicy[12];
  unsigned capacity, freeCount, good;
  const char *sentinel;
  void *allocator;
  Entry *entries;
public:
  static unsigned RoundCapacity(unsigned requested) {
    unsigned size = 1;
    unsigned bits = 31;
    while (size < requested && bits--)
      size *= 2;
    return size;
  }
  static Entry *Allocate(unsigned size) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<Entry *>(MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), size * sizeof(Entry), 0, false));
  }
  BSTHashMap(const char *end, unsigned size) : capacity(size), freeCount(capacity), good(capacity), sentinel(end) {
    entries = Allocate(capacity);
    ClearEntries();
  }
  void ClearEntries() {
    if (entries) {
      Entry *entry = entries;
      for (unsigned i = capacity; i; --i, ++entry)
        entry->next = 0;
    }
  }
};

template <class A, class B> struct BSTTuple {
  A first;
  B second;
};

template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase array;
  BSTArray(unsigned reserve) throw() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&array);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&array, functor, reserve, sizeof(T));
  }
};

struct CellLock : BSSpinLock {
  CellLock() throw() {
    owningThread = 0;
    lockCount = 0;
  }
};

class Pathing : public BSTSingletonSDM<Pathing, BSTSingletonSDMOpStaticBuffer<Pathing> >,
                public BSPathing,
                public BSPathingCellManager,
                public MovementManager,
                public BSTEventSink<CellAttachDetachEvent> {
public:
  Pathing();
  virtual ~Pathing();
  virtual unsigned ProcessEvent(const CellAttachDetachEvent &aEvent, BSTEventSource<CellAttachDetachEvent> *apSource);

  CellLock CellCacheLock;
  BSTHashMap<PathingCellInfo, BSTSmartPointer<PathingCell> > LoadedCells;
  BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell> > > RecentCells;
};

// src: PC_PDB_2019 0x140767f70
Pathing::Pathing()
    : LoadedCells(&BSTScatterTableKernel_deadbeef_PathingCellInfo, BSTHashMap<PathingCellInfo, BSTSmartPointer<PathingCell> >::RoundCapacity(32)),
      RecentCells(32) {
  BSPathingRequest_InitSDM();
}
}   // namespace ns_Pathing_ctor

// @f4 0x140768100  shared/pathfinding/pathing/Pathfind.cpp:95
namespace ns_Pathing_dtor {
uint64_t BSPathingRequest_KillSDM();
uint64_t BSTArray_dtor_PathingCell(uint64_t);
uint64_t BSTScatterTableBase_KillTable_PathingCellInfo(uint64_t, uint64_t, uint8_t);
uint64_t MovementManager_dtor(uint64_t);
uint64_t BSPathing_dtor(uint64_t);

extern unsigned char Pathing_vftable_BSPathing[];
extern unsigned char Pathing_vftable_BSPathingCellManager[];
extern unsigned char Pathing_vftable_BSTEventSink[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_PathingCellInfo[];
extern unsigned char BSTEventSink_CellAttachDetachEvent_vftable[];
extern unsigned char BSPathingCellManager_vftable[];
extern uint64_t BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;
extern uint64_t BSTSingletonSDMBase_pinstanceS_Pathing;

uint64_t Pathing_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Pathing_vftable_BSPathing);
    *reinterpret_cast<uint64_t*>(self + 0x38) = reinterpret_cast<uintptr_t>(Pathing_vftable_BSPathingCellManager);
    *reinterpret_cast<uint64_t*>(self + 0x40) = reinterpret_cast<uintptr_t>(Pathing_vftable_BSTEventSink);
    BSPathingRequest_KillSDM();
    BSTArray_dtor_PathingCell(self + 0xc0);
    BSTScatterTableBase_KillTable_PathingCellInfo(self + 0x98, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_PathingCellInfo), 1);
    *reinterpret_cast<uint64_t*>(self + 0x40) = reinterpret_cast<uintptr_t>(BSTEventSink_CellAttachDetachEvent_vftable);
    MovementManager_dtor(self + 0x50);
    *reinterpret_cast<uint64_t*>(self + 0x38) = reinterpret_cast<uintptr_t>(BSPathingCellManager_vftable);
    BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS = 0;
    const uint64_t callResult5 = BSPathing_dtor(self);
    BSTSingletonSDMBase_pinstanceS_Pathing = 0;
    return callResult5;
}
}   // namespace ns_Pathing_dtor

// @f4 0x1407681a0  shared/pathfinding/pathing/Pathfind.cpp:1680
namespace ns_Pathing_GetAllLoadedNavmeshes_BSTArray_BSTSmartPointer {
class Pathing;
// Pathing_GetAllLoadedNavmeshes_BSTArray_BSTSmartPointer: hands a functor made from the given context to NavMeshArray_ForEachNonDeleted_BSTArray for the global manager's current entry (through
// TESObjectCELL_GetNavMeshArray) when there is one, otherwise for every entry of the manager's list that TESObjectCELL_GetNavMeshArray resolves;
// always returns true. The first argument is not used. The manager, its entries and the functor are private stand-ins
// in own words.

struct ListEntry;
struct ResolvedEntry;

struct EntryFunctor
{
    void* context;
};

ResolvedEntry* TESObjectCELL_GetNavMeshArray(ListEntry* entry);
void NavMeshArray_ForEachNonDeleted_BSTArray(ResolvedEntry* entry, EntryFunctor& functor);

struct EntryManager
{
    uint32_t TES_GetExteriorBufferSize();   // the number of entries in the list

    uint8_t unknown000[0x58];
    ListEntry* current;
    uint8_t unknown060[0x8];
    ListEntry** entries;
};

extern EntryManager* tes_2;

bool Pathing_GetAllLoadedNavmeshes_BSTArray_BSTSmartPointer(Pathing* unused, void* arRetNavMeshes)
{
    EntryFunctor functor = { arRetNavMeshes };
    EntryManager* manager = tes_2;
    if (manager->current)
    {
        if (ResolvedEntry* resolved = TESObjectCELL_GetNavMeshArray(manager->current))
            NavMeshArray_ForEachNonDeleted_BSTArray(resolved, functor);
        return true;
    }
    uint32_t count = manager->TES_GetExteriorBufferSize();
    for (uint32_t i = 0; i < count; ++i)
    {
        ListEntry* entry = tes_2->entries[i];
        if (entry)
        {
            if (ResolvedEntry* resolved = TESObjectCELL_GetNavMeshArray(entry))
                NavMeshArray_ForEachNonDeleted_BSTArray(resolved, functor);
        }
    }
    return true;
}
}   // namespace ns_Pathing_GetAllLoadedNavmeshes_BSTArray_BSTSmartPointer

// @f4 0x140768240  shared/pathfinding/pathing/Pathfind.cpp:1689
namespace ns_Pathing_GetAllLoadedNavmeshes_BSTObjectArena {
uint32_t ForEachLoadedNavmesh_BSTObjectArena(void* const* value);

// Reasoned: ForEachLoadedNavmesh_BSTObjectArena of a value passed by address (the owner is not used).
struct Pathing
{
    uint32_t Pathing_GetAllLoadedNavmeshes_BSTObjectArena(void* value);
};

uint32_t Pathing::Pathing_GetAllLoadedNavmeshes_BSTObjectArena(void* value)
{
    void* copy = value;
    return ForEachLoadedNavmesh_BSTObjectArena(&copy);
}
}   // namespace ns_Pathing_GetAllLoadedNavmeshes_BSTObjectArena

// @f4 0x140768260  shared/pathfinding/pathing/Pathfind.cpp:1698
namespace ns_Pathing_GetAllLoadedNavmeshes_BSTArray_BSNavmeshInfo {
class Pathing;
// Pathing_GetAllLoadedNavmeshes_BSTArray_BSNavmeshInfo: hands a functor made from the given context to NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSTArrayHeapAllocator for the global manager's current entry (through
// TESObjectCELL_GetNavMeshArray) when there is one, otherwise for every entry of the manager's list that TESObjectCELL_GetNavMeshArray resolves;
// always returns true. The first argument is not used. The manager, its entries and the functor are private stand-ins
// in own words.

struct ListEntry;
struct ResolvedEntry;

struct EntryFunctor
{
    void* context;
};

ResolvedEntry* TESObjectCELL_GetNavMeshArray(ListEntry* entry);
void NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSTArrayHeapAllocator(ResolvedEntry* entry, EntryFunctor& functor);

struct EntryManager
{
    uint32_t TES_GetExteriorBufferSize();   // the number of entries in the list

    uint8_t unknown000[0x58];
    ListEntry* current;
    uint8_t unknown060[0x8];
    ListEntry** entries;
};

extern EntryManager* tes_2;

bool Pathing_GetAllLoadedNavmeshes_BSTArray_BSNavmeshInfo(Pathing* unused, void* arRetNavMeshes)
{
    EntryFunctor functor = { arRetNavMeshes };
    EntryManager* manager = tes_2;
    if (manager->current)
    {
        if (ResolvedEntry* resolved = TESObjectCELL_GetNavMeshArray(manager->current))
            NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSTArrayHeapAllocator(resolved, functor);
        return true;
    }
    uint32_t count = manager->TES_GetExteriorBufferSize();
    for (uint32_t i = 0; i < count; ++i)
    {
        ListEntry* entry = tes_2->entries[i];
        if (entry)
        {
            if (ResolvedEntry* resolved = TESObjectCELL_GetNavMeshArray(entry))
                NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSTArrayHeapAllocator(resolved, functor);
        }
    }
    return true;
}
}   // namespace ns_Pathing_GetAllLoadedNavmeshes_BSTArray_BSNavmeshInfo

// @f4 0x140768300  shared/pathfinding/pathing/Pathfind.cpp:1707
namespace ns_Pathing_GetAllLoadedNavmeshes_BSScrapArray {
struct Handler;
struct Context;
struct UpdateData {
    void* target;
};

struct Controller {
    uint64_t state[11];
    Context* activeContext;
    uint64_t updateState;
    Context** contexts;

    uint32_t TES_GetExteriorBufferSize();
};

extern Controller* tes_2;
Handler* TESObjectCELL_GetNavMeshArray(Context*);
void NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSScrapArrayAllocator(Handler*, const UpdateData&);

bool Pathing_GetAllLoadedNavmeshes_BSScrapArray(void*, void* target)
{
    Controller* controller = tes_2;
    UpdateData update = { target };
    if (Context* context = controller->activeContext) {
        if (Handler* handler = TESObjectCELL_GetNavMeshArray(context))
            NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSScrapArrayAllocator(handler, update);
    } else {
        uint32_t count = controller->TES_GetExteriorBufferSize();
        if (count) {
            size_t remaining = count;
            size_t offset = 0;
            do {
                const char* entries = reinterpret_cast<const char*>(tes_2->contexts);
                Context* context = *reinterpret_cast<Context* const*>(entries + offset);
                if (context) {
                    if (Handler* handler = TESObjectCELL_GetNavMeshArray(context))
                        NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSScrapArrayAllocator(handler, update);
                }
                offset += sizeof(Context*);
            } while (--remaining);
        }
    }
    return true;
}
}   // namespace ns_Pathing_GetAllLoadedNavmeshes_BSScrapArray

// @f4 0x1407683a0  shared/pathfinding/pathing/Pathfind.cpp:1716
namespace ns_Pathing_GetAllLoadedNavmeshes_BSTScrapHashMap {
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class Key, class Value>
class BSTScrapHashMap;

class BSNavmesh;
class NavMesh;


extern BSReadWriteLock NavMeshArray_ArrayAccessLock;   // the lock NavMeshArray::ForEachNonDeleted takes for reading

namespace {
struct FetchNavmeshPtrIntoScrapMap {
    BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> >& rNavmeshes;   // field name is a guess
};
}

class NavMeshArray {
public:
    template <class Functor>
    struct NonDeletedWrapper {
        Functor& rFunctor;
    };

    template <class Functor>
    void ForEachNonDeleted(Functor& arFunctor);

    BSTArray<BSTSmartPointer<NavMesh> > NavMeshes;
};

// NavMeshArray::NonDeletedWrapper<FetchNavmeshPtrIntoScrapMap>::operator()
BSContainer::ForEachResult NavMeshArray_NonDeletedWrapper_FetchNavmeshPtrIntoScrapMap_operator_call(NavMeshArray::NonDeletedWrapper<FetchNavmeshPtrIntoScrapMap>* apWrapper,
                                         BSTSmartPointer<NavMesh>& aspNavmesh);

template <class Functor>
inline void NavMeshArray::ForEachNonDeleted(Functor& arFunctor)
{
    NonDeletedWrapper<Functor> wrapper = { arFunctor };
    NavMeshArray_ArrayAccessLock.LockForRead();
    for (BSTArray<BSTSmartPointer<NavMesh> >::iterator it = NavMeshes.begin(), itEnd = NavMeshes.end(); it != itEnd; ++it) {
        if (NavMeshArray_NonDeletedWrapper_FetchNavmeshPtrIntoScrapMap_operator_call(&wrapper, *it) != BSContainer::Continue)
            break;
    }
    NavMeshArray_ArrayAccessLock.UnlockRead();
}

class TESObjectCELL {
public:
    NavMeshArray* GetNavMeshArray();
};

class GridDistantArray;
class GridCellArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }
struct PositionPlayerEvent;


class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
};

extern TES* tes_2;                 // the TES singleton
uint32_t TES_GetExteriorBufferSize(TES* pTES);         // TES::GetInteriorBufferSize

class Pathing {
public:
    virtual bool GetAllLoadedNavmeshes(BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> >& arRetNavMeshes);
};

// src: PC_PDB_2019 0x1407683a0
bool Pathing::GetAllLoadedNavmeshes(BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> >& arRetNavMeshes)
{
    FetchNavmeshPtrIntoScrapMap functor = { arRetNavMeshes };
    TESObjectCELL* pInterior = tes_2->pInteriorCell;
    if (pInterior) {
        NavMeshArray* pNavMeshes = pInterior->GetNavMeshArray();
        if (pNavMeshes)
            pNavMeshes->ForEachNonDeleted(functor);
    } else {
        uint32_t uiCount = TES_GetExteriorBufferSize(tes_2);
        for (uint32_t i = 0; i < uiCount; ++i) {
            TESObjectCELL* pCell = tes_2->pExteriorBuffer[i];
            if (pCell) {
                NavMeshArray* pNavMeshes = pCell->GetNavMeshArray();
                if (pNavMeshes)
                    pNavMeshes->ForEachNonDeleted(functor);
            }
        }
    }
    return true;
}
}   // namespace ns_Pathing_GetAllLoadedNavmeshes_BSTScrapHashMap

// @f4 0x140768570  shared/pathfinding/pathing/Pathfind.cpp:1727
namespace ns_Pathing_MakePathingLocation_Actor {
// Reference-counted object: virtual release at vtable slot 0, count at +8.
struct BSPathingCell {
    virtual void DeleteThis(int aFree);
    long uiRefCount;
};

// Values handed back to the caller.
struct BSPathingLocation {
    float Location_x;
    float Location_y;
    float Location_z;
    BSNavmeshInfo* pNavMesh;
    void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};


struct Actor {
    uint8_t pad00[0xd0];
    NiPoint3A data_Location;
    uint8_t pad0dc[0x300 - 0xdc];
    AIProcess* pCurrentProcess;
};

BSPathingLocation* BSPathingLocation_ctor(BSPathingLocation* self);
BSPathingLocation* BSPathingLocation_ctor_BSTSmartPointer(BSPathingLocation* self, NiPoint3A* origin, BSPathingCell** owner);
BSPathingLocation* BSPathingLocation_operator_assign(BSPathingLocation* self, const BSPathingLocation* source);
void BSPathingLocation_dtor(BSPathingLocation* self);
bool Actor_GetCachedPathingLocation(Actor* owner, BSPathingLocation* settings);
void Pathing_GetPathingCell_TESObjectREFR(void* a1, Actor* owner, BSPathingCell** out);

BSPathingLocation* Pathing_MakePathingLocation_Actor(void* a1, BSPathingLocation* settings, Actor* apActor)
{
    BSPathingLocation_ctor(settings);
    if (!Actor_GetCachedPathingLocation(apActor, settings)) {
        BSPathingCell* found = 0;
        Pathing_GetPathingCell_TESObjectREFR(a1, apActor, &found);
        {
            BSPathingLocation built;
            BSPathingLocation_operator_assign(settings, BSPathingLocation_ctor_BSTSmartPointer(&built, &apActor->data_Location, &found));
            BSPathingLocation_dtor(&built);
        }
        BSPathingCell* keep = found;
        if (keep && _InterlockedDecrement(&keep->uiRefCount) == 0)
            keep->DeleteThis(1);
    }
    return settings;
}
}   // namespace ns_Pathing_MakePathingLocation_Actor

// @f4 0x140768620  shared/pathfinding/pathing/Pathfind.cpp:1745
namespace ns_Pathing_MakePathingLocation_TESObjectREFR {
uint64_t Pathing_GetPathingCell_TESObjectREFR(uint64_t, uint64_t, uint64_t);
uint64_t BSPathingLocation_ctor_BSTSmartPointer(uint64_t, uint64_t, uint64_t);
class BSPathingCell {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t Pathing_MakePathingLocation_TESObjectREFR(uint64_t arg1, uint64_t arg2, uint64_t apRef)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    Pathing_GetPathingCell_TESObjectREFR(arg1, apRef, reinterpret_cast<uintptr_t>(&outputValue1));
    BSPathingLocation_ctor_BSTSmartPointer(arg2, apRef + 0xd0, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value581 = outputValue1;
    if (!(value581 == 0)) {
        const uint32_t atomicValue681 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value581 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue681 != 0)) {
            const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value581);
            reinterpret_cast<BSPathingCell*>(value581)->Invoke(1);
        }
    }
    return arg2;
}
}   // namespace ns_Pathing_MakePathingLocation_TESObjectREFR

// @f4 0x140768690  shared/pathfinding/pathing/Pathfind.cpp:1757
namespace ns_Pathing_MakePathingLocation_NiPoint3_TESObjectCELL {
uint64_t Pathing_GetPathingCell_TESObjectCELL(uint64_t, uint64_t, uint64_t);
uint64_t BSPathingLocation_ctor_BSTSmartPointer(uint64_t, uint64_t, uint64_t);
class BSPathingCell {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t Pathing_MakePathingLocation_NiPoint3_TESObjectCELL(uint64_t arg1, uint64_t arg2, uint64_t arLocation, uint64_t apCell)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    Pathing_GetPathingCell_TESObjectCELL(arg1, apCell, reinterpret_cast<uintptr_t>(&outputValue1));
    BSPathingLocation_ctor_BSTSmartPointer(arg2, arLocation, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value541 = outputValue1;
    if (!(value541 == 0)) {
        const uint32_t atomicValue641 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value541 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue641 != 0)) {
            const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value541);
            reinterpret_cast<BSPathingCell*>(value541)->Invoke(1);
        }
    }
    return arg2;
}
}   // namespace ns_Pathing_MakePathingLocation_NiPoint3_TESObjectCELL

// @f4 0x140768700  shared/pathfinding/pathing/Pathfind.cpp:1769
namespace ns_Pathing_MakePathingLocation_NiPoint3_TESObjectREFR {
class TESWorldSpace;
uint8_t * Pathing_MakePathingLocation_NiPoint3_TESObjectREFR(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);

bool Pathing_GetPathingCell_NiPoint3_TESObjectCELL(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *);
uint64_t BSPathingLocation_ctor_BSTSmartPointer(uint8_t *, uint8_t *, uint8_t *);

inline void decref_12(int * v1, uint64_t * home_10)
{
    if (_InterlockedDecrement((long *)&*v1) == 0) {
        (*(void (**)(uint64_t *, uint64_t))*home_10)(home_10,1);
    }
}

uint8_t * Pathing_MakePathingLocation_NiPoint3_TESObjectREFR(uint8_t *self,uint8_t *a1,uint8_t *arLocation, uint8_t *apRef)
{
    int *v1;
    uint8_t *v2;
    uint64_t *home_10;

    v2 = *(uint8_t **)(apRef + 0xb8);
    home_10 = (uint64_t *)0x0;
    Pathing_GetPathingCell_NiPoint3_TESObjectCELL(self,arLocation,v2,(((uint8_t *)(((TESObjectREFR *)(apRef))->GetWorldSpace()))), (uint8_t *)&home_10);
    BSPathingLocation_ctor_BSTSmartPointer(a1,arLocation, (uint8_t *)&home_10) ;
    if (home_10 != (uint64_t *)0x0) {
        v1 = (int *)(home_10 + 1);
        decref_12(v1, home_10);
    }
    return a1;
}
}   // namespace ns_Pathing_MakePathingLocation_NiPoint3_TESObjectREFR

// @f4 0x1407687a0  shared/pathfinding/pathing/Pathfind.cpp:1781
namespace ns_Pathing_MakePathingLocation_NiPoint3_TESWorldSpace {
// The thread-local marker that records the active work kind.  Its address is the thread-local slot at
// .tls + 0x9c0, so the shared-symbol placeholder keeps the real address.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;

// Hashes the source into the second half of the lookup key.  src: reasoned name
extern "C" int32_t TESWorldSpace_GetKeyForWorldCoord(void* key);

// Looks the key up in the container and hands back the found object.  src: reasoned name
extern "C" void Pathing_GetPathingCell_PathingCellInfo(void* self, const void* key, void** result);

// Copies the source's data into the target.  src: reasoned name
extern "C" void BSPathingLocation_ctor_BSTSmartPointer(void* self, void* source, void** result);

// The eight-byte lookup key: the caller's id and the hash of the source.  src: reasoned name
struct LookupKey {
    uint32_t first;   // 0x00
    uint32_t second;  // 0x04
};

// The object that supplies the first key half at 0x14.  src: reasoned name
struct KeySource {
    char pad00[0x14];
    uint32_t field14;  // 0x14
};

// A reference-counted result object: vtable first, count at 0x08.  src: reasoned name
class BSPathingCell {
public:
    virtual void Release(int flags);  // 0x00
    volatile long refCount;           // 0x08
};

// Looks up the keyed object, copies it into the target and drops the temporary reference.  src: reasoned name
void* Lookup_AndAssign(void* lookupOwner, void* target, void* arLocation, KeySource* keySource)
{
    // The result slot is established first so the null value is shared with the key's zero half.
    void* result = NULL;

    int32_t saved = etMemContextS;
    etMemContextS = 0x47;

    LookupKey key = { keySource->field14, 0 };
    key.second = (uint32_t)TESWorldSpace_GetKeyForWorldCoord(arLocation);

    Pathing_GetPathingCell_PathingCellInfo(lookupOwner, &key, &result);

    etMemContextS = saved;

    BSPathingLocation_ctor_BSTSmartPointer(target, arLocation, &result);

    BSPathingCell* object = (BSPathingCell*)result;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
        object->Release(1);

    return target;
}
}   // namespace ns_Pathing_MakePathingLocation_NiPoint3_TESWorldSpace

// @f4 0x140768860  shared/pathfinding/pathing/Pathfind.cpp:1794
namespace ns_Pathing_MakePathingLocation_TESObjectCELL_TESWorldSpace {
uint64_t Pathing_GetPathingCell_NiPoint3_TESObjectCELL(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSPathingLocation_ctor_BSTSmartPointer(uint64_t, uint64_t, uint64_t);
class BSPathingCell {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t Pathing_MakePathingLocation_TESWorldSpace(uint64_t arg1, uint64_t arg2, uint64_t arLocation, uint64_t apCell, uint64_t apWorldSpace)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    Pathing_GetPathingCell_NiPoint3_TESObjectCELL(arg1, arLocation, apCell, apWorldSpace, reinterpret_cast<uintptr_t>(&outputValue1));
    BSPathingLocation_ctor_BSTSmartPointer(arg2, arLocation, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value701 = outputValue1;
    if (!(value701 == 0)) {
        const uint32_t atomicValue801 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value701 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue801 != 0)) {
            const uint64_t value861 = *reinterpret_cast<const uint64_t*>(value701);
            reinterpret_cast<BSPathingCell*>(value701)->Invoke(1);
        }
    }
    return arg2;
}
}   // namespace ns_Pathing_MakePathingLocation_TESObjectCELL_TESWorldSpace

// @f4 0x1407688e0  shared/pathfinding/pathing/Pathfind.cpp:1805
namespace ns_Pathing_MakePathingLocation_BGSWorldLocation {
extern "C" void Pathing_GetPathingCell_BGSWorldLocation(void* owner, const void* keys, void** found);
extern "C" void BSPathingLocation_ctor_BSTSmartPointer(void* dst, const void* keys, void** found);

// The lookup key.  src: reasoned name
struct LookupKeys
{
    uint32_t m_uField00;  // 0x00
    uint32_t m_uField04;  // 0x04
    uint32_t m_uField08;  // 0x08
};

// The reference-counted value the lookup resolves to.  src: reasoned name
struct BSPathingCell
{
    virtual void m_vfunc00(uint32_t mode);
    virtual void m_vfunc08();

    volatile long m_uRefCount;  // 0x08
};

// src: reasoned name — builds the entry for the key and releases the lookup result.
void* Pathing_MakePathingLocation_BGSWorldLocation(void* owner, void* result, const LookupKeys* arWorldLocation)
{
    void* found = NULL;
    Pathing_GetPathingCell_BGSWorldLocation(owner, arWorldLocation, &found);
    BSPathingLocation_ctor_BSTSmartPointer(result, arWorldLocation, &found);

    if (found)
    {
        BSPathingCell* value = (BSPathingCell*)found;
        if (_InterlockedDecrement(&value->m_uRefCount) == 0)
            value->m_vfunc00(1);
    }

    return result;
}
}   // namespace ns_Pathing_MakePathingLocation_BGSWorldLocation

// @f4 0x140768950  shared/pathfinding/pathing/Pathfind.cpp:878
namespace ns_Pathing_GetPotentialNavMeshInfoForLocation_BSPathingCell {
struct Arg1;

struct Arg1
{
	char pad00[0x14];
	unsigned int u14;
};

extern unsigned __int64 tes_2;
unsigned __int64 PathingCell_GetInteriorCell(Arg1*);
unsigned __int64 TES_GetNavMeshInfoMap(unsigned __int64);
void NavMeshInfoMap_FindNavMeshInfoForCell(unsigned __int64, unsigned __int64);
unsigned __int64 PathingCell_GetWorldSpace(Arg1*);
void NavMeshInfoMap_FindNavMeshInfoForCellKey(unsigned __int64, unsigned __int64, unsigned int);

void Pathing_GetPotentialNavMeshInfoForLocation_BSPathingCell(void*, Arg1* aCell)
{
	unsigned __int64 interiorCell = PathingCell_GetInteriorCell(aCell);
	if (interiorCell)
	{
	unsigned __int64 interiorCell2 = PathingCell_GetInteriorCell(aCell);
	unsigned __int64 v0 = interiorCell2;
	unsigned __int64 navMeshInfoMap = TES_GetNavMeshInfoMap(tes_2);
	NavMeshInfoMap_FindNavMeshInfoForCell(navMeshInfoMap, v0);
	return;
	}
	unsigned int u142 = aCell->u14;
	unsigned __int64 worldSpace = PathingCell_GetWorldSpace(aCell);
	unsigned __int64 v2 = worldSpace;
	unsigned __int64 navMeshInfoMap2 = TES_GetNavMeshInfoMap(tes_2);
	NavMeshInfoMap_FindNavMeshInfoForCellKey(navMeshInfoMap2, v2, u142);
}
}   // namespace ns_Pathing_GetPotentialNavMeshInfoForLocation_BSPathingCell

// @f4 0x1407689d0  shared/pathfinding/pathing/Pathfind.cpp:892
namespace ns_Pathing_GetPotentialNavMeshInfoForLocation_TESObjectCELL {
class TESObjectCELL;
extern void* tes_2;

void* TES_GetNavMeshInfoMap(void*);
void NavMeshInfoMap_FindNavMeshInfoForCell(void*, void*);

void Pathing_GetPotentialNavMeshInfoForLocation_TESObjectCELL(void*, TESObjectCELL* apCell)
{
    NavMeshInfoMap_FindNavMeshInfoForCell(TES_GetNavMeshInfoMap(tes_2), apCell);
}
}   // namespace ns_Pathing_GetPotentialNavMeshInfoForLocation_TESObjectCELL

// @f4 0x140768a00  shared/pathfinding/pathing/Pathfind.cpp:917
namespace ns_Pathing_GetPotentialNavMeshInfoForLocation_int {
extern unsigned __int64 tes_2;
unsigned __int64 TES_GetNavMeshInfoMap(unsigned __int64);
void NavMeshInfoMap_FindNavMeshInfoForCellKey(unsigned __int64, unsigned __int64, unsigned int);

void Pathing_GetPotentialNavMeshInfoForLocation_int(void*, unsigned __int64 apWorldSpace, int aiCellKey)
{
	unsigned __int64 navMeshInfoMap = TES_GetNavMeshInfoMap(tes_2);
	NavMeshInfoMap_FindNavMeshInfoForCellKey(navMeshInfoMap, apWorldSpace, (unsigned int)aiCellKey);
}
}   // namespace ns_Pathing_GetPotentialNavMeshInfoForLocation_int

// @f4 0x140768a40  shared/pathfinding/pathing/Pathfind.cpp:904
namespace ns_Pathing_GetPotentialNavMeshInfoForLocation_NiPoint3 {
class TESWorldSpace;
extern void* tes_2;

void* TES_GetNavMeshInfoMap(void*);
uint32_t TESWorldSpace_GetKeyForWorldCoord(void*);
void NavMeshInfoMap_FindNavMeshInfoForCellKey(void*, void*, uint32_t);

void Pathing_GetPotentialNavMeshInfoForLocation_NiPoint3(void*, TESWorldSpace* apWorldSpace, void* aLocation)
{
    NavMeshInfoMap_FindNavMeshInfoForCellKey(TES_GetNavMeshInfoMap(tes_2), apWorldSpace, TESWorldSpace_GetKeyForWorldCoord(aLocation));
}
}   // namespace ns_Pathing_GetPotentialNavMeshInfoForLocation_NiPoint3

// @f4 0x140768a90  shared/pathfinding/pathing/Pathfind.cpp:927
namespace ns_Pathing_GetPotentialNavMeshInfoForActorLocation {
class Pathing;
extern "C" void* TESObjectREFR_GetWorldSpace(void* self);
extern "C" uint32_t TESWorldSpace_GetKeyForWorldCoord(void* self);
extern "C" void* TES_GetNavMeshInfoMap(void* self);
extern "C" void NavMeshInfoMap_FindNavMeshInfoForCellKey(void* a, void* b, uint32_t c);
extern "C" void NavMeshInfoMap_FindNavMeshInfoForCell(void* a, void* b);
extern "C" void* tes_2;

struct TESObjectREFR {
    uint8_t unk00[0xb8];
    TESObjectCELL* pParentCell;
    uint8_t unk_c0[0x10];
    uint8_t unk_d0;
};

extern "C" void Pathing_GetPotentialNavMeshInfoForActorLocation(Pathing* a, TESObjectREFR* pActor)
{
    void* rbx = pActor->pParentCell;
    if (rbx == nullptr) {
        void* world = TESObjectREFR_GetWorldSpace(pActor);
        uint32_t v = TESWorldSpace_GetKeyForWorldCoord(&pActor->unk_d0);
        void* mgr = TES_GetNavMeshInfoMap(tes_2);
        NavMeshInfoMap_FindNavMeshInfoForCellKey(mgr, world, v);
        return;
    }
    void* mgr = TES_GetNavMeshInfoMap(tes_2);
    NavMeshInfoMap_FindNavMeshInfoForCell(mgr, rbx);
}
}   // namespace ns_Pathing_GetPotentialNavMeshInfoForActorLocation

// @f4 0x140768b20  shared/pathfinding/pathing/Pathfind.cpp:941
extern unsigned __int64 BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
void Pathing_FindClosestPointOnNavmesh_FindTriangleForLocationFilter(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void Pathing_FindClosestPointOnNavmesh_Pathfind(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Pathing_FindClosestPointOnNavmesh_FindTriangleForLocationFilter(auiArg0, auiArg1, auiArg2, BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS + 8, auiArg3);
}

// @f4 0x140768e70  shared/pathfinding/pathing/Pathfind.cpp:104
namespace ns_Pathing_FindClosePoint {
struct WorldSpace;
struct HeightProvider;

struct PositionRecord
{
    uint8_t ownerData[0x10];
    Point3 position;
    uint8_t pathData[0x15c];
    float minimumDistance;
    float maximumDistance;
};

bool Pathing_FindClosePointViaNavMesh(CombatState* state, PositionRecord* const* source, Point3* destination);
float BSRandom_FloatTwoPi();
float cosf_2(float heading); // Cosine
float sinf_2(float heading); // Sine
float BSRandom_Float(float minimum, float maximum);
WorldSpace* const* BSPathingLocation_GetCell(const Point3* position);
HeightProvider* PathingCell_GetCell(WorldSpace* world);
bool TESObjectCELL_GetLandHeight(HeightProvider* provider, const Point3* position, float* height);

void Pathing_FindClosePoint(CombatState* state, PositionRecord* const* aspRequest, Point3* apRetPt)
{
    if (!Pathing_FindClosePointViaNavMesh(state, aspRequest, apRetPt))
    {
        const float heading = BSRandom_FloatTwoPi();
        const float distance = BSRandom_Float((*aspRequest)->minimumDistance, (*aspRequest)->maximumDistance);
        const float xOffset = cosf_2(heading) * distance;
        const float yOffset = sinf_2(heading) * distance;
        const Point3& origin = (*aspRequest)->position;
        const float x = xOffset + origin.x;
        const float y = yOffset + origin.y;
        const float z = origin.z;
        apRetPt->x = x;
        apRetPt->z = z;
        apRetPt->y = y;

        HeightProvider* provider = PathingCell_GetCell(*BSPathingLocation_GetCell(&(*aspRequest)->position));
        float height;
        if (provider && TESObjectCELL_GetLandHeight(provider, apRetPt, &height))
            apRetPt->z = height;
    }
}
}   // namespace ns_Pathing_FindClosePoint

// @f4 0x140769bc0  shared/pathfinding/pathing/Pathfind.cpp:1816
namespace ns_Pathing_FindClosestReachableLocation {
struct Obj
{
    void** vtable; // +0x0
    long refCount; // +0x8

    void Release()
    {
        if (_InterlockedDecrement(&refCount) == 0)
        {
            ((void (*)(Obj*, int))vtable[0])(this, 1);
        }
    }
};

struct BSPathingCellManager
{
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void find(void*, float, void*);
};

struct StackObj58
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct StackObj78
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct StackObjc8
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct StackObja8
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct BigObj
{
    uint8_t pad0[0x170];
    float m170;
    uint8_t pad174[0x22c];
    float m3a0;
};

struct Frame
{
    unsigned short goalTri; // +0x0
    unsigned short reserved; // +0x2
    unsigned short startTri; // +0x4
    Obj* startMesh; // +0x8
    Obj* goalMesh; // +0x10
    StackObj58 infos; // +0x18
    int req1; // +0x30
    StackObj78 ignoreBadNodes; // +0x38
    int req2; // +0x50
    uint32_t reserved2; // +0x54
    uint8_t retPoint[0x10]; // +0x58
    StackObja8 goalNode; // +0x68
    StackObjc8 startNode; // +0x88
    uint8_t retLoc[0x38]; // +0xa8
    uint8_t storage[0x150]; // +0xe0
    uint8_t search[0x1e0]; // +0x230
};

extern "C" BSPathingCellManager* BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;
extern "C" void PathingRequest_dtor(void*);
extern "C" void NavMeshSearchMaxCost_ctor(void*, void*, void*, void*);
extern "C" void NavMeshSearchMaxCost_dtor(void*);
extern "C" void NavMeshSearchMaxCost_FindClosestPoint(void*, void*, void*, void*, void*, void*, float);
extern "C" void PathingRequestOptimalLocation_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
extern "C" void BSPathingLocation_ctor_2(void*, void*);
extern "C" void BSPathingLocation_dtor(void*);
extern "C" void BSPathingLocation_SetLocation(void*, void*);
extern "C" bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(void*, void*, void*);
extern "C" bool BSPathingLocation_ResolveNavMeshInfo(Obj*);

void* Pathing_FindClosestReachableLocation(void* apThis, void* aStartLocation, void* aGoalLocation, void* afMaxPathingDistance, float apArg5)
{
    Frame usgoalTri;
    float maxDist;

    if (BSPathingLocation_ResolveNavMeshInfo((Obj*)aGoalLocation))
    {
        usgoalTri.startMesh = 0;
        if (BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(aGoalLocation, &usgoalTri.startMesh, &usgoalTri.startTri))
        {
            usgoalTri.startNode.m0 = usgoalTri.startMesh;
            usgoalTri.startNode.m8 = usgoalTri.startTri;
            if (usgoalTri.startMesh != 0)
            {
                usgoalTri.startMesh->Release();
            }

            usgoalTri.goalNode.m0 = 0;
            usgoalTri.goalNode.m8 = 0xffff;
            if (BSPathingLocation_ResolveNavMeshInfo((Obj*)afMaxPathingDistance))
            {
                usgoalTri.goalMesh = 0;
                if (BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(afMaxPathingDistance, &usgoalTri.goalMesh, &usgoalTri.goalTri))
                {
                    usgoalTri.goalNode.m0 = usgoalTri.goalMesh;
                    usgoalTri.goalNode.m8 = usgoalTri.goalTri;
                }
                if (usgoalTri.goalMesh != 0)
                {
                    usgoalTri.goalMesh->Release();
                }
            }

            PathingRequestOptimalLocation_ctor(usgoalTri.storage);
            usgoalTri.infos.m0 = 0;
            usgoalTri.infos.m8 = 0;
            usgoalTri.infos.m10 = 0;
            BSTArrayBase_ctor(&usgoalTri.req1);
            maxDist = ((BigObj*)aGoalLocation)->m3a0;
            BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS->find(aGoalLocation, apArg5, &usgoalTri.infos);
            usgoalTri.ignoreBadNodes.m0 = 0;
            usgoalTri.ignoreBadNodes.m8 = 0;
            usgoalTri.ignoreBadNodes.m10 = 0;
            BSTArrayBase_ctor(&usgoalTri.req2);
            NavMeshSearchMaxCost_ctor(usgoalTri.search, usgoalTri.storage, &usgoalTri.infos, &usgoalTri.ignoreBadNodes);
            NavMeshSearchMaxCost_FindClosestPoint(usgoalTri.search, usgoalTri.retPoint, aGoalLocation, &usgoalTri.startNode, afMaxPathingDistance, &usgoalTri.goalNode, apArg5);
            BSPathingLocation_ctor_2(usgoalTri.retLoc, aGoalLocation);
            BSPathingLocation_SetLocation(usgoalTri.retLoc, usgoalTri.retPoint);
            BSPathingLocation_ctor_2(aStartLocation, usgoalTri.retLoc);
            BSPathingLocation_dtor(usgoalTri.retLoc);
            NavMeshSearchMaxCost_dtor(usgoalTri.search);
            if (usgoalTri.ignoreBadNodes.m8 != 0)
            {
                BSScrapArrayAllocator_Deallocate(&usgoalTri.ignoreBadNodes);
                usgoalTri.req2 = 0;
            }
            BSTArrayBase_dtor(&usgoalTri.req2);
            if (usgoalTri.infos.m8 != 0)
            {
                BSScrapArrayAllocator_Deallocate(&usgoalTri.infos);
                usgoalTri.req1 = 0;
            }
            BSTArrayBase_dtor(&usgoalTri.req1);
            PathingRequest_dtor(usgoalTri.storage);
        }
        else
        {
            BSPathingLocation_ctor_2(aStartLocation, aGoalLocation);
            if (usgoalTri.startMesh != 0)
            {
                usgoalTri.startMesh->Release();
            }
        }
    }
    else
    {
        BSPathingLocation_ctor_2(aStartLocation, aGoalLocation);
    }
    return aStartLocation;
}
}   // namespace ns_Pathing_FindClosestReachableLocation

// @f4 0x14076acd0  shared/pathfinding/pathing/Pathfind.cpp:407
struct PathSearch;
struct PathActor;
struct PathFilter;


struct PathArray
{
    void* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct PathResult
{
    PathArray nodes;
    PathArray segments;
    Point3 start;
    Point3 end;
    bool complete;
};

void TeleportPath_ctor(PathResult* result);
void TeleportPath_dtor(PathResult* result);
float TeleportPath_ComputeLength(const PathResult* result);
bool Pathing_BuildTeleportDoorPath(PathSearch* search, PathActor* actor, const Point3* destination,
                   PathResult* result, uint32_t options, float range,
                   const PathFilter* filter, uint32_t searchFlags);

float Pathing_ComputeTeleportDoorPathLength(PathSearch* search, PathActor* actor, const Point3* destination,
                   float range, const PathFilter* filter, uint32_t searchFlags)
{
    PathResult path;
    TeleportPath_ctor(&path);
    const bool found = Pathing_BuildTeleportDoorPath(search, actor, destination, &path, 0, range,
                                     filter, searchFlags);
    const float length = found ? TeleportPath_ComputeLength(&path) : FLT_MAX;
    TeleportPath_dtor(&path);
    return length;
}

// @f4 0x14076ad80  shared/pathfinding/pathing/Pathfind.cpp:531
namespace ns_Pathing_BuildLowStraightLinePath {
class Pathing;
// A point (three floats).
struct BSPathingLocation {
    float Location_x;   // 00
    float Location_y;   // 04
    float Location_z;   // 08
};

// A recorded step (24 bytes): whether it has a start, the start and the end.
struct AD80Step {
    bool hasStart;     // 00
    void* start;       // 08
    void* end;         // 10
};

// The step list: the steps, then the two points of the request.
struct TeleportPath {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase steps;                // 10
    char unk14[0x1C];                  // 14
    BSPathingLocation Start;                    // 30
    BSPathingLocation End;                      // 3C
};

void** BSPathingLocation_GetCell(const BSPathingLocation* point);   // the shape held at a point
void* PathingCell_GetWorldSpace(void* shape);               // the shape's start
void* PathingCell_GetInteriorCell(void* shape);               // the shape's end

// src: reasoned name (records a step between two points; the real name is not known yet).
// Fails without a list or a shape at the end point; otherwise appends the shape's start and end as a step and stores
// both points.
bool Pathing_BuildLowStraightLinePath(Pathing* unused, BSPathingLocation& aOrigin, BSPathingLocation& aDestination, TeleportPath* apRetPath)
{
    if (!apRetPath || !*BSPathingLocation_GetCell(&aDestination)) {
        return false;
    }
    void* shape = *BSPathingLocation_GetCell(&aDestination);
    void* start = PathingCell_GetWorldSpace(shape);
    void* end = PathingCell_GetInteriorCell(shape);
    AD80Step space;
    space.hasStart = PathingCell_GetWorldSpace(shape) != NULL;
    space.start = start;
    space.end = end;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&apRetPath->allocator);
    const uint32_t index = apRetPath->steps.AddUninitialized(functor, apRetPath->allocator.capacity, sizeof(AD80Step));
    if (index != static_cast<uint32_t>(-1)) {
        new (&static_cast<AD80Step*>(apRetPath->allocator.data)[index]) AD80Step(space);
    }
    apRetPath->Start = aOrigin;
    apRetPath->End = aDestination;
    return true;
}
}   // namespace ns_Pathing_BuildLowStraightLinePath

// @f4 0x14076b7b0  shared/pathfinding/pathing/Pathfind.cpp:1532
namespace ns_Pathing_FindTeleportDoorsForLocation {
void* TESWorldSpace_FindTeleportDoorsForLocation(void* obj, void* a, float f, uint64_t e);
void* TESObjectCELL_FindTeleportDoorsForLocation(void* obj, void* a, float f, uint64_t e);

class Obj2 {
public:
    uint8_t pad0[0x1a];
    uint8_t type;
};

class Handler {
public:
    void* Dispatch(Obj2* obj, void* a, float f, uint64_t e);
};

void* Handler::Dispatch(Obj2* apSpace, void* arLocation, float afRadius, uint64_t arRetDoors)
{
    if (apSpace) {
        if (apSpace->type == 0x4a) {
            return TESWorldSpace_FindTeleportDoorsForLocation(apSpace, arLocation, afRadius, arRetDoors);
        }
        return TESObjectCELL_FindTeleportDoorsForLocation(apSpace, arLocation, afRadius, arRetDoors);
    }
    return 0;
}
}   // namespace ns_Pathing_FindTeleportDoorsForLocation

// @f4 0x14076b890  shared/pathfinding/pathing/Pathfind.cpp:1554
namespace ns_Pathing_GetNavMeshZForLocation {
struct Localm48;
class BSPathingCell;

struct Member8_Localm48
{
	char data[0x8];
};

struct Localm48
{
	BSPathingCell* p0;
	Member8_Localm48 k8;
	char pad10[0x30];
};

class BSPathingCell
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

void Pathing_GetPathingCell_NiPoint3_TESObjectCELL(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void BSPathingLocation_ctor_BSTSmartPointer(void*, unsigned __int64, void*);
unsigned char BSPathing_GetNavMeshZForLocation(unsigned __int64, void*, unsigned __int64);
void BSPathingLocation_dtor(void*);

unsigned char Pathing_GetNavMeshZForLocation(unsigned __int64 auiArg0, unsigned __int64 aLocation, unsigned __int64 apCell, unsigned __int64 apWorldSpace, unsigned __int64 aRetHeight)
{
	Localm48 kLocalm48;
	kLocalm48.p0 = 0;
	Pathing_GetPathingCell_NiPoint3_TESObjectCELL(auiArg0, aLocation, apCell, apWorldSpace, &kLocalm48);
	BSPathingLocation_ctor_BSTSmartPointer(&kLocalm48.k8, aLocation, &kLocalm48);
	BSPathingCell* v0 = kLocalm48.p0;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	unsigned char navMeshZForLocation = BSPathing_GetNavMeshZForLocation(auiArg0, &kLocalm48.k8, aRetHeight);
	unsigned int v1 = (unsigned char)navMeshZForLocation;
	BSPathingLocation_dtor(&kLocalm48.k8);
	return (unsigned char)v1;
}
}   // namespace ns_Pathing_GetNavMeshZForLocation

// @f4 0x14076ba00  shared/pathfinding/pathing/Pathfind.cpp:1338
namespace ns_Pathing_FindPotentialNavmeshesForLocation_BSTArray {
void FindNavmeshesForLocation_BSScrapArray(void* unk1, float unk2, void* unk3, void* unk4);
void FindNavmeshesForLocation_BSTArray(void* unk1, float unk2, void* unk3, void* unk4);
void FindNavmeshesForLocation_BSTObjectArena(void* unk1, float unk2, void* unk3, void* unk4);

// src: RTTI .?AVPathing@@; slots 3, 4 and 10 of its vtable forward their arguments to free helpers with a null last
// argument. Their real names are not known yet.
class Pathing {
public:
    virtual void Pathing_FindPotentialNavmeshesForLocation_BSTObjectArena(void* unk1, float unk2, void* unk3);  // vtable slot 3
    virtual void Pathing_FindPotentialNavmeshesForLocation_BSTArray(void* unk1, float unk2, void* unk3);  // vtable slot 4
    virtual void Pathing_FindPotentialNavmeshesForLocation_BSScrapArray(void* unk1, float unk2, void* unk3);  // vtable slot 10
};

// Forwards to the slot 4 helper.
void Pathing::Pathing_FindPotentialNavmeshesForLocation_BSTArray(void* aLocation, float afRadius, void* arRetNavMeshes)
{
    FindNavmeshesForLocation_BSTArray(aLocation, afRadius, arRetNavMeshes, NULL);
}
}   // namespace ns_Pathing_FindPotentialNavmeshesForLocation_BSTArray

// @f4 0x14076ba20  shared/pathfinding/pathing/Pathfind.cpp:1348
namespace ns_Pathing_FindPotentialNavmeshesForLocation_BSScrapArray {
void FindNavmeshesForLocation_BSScrapArray(void* unk1, float unk2, void* unk3, void* unk4);
void FindNavmeshesForLocation_BSTArray(void* unk1, float unk2, void* unk3, void* unk4);
void FindNavmeshesForLocation_BSTObjectArena(void* unk1, float unk2, void* unk3, void* unk4);

// src: RTTI .?AVPathing@@; slots 3, 4 and 10 of its vtable forward their arguments to free helpers with a null last
// argument. Their real names are not known yet.
class Pathing {
public:
    virtual void Pathing_FindPotentialNavmeshesForLocation_BSTObjectArena(void* unk1, float unk2, void* unk3);  // vtable slot 3
    virtual void Pathing_FindPotentialNavmeshesForLocation_BSTArray(void* unk1, float unk2, void* unk3);  // vtable slot 4
    virtual void Pathing_FindPotentialNavmeshesForLocation_BSScrapArray(void* unk1, float unk2, void* unk3);  // vtable slot 10
};

// Forwards to the slot 10 helper.
void Pathing::Pathing_FindPotentialNavmeshesForLocation_BSScrapArray(void* aLocation, float afRadius, void* arRetNavMeshes)
{
    FindNavmeshesForLocation_BSScrapArray(aLocation, afRadius, arRetNavMeshes, NULL);
}
}   // namespace ns_Pathing_FindPotentialNavmeshesForLocation_BSScrapArray

// @f4 0x14076ba40  shared/pathfinding/pathing/Pathfind.cpp:1358
namespace ns_Pathing_FindPotentialNavmeshesForLocation_BSTObjectArena {
void FindNavmeshesForLocation_BSScrapArray(void* unk1, float unk2, void* unk3, void* unk4);
void FindNavmeshesForLocation_BSTArray(void* unk1, float unk2, void* unk3, void* unk4);
void FindNavmeshesForLocation_BSTObjectArena(void* unk1, float unk2, void* unk3, void* unk4);

// src: RTTI .?AVPathing@@; slots 3, 4 and 10 of its vtable forward their arguments to free helpers with a null last
// argument. Their real names are not known yet.
class Pathing {
public:
    virtual void Pathing_FindPotentialNavmeshesForLocation_BSTObjectArena(void* unk1, float unk2, void* unk3);  // vtable slot 3
    virtual void Pathing_FindPotentialNavmeshesForLocation_BSTArray(void* unk1, float unk2, void* unk3);  // vtable slot 4
    virtual void Pathing_FindPotentialNavmeshesForLocation_BSScrapArray(void* unk1, float unk2, void* unk3);  // vtable slot 10
};

// Forwards to the slot 3 helper.
void Pathing::Pathing_FindPotentialNavmeshesForLocation_BSTObjectArena(void* aLocation, float afRadius, void* arRetNavMeshes)
{
    FindNavmeshesForLocation_BSTObjectArena(aLocation, afRadius, arRetNavMeshes, NULL);
}
}   // namespace ns_Pathing_FindPotentialNavmeshesForLocation_BSTObjectArena

// @f4 0x14076ba60  shared/pathfinding/pathing/Pathfind.cpp:1368
namespace ns_Pathing_FindConnectedNavmeshesForLocation_BSTArray_BSTSmartPointer {
extern float real_ff7fffff;
extern float real_7f7fffff;

struct BSPathingLocation
{
    float x;
    float y;
    float z;
    uint32_t unk0C;
    BSNavmeshInfo* pNavMesh;
};

bool BSPathingLocation_ResolveNavMeshInfo(BSPathingLocation* location);
void ForEachConnectedNavmeshWithinRadiusRecursive_BSTArray(void* navMesh, const NiPoint3* min, const NiPoint3* max, const uint64_t* filter);

class Pathing
{
public:
    void Pathing_FindConnectedNavmeshesForLocation_BSTArray_BSTSmartPointer(BSPathingLocation& location, float radius, uint64_t filter);
};

void Pathing::Pathing_FindConnectedNavmeshesForLocation_BSTArray_BSTSmartPointer(BSPathingLocation& location, float afRadius, uint64_t arRetNavMeshes)
{
    uint64_t search = arRetNavMeshes;
    NiPoint3 max;
    NiPoint3 min;
    min.x = location.x - afRadius;
    min.y = location.y - afRadius;
    min.z = real_ff7fffff;
    max.x = location.x + afRadius;
    max.y = location.y + afRadius;
    max.z = real_7f7fffff;
    if (BSPathingLocation_ResolveNavMeshInfo(&location))
        ForEachConnectedNavmeshWithinRadiusRecursive_BSTArray(location.pNavMesh, &min, &max, &search);
}
}   // namespace ns_Pathing_FindConnectedNavmeshesForLocation_BSTArray_BSTSmartPointer

// @f4 0x14076baf0  shared/pathfinding/pathing/Pathfind.cpp:1380
namespace ns_Pathing_FindConnectedNavmeshesForLocation_BSTObjectArena {
class Pathing;
// Pathing_FindConnectedNavmeshesForLocation_BSTObjectArena: visits what lies within a square around an area's point: builds the box from the point less and plus
// the radius in x and y (the height bounds are the fixed values in real_ff7fffff and real_7f7fffff) and, when
// BSPathingLocation_ResolveNavMeshInfo accepts the area, hands the box and a visitor made from the given context to ForEachConnectedNavmeshWithinRadiusRecursive_BSTObjectArena with the
// area's cells. The first argument is not used. The area, its cells and the visitor are private stand-ins in own words.

struct Visitor
{
    void* context;
};

extern float real_ff7fffff;   // the lowest height of the box
extern float real_7f7fffff;   // the highest height of the box

bool BSPathingLocation_ResolveNavMeshInfo(Area* area);
void ForEachConnectedNavmeshWithinRadiusRecursive_BSTObjectArena(CellSet* cells, const Point3& lower, const Point3& upper, Visitor& visitor);

void Pathing_FindConnectedNavmeshesForLocation_BSTObjectArena(const Pathing* owner, Area* area, float afRadius, void* arRetNavMeshes)
{
    Visitor visitor = { arRetNavMeshes };
    Point3 lower = { area->x - afRadius, area->y - afRadius, real_ff7fffff };
    Point3 upper = { area->x + afRadius, area->y + afRadius, real_7f7fffff };
    if (BSPathingLocation_ResolveNavMeshInfo(area))
        ForEachConnectedNavmeshWithinRadiusRecursive_BSTObjectArena(area->cells, lower, upper, visitor);
}
}   // namespace ns_Pathing_FindConnectedNavmeshesForLocation_BSTObjectArena

// @f4 0x14076bb80  shared/pathfinding/pathing/Pathfind.cpp:1392
namespace ns_Pathing_FindConnectedNavmeshesForLocation_BSTArray_BSNavmeshInfo {
class Pathing;
// Pathing_FindConnectedNavmeshesForLocation_BSTArray_BSNavmeshInfo: visits what lies within a square around an area's point: builds the box from the point less and plus
// the radius in x and y (the height bounds are the fixed values in real_ff7fffff and real_7f7fffff) and, when
// BSPathingLocation_ResolveNavMeshInfo accepts the area, hands the box and a visitor made from the given context to ForEachConnectedNavmeshWithinRadiusRecursive_FetchConnectedNavmeshinfoFunctor with the
// area's cells. The first argument is not used. The area, its cells and the visitor are private stand-ins in own words.

struct Visitor
{
    void* context;
};

extern float real_ff7fffff;   // the lowest height of the box
extern float real_7f7fffff;   // the highest height of the box

bool BSPathingLocation_ResolveNavMeshInfo(Area* area);
void ForEachConnectedNavmeshWithinRadiusRecursive_FetchConnectedNavmeshinfoFunctor(CellSet* cells, const Point3& lower, const Point3& upper, Visitor& visitor);

void Pathing_FindConnectedNavmeshesForLocation_BSTArray_BSNavmeshInfo(const Pathing* owner, Area* area, float afRadius, void* arRetNavMeshes)
{
    Visitor visitor = { arRetNavMeshes };
    Point3 lower = { area->x - afRadius, area->y - afRadius, real_ff7fffff };
    Point3 upper = { area->x + afRadius, area->y + afRadius, real_7f7fffff };
    if (BSPathingLocation_ResolveNavMeshInfo(area))
        ForEachConnectedNavmeshWithinRadiusRecursive_FetchConnectedNavmeshinfoFunctor(area->cells, lower, upper, visitor);
}
}   // namespace ns_Pathing_FindConnectedNavmeshesForLocation_BSTArray_BSNavmeshInfo

// @f4 0x14076bc10  shared/pathfinding/pathing/Pathfind.cpp:1404
namespace ns_Pathing_FindConnectedNavmeshesForLocation_BSScrapArray {
class Pathing;
// Pathing_FindConnectedNavmeshesForLocation_BSScrapArray: visits what lies within a square around an area's point: builds the box from the point less and plus
// the radius in x and y (the height bounds are the fixed values in real_ff7fffff and real_7f7fffff) and, when
// BSPathingLocation_ResolveNavMeshInfo accepts the area, hands the box and a visitor made from the given context to ForEachConnectedNavmeshWithinRadiusRecursive_BSScrapArrayAllocator with the
// area's cells. The first argument is not used. The area, its cells and the visitor are private stand-ins in own words.

struct Visitor
{
    void* context;
};

extern float real_ff7fffff;   // the lowest height of the box
extern float real_7f7fffff;   // the highest height of the box

bool BSPathingLocation_ResolveNavMeshInfo(Area* area);
void ForEachConnectedNavmeshWithinRadiusRecursive_BSScrapArrayAllocator(CellSet* cells, const Point3& lower, const Point3& upper, Visitor& visitor);

void Pathing_FindConnectedNavmeshesForLocation_BSScrapArray(const Pathing* owner, Area* area, float afRadius, void* arRetNavMeshes)
{
    Visitor visitor = { arRetNavMeshes };
    Point3 lower = { area->x - afRadius, area->y - afRadius, real_ff7fffff };
    Point3 upper = { area->x + afRadius, area->y + afRadius, real_7f7fffff };
    if (BSPathingLocation_ResolveNavMeshInfo(area))
        ForEachConnectedNavmeshWithinRadiusRecursive_BSScrapArrayAllocator(area->cells, lower, upper, visitor);
}
}   // namespace ns_Pathing_FindConnectedNavmeshesForLocation_BSScrapArray

// @f4 0x14076bca0  shared/pathfinding/pathing/Pathfind.cpp:2453
namespace ns_Pathing_GetWaterHeight {
typedef uint64_t vfunc_t(...);

class NiPoint3;
class PathingCell;
class TESObjectCELL;
class TESWorldSpace;
float Pathing_GetWaterHeight(uint8_t *self,uint8_t *a1);
class PathingCell {
public:
    TESWorldSpace * GetWorldSpace() const;
    TESObjectCELL * GetInteriorCell() const;
};
class TESWorldSpace {
public:
    bool GetWaterHeight(NiPoint3 const &, float &);
};

bool TESObjectCELL_GetWaterHeight(uint8_t *, uint8_t *, float *, uint8_t *);

int PathingCell_GetClassType();

uint8_t * BSPathingLocation_GetCell(uint8_t *);

float Pathing_GetWaterHeight(uint8_t *self,uint8_t *arLocation)
{
    uint8_t *v1;
    uint8_t *this_00;
    float v2;
    int v3;
    int classType;
    uint8_t *cell;
    uint8_t *this_01;
    uint8_t *this_02;
    float fret;

    fret = -3.402823466e+38f;
    cell = BSPathingLocation_GetCell(arLocation);
    this_00 = *(uint8_t **)cell;
    if (this_00 != (uint8_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(this_00 + 8));
        if (this_00 > 0) {
            v3 = (*(int (**)(uint8_t *))(*(int64_t *)this_00 + 8))(this_00);
            classType = PathingCell_GetClassType();
            if (v3 == classType) {
                this_01 = ((uint8_t *)(((PathingCell *)(this_00))->GetWorldSpace()));
                if (this_01 != (uint8_t *)0x0) {
                    ((TESWorldSpace *)(this_01))->GetWaterHeight(*(NiPoint3 const *)(arLocation), *(float *)(&fret));
                }
                else {
                    this_02 = ((uint8_t *)(((PathingCell *)(this_00))->GetInteriorCell()));
                    if (this_02 != (uint8_t *)0x0) {
                        TESObjectCELL_GetWaterHeight(this_02,arLocation,&fret, (uint8_t *)0x0);
                    }
                }
            }
        }
    }
    v2 = fret;
    if (this_00 != (uint8_t *)0x0) {
        v1 = this_00 + 8;
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)this_00))(this_00,1);
        }
    }
    return v2;
}
}   // namespace ns_Pathing_GetWaterHeight

// @f4 0x14076bd70  shared/pathfinding/pathing/Pathfind.cpp:1413
namespace ns_Pathing_FindConnectedNavmeshes_BSTArray_BSTSmartPointer {
class BSNavmeshInfo;
class Pathing;
void ForEachConnectedNavmesh_BSTArray(void* arg0, void* arg1, void* arg2);

void Pathing_FindConnectedNavmeshes_BSTArray_BSTSmartPointer(const Pathing* self, void* apNavmesh, void* arRetNavMeshes)
{
    void* functor = arRetNavMeshes;
    ForEachConnectedNavmesh_BSTArray(apNavmesh, &functor, arRetNavMeshes);
}
}   // namespace ns_Pathing_FindConnectedNavmeshes_BSTArray_BSTSmartPointer

// @f4 0x14076bda0  shared/pathfinding/pathing/Pathfind.cpp:1422
namespace ns_Pathing_FindConnectedNavmeshes_BSScrapArray_BSTSmartPointer {
class BSNavmeshInfo;
class Pathing;
void ForEachConnectedNavmesh_BSScrapArray(void* arg0, void* arg1, void* arg2);

void Pathing_FindConnectedNavmeshes_BSScrapArray_BSTSmartPointer(const Pathing* self, void* apNavmesh, void* arRetNavMeshes)
{
    void* functor = arRetNavMeshes;
    ForEachConnectedNavmesh_BSScrapArray(apNavmesh, &functor, arRetNavMeshes);
}
}   // namespace ns_Pathing_FindConnectedNavmeshes_BSScrapArray_BSTSmartPointer

// @f4 0x14076bdd0  shared/pathfinding/pathing/Pathfind.cpp:1431
namespace ns_Pathing_FindConnectedNavmeshes_BSTObjectArena {
class BSNavmeshInfo;
class Pathing;
void ForEachConnectedNavmesh_BSTObjectArena(void* arg0, void* arg1, void* arg2);

void Pathing_FindConnectedNavmeshes_BSTObjectArena(const Pathing* self, void* apNavmesh, void* arRetNavMeshes)
{
    void* functor = arRetNavMeshes;
    ForEachConnectedNavmesh_BSTObjectArena(apNavmesh, &functor, arRetNavMeshes);
}
}   // namespace ns_Pathing_FindConnectedNavmeshes_BSTObjectArena

// @f4 0x14076be00  shared/pathfinding/pathing/Pathfind.cpp:1441
namespace ns_Pathing_FindConnectedNavmeshes_BSTArray {
class BSNavmeshInfo;
class Pathing;
void ForEachConnectedNavmesh_FetchConnectedNavmeshinfoFunctor(void* arg0, void* arg1, void* arg2);

void Pathing_FindConnectedNavmeshes_BSTArray(const Pathing* self, void* apNavmesh, void* arRetNavMeshes)
{
    void* functor = arRetNavMeshes;
    ForEachConnectedNavmesh_FetchConnectedNavmeshinfoFunctor(apNavmesh, &functor, arRetNavMeshes);
}
}   // namespace ns_Pathing_FindConnectedNavmeshes_BSTArray

// @f4 0x14076be30  shared/pathfinding/pathing/Pathfind.cpp:1451
namespace ns_Pathing_FindConnectedNavmeshes_BSScrapArray {
class BSNavmeshInfo;
class Pathing;
void ForEachConnectedNavmesh_BSScrapArrayAllocator(void* arg0, void* arg1, void* arg2);

void Pathing_FindConnectedNavmeshes_BSScrapArray(const Pathing* self, void* apNavmesh, void* arRetNavMeshes)
{
    void* functor = arRetNavMeshes;
    ForEachConnectedNavmesh_BSScrapArrayAllocator(apNavmesh, &functor, arRetNavMeshes);
}
}   // namespace ns_Pathing_FindConnectedNavmeshes_BSScrapArray

// @f4 0x14076be60  shared/pathfinding/pathing/Pathfind.cpp:1461
namespace ns_Pathing_CheckLocationsConnected {
extern "C" bool BSPathingLocation_ResolveNavMeshInfo(void* object);
extern "C" bool Pathing_CheckNavmeshesConnected(void* owner, void* first, void* second);

// The state object whose first field at +0x10 is used.
// src: reasoned name
struct Tracked {
    char pad0[0x10];
    void* value;  // +0x10
};

// Combines the two tracked values when both are usable.
// src: reasoned name
bool CombineValues(void* owner, Tracked* arLocation1, Tracked* arLocation2)
{
    if (!BSPathingLocation_ResolveNavMeshInfo(arLocation1) || !BSPathingLocation_ResolveNavMeshInfo(arLocation2))
        return false;
    return Pathing_CheckNavmeshesConnected(owner, arLocation1->value, arLocation2->value);
}
}   // namespace ns_Pathing_CheckLocationsConnected

// @f4 0x14076bed0  shared/pathfinding/pathing/Pathfind.cpp:1508
namespace ns_Pathing_CheckNavmeshesConnected {
class Pathing;

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern "C" const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// Navmesh link counts  // src: PDB 1.10.155
struct BSNavmeshInfo
{
    char pad0[0x30];
    uint16_t adjacentDynamicMeshCount;  // AdjacentDynamicMeshesA.iSize  // src: PDB 1.10.155
    char pad32[8];
    uint16_t adjacentMeshCount;  // src: PDB 1.10.155
};

// BSTArray<const BSNavmeshInfo*, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct VisitedNavmeshArray
{
    BSScrapArrayAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x18
};

extern "C" {
// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* apBase);
// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
void BSTArrayBase_InitialReserve(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);
// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_dtor(BSTArrayBase* apBase);
// BSScrapArrayAllocator::Deallocate  // src: PDB 1.10.155
void BSScrapArrayAllocator_Deallocate(VisitedNavmeshArray* apArray);
// anonymous namespace::CheckNavmeshesConnectedRecursive  // src: PDB 1.10.155
bool CheckNavmeshesConnectedRecursive(const BSNavmeshInfo* apNavmesh1, const BSNavmeshInfo* apNavmesh2, VisitedNavmeshArray* apVisited);
}

// Pathing::CheckNavmeshesConnected  // src: PDB 1.10.155
bool Pathing_CheckNavmeshesConnected(const Pathing* aThis, const BSNavmeshInfo* apNavmesh1, const BSNavmeshInfo* apNavmesh2)
{
    if (apNavmesh1 == apNavmesh2)
        return true;

    unsigned short n1 = apNavmesh1->adjacentMeshCount + apNavmesh1->adjacentDynamicMeshCount;
    unsigned short n2 = apNavmesh2->adjacentMeshCount + apNavmesh2->adjacentDynamicMeshCount;
    if (n1 == 0 || n2 == 0)
        return false;

    VisitedNavmeshArray visitedNavmeshArray;
    visitedNavmeshArray.allocator.pScrapHeap = nullptr;
    visitedNavmeshArray.allocator.pBuffer = nullptr;
    visitedNavmeshArray.allocator.uiAllocSize = 0;
    BSTArrayBase_ctor(&visitedNavmeshArray.base);

    ScrapAllocatorFunctor functor;
    functor.__vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.pAllocator = &visitedNavmeshArray.allocator;
    BSTArrayBase_InitialReserve(&visitedNavmeshArray.base, &functor, 0x20u, 8u);

    bool connected = CheckNavmeshesConnectedRecursive(apNavmesh1, apNavmesh2, &visitedNavmeshArray);

    if (visitedNavmeshArray.allocator.pBuffer != nullptr)
    {
        BSScrapArrayAllocator_Deallocate(&visitedNavmeshArray);
        visitedNavmeshArray.base.size = 0;
    }
    BSTArrayBase_dtor(&visitedNavmeshArray.base);
    return connected;
}
}   // namespace ns_Pathing_CheckNavmeshesConnected

// @f4 0x14076bfc0  shared/pathfinding/pathing/Pathfind.cpp:1875
extern float CELL_WIDTH_FLOAT;

float Pathing_GetExteriorCellWidth()
{
    return CELL_WIDTH_FLOAT;
}

// @f4 0x14076c070  shared/pathfinding/pathing/Pathfind.cpp:1974
namespace ns_Pathing_GetPathingCell_TESObjectREFR {
// Pathing_GetPathingCell_TESObjectREFR: 186 bytes.
// Real name (PC_PDB_2019): Pathing::GetPathingCell
// Declaration: bool Pathing::GetPathingCell(TESObjectREFR const* apRef, BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount>& aspRetCell)
// Decorated: ?GetPathingCell@Pathing@@QEAA_NPEBVTESObjectREFR@@AEAV?$BSTSmartPointer@VBSPathingCell@@UBSTSmartPointerIntrusiveRefCount@@@@@Z
// Locals: newCellInfo
// Original source file: Shared/Pathfinding/Pathing/Pathfind.cpp
// Tag it: // src: PC_PDB_2019 0x14076c070   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x14076c070` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// src: PC_PDB_2019 0x14076c070 (names, layouts and the callee names below)
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

class TESWorldSpace
{
public:
    static int GetKeyForWorldCoord(const NiPoint3& arPos) throw();

    char pad0[0x14];
    uint32_t formID;
};

class TESObjectCELL
{
public:
    char pad0[0x14];
    uint32_t formID;
};

class TESObjectREFR
{
public:
    TESWorldSpace* GetWorldspace() throw();

    char pad0[0xb8];
    TESObjectCELL* parentCell;
    char pad1[0xd0 - 0xc0];
    NiPoint3 kPosition;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pObject;
};

struct PathingCellInfo
{
    PathingCellInfo() : uiWorldSpaceID(0), iCellKey(0) {}

    uint32_t uiWorldSpaceID;
    int iCellKey;
};

class Pathing
{
public:
    bool GetPathingCell(const PathingCellInfo& arInfo, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) throw();
    bool GetPathingCell(const TESObjectREFR* apRef, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) throw();
};

bool Pathing::GetPathingCell(const TESObjectREFR* apRef, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell)
{
    MemoryContextScope kScope(0x47);
    PathingCellInfo newCellInfo;
    uint32_t uiWorldSpaceID = 0;
    if (const_cast<TESObjectREFR*>(apRef)->GetWorldspace())
        uiWorldSpaceID = const_cast<TESObjectREFR*>(apRef)->GetWorldspace()->formID;
    newCellInfo.uiWorldSpaceID = uiWorldSpaceID;
    bool bResult = false;
    if (uiWorldSpaceID) {
        newCellInfo.iCellKey = TESWorldSpace::GetKeyForWorldCoord(apRef->kPosition);
        bResult = GetPathingCell(newCellInfo, aspRetCell);
    } else if (apRef->parentCell) {
        newCellInfo.iCellKey = apRef->parentCell->formID;
        bResult = GetPathingCell(newCellInfo, aspRetCell);
    }
    return bResult;
}
}   // namespace ns_Pathing_GetPathingCell_TESObjectREFR

// @f4 0x14076c130  shared/pathfinding/pathing/Pathfind.cpp:2008
namespace ns_Pathing_GetPathingCell_TESObjectCELL {
// src: PC_PDB_2019 0x14076c130 (Pathing::GetPathingCell, Shared/Pathfinding/Pathing/Pathfind.cpp)

extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
	MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
	~MemoryContextScope() { etMemContextS = saved; }
	uint32_t saved;
};

class TESWorldSpace
{
public:
	uint8_t pad00[0x14];
	uint32_t iFormID;   // 14
};

class TESObjectCELL
{
public:
	enum
	{
		CF_INTERIOR = 1,
	};

	bool IsInterior() const { return (sCellFlags & CF_INTERIOR) != 0; }
	TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }
	uint32_t GetWorldSpaceID() const
	{
		uint32_t iID = 0;
		if (GetWorldSpace())
			iID = GetWorldSpace()->iFormID;
		return iID;
	}
	void GetDataXandY(int& aiX, int& aiY) const throw();

	uint8_t pad00[0x14];
	uint32_t iFormID;              // 14
	uint8_t pad18[0x40 - 0x18];
	uint16_t sCellFlags;           // 40
	uint8_t pad42[0xC8 - 0x42];
	TESWorldSpace* pWorldSpace;    // C8
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
	T* pPtr;
};

// The key of a loaded pathing cell: the worldspace (0 for interiors) and either the packed grid coordinates or the
// interior cell's form ID.
struct PathingCellInfo
{
	uint32_t iWorldSpaceID;
	uint32_t iCellKey;
};

class Pathing
{
public:
	bool GetPathingCell(const PathingCellInfo& arInfo, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) throw();
	bool GetPathingCell(TESObjectCELL* apCell, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);
};

bool Pathing::GetPathingCell(TESObjectCELL* apCell, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell)
{
	MemoryContextScope kScope(0x47);
	if (apCell)
	{
		PathingCellInfo newCellInfo = { 0, 0 };
		newCellInfo.iWorldSpaceID = apCell->GetWorldSpaceID();
		if (newCellInfo.iWorldSpaceID)
		{
			int icellx;
			int icelly;
			apCell->GetDataXandY(icellx, icelly);
			newCellInfo.iCellKey = ((int16_t)icellx << 16) | (uint16_t)icelly;
		}
		else
		{
			newCellInfo.iCellKey = apCell->iFormID;
		}
		return GetPathingCell(newCellInfo, aspRetCell);
	}
	return false;
}
}   // namespace ns_Pathing_GetPathingCell_TESObjectCELL

// @f4 0x14076c220  shared/pathfinding/pathing/Pathfind.cpp:2036
namespace ns_Pathing_GetPathingCell_NiPoint3_TESWorldSpace {
struct Local18;
struct TESWorldSpace;

struct Local18
{
	unsigned int u0;
	unsigned int u4;
};

struct TESWorldSpace
{
	char pad00[0x14];
	unsigned int iFormID;
};

extern __declspec(thread) unsigned int etMemContextS;
unsigned int TESWorldSpace_GetKeyForWorldCoord(unsigned __int64);
void Pathing_GetPathingCell_PathingCellInfo(unsigned __int64, void*, unsigned __int64);

void Pathing_GetPathingCell_NiPoint3_TESWorldSpace(unsigned __int64 auiArg0, unsigned __int64 arLocation, TESWorldSpace* apArg2, unsigned __int64 aspRetCell)
{
	Local18 kLocal18;
	kLocal18.u4 = 0;
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x47;
	kLocal18.u0 = apArg2->iFormID;
	unsigned int keyForWorldCoord = TESWorldSpace_GetKeyForWorldCoord(arLocation);
	kLocal18.u4 = (unsigned int)keyForWorldCoord;
	Pathing_GetPathingCell_PathingCellInfo(auiArg0, &kLocal18, aspRetCell);
	etMemContextS = v0;
}
}   // namespace ns_Pathing_GetPathingCell_NiPoint3_TESWorldSpace

// @f4 0x14076c2b0  shared/pathfinding/pathing/Pathfind.cpp:2054
namespace ns_Pathing_GetPathingCell_TESObjectCELL_TESWorldSpace {
// addr: 0x14076c2b0
// src: reasoned; PC_PDB_2019 0x14076c2b0 (Pathing::GetPathingCell)

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context


struct BSTSmartPointerIntrusiveRefCount;
template <class T, class P> class BSTSmartPointer { public: T* pPtr; };

struct PathingCellInfo
{
    uint32_t worldID;
    int cellKey;
};

class TESForm
{
public:
    virtual void v0();
    char pad08[0xc];
    uint32_t formID;            // 0x14
};

class TESWorldSpace : public TESForm
{
public:
    static int TESWorldSpace_GetKeyForWorldCoord(const NiPoint3& arLocation) throw();
};

class TESObjectCELL : public TESForm
{
public:
    void TESObjectCELL_GetDataXandY(int& x, int& y) const throw();

    char pad18[0x28];
    uint16_t sCellFlags;        // 0x40
    char pad42[0x86];
    TESWorldSpace* pWorldSpace; // 0xc8
};

class Pathing
{
public:
    bool Pathing_GetPathingCell_NiPoint3_TESObjectCELL(const NiPoint3& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) throw();
    bool Pathing_GetPathingCell_PathingCellInfo(const PathingCellInfo& info, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) throw();
};

struct Scope
{
    uint32_t saved;
    Scope(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~Scope() throw() { etMemContextS = saved; }
};

// Pathing::GetPathingCell(arLocation, apCell, apWorldSpace, aspRetCell)
bool Pathing::Pathing_GetPathingCell_NiPoint3_TESObjectCELL(const NiPoint3& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell)
{
    Scope scope(0x47);
    PathingCellInfo newCellInfo = {0};
    bool valid = true;
    uint32_t worldID = newCellInfo.worldID;
    if (apWorldSpace)
        worldID = apWorldSpace->formID;
    if (worldID)
    {
        newCellInfo.worldID = worldID;
        newCellInfo.cellKey = TESWorldSpace::TESWorldSpace_GetKeyForWorldCoord(arLocation);
    }
    else
    {
        valid = apCell != 0;
        if (valid)
        {
            if (!(apCell->sCellFlags & 1) && apCell->pWorldSpace)
            {
                int icellx, icelly;
                newCellInfo.worldID = apCell->pWorldSpace->formID;
                apCell->TESObjectCELL_GetDataXandY(icellx, icelly);
                newCellInfo.cellKey = ((int)(short)icellx << 16) | (uint16_t)icelly;
            }
            else
                newCellInfo.cellKey = apCell->formID;
        }
    }
    return valid && Pathing_GetPathingCell_PathingCellInfo(newCellInfo, aspRetCell);
}
}   // namespace ns_Pathing_GetPathingCell_TESObjectCELL_TESWorldSpace

// @f4 0x14076c780  shared/pathfinding/pathing/Pathfind.cpp:2215
namespace ns_Pathing_MakePathingSpace {
class Pathing;
// A game form, as far as this lookup needs it.
struct Form {
    void* vtable;
    void* sourceFile;
    uint32_t flags;
    uint32_t id;
    uint16_t loadState;
    uint8_t type;
};

// An object with an intrusive reference count and a virtual release.
struct PathingSpace {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Release(uint32_t freeMemory);

    uint32_t uiRefCount;
};

// A counted pointer that releases what it used to hold when it is reassigned.
struct RefCountedPtr {
    PathingSpace* object;
};

Form* TESForm_GetFormByNumericID(uint32_t formId);
void MemoryManager_UpdateInitState(void* lock, int* state);
void* MemoryManager_Allocate(void* lock, uint32_t size, uint32_t flags, uint32_t extra);
PathingSpace* PathingSpace_ctor(void* owner, void* first, void* second);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Looks the form up, splits it into the two roles by type and stores the result.
void Pathing_MakePathingSpace(Pathing* unused, uint32_t aiSpaceID, RefCountedPtr* aspRetSpace)
{
    Form* secondary = 0;
    Form* primary = 0;
    Form* form = TESForm_GetFormByNumericID(aiSpaceID);
    if (form->type == 0x3f)
        primary = form;
    else
        secondary = form;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* owner = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    PathingSpace* created = owner ? PathingSpace_ctor(owner, secondary, primary) : 0;

    PathingSpace* previous = aspRetSpace->object;
    if (created != previous)
    {
        if (created)
            _InterlockedIncrement(&created->uiRefCount);
        aspRetSpace->object = created;
        if (previous && _InterlockedDecrement(&previous->uiRefCount) == 0)
            previous->Release(1);
    }
}
}   // namespace ns_Pathing_MakePathingSpace

// @f4 0x14076c840  shared/pathfinding/pathing/Pathfind.cpp:1916
namespace ns_Pathing_GetCell {
extern void* PathingCell_GetCell(void* reference);

// src: REASONED resolves the referenced form when present.
void* ResolveOptionalFormReferenceAt0(const void*, void* const* aspCell) {
    if (aspCell[0]) {
        return PathingCell_GetCell(aspCell[0]);
    }
    return nullptr;
}
}   // namespace ns_Pathing_GetCell

// @f4 0x14076c860  shared/pathfinding/pathing/Pathfind.cpp:1926
namespace ns_Pathing_GetWorldSpace {
extern void* PathingCell_GetWorldSpace(void* reference);

// src: REASONED resolves the referenced form when present.
void* ResolveOptionalTaggedFormReferenceAt0(const void*, void* const* aspCell) {
    if (aspCell[0]) {
        return PathingCell_GetWorldSpace(aspCell[0]);
    }
    return nullptr;
}
}   // namespace ns_Pathing_GetWorldSpace

// @f4 0x14076c880  shared/pathfinding/pathing/Pathfind.cpp:2245
namespace ns_Pathing_MakePathingDoor_TESObjectREFR {
class Pathing;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

CreatedObject* PathingDoor_ctor(void* memory, uint32_t id);


// Creates a 0x78-byte object for source's id; null when out of memory.
CreatedObject* Pathing_MakePathingDoor_TESObjectREFR(Pathing* unused, TESObjectREFR* apDoor) {
    void* memory = GetMemoryManager().Allocate(0x78, 0, false);
    if (memory) {
        return PathingDoor_ctor(memory, apDoor->iFormID);
    }
    return 0;
}
}   // namespace ns_Pathing_MakePathingDoor_TESObjectREFR

// @f4 0x14076c8e0  shared/pathfinding/pathing/Pathfind.cpp:2255
namespace ns_Pathing_MakePathingDoor_uint {
class Pathing;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void PathingDoor_ctor(void* self, uint32_t flags);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

extern "C" void Pathing_MakePathingDoor_uint(Pathing* self, uint32_t aiDoorID)
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* p = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x78, 0, 0);
    if (p != nullptr) {
        PathingDoor_ctor(p, aiDoorID);
    }
}
}   // namespace ns_Pathing_MakePathingDoor_uint

// @f4 0x14076c940  shared/pathfinding/pathing/Pathfind.cpp:2265
struct Form;

Form* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form up by id on behalf of its owner.
Form* Pathing_GetFormByNumericID(void* owner, uint32_t formID)
{
    return TESForm_GetFormByNumericID(formID);
}

// @f4 0x14076c950  shared/pathfinding/pathing/Pathfind.cpp:2302
namespace ns_Pathing_GetPathingDoorFromCollision {

class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    long refCount;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};


template <class Event> class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    uint8_t notifying;
};

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { protected: virtual ~IAnimationGraphManagerHolder(); };

class NiPoint3A {
    __m128 value;
public:
    const NiPoint3A& operator=(const NiPoint3A& rhs) {
        value = rhs.value;
        return *this;
    }
};

class TESBoundObject : public TESForm {};
class TESObjectDOOR : public TESBoundObject {
public:
    enum { kFormType = 0x20 };
};

template <class T> T* FormCast(TESForm* form)
{
    return form && form->formType == T::kFormType ? static_cast<T*>(form) : 0;
}
class TESObjectCELL;
class NiAVObject;
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};

// The base offsets are present in RTTI. The reference constructor at
// 0x1403eb590 initializes the event source before pParentCell and data.
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* object);
    TESBoundObject* GetObjectReference() const { return data.objectReference; }
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

struct BSIntrusiveRefCounted {
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* p) { _InterlockedIncrement(&p->refCount); }
    template <class T> static void Release(T* p) {
        if (_InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pPtr;
public:
    BSTSmartPointer& operator=(T* next) {
        T* previous = pPtr;
        if (next != previous) {
            if (next)
                Policy::Acquire(next);
            pPtr = next;
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }
};

class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor();
};
class PathingDoor : public BSPathingDoor {};
class Pathing {
public:
    PathingDoor* MakePathingDoor(TESObjectREFR* reference);
    virtual bool GetPathingDoorFromCollision(NiAVObject* object, BSTSmartPointer<BSPathingDoor>& door);
};

// src: PC_PDB_2019 0x14076c950
bool Pathing::GetPathingDoorFromCollision(NiAVObject* apAvObj, BSTSmartPointer<BSPathingDoor>& arRetDoor)
{
    bool found = false;
    TESObjectREFR* reference = TESObjectREFR::FindReferenceFor3D(apAvObj);
    TESBoundObject* base = reference ? reference->GetObjectReference() : 0;
    if (FormCast<TESObjectDOOR>(base)) {
        arRetDoor = MakePathingDoor(reference);
        found = true;
    }
    return found;
}
}   // namespace ns_Pathing_GetPathingDoorFromCollision

// @f4 0x14076ca50  shared/pathfinding/pathing/Pathfind.cpp:2343
// The search object built on the stack.  src: RTTI (NavMeshSearchFitSphere)
struct NavMeshSearchFitSphere {
    uint8_t m_auData[0x1b0];
};

// Constructs the search object.  src: traced callee
extern "C" void NavMeshSearchFitSphere_ctor(NavMeshSearchFitSphere* pSelf);
// Runs the search with the caller's parameters.  src: traced callee
extern "C" bool NavMeshSearchFitSphere_FindClosestLocationForSphere(NavMeshSearchFitSphere* pSelf, void* pArg,
                              float f3, float f4, uint64_t ui5, uint64_t ui6,
                              uint8_t uc7, uint8_t uc8);
// Destroys the search object.  src: traced callee
extern "C" void NavMeshSearchFitSphere_dtor(NavMeshSearchFitSphere* pSelf);

// Builds the search object, runs it and destroys it.
// src: RTTI (NavMeshSearchFitSphere)
bool Pathing_FindClosestLocationForSphere(void* self, void* pArg, float f3, float f4, uint64_t ui5,
                   uint64_t ui6, uint8_t uc7, uint8_t uc8)
{
    NavMeshSearchFitSphere search;
    NavMeshSearchFitSphere_ctor(&search);
    bool result = NavMeshSearchFitSphere_FindClosestLocationForSphere(&search, pArg, f3, f4, ui5, ui6, uc7, uc8);
    NavMeshSearchFitSphere_dtor(&search);
    return result;
}

// @f4 0x14076caf0  shared/pathfinding/pathing/Pathfind.cpp:2501
namespace ns_Pathing_AddAvoidNodesForActorFunctor_ctor {
struct Actor;
struct AddAvoidNodesForActorFunctor;
struct IMovementState;

struct Actor
{
    uint8_t pad0[0xd0];
    int data_Location_x; // +0xd0
    int data_Location_y; // +0xd4
    int data_Location_z; // +0xd8
    uint8_t paddc[0x4c];
    unsigned char m128; // +0x128
};

struct AddAvoidNodesForActorFunctor
{
    int ThisActorLocation_x; // +0x0
    int ThisActorLocation_y; // +0x4
    int ThisActorLocation_z; // +0x8
    uint8_t padc[0x4];
    void* rOutArray; // +0x10
    void* rThisActor; // +0x18
    float fThisActorRadius; // +0x20
    float fMaxDistance; // +0x24
};

struct IMovementState
{
    virtual void vf0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual float DoGetMovementRadius(void*, Actor*);
};


void* Pathing_AddAvoidNodesForActorFunctor_ctor(AddAvoidNodesForActorFunctor* apArg1, void* arOutArray, Actor* arThisActor, float afMaxDistance)
{
    apArg1->ThisActorLocation_x = arThisActor->data_Location_x;
    apArg1->ThisActorLocation_y = arThisActor->data_Location_y;
    apArg1->ThisActorLocation_z = arThisActor->data_Location_z;
    (&apArg1->rOutArray)[0] = arOutArray;
    apArg1->rThisActor = arThisActor;
    IMovementState* sub = (IMovementState*)&arThisActor->m128;
    float result = sub->DoGetMovementRadius(arOutArray, arThisActor);
    apArg1->fMaxDistance = afMaxDistance;
    apArg1->fThisActorRadius = result;
    return apArg1;
}
}   // namespace ns_Pathing_AddAvoidNodesForActorFunctor_ctor

// @f4 0x14076cee0  shared/pathfinding/pathing/Pathfind.cpp:1478
namespace ns_CheckNavmeshesConnectedRecursive {

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& arA, const T& arB) const
    {
        if (arA > arB)
        {
            return 1;
        }
        if (arB <= arA)
        {
            return 0;
        }
        return -1;
    }
};

template <class T, class TFunctor, class TAllocator>
inline bool FindSorted(const BSTArray<T, TAllocator>& arArray, const T& arValue, unsigned int& auiIndex, const TFunctor& arFunctor)
{
    int iFoundIndex = -1;
    bool bFound = false;
    unsigned int uiSize = arArray.size;
    if (uiSize == 0)
    {
        iFoundIndex = 0;
    }
    else
    {
        int iLo = 0;
        int iHi = static_cast<int>(uiSize) - 1;
        while (iLo <= iHi && iFoundIndex == -1)
        {
            int iMid = iLo + ((iHi - iLo) >> 1);
            const T* pItems = static_cast<const T*>(arArray.data);
            int iCmp = arFunctor(arValue, pItems[static_cast<unsigned int>(iMid)]);
            if (iCmp > 0)
            {
                iLo = iMid + 1;
            }
            else if (iCmp == 0)
            {
                iFoundIndex = iMid;
                bFound = true;
            }
            else
            {
                iHi = iMid - 1;
            }
        }
        if (iFoundIndex == -1)
        {
            iFoundIndex = iLo;
        }
    }
    auiIndex = static_cast<unsigned int>(iFoundIndex);
    return bFound;
}

template <class T, class TAllocator>
inline unsigned int SortedFind(const BSTArray<T, TAllocator>& arArray, const T& arValue)
{
    unsigned int uiIndex = static_cast<unsigned int>(-1);
    return FindSorted(arArray, arValue, uiIndex, ArrayQuickSortFunctor<T>()) ? uiIndex : static_cast<unsigned int>(-1);
}

class BSNavmeshInfo;

unsigned int SortedInsert_BSNavmeshInfo_BSScrapArrayAllocator(BSScrapArray<const BSNavmeshInfo*>& arArray, const BSNavmeshInfo* const& arValue)
{
    unsigned int uiIndex = static_cast<unsigned int>(-1);
    if (!FindSorted(arArray, arValue, uiIndex, ArrayQuickSortFunctor<const BSNavmeshInfo*>()) &&
        uiIndex != static_cast<unsigned int>(-1))
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(&arArray);
        if (arArray.InsertUninitialized(kFunctor, arArray.data, uiIndex, 1, sizeof(const BSNavmeshInfo*)))
        {
            static_cast<const BSNavmeshInfo**>(arArray.data)[uiIndex] = arValue;
        }
    }
    return uiIndex;
}

class BSNavmeshInfo
{
public:
    unsigned short QAdjacentMeshCount() const
    {
        return static_cast<unsigned short>(usAdjacentMeshCount + AdjacentDynamicMeshesA.size);
    }

    unsigned int QAdjacentMesh(unsigned short ausIndex) const
    {
        unsigned int uiMeshID = 0;
        if (ausIndex < usAdjacentMeshCount)
        {
            if (pAdjacentMeshesA)
            {
                uiMeshID = pAdjacentMeshesA[ausIndex];
            }
        }
        else
        {
            unsigned short usDynamicIndex = static_cast<unsigned short>(ausIndex - usAdjacentMeshCount);
            if (usDynamicIndex < AdjacentDynamicMeshesA.size)
            {
                uiMeshID = static_cast<const unsigned int*>(AdjacentDynamicMeshesA.data)[usDynamicIndex];
            }
        }
        return uiMeshID;
    }

    bool HasNavMesh() const { return pNavMesh != 0; }

    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
    unsigned int* pAdjacentMeshesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount;
    unsigned short usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
    BSCompressedNavmeshBounds* pBounds;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usPreferredStartIndex;
    unsigned char uiFlags;
};

class BSNavmeshInfoMap
{
public:
    class IVisitor;
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int) = 0;
    virtual BSNavmeshInfo* GetNavmeshInfo(unsigned int auiNavMeshID) = 0;
    virtual void GetAllNavMeshInfo(BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*) = 0;
    virtual void BuildListOfConnectedInfos(const BSNavmeshInfo*, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*) = 0;
    virtual void ForEach(IVisitor&) = 0;
};

extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

namespace
{
    // src: PC_PDB_2019 0x14076cee0
    bool CheckNavmeshesConnectedRecursive(const BSNavmeshInfo* apNavmesh1, const BSNavmeshInfo* apNavmesh2,
                                          BSScrapArray<const BSNavmeshInfo*>& arVisitedNavmeshArray)
    {
        bool bConnected = false;
        SortedInsert_BSNavmeshInfo_BSScrapArrayAllocator(arVisitedNavmeshArray, apNavmesh1);
        for (unsigned short usIndex = 0; usIndex < apNavmesh1->QAdjacentMeshCount() && !bConnected; ++usIndex)
        {
            bConnected = (apNavmesh1->QAdjacentMesh(usIndex) == apNavmesh2->NavMeshID);
        }
        if (!bConnected)
        {
            for (unsigned short usIndex = 0; usIndex < apNavmesh1->QAdjacentMeshCount() && !bConnected; ++usIndex)
            {
                BSNavmeshInfoMap* pNavmeshInfoMap = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
                const BSNavmeshInfo* pAdjacentInfo = pNavmeshInfoMap->GetNavmeshInfo(apNavmesh1->QAdjacentMesh(usIndex));
                if (pAdjacentInfo && pAdjacentInfo->HasNavMesh() &&
                    SortedFind(arVisitedNavmeshArray, pAdjacentInfo) == static_cast<unsigned int>(-1))
                {
                    bConnected = CheckNavmeshesConnectedRecursive(pAdjacentInfo, apNavmesh2, arVisitedNavmeshArray);
                }
            }
        }
        return bConnected;
    }
}
}   // namespace ns_CheckNavmeshesConnectedRecursive

// @f4 0x14076d0e0  shared/pathfinding/pathing/Pathfind.cpp:2123
namespace ns_FindMatchingOrOldestCell {
struct Key {
    uint32_t unk00;
    uint32_t unk04;
};

struct Entry {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

struct Cls {
    uint8_t* data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" void FindMatchingOrOldestCell(Cls* arCellArray, Key* arInfoToMatch, uint32_t* arOutMatching, uint32_t* arOutOldest)
{
    *arOutOldest = 0xFFFFFFFFU;
    *arOutMatching = 0xFFFFFFFFU;
    uint32_t count = arCellArray->count;
    uint64_t best = 0xFFFFFFFFFFFFFFFFULL;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (*arOutMatching != 0xFFFFFFFFU) {
                break;
            }
            uint8_t* data = arCellArray->data;
            Entry* entry = *reinterpret_cast<Entry**>(data + offset + 8);
            if (entry->unk10 == arInfoToMatch->unk00 && entry->unk14 == arInfoToMatch->unk04) {
                *arOutMatching = i;
                *arOutOldest = 0xFFFFFFFFU;
            } else {
                uint64_t v = *reinterpret_cast<uint64_t*>(data + offset);
                if (v < best) {
                    best = v;
                    *arOutOldest = i;
                }
            }
            ++i;
            offset += 0x10;
        } while (i < count);
    }
}
}   // namespace ns_FindMatchingOrOldestCell

// @f4 0x14076d190  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Pathfind_lambda_0d8004ac_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool Pathfind_lambda_0d8004ac_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_Pathfind_lambda_0d8004ac_operator_call

// @f4 0x14076d210  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Pathfind_lambda_bdd412e9_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool Pathfind_lambda_bdd412e9_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_Pathfind_lambda_bdd412e9_operator_call

// @f4 0x14076d2c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Pathfind_lambda_e0e69d45_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool Pathfind_lambda_e0e69d45_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_Pathfind_lambda_e0e69d45_operator_call

// @f4 0x14076d310  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Pathfind_lambda_e0e69d45_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Pathfind_lambda_e0e69d45_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Pathfind_lambda_e0e69d45_helper_func_cdecl

// @f4 0x14076d390  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Pathfind_lambda_e637cd72_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Pathfind_lambda_e637cd72_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Pathfind_lambda_e637cd72_operator_call

// @f4 0x14076d3b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Pathfind_lambda_e637cd72_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool Pathfind_lambda_e637cd72_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Pathfind_lambda_e637cd72_helper_func_cdecl

// @f4 0x14076d520  bssystem/BSTSmartPointer.h:224
namespace ns_BSTSmartPointer_operator_assign_BSPathingCell_PathingCell {
struct BSPathingCell
{
	virtual void* Dtor(unsigned int auiFlags);
	long uiRefCount;
};

BSPathingCell** BSTSmartPointer_operator_assign_BSPathingCell_PathingCell(BSPathingCell** apThis, BSPathingCell* const* aRhs)
{
	BSPathingCell* pNew = *aRhs;
	BSPathingCell* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->uiRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSPathingCell_PathingCell

// @f4 0x14076d570  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_BSPathingAvoidNode_Pathfind {
// addr: 0x14076d570
// src: PC_PDB_2019 0x14076d570
// src: public symbol BSTArray Add of a pathing avoid node from a point and two floats


struct BSPathingAvoidNode
{
    NiPoint3 position;  // 0x00
    float Point2_x;                  // 0x0c
    float Point2_y;                  // 0x10
    float Point2_z;                  // 0x14
    float fRadius;                    // 0x18
    float fCost;                    // 0x1c
    uint32_t eType;               // 0x20
};

struct AvoidNodeArray : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

unsigned int BSTArray_Add_BSPathingAvoidNode_NiPoint3(AvoidNodeArray* arr, NiPoint3 const& aP0, float aP1, float aP2)
{
    uint32_t capacity = arr->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(arr);
    uint32_t index = arr->base.AddUninitialized(functor, capacity, sizeof(BSPathingAvoidNode));
    if (index != 0xffffffff)
    {
        BSPathingAvoidNode* element = (BSPathingAvoidNode*)arr->data + index;
        if (element)
        {
            NiPoint3& pos = element->position;
            pos.x = aP0.x;
            pos.y = aP0.y;
            pos.z = aP0.z;
            element->eType = ::BSPathingAvoidNode::AVOID_NODE_SPHERE;
            element->fRadius = aP1;
            element->fCost = aP2;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSPathingAvoidNode_Pathfind

// @f4 0x14076d610  bscore/BSTArray.inl:629
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Add_BSNavmeshInfo {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Add_BSNavmeshInfo(ScrapArray<void*>* array, void* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Add_BSNavmeshInfo

// @f4 0x14076d670  bscore/BSTArray.inl:629
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Add_BSNavmeshInfo {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Add_BSNavmeshInfo(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Add_BSNavmeshInfo

// @f4 0x14076d6d0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator_NavMesh {
struct Object;
struct Object2;
struct NavMesh;
struct Object4;
struct Object5;

struct Object
{
    void* mHeap;
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object2
{
    NavMesh* m0;
};

struct NavMesh
{
    virtual void* unk0(int);
    uint8_t pad8[0x20];
    unsigned char m28;
    uint8_t pad29[0x7];
    int uiRefCount;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    virtual void* unk0(int);
};

struct StackObj20
{
    void* m0;
    void* m8;
    uint8_t pad10[0x10];
    Object5* m20;
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];   // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

// BSTArray_Add_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator_NavMesh: BSTArray<BSTSmartPointer<BSNavmesh>, BSScrapArrayAllocator>::Add<BSTSmartPointer<NavMesh>> (the
// scrap-array twin of 0x14076d7b0).
int BSTArray_Add_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator_NavMesh(Object* apArg1, Object2* aP0)
{
#ifdef __clang__
    void* functor[5];
#else
    void* functor[2];
#endif
    StackObj20* tmp = (StackObj20*)functor;
    int value;
    unsigned int result;
    NavMesh* value4;
    void* value3;
    NavMesh* value7;
    Object4* sub;
    void* result2;
    NavMesh* value9;
    void* result3;
    value = apArg1->m8;
    tmp->m8 = apArg1;
    tmp->m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    result = BSTArrayBase_AddUninitialized(&apArg1->m10, tmp, value, 8);
    if (result != -1)
    {
        tmp->m20 = (Object5*)aP0->m0;
        value4 = aP0->m0;
        if (aP0->m0 != 0)
        {
            value3 = aP0->m0;
            _InterlockedIncrement((long*)&aP0->m0->uiRefCount);
            value4 = (NavMesh*)tmp->m20;
        }
        value7 = value4;
        void** base = (void**)apArg1->m0;
        uintptr_t slotAddr = (uintptr_t)(base + result);
        if (slotAddr != 0)
        {
            void* value5;
            if (value4 != 0)
                value5 = &value4->m28;
            else
                value5 = 0;
            sub = (Object4*)slotAddr;
            sub->m0 = value5;
            if (value4 == 0)
                goto L_a5;
            _InterlockedIncrement((long*)&value4->uiRefCount);
            value7 = (NavMesh*)tmp->m20;
        }
        if (value7 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value7->uiRefCount);
            if (count0 == 0)
                result2 = tmp->m20->unk0(1);
        }
    }
L_a5:
    if (aP0->m0 != 0)
    {
        value9 = aP0->m0;
        long count1 = _InterlockedDecrement((long*)&aP0->m0->uiRefCount);
        if (count1 == 0)
        {
            result3 = value9->unk0(1);
        }
    }
    return result;
}
}   // namespace ns_BSTArray_Add_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator_NavMesh

// @f4 0x14076d7b0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_NavMesh {
struct Object;
struct Object2;
struct NavMesh;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object2
{
    NavMesh* m0;
};

struct NavMesh
{
    virtual void* unk0(int);
    uint8_t pad8[0x20];
    unsigned char m28;
    uint8_t pad29[0x7];
    int uiRefCount;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    virtual void* unk0(int);
};

struct StackObj20
{
    void* m0;
    void* m8;
    uint8_t pad10[0x10];
    Object5* m20;
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

int BSTArray_Add_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_NavMesh(Object* apArg1, Object2* aP0)
{
#ifdef __clang__
    void* functor[5];
#else
    void* functor[2];
#endif
    StackObj20* tmp = (StackObj20*)functor;
    int value;
    unsigned int result;
    NavMesh* value4;
    void* value3;
    NavMesh* value7;
    Object4* sub;
    void* result2;
    NavMesh* value9;
    void* result3;
    value = apArg1->m8;
    tmp->m8 = apArg1;
    tmp->m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    result = BSTArrayBase_AddUninitialized(&apArg1->m10, tmp, value, 8);
    if (result != -1)
    {
        tmp->m20 = (Object5*)aP0->m0;
        value4 = aP0->m0;
        if (aP0->m0 != 0)
        {
            value3 = aP0->m0;
            _InterlockedIncrement((long*)&aP0->m0->uiRefCount);
            value4 = (NavMesh*)tmp->m20;
        }
        value7 = value4;
        void** base = (void**)apArg1->m0;
        uintptr_t slotAddr = (uintptr_t)(base + result);
        if (slotAddr != 0)
        {
            void* value5;
            if (value4 != 0)
                value5 = &value4->m28;
            else
                value5 = 0;
            sub = (Object4*)slotAddr;
            sub->m0 = value5;
            if (value4 == 0)
                goto L_a5;
            _InterlockedIncrement((long*)&value4->uiRefCount);
            value7 = (NavMesh*)tmp->m20;
        }
        if (value7 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value7->uiRefCount);
            if (count0 == 0)
                result2 = tmp->m20->unk0(1);
        }
    }
L_a5:
    if (aP0->m0 != 0)
    {
        value9 = aP0->m0;
        long count1 = _InterlockedDecrement((long*)&aP0->m0->uiRefCount);
        if (count1 == 0)
        {
            result3 = value9->unk0(1);
        }
    }
    return result;
}
}   // namespace ns_BSTArray_Add_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_NavMesh

// @f4 0x14076d8f0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_PathingCell {
// src: PC_PDB_2019 0x14076d8f0

class BSIntrusiveRefCounted
{
public:
    volatile long iRefCount;
};

class PathingCell
{
public:
    virtual ~PathingCell();
    BSIntrusiveRefCounted kRef; // +0x08
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr)
    {
        if (rhs.pPtr)
            _InterlockedIncrement(&rhs.pPtr->kRef.iRefCount);
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->kRef.iRefCount) == 0)
            delete p;
    }
    T* pPtr;
};

template <class T1, class T2> struct BSTTuple
{
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    T1 first;
    T2 second;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class P0, class P1> void ConstructItem(unsigned int uiIndex, P0 aP0, P1 aP1)
    {
        T* pEntry = static_cast<T*>(data) + uiIndex;
        if (pEntry)
            new (pEntry) T(aP0, aP1);
    }
    template <class P0, class P1> __declspec(nothrow) unsigned int Add(P0 aP0, P1 aP1)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            ConstructItem(uiIndex, aP0, aP1);
        return uiIndex;
    }
};

typedef BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell> >, BSTArrayHeapAllocator> PathingCellPairArray;

template unsigned int PathingCellPairArray::Add<unsigned __int64, BSTSmartPointer<PathingCell> >(unsigned __int64, BSTSmartPointer<PathingCell>);
}   // namespace ns_BSTArray_Add_PathingCell

// @f4 0x14076d9c0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_PathingCellInfo_Pathfind: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_PathingCellInfo_Pathfind(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x14076d9e0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_PathingCellInfo_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_PathingCellInfo_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_PathingCellInfo_BSIntToType

// @f4 0x14076da00  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PathingCellInfo {
struct PathingCellInfo {
    uint32_t WorldSpaceID;
    uint32_t iCellKey;
};



struct ScatterEntry {
    PathingCellInfo key;
    SmartPtr value;
    ScatterEntry* next;
    __forceinline ~ScatterEntry() { next = 0; }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const PathingCellInfo* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x14076da00
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const PathingCellInfo* arKey, AlwaysMatch* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key.WorldSpaceID == arKey->WorldSpaceID && cur->key.iCellKey == arKey->iCellKey) {
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) prev->next = sentinel;
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PathingCellInfo

// @f4 0x14076db30  bscore/BSTArray.inl:1352
namespace ns_BSTArray_float_BSScrapArrayAllocator_ConstructItems_float {
class ScrapHeap;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class Arg>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template <>
template <>
// src: PC_PDB_2019 0x14076db30
void BSTArray<float, BSScrapArrayAllocator>::ConstructItems<const float&>(
    unsigned aiStartIndex, unsigned aiCount, const float& aP0)
{
    float* next = static_cast<float*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) float(aP0);
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_ConstructItems_float

// @f4 0x14076dbc0  bscore/BSTArray.inl:1352
// A 24-byte record copied by this routine.
struct Elem {
    uint64_t field0;
    uint64_t field1;
    uint64_t field2;
};

struct Holder {
    Elem* items;
};

void BSTArray_ConstructItems_ParentSpaceNode(Holder* self, uint32_t index, uint32_t count, const Elem* src)
{
    Elem* dst = self->items + index;
    if (count == 0)
        return;
    size_t remaining = count;
    do {
        if (dst != nullptr)
            *dst = *src;
        ++dst;
    } while (--remaining != 0);
}

// @f4 0x14076dc00  bscore/BSTArray.inl:1352
namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_ConstructItems_TeleportLink {

// A point in 3D space: three floats, copied member by member (members and the copy
// constructor inferred; same shape as the confirmed Library claim on the 3-float point).
class NiPoint3 {
public:
	NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}

	float x;
	float y;
	float z;
};

// A door and where it teleports to, 24 bytes.  src: PC_PDB_2019 0x14076dc00
struct TeleportLink {
	TESObjectREFR* pDoor;
	NiPoint3 DoorTeleportLocation;
};

// A growable array: the heap allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x14076dc00
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	template <class P0>
	void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0);
};

// Copy-constructs aiCount elements from aP0, starting at aiStartIndex.
// src: PC_PDB_2019 0x14076dc00
template <class T, class Allocator>
template <class P0>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0)
{
	T* item = static_cast<T*>(this->data) + aiStartIndex;
	for (uint32_t i = 0; i < aiCount; ++i, ++item) {
		new (item) T(aP0);
	}
}

template void BSTArray<TeleportLink, BSTArrayHeapAllocator>::
	ConstructItems<const TeleportLink&>(uint32_t, uint32_t, const TeleportLink&);
}   // namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_ConstructItems_TeleportLink

// @f4 0x14076dda0  bscore/BSTArray.inl:1380
namespace ns_BSTArray_ConstructItems_Pathfind {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

class BSPathingAvoidNode {
    enum AVOID_NODE_TYPE { kPoint };
    NiPoint3 Point1, Point2;
    float fRadius, fCost;
    AVOID_NODE_TYPE eType;
public:
    BSPathingAvoidNode(const NiPoint3& point, float radius, float cost)
        : Point1(point), fRadius(radius), fCost(cost), eType(kPoint) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2);
};

template<> template<>
// src: PC_PDB_2019 0x14076dda0
void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::ConstructItems<const NiPoint3&, float, float>(
    unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0, float aP1, float aP2)
{
    BSPathingAvoidNode* next = static_cast<BSPathingAvoidNode*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSPathingAvoidNode(aP0, aP1, aP2);
}
}   // namespace ns_BSTArray_ConstructItems_Pathfind

// @f4 0x14076e170  bscore/bstarrayalg.h:197
namespace ns_Find_Pathfind {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Pathfind(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Pathfind

// @f4 0x14076e1c0  bscore/bstarrayalg.h:220
namespace ns_Find_BSNavmeshInfo_BSTArrayHeapAllocator_BSNavmeshInfo_Pathfind {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSNavmeshInfo_BSTArrayHeapAllocator_BSNavmeshInfo_Pathfind(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSNavmeshInfo_BSTArrayHeapAllocator_BSNavmeshInfo_Pathfind

// @f4 0x14076e210  bscore/bstarrayalg.h:197
namespace ns_Find_PathingCell {
// A cell lookup key: world-space id and cell key.  // src: PDB 1.10.155
struct PathingCellInfo {
    uint32_t worldSpaceId;
    uint32_t cellId;
};

// A pathing cell carries its world-space id and cell key after a fixed prefix.  // src: PDB 1.10.155
struct PathingCell {
    char pad[0x10];
    uint32_t worldSpaceId;
    uint32_t cellId;
};

struct PathingCellEntry {
    uint64_t key;
    PathingCell* cell;
};

struct PathingCellArray {
    PathingCellEntry* entries;
    char pad[0x8];
    uint32_t size;
};

// Finds the pathing cell whose world-space id and cell key match.  // src: PDB 1.10.155
uint32_t Find_PathingCell(const PathingCellArray* arArray, const PathingCellInfo* arValue, uint32_t aiStartIndex)
{
    uint32_t iSize = arArray->size;
    int result = -1;
    if (aiStartIndex < iSize)
    {
        do
        {
            if (result != -1)
                break;
            PathingCell* cell = arArray->entries[aiStartIndex].cell;
            if (cell->worldSpaceId == arValue->worldSpaceId)
            {
                if (cell->cellId == arValue->cellId)
                    result = aiStartIndex;
            }
            ++aiStartIndex;
        } while (aiStartIndex < iSize);
    }
    return result;
}
}   // namespace ns_Find_PathingCell

// @f4 0x14076e270  bscore/bstarrayalg.h:226
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock {
    void* items[32];
    PointerBlock* next;
};

struct SegmentIterator {
    void** current;
    PointerBlock* block;

    SegmentIterator(void** position, PointerBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray {
    void* unk00;
    PointerBlock* readBlock;
    void* unk10;
    PointerBlock* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf(SegmentedPointerArray* array, void* const* value)
{
    int index = 0;
    SegmentIterator it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}

// @f4 0x14076e340  bscore/bstarrayalg.h:197
int32_t Find_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor_BSScrapArrayAllocator(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x14076e390  bscore/bstarrayalg.h:197
namespace ns_Find_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor

// @f4 0x14076e3f0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(PointerArray* arArray, LookupKey* arValue)
{
    int found = -1;
    for (unsigned int index = 0; index < arArray->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = arArray->items + index;
        if (*slot == arValue->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x14076e440  bscore/bstarrayalg.h:220
namespace ns_Find_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSTArray {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSTArray(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSTArray

// @f4 0x14076e490  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_BSNavmeshInfo {
// src: modding community (Buffout 4 PDB)



// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
template <>
class BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
};

// Orders two items for a sort or a sorted search: 1 when a comes after b, -1 when before, else 0.
// src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayQuickSortFunctor {
    int32_t operator()(const T& a, const T& b) const
    {
        if (a > b) {
            return 1;
        }
        if (b > a) {
            return -1;
        }
        return 0;
    }
};

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<BSNavmeshInfo*, ArrayQuickSortFunctor<BSNavmeshInfo*>, BSScrapArrayAllocator, BSNavmeshInfo*>(BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>& array, BSNavmeshInfo*& key, ArrayQuickSortFunctor<BSNavmeshInfo*>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            BSNavmeshInfo*& item = static_cast<BSNavmeshInfo**>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSNavmeshInfo

// @f4 0x14076e510  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSNavmeshInfo_ArrayQuickSortFunctor_BSScrapArrayAllocator_bool {

// The block of a BSTArray that lives on a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->m_pData)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x14076e510
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

typedef const BSNavmeshInfo* SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSScrapArrayAllocator, SearchKey>(
    const BSTArray<SearchKey, BSScrapArrayAllocator>&, const SearchKey&, const CompareKeys&, bool&);
}   // namespace ns_FindFirstGreaterEqualSorted_BSNavmeshInfo_ArrayQuickSortFunctor_BSScrapArrayAllocator_bool

// @f4 0x14076fd10  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_Pathfind {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int NavMeshArray_NonDeletedWrapper_operator_call_BSScrapArrayAllocator(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_Pathfind(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = NavMeshArray_NonDeletedWrapper_operator_call_BSScrapArrayAllocator(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_Pathfind

// @f4 0x14076fd80  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_Pathfind_2 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int NavMeshArray_NonDeletedWrapper_operator_call_FetchNavmeshInfo(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_Pathfind_2(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = NavMeshArray_NonDeletedWrapper_operator_call_FetchNavmeshInfo(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_Pathfind_2

// @f4 0x14076fdf0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_FetchNavmeshPtr_BSNavmesh {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int NavMeshArray_NonDeletedWrapper_operator_call_BSTArray(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_FetchNavmeshPtr_BSNavmesh(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = NavMeshArray_NonDeletedWrapper_operator_call_BSTArray(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_FetchNavmeshPtr_BSNavmesh

// @f4 0x14076fe60  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BSTObjectArena {
namespace BSContainer
{
    // src: PC_PDB_2019 return type, with the continue value inferred from the traversal
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// src: modding community form layout
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool IsDeleted() const { return (formFlags & (1u << 5)) != 0; }
};

// src: PC_PDB_2019 type name, with the reference count inferred from the lifetime operations
class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    long refCount;
};

// src: PC_PDB_2019 type name, with the bases inferred from the form flags and mesh conversion
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
};

// src: PC_PDB_2019 smart pointer and reference counting policy
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* object)
    {
        _InterlockedIncrement(&object->refCount);
    }

    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefCount>& other) : pointer(other.get())
    {
        if (other.get())
            RefCount::Acquire(other.get());
    }

    BSTSmartPointer(const BSTSmartPointer& other) : pointer(other.pointer)
    {
        if (pointer)
            RefCount::Acquire(pointer);
    }

    ~BSTSmartPointer()
    {
        if (pointer)
            RefCount::Release(pointer);
    }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 arena and allocator type names

template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena
{
public:
    void Create(const T& value)
    {
        if (void* slot = Reserve())
            new (slot) T(value);
    }

private:
    // src: PC_PDB_2019 0x140775990
    void* Reserve() throw(); // Q14: The allocation call does not require temporary cleanup on unwind.
};

// src: PC_PDB_2019 functor type name
namespace
{
    template <class Arena>
    struct FetchNavmeshPtr
    {
        Arena& arena;

        BSContainer::ForEachResult operator()(const BSTSmartPointer<BSNavmesh>& mesh)
        {
            arena.Create(mesh);
            return BSContainer::kContinue;
        }
    };
}

// src: PC_PDB_2019 wrapper type and reference member
class NavMeshArray
{
public:
    template <class Functor>
    struct NonDeletedWrapper
    {
        Functor& rFunctor;

        BSContainer::ForEachResult operator()(const BSTSmartPointer<NavMesh>& mesh)
        {
            if (!mesh->IsDeleted())
                return rFunctor(mesh);
            return BSContainer::kContinue;
        }
    };
};



// src: PC_PDB_2019 template name and base classes
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> Iterator;

    T* FirstItem()
    {
        if (size == 0)
            return nullptr;
        return static_cast<T*>(this->data);
    }

    T* PastLastItem()
    {
        if (size == 0)
            return nullptr;
        return static_cast<T*>(this->data) + size;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor);
};

typedef BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32> NavmeshArena;
typedef NavMeshArray::NonDeletedWrapper<FetchNavmeshPtr<NavmeshArena>> FetchNonDeletedNavmesh;

// src: PC_PDB_2019 0x14076fe60
template <>
template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<NavMesh>, BSTArrayHeapAllocator>::ForEach(
    FetchNonDeletedNavmesh& functor)
{
    Iterator&& current = Iterator(FirstItem());
    const Iterator last(PastLastItem());
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (current != last)
    {
        result = functor(*current);
        if (result != BSContainer::kContinue)
            break;
        ++current;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_BSTObjectArena

// @f4 0x14076ff30  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_FetchNavmeshPtrIntoScrapMap {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int NavMeshArray_NonDeletedWrapper_FetchNavmeshPtrIntoScrapMap_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_FetchNavmeshPtrIntoScrapMap(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = NavMeshArray_NonDeletedWrapper_FetchNavmeshPtrIntoScrapMap_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_FetchNavmeshPtrIntoScrapMap

// @f4 0x14076ffa0  shared/pathfinding/pathing/Pathfind.cpp:1169
namespace ns_ForEachConnectedNavmesh_BSScrapArray {
// A form that owns two id lists: a fixed one and an extra one.
struct IdListOwner
{
    void* vtable;          // 00
    void* unk08;           // 08
    void* unk10;           // 10
    uint32_t* fixedIds;    // 18
    uint32_t* extraIds;    // 20
    void* unk28;           // 28
    uint32_t extraCount;   // 30
    uint32_t unk34;        // 34
    uint16_t unk38;        // 38
    uint16_t fixedCount;   // 3A
    uint32_t unk3C;        // 3C
    void* payload;         // 40
};

struct BSNavmeshInfoMap
{
    virtual void Unk00();
    virtual void GetNavMeshInfoFixID();
    virtual IdListOwner* Resolve(uint32_t id);
};

extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

int FetchConnectedNavmeshPtrFunctor_operator_call_BSScrapArray(void* visitor, IdListOwner* owner);

// Visits the owner, then every resolved entry of its two id lists, stopping at the first failure.
bool ForEachConnectedNavmesh_BSScrapArray(IdListOwner* apNavmeshInfo, void* arFunctor)
{
    bool ok = apNavmeshInfo != 0;
    if (ok && FetchConnectedNavmeshPtrFunctor_operator_call_BSScrapArray(arFunctor, apNavmeshInfo) == 1)
    {
        for (uint16_t i = 0; ok && i < (uint16_t)(apNavmeshInfo->fixedCount + (uint16_t)apNavmeshInfo->extraCount); ++i)
        {
            BSNavmeshInfoMap* resolver = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
            uint32_t id = 0;
            if (i < apNavmeshInfo->fixedCount)
            {
                if (apNavmeshInfo->fixedIds)
                    id = apNavmeshInfo->fixedIds[i];
            }
            else
            {
                uint16_t j = i - apNavmeshInfo->fixedCount;
                if (j < apNavmeshInfo->extraCount)
                    id = apNavmeshInfo->extraIds[j];
            }
            IdListOwner* child = resolver->Resolve(id);
            if (child && child->payload)
                ok = ok && ForEachConnectedNavmesh_BSScrapArray(child, arFunctor);
        }
    }
    return ok;
}
}   // namespace ns_ForEachConnectedNavmesh_BSScrapArray

// @f4 0x1407700b0  shared/pathfinding/pathing/Pathfind.cpp:1169
namespace ns_ForEachConnectedNavmesh_BSTArray {
// A form that owns two id lists: a fixed one and an extra one.
struct IdListOwner
{
    void* vtable;          // 00
    void* unk08;           // 08
    void* unk10;           // 10
    uint32_t* fixedIds;    // 18
    uint32_t* extraIds;    // 20
    void* unk28;           // 28
    uint32_t extraCount;   // 30
    uint32_t unk34;        // 34
    uint16_t unk38;        // 38
    uint16_t fixedCount;   // 3A
    uint32_t unk3C;        // 3C
    void* payload;         // 40
};

struct BSNavmeshInfoMap
{
    virtual void Unk00();
    virtual void GetNavMeshInfoFixID();
    virtual IdListOwner* Resolve(uint32_t id);
};

extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

int FetchConnectedNavmeshPtrFunctor_operator_call_BSTArray(void* visitor, IdListOwner* owner);

// Visits the owner, then every resolved entry of its two id lists, stopping at the first failure.
bool ForEachConnectedNavmesh_BSTArray(IdListOwner* apNavmeshInfo, void* arFunctor)
{
    bool ok = apNavmeshInfo != 0;
    if (ok && FetchConnectedNavmeshPtrFunctor_operator_call_BSTArray(arFunctor, apNavmeshInfo) == 1)
    {
        for (uint16_t i = 0; ok && i < (uint16_t)(apNavmeshInfo->fixedCount + (uint16_t)apNavmeshInfo->extraCount); ++i)
        {
            BSNavmeshInfoMap* resolver = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
            uint32_t id = 0;
            if (i < apNavmeshInfo->fixedCount)
            {
                if (apNavmeshInfo->fixedIds)
                    id = apNavmeshInfo->fixedIds[i];
            }
            else
            {
                uint16_t j = i - apNavmeshInfo->fixedCount;
                if (j < apNavmeshInfo->extraCount)
                    id = apNavmeshInfo->extraIds[j];
            }
            IdListOwner* child = resolver->Resolve(id);
            if (child && child->payload)
                ok = ok && ForEachConnectedNavmesh_BSTArray(child, arFunctor);
        }
    }
    return ok;
}
}   // namespace ns_ForEachConnectedNavmesh_BSTArray

// @f4 0x1407701c0  shared/pathfinding/pathing/Pathfind.cpp:1169
namespace ns_ForEachConnectedNavmesh_BSTObjectArena {
// A form that owns two id lists: a fixed one and an extra one.
struct IdListOwner
{
    void* vtable;          // 00
    void* unk08;           // 08
    void* unk10;           // 10
    uint32_t* fixedIds;    // 18
    uint32_t* extraIds;    // 20
    void* unk28;           // 28
    uint32_t extraCount;   // 30
    uint32_t unk34;        // 34
    uint16_t unk38;        // 38
    uint16_t fixedCount;   // 3A
    uint32_t unk3C;        // 3C
    void* payload;         // 40
};

struct BSNavmeshInfoMap
{
    virtual void Unk00();
    virtual void GetNavMeshInfoFixID();
    virtual IdListOwner* Resolve(uint32_t id);
};

extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

int FetchConnectedNavmeshPtrFunctor_operator_call_BSTObjectArena(void* visitor, IdListOwner* owner);

// Visits the owner, then every resolved entry of its two id lists, stopping at the first failure.
bool ForEachConnectedNavmesh_BSTObjectArena(IdListOwner* apNavmeshInfo, void* arFunctor)
{
    bool ok = apNavmeshInfo != 0;
    if (ok && FetchConnectedNavmeshPtrFunctor_operator_call_BSTObjectArena(arFunctor, apNavmeshInfo) == 1)
    {
        for (uint16_t i = 0; ok && i < (uint16_t)(apNavmeshInfo->fixedCount + (uint16_t)apNavmeshInfo->extraCount); ++i)
        {
            BSNavmeshInfoMap* resolver = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
            uint32_t id = 0;
            if (i < apNavmeshInfo->fixedCount)
            {
                if (apNavmeshInfo->fixedIds)
                    id = apNavmeshInfo->fixedIds[i];
            }
            else
            {
                uint16_t j = i - apNavmeshInfo->fixedCount;
                if (j < apNavmeshInfo->extraCount)
                    id = apNavmeshInfo->extraIds[j];
            }
            IdListOwner* child = resolver->Resolve(id);
            if (child && child->payload)
                ok = ok && ForEachConnectedNavmesh_BSTObjectArena(child, arFunctor);
        }
    }
    return ok;
}
}   // namespace ns_ForEachConnectedNavmesh_BSTObjectArena

// @f4 0x1407702d0  shared/pathfinding/pathing/Pathfind.cpp:1169
namespace ns_ForEachConnectedNavmesh_BSScrapArrayAllocator {
// A form that owns two id lists: a fixed one and an extra one.
struct IdListOwner
{
    void* vtable;          // 00
    void* unk08;           // 08
    void* unk10;           // 10
    uint32_t* fixedIds;    // 18
    uint32_t* extraIds;    // 20
    void* unk28;           // 28
    uint32_t extraCount;   // 30
    uint32_t unk34;        // 34
    uint16_t unk38;        // 38
    uint16_t fixedCount;   // 3A
    uint32_t unk3C;        // 3C
    void* payload;         // 40
};

struct BSNavmeshInfoMap
{
    virtual void Unk00();
    virtual void GetNavMeshInfoFixID();
    virtual IdListOwner* Resolve(uint32_t id);
};

extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

int FetchConnectedNavmeshinfoFunctor_BSScrapArrayAllocator_operator_call(void* visitor, IdListOwner* owner);

// Visits the owner, then every resolved entry of its two id lists, stopping at the first failure.
bool ForEachConnectedNavmesh_BSScrapArrayAllocator(IdListOwner* apNavmeshInfo, void* arFunctor)
{
    bool ok = apNavmeshInfo != 0;
    if (ok && FetchConnectedNavmeshinfoFunctor_BSScrapArrayAllocator_operator_call(arFunctor, apNavmeshInfo) == 1)
    {
        for (uint16_t i = 0; ok && i < (uint16_t)(apNavmeshInfo->fixedCount + (uint16_t)apNavmeshInfo->extraCount); ++i)
        {
            BSNavmeshInfoMap* resolver = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
            uint32_t id = 0;
            if (i < apNavmeshInfo->fixedCount)
            {
                if (apNavmeshInfo->fixedIds)
                    id = apNavmeshInfo->fixedIds[i];
            }
            else
            {
                uint16_t j = i - apNavmeshInfo->fixedCount;
                if (j < apNavmeshInfo->extraCount)
                    id = apNavmeshInfo->extraIds[j];
            }
            IdListOwner* child = resolver->Resolve(id);
            if (child && child->payload)
                ok = ok && ForEachConnectedNavmesh_BSScrapArrayAllocator(child, arFunctor);
        }
    }
    return ok;
}
}   // namespace ns_ForEachConnectedNavmesh_BSScrapArrayAllocator

// @f4 0x1407703e0  shared/pathfinding/pathing/Pathfind.cpp:1169
namespace ns_ForEachConnectedNavmesh_FetchConnectedNavmeshinfoFunctor {
// A form that owns two id lists: a fixed one and an extra one.
struct IdListOwner
{
    void* vtable;          // 00
    void* unk08;           // 08
    void* unk10;           // 10
    uint32_t* fixedIds;    // 18
    uint32_t* extraIds;    // 20
    void* unk28;           // 28
    uint32_t extraCount;   // 30
    uint32_t unk34;        // 34
    uint16_t unk38;        // 38
    uint16_t fixedCount;   // 3A
    uint32_t unk3C;        // 3C
    void* payload;         // 40
};

struct BSNavmeshInfoMap
{
    virtual void Unk00();
    virtual void GetNavMeshInfoFixID();
    virtual IdListOwner* Resolve(uint32_t id);
};

extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

int FetchConnectedNavmeshinfoFunctor_BSTArrayHeapAllocator_operator_call(void* visitor, IdListOwner* owner);

// Visits the owner, then every resolved entry of its two id lists, stopping at the first failure.
bool ForEachConnectedNavmesh_FetchConnectedNavmeshinfoFunctor(IdListOwner* apNavmeshInfo, void* arFunctor)
{
    bool ok = apNavmeshInfo != 0;
    if (ok && FetchConnectedNavmeshinfoFunctor_BSTArrayHeapAllocator_operator_call(arFunctor, apNavmeshInfo) == 1)
    {
        for (uint16_t i = 0; ok && i < (uint16_t)(apNavmeshInfo->fixedCount + (uint16_t)apNavmeshInfo->extraCount); ++i)
        {
            BSNavmeshInfoMap* resolver = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
            uint32_t id = 0;
            if (i < apNavmeshInfo->fixedCount)
            {
                if (apNavmeshInfo->fixedIds)
                    id = apNavmeshInfo->fixedIds[i];
            }
            else
            {
                uint16_t j = i - apNavmeshInfo->fixedCount;
                if (j < apNavmeshInfo->extraCount)
                    id = apNavmeshInfo->extraIds[j];
            }
            IdListOwner* child = resolver->Resolve(id);
            if (child && child->payload)
                ok = ok && ForEachConnectedNavmesh_FetchConnectedNavmeshinfoFunctor(child, arFunctor);
        }
    }
    return ok;
}
}   // namespace ns_ForEachConnectedNavmesh_FetchConnectedNavmeshinfoFunctor

// @f4 0x1407704f0  shared/pathfinding/pathing/Pathfind.cpp:1096
namespace ns_ForEachConnectedNavmeshWithinRadius_BSTArray {
bool BSPathingLocation_ResolveNavMeshInfo();
bool ForEachConnectedNavmeshWithinRadiusRecursive_BSTArray(void* tree, const NiPoint3* lower, const NiPoint3* upper, void* results);

// A position on the ground with a spatial index of nearby objects.
struct GroundQuery {
    float x;
    float y;
    uint64_t unknown08;
    void* tree;

    bool ForEachConnectedNavmeshWithinRadius_BSTArray(float radius, void* results);
};

// Collects everything within radius of the position on the ground, at any height.
bool GroundQuery::ForEachConnectedNavmeshWithinRadius_BSTArray(float afRadius, void* arFunctor)
{
    NiPoint3 searchAABBMin;
    searchAABBMin.x = x - afRadius;
    searchAABBMin.y = y - afRadius;
    searchAABBMin.z = -FLT_MAX;
    NiPoint3 searchAABBMax;
    searchAABBMax.x = x + afRadius;
    searchAABBMax.y = y + afRadius;
    searchAABBMax.z = FLT_MAX;
    if (BSPathingLocation_ResolveNavMeshInfo() && ForEachConnectedNavmeshWithinRadiusRecursive_BSTArray(tree, &searchAABBMin, &searchAABBMax, arFunctor)) {
        return true;
    }
    return false;
}
}   // namespace ns_ForEachConnectedNavmeshWithinRadius_BSTArray

// @f4 0x140770590  shared/pathfinding/pathing/Pathfind.cpp:1096
namespace ns_ForEachConnectedNavmeshWithinRadius_BSTObjectArena {
extern float real_ff7fffff;
extern float real_7f7fffff;

struct Obj {
    float x;
    float y;
    uint8_t pad8[0x8];
    void* ptr;
};

struct Box {
    float x;
    float y;
    float z;
    float w;
};

bool BSPathingLocation_ResolveNavMeshInfo(Obj* a1);
bool ForEachConnectedNavmeshWithinRadiusRecursive_BSTObjectArena(void* a1, Box* a2, Box* a3, void* a4);

bool ForEachConnectedNavmeshWithinRadius_BSTObjectArena(Obj* aLocation, float afRadius, void* arFunctor)
{
    Box searchAABBMin;
    Box searchAABBMax;
    searchAABBMin.x = aLocation->x - afRadius;
    searchAABBMin.z = real_ff7fffff;
    searchAABBMin.y = aLocation->y - afRadius;
    searchAABBMax.z = real_7f7fffff;
    searchAABBMax.x = aLocation->x + afRadius;
    searchAABBMax.y = aLocation->y + afRadius;

    if (BSPathingLocation_ResolveNavMeshInfo(aLocation)) {
        if (ForEachConnectedNavmeshWithinRadiusRecursive_BSTObjectArena(aLocation->ptr, &searchAABBMin, &searchAABBMax, arFunctor)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_ForEachConnectedNavmeshWithinRadius_BSTObjectArena

// @f4 0x140770630  shared/pathfinding/pathing/Pathfind.cpp:1096
namespace ns_ForEachConnectedNavmeshWithinRadius_BSScrapArrayAllocator {
class NiPoint3 {
public:
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    float x;
    float y;
    float z;
};



template <class T>
class BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    T* pObject;
};

class BSPathingLocation {
public:
    bool ResolveNavMeshInfo();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// `anonymous namespace'::FetchConnectedNavmeshinfoFunctor<BSScrapArrayAllocator> (placeholder name).
struct FetchConnectedNavmeshinfoFunctor_BSScrapArrayAllocator;

// `anonymous namespace'::ForEachConnectedNavmeshWithinRadiusRecursive<FetchConnectedNavmeshinfoFunctor<...> >
bool ForEachConnectedNavmeshWithinRadiusRecursive_BSScrapArrayAllocator(const BSNavmeshInfo* apNavMesh, const NiPoint3& arSearchAABBMin, const NiPoint3& arSearchAABBMax,
                   FetchConnectedNavmeshinfoFunctor_BSScrapArrayAllocator& arFunctor);

// src: PC_PDB_2019 0x140770630
// `anonymous namespace'::ForEachConnectedNavmeshWithinRadius<FetchConnectedNavmeshinfoFunctor<BSScrapArrayAllocator> >
bool ForEachConnectedNavmeshWithinRadius_BSScrapArrayAllocator(BSPathingLocation& aLocation, float afRadius,
                   FetchConnectedNavmeshinfoFunctor_BSScrapArrayAllocator& arFunctor) {
    NiPoint3 searchAABBMin(aLocation.Location.x - afRadius, aLocation.Location.y - afRadius, -FLT_MAX);
    NiPoint3 searchAABBMax(aLocation.Location.x + afRadius, aLocation.Location.y + afRadius, FLT_MAX);
    if (aLocation.ResolveNavMeshInfo() &&
        ForEachConnectedNavmeshWithinRadiusRecursive_BSScrapArrayAllocator(aLocation.pNavMesh, searchAABBMin, searchAABBMax, arFunctor)) {
        return true;
    }
    return false;
}
}   // namespace ns_ForEachConnectedNavmeshWithinRadius_BSScrapArrayAllocator

// @f4 0x1407706d0  shared/pathfinding/pathing/Pathfind.cpp:1096
namespace ns_ForEachConnectedNavmeshWithinRadius_FetchConnectedNavmeshinfoFunctor {
struct Object;

struct Object
{
    float m0; // +0x0
    float m4; // +0x4
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct StackObj20
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

struct StackObj30
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

extern float real_7f7fffff;
extern float real_ff7fffff;
unsigned char ForEachConnectedNavmeshWithinRadiusRecursive_FetchConnectedNavmeshinfoFunctor(void*, void*, void*, void*);
unsigned char BSPathingLocation_ResolveNavMeshInfo(float, float, float, float);

bool ForEachConnectedNavmeshWithinRadius_FetchConnectedNavmeshinfoFunctor(Object* aLocation, float afRadius, void* arFunctor)
{
    StackObj30 searchAABBMin;
    StackObj20 searchAABBMax;
    float value = aLocation->m0;
    float value2 = aLocation->m4;
    searchAABBMin.m0 = aLocation->m0 - afRadius;
    searchAABBMin.m8 = real_ff7fffff;
    searchAABBMax.m8 = real_7f7fffff;
    searchAABBMin.m4 = value2 - afRadius;
    searchAABBMax.m0 = value + afRadius;
    searchAABBMax.m4 = value2 + afRadius;
    if ((BSPathingLocation_ResolveNavMeshInfo(real_7f7fffff, afRadius, value2 - afRadius, value2 + afRadius)) != 0 && (ForEachConnectedNavmeshWithinRadiusRecursive_FetchConnectedNavmeshinfoFunctor(aLocation->m10, &searchAABBMin, &searchAABBMax, arFunctor)) != 0)
    {
        return true;
    }
    return false;
}
}   // namespace ns_ForEachConnectedNavmeshWithinRadius_FetchConnectedNavmeshinfoFunctor

// @f4 0x1407710b0  shared/pathfinding/pathing/Pathfind.cpp:1645
namespace ns_ForEachLoadedNavmesh_FetchNavmeshInfo_BSScrapArrayAllocator {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    uint8_t pad60[0x8];
    void* m68; // +0x68
};

extern Object* tes_2;
int TES_GetExteriorBufferSize(void*);
void* TESObjectCELL_GetNavMeshArray(void*);
void* NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSScrapArrayAllocator(void*, void*);

bool ForEachLoadedNavmesh_FetchNavmeshInfo_BSScrapArrayAllocator(void* arFunctor)
{
    if (tes_2->m58 != 0)
    {
        void* result = TESObjectCELL_GetNavMeshArray(tes_2->m58);
        if (result == 0)
        {
            return true;
        }
        NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSScrapArrayAllocator(result, arFunctor);
        return true;
    }
    int result3 = TES_GetExteriorBufferSize(tes_2);
    if (result3 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)result3;
        do
        {
            if ((*(void**)((uint8_t*)tes_2->m68 + cur)) != 0)
            {
                void* result4 = TESObjectCELL_GetNavMeshArray((*(void**)((uint8_t*)tes_2->m68 + cur)));
                if (result4 != 0)
                {
                    NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSScrapArrayAllocator(result4, arFunctor);
                }
            }
            cur = cur + 8;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    return true;
}
}   // namespace ns_ForEachLoadedNavmesh_FetchNavmeshInfo_BSScrapArrayAllocator

// @f4 0x140771150  shared/pathfinding/pathing/Pathfind.cpp:1645
namespace ns_ForEachLoadedNavmesh_FetchNavmeshInfo_BSTArrayHeapAllocator {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    uint8_t pad60[0x8];
    void* m68; // +0x68
};

extern Object* tes_2;
int TES_GetExteriorBufferSize(void*);
void* TESObjectCELL_GetNavMeshArray(void*);
void* NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSTArrayHeapAllocator(void*, void*);

bool ForEachLoadedNavmesh_FetchNavmeshInfo_BSTArrayHeapAllocator(void* arFunctor)
{
    if (tes_2->m58 != 0)
    {
        void* result = TESObjectCELL_GetNavMeshArray(tes_2->m58);
        if (result == 0)
        {
            return true;
        }
        NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSTArrayHeapAllocator(result, arFunctor);
        return true;
    }
    int result3 = TES_GetExteriorBufferSize(tes_2);
    if (result3 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)result3;
        do
        {
            if ((*(void**)((uint8_t*)tes_2->m68 + cur)) != 0)
            {
                void* result4 = TESObjectCELL_GetNavMeshArray((*(void**)((uint8_t*)tes_2->m68 + cur)));
                if (result4 != 0)
                {
                    NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSTArrayHeapAllocator(result4, arFunctor);
                }
            }
            cur = cur + 8;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    return true;
}
}   // namespace ns_ForEachLoadedNavmesh_FetchNavmeshInfo_BSTArrayHeapAllocator

// @f4 0x1407711f0  shared/pathfinding/pathing/Pathfind.cpp:1645
namespace ns_ForEachLoadedNavmesh_BSTArray {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    uint8_t pad60[0x8];
    void* m68; // +0x68
};

extern Object* tes_2;
int TES_GetExteriorBufferSize(void*);
void* TESObjectCELL_GetNavMeshArray(void*);
void* NavMeshArray_ForEachNonDeleted_BSTArray(void*, void*);

bool ForEachLoadedNavmesh_BSTArray(void* arFunctor)
{
    if (tes_2->m58 != 0)
    {
        void* result = TESObjectCELL_GetNavMeshArray(tes_2->m58);
        if (result == 0)
        {
            return true;
        }
        NavMeshArray_ForEachNonDeleted_BSTArray(result, arFunctor);
        return true;
    }
    int result3 = TES_GetExteriorBufferSize(tes_2);
    if (result3 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)result3;
        do
        {
            if ((*(void**)((uint8_t*)tes_2->m68 + cur)) != 0)
            {
                void* result4 = TESObjectCELL_GetNavMeshArray((*(void**)((uint8_t*)tes_2->m68 + cur)));
                if (result4 != 0)
                {
                    NavMeshArray_ForEachNonDeleted_BSTArray(result4, arFunctor);
                }
            }
            cur = cur + 8;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    return true;
}
}   // namespace ns_ForEachLoadedNavmesh_BSTArray

// @f4 0x140771290  shared/pathfinding/pathing/Pathfind.cpp:1645
namespace ns_ForEachLoadedNavmesh_BSTObjectArena {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();   // LockForRead
    void BSReadWriteLock_UnlockRead() throw();   // UnlockRead
};

struct BSAutoReadLock
{
    explicit BSAutoReadLock(BSReadWriteLock* l) throw() : lock(l) /* acquire */ { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock() throw() { if (lock) lock->BSReadWriteLock_UnlockRead(); }
    BSReadWriteLock* lock;
};

class NavMeshArray;

class TESObjectCELL
{
public:
    NavMeshArray* TESObjectCELL_GetNavMeshArray();   // GetNavMeshArray
};

struct TES
{
    char pad00[0x58];
    TESObjectCELL* pInteriorCell;     // 0x58
    char pad60[8];
    TESObjectCELL** pGridCells;       // 0x68

    uint32_t TES_GetExteriorBufferSize() throw();           // loaded grid cell count
};

struct FetchNavmeshPtr;

struct NonDeletedWrapper
{
    FetchNavmeshPtr* functor;
};

extern TES* tes_2;
extern BSReadWriteLock NavMeshArray_ArrayAccessLock;
void BSTArray_ForEach_BSTObjectArena(NavMeshArray* arr, NonDeletedWrapper* w) throw();

struct CellVisitor
{
    static void Visit(TESObjectCELL* cell, FetchNavmeshPtr& arFunctor) // one cell
    {
        NavMeshArray* arr = cell->TESObjectCELL_GetNavMeshArray();
        if (arr)
        {
            NonDeletedWrapper w = { &arFunctor };
            BSAutoReadLock guard(&NavMeshArray_ArrayAccessLock);
            BSTArray_ForEach_BSTObjectArena(arr, &w);
        }
    }
};

// addr: 0x140771290
// src: reasoned from PC_PDB_2019 0x140771290 (ForEachLoadedNavmesh)
bool ForEachLoadedNavmesh_BSTObjectArena(FetchNavmeshPtr& arFunctor)
{
    TESObjectCELL* cell = tes_2->pInteriorCell;
    if (cell)
    {
        CellVisitor::Visit(cell, arFunctor);
    }
    else
    {
        uint32_t n = tes_2->TES_GetExteriorBufferSize();
        for (uint32_t i = 0; i < n; i++)
        {
            TESObjectCELL* c = tes_2->pGridCells[i];
            if (c)
                CellVisitor::Visit(c, arFunctor);
        }
    }
    return true;
}
}   // namespace ns_ForEachLoadedNavmesh_BSTObjectArena

// @f4 0x140771380  shared/pathfinding/pathing/Pathfind.cpp:1645
namespace ns_ForEachLoadedNavmesh_FetchNavmeshPtrIntoScrapMap {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    uint8_t pad60[0x8];
    void* m68; // +0x68
};

extern Object* tes_2;
int TES_GetExteriorBufferSize(void*);
void* TESObjectCELL_GetNavMeshArray(void*);
void* NavMeshArray_ForEachNonDeleted_FetchNavmeshPtrIntoScrapMap(void*, void*);

bool ForEachLoadedNavmesh_FetchNavmeshPtrIntoScrapMap(void* arFunctor)
{
    if (tes_2->m58 != 0)
    {
        void* result = TESObjectCELL_GetNavMeshArray(tes_2->m58);
        if (result == 0)
        {
            return true;
        }
        NavMeshArray_ForEachNonDeleted_FetchNavmeshPtrIntoScrapMap(result, arFunctor);
        return true;
    }
    int result3 = TES_GetExteriorBufferSize(tes_2);
    if (result3 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)result3;
        do
        {
            if ((*(void**)((uint8_t*)tes_2->m68 + cur)) != 0)
            {
                void* result4 = TESObjectCELL_GetNavMeshArray((*(void**)((uint8_t*)tes_2->m68 + cur)));
                if (result4 != 0)
                {
                    NavMeshArray_ForEachNonDeleted_FetchNavmeshPtrIntoScrapMap(result4, arFunctor);
                }
            }
            cur = cur + 8;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    return true;
}
}   // namespace ns_ForEachLoadedNavmesh_FetchNavmeshPtrIntoScrapMap

// @f4 0x140771800  shared/pathfinding/navmesh/NavMeshArray.h:149
namespace ns_NavMeshArray_ForEachNonDeleted_BSTObjectArena {
extern unsigned char NavMeshArray_ArrayAccessLock[];

extern "C" void BSTArray_ForEach_BSTObjectArena(void* array, void* functor);
extern "C" void BSReadWriteLock_LockForRead(void* lock, void* arg2);
extern "C" void BSReadWriteLock_UnlockRead(void* lock);

// src: PC_PDB_2019 0x140771800
void NavMeshArray_ForEachNonDeleted_BSTObjectArena(void* array, void* arFunctor)
{
    void* savedArray = array;
    {
        void* wrapper = arFunctor;
        BSReadWriteLock_LockForRead(NavMeshArray_ArrayAccessLock, arFunctor);
        BSTArray_ForEach_BSTObjectArena(savedArray, &wrapper);
    }
    BSReadWriteLock_UnlockRead(NavMeshArray_ArrayAccessLock);
}
}   // namespace ns_NavMeshArray_ForEachNonDeleted_BSTObjectArena

// @f4 0x140771840  shared/pathfinding/navmesh/NavMeshArray.h:149
namespace ns_NavMeshArray_ForEachNonDeleted_FetchNavmeshPtrIntoScrapMap {
// src: PC_PDB_2019 0x140771840
struct NavMesh;


extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

struct NavMeshPtr {
    NavMesh* ptr;
};

struct NavMeshPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    NavMeshPtr* begin() { if (!size) return 0; return static_cast<NavMeshPtr*>(data); }
    NavMeshPtr* end() { if (!size) return 0; return static_cast<NavMeshPtr*>(data) + size; }
};

struct FetchNavmeshPtrIntoScrapMap {
    void* rMap;
};

struct NonDeletedWrapper {
    FetchNavmeshPtrIntoScrapMap* pFunctor;
};

int NavMeshArray_NonDeletedWrapper_FetchNavmeshPtrIntoScrapMap_operator_call(NonDeletedWrapper* apWrapper, NavMeshPtr* apPtr);

class NavMeshArray {
public:
    void NavMeshArray_ForEachNonDeleted_FetchNavmeshPtrIntoScrapMap(FetchNavmeshPtrIntoScrapMap& arFunctor);

    NavMeshPtrArray NavMeshes;
};

void NavMeshArray::NavMeshArray_ForEachNonDeleted_FetchNavmeshPtrIntoScrapMap(FetchNavmeshPtrIntoScrapMap& arFunctor)
{
    {
        NonDeletedWrapper wrapper;
        wrapper.pFunctor = &arFunctor;
        NavMeshArray_ArrayAccessLock.LockForRead();
        NavMeshPtr* it = NavMeshes.begin();
        NavMeshPtr* last = NavMeshes.end();
        for (; it != last; ++it) {
            if (NavMeshArray_NonDeletedWrapper_FetchNavmeshPtrIntoScrapMap_operator_call(&wrapper, it) != 1)
                break;
        }
    }
    NavMeshArray_ArrayAccessLock.UnlockRead();
}
}   // namespace ns_NavMeshArray_ForEachNonDeleted_FetchNavmeshPtrIntoScrapMap

// @f4 0x1407718c0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_Pathfind {
// Refcount at +0x08, first virtual releases the object. src: reasoned from lock inc/dec and the virtual call.
struct PathingCell {
    virtual void Destroy(int flags) = 0;
    volatile long refCount;
};

// 24-byte chained bucket: two key dwords, a refcounted pointer, then next.
// src: reasoned from the 24-byte stride and the compares at +0x00, +0x04 and +0x10.
struct PairHashEntry {
    uint32_t keyA;
    uint32_t keyB;
    PathingCell* value;
    PairHashEntry* next;
};

struct PathingCellInfo {
    uint32_t WorldSpaceID;
    uint32_t iCellKey;
};

// capacity at +0x04, sentinel at +0x10. src: reasoned from the mask and the chain end.
class PairHashMap {
public:
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    PairHashEntry* sentinel;

    bool BSTScatterTableKernel_GetAt_Pathfind(PairHashEntry* buckets, uint32_t hash, const PathingCellInfo* key, PathingCell** slot);
};

bool PairHashMap::BSTScatterTableKernel_GetAt_Pathfind(PairHashEntry* apTable, uint32_t auiHashValue, const PathingCellInfo* aKey, PathingCell** aValue) {
    PairHashEntry* found = nullptr;
    if (apTable) {
        PairHashEntry* entry = &apTable[auiHashValue & (capacity - 1u)];
        if (entry && entry->next) {
            do {
                if (entry->keyA == aKey->WorldSpaceID && entry->keyB == aKey->iCellKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry || entry == sentinel)
                    break;
            } while (true);
        }
    }

    bool hit = found != nullptr;
    if (hit) {
        PathingCell* next = found->value;
        PathingCell* prev = *aValue;
        if (next != prev) {
            if (next)
                _InterlockedIncrement(&next->refCount);
            *aValue = next;
            if (prev && _InterlockedDecrement(&prev->refCount) == 0)
                prev->Destroy(1);
        }
    }
    return hit;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Pathfind

// @f4 0x140771970  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_PathingCellInfo {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}


// Smart pointer that releases its object when the last reference goes away.
struct RefCountedPtr
{
    RefCountedObject* object;
};

// One slot of a hash table with a plain key and a reference-counted value.
struct HashEntry
{
    uint64_t key;         // 00
    RefCountedPtr value;  // 08
    HashEntry* next;      // 10
};

typedef void (*HashEntryVisitor)(HashEntry* entry, RefCountedPtr* value);

// Hash table of reference-counted objects.
struct HashTable
{
    uint32_t pad00;       // 00
    uint32_t capacity;    // 04
    uint32_t free;        // 08
    uint32_t good;        // 0C
    HashEntry* sentinel;  // 10
    uint64_t pad18;       // 18
    HashEntry* entries;   // 20
};

// Destroys every used slot (after handing it to the visitor) and optionally releases the slot storage.
void BSTScatterTableBase_KillTable_PathingCellInfo(HashTable* table, HashEntryVisitor aFunctor, bool abFreeMemory)
{
    HashEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                aFunctor(entry, &entry->value);
                RefCountedObject* object = entry->value.object;
                entry->next = 0;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    delete object;
                }
            }
            ++entry;
        }
        if (abFreeMemory) {
            HashEntry* storage = table->entries;
            GetMemoryManager().Deallocate(storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->free = table->capacity;
    table->good = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_PathingCellInfo

// @f4 0x140771a60  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSNavmesh_Pathfind {
struct BSNavmesh {
    virtual ~BSNavmesh();
    volatile long refCount;
};

struct Ptr {
    BSNavmesh* ptr;

    __forceinline Ptr& operator=(const Ptr& other) {
        BSNavmesh* old = ptr;
        BSNavmesh* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    Ptr(const Ptr& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry {
    uint32_t key;
    Ptr value;
    ScatterEntry* next;
    ScatterEntry(const uint32_t& newKey, const Ptr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSNavmesh(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const Ptr* value);
};

// src: PC_PDB_2019 0x140771a60
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const Ptr* aValue) {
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
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSNavmesh(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSNavmesh_Pathfind

// @f4 0x140771c20  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_Pathfind {
struct PathingCell {
    virtual ~PathingCell() = 0;
    volatile long refCount;
};
struct SmartVal {
    PathingCell* ptr;
    __forceinline SmartVal(const SmartVal& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }
    __forceinline SmartVal& operator=(const SmartVal& o) {
        PathingCell* np = o.ptr;
        PathingCell* op = ptr;
        if (np != op) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    delete op;
                }
            }
        }
        return *this;
    }
};
struct PathingCellInfo {
    uint32_t a;
    uint32_t b;
    __forceinline PathingCellInfo(const PathingCellInfo& o) : a(o.a), b(o.b) {}
    __forceinline bool operator==(const PathingCellInfo& o) const {
        return a == o.a && b == o.b;
    }
};
typedef SmartVal ScatterVal;
struct ScatterEntry {
    PathingCellInfo key;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(const PathingCellInfo& k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall BSTScatterTableKernel_GetNewEntry_PathingCellInfo(void* table, ScatterEntry* entries);
void __fastcall BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x140771c20
    bool SetAt(ScatterEntry* entries, uint32_t hash, const PathingCellInfo& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const PathingCellInfo& aKey, const ScatterVal& aValue, void* arPreviousValueHandler) {
    (void)arPreviousValueHandler;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            new (slot) ScatterEntry(aKey, aValue, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key == aKey) {
                    cur->val = aValue;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_PathingCellInfo(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_uint64(&homeHash, *reinterpret_cast<const uint64_t*>(&slot->key), 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(aKey, aValue, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(aKey, aValue, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_Pathfind

// @f4 0x140771e20  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_Pathfind {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSNavmesh_Pathfind(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSNavmesh(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_Pathfind(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSNavmesh_Pathfind(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSNavmesh(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_Pathfind

// @f4 0x140771eb0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_Pathfind {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_Pathfind(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_PathingCellInfo(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_Pathfind(ScatterTableHeader20* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_Pathfind(table, table->entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_PathingCellInfo(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_Pathfind

// @f4 0x140771f40  bscore/bstarrayalg.inl:372
namespace ns_SortedFind_BSNavmeshInfo {
class BSNavmeshInfo;

struct NavmeshInfoArray
{
    void* allocatorState;
    BSNavmeshInfo const** data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
    uint32_t pad1C;
};

struct NavmeshInfoCompareFunctor
{
    int32_t operator()(BSNavmeshInfo const* const& a, BSNavmeshInfo const* const& b) const
    {
        if (a > b)
            return 1;
        if (b <= a)
            return 0;
        return -1;
    }
};

uint32_t SortedFind_BSNavmeshInfo(const NavmeshInfoArray& arArray, BSNavmeshInfo const* const& arValue,
                       const NavmeshInfoCompareFunctor& arFunctor)
{
    bool found = false;
    uint32_t index = 0xFFFFFFFF;
    int32_t low = 0;

    if (arArray.size == 0)
    {
        index = 0;
    }
    else
    {
        int32_t high = static_cast<int32_t>(arArray.size) - 1;
        while (low <= high && index == 0xFFFFFFFF)
        {
            int32_t mid = low + ((high - low) >> 1);
            int32_t cmp = arFunctor(arValue, arArray.data[static_cast<uint32_t>(mid)]);
            if (cmp > 0)
            {
                low = mid + 1;
            }
            else if (cmp == 0)
            {
                index = static_cast<uint32_t>(mid);
                found = true;
            }
            else
            {
                high = mid - 1;
            }
        }
        if (index == 0xFFFFFFFF)
        {
            index = static_cast<uint32_t>(low);
        }
    }

    return found ? index : 0xFFFFFFFF;
}
}   // namespace ns_SortedFind_BSNavmeshInfo

// @f4 0x140771fe0  bscore/bstarrayalg.inl:381
namespace ns_SortedFind_BSNavmeshInfo_BSScrapArrayAllocator {
struct SortedArray
{
    char pad00[8];
    uint64_t* data;     // 0x08
    char pad10[8];
    uint32_t size;      // 0x18
};

static inline int Compare(uint64_t a, uint64_t b) { int r = 0; if (a > b) r = 1; else if (b > a) r = -1; return r; }
// Binary search for key; returns its index or 0xFFFFFFFF.
uint32_t SortedFind_BSNavmeshInfo_BSScrapArrayAllocator(SortedArray* arArray, const uint64_t* arValue)
{
    uint32_t index = 0xffffffff;
    bool found = false;
    int lo = 0;
    if (arArray->size == 0)
    {
        index = lo;
    }
    else
    {
        int hi = arArray->size - 1;
        if (hi >= 0)
        {
            do
            {
                if (index != 0xffffffff)
                    break;
                uint64_t kv = *arValue;
                uint32_t mid = lo + ((hi - lo) >> 1);
                uint64_t k = arArray->data[mid];
                int c = Compare(kv, k);
                if (c > 0)
                    lo = mid + 1;
                else if (c < 0)
                    hi = mid - 1;
                else
                {
                    index = mid;
                    found = true;
                }
            } while (lo <= hi);
        }
        if (index == 0xffffffff)
            index = lo;
    }
    return found ? index : 0xffffffff;
}
}   // namespace ns_SortedFind_BSNavmeshInfo_BSScrapArrayAllocator

// @f4 0x140772080  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_BSNavmeshInfo {
class SortedArray;

extern int32_t FindFirstGreaterEqualSorted_BSNavmeshInfo(const SortedArray* entries, const uint64_t& entry);
extern void BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Insert(SortedArray* entries, uint32_t index, const uint64_t& entry);

int32_t SortedInsert_BSNavmeshInfo(SortedArray* arArray, const uint64_t& arValue)
{
    const int32_t index = FindFirstGreaterEqualSorted_BSNavmeshInfo(arArray, arValue);
    if (index != -1)
        BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_BSNavmeshInfo

// @f4 0x1407720c0  bscore/bstarrayalg.inl:346
namespace ns_SortedInsert_BSNavmeshInfo_BSScrapArrayAllocator {
class BSNavmeshInfo;
typedef const BSNavmeshInfo* NavmeshInfoPointer;

class ScrapHeap;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x1407720c0
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Insert(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<NavmeshInfoPointer, BSScrapArrayAllocator>&, const NavmeshInfoPointer&);
}   // namespace ns_SortedInsert_BSNavmeshInfo_BSScrapArrayAllocator

// @f4 0x140772170  bspathfinding/BSPathfind.h:76
namespace ns_BSPathfindingTemporary_BSPathingSolution_ctor {
extern "C" void BSPathingSolution_ctor(void* self);
extern "C" void* BSPathfindingTemporary_BSPathingSolution_vftable;

extern "C" BSPathfindingTemporary* BSPathfindingTemporary_BSPathingSolution_ctor(BSPathfindingTemporary* self)
{
    BSPathingSolution_ctor(reinterpret_cast<uint8_t*>(self) + 8);
    self->vtable = &BSPathfindingTemporary_BSPathingSolution_vftable;
    _InterlockedIncrement(&self->refCount);
    return self;
}
}   // namespace ns_BSPathfindingTemporary_BSPathingSolution_ctor

// @f4 0x1407721b0  bspathfinding/BSPathfind.h:76
namespace ns_BSPathfindingTemporary_PathingRequest_ctor {
extern unsigned char BSPathfindingTemporary_PathingRequest_vftable[];

struct Object
{
    unsigned char* unknown000;
    long refCount;
};

void PathingRequest_ctor(void* object);

Object* BSPathfindingTemporary_PathingRequest_ctor(Object* object)
{
    PathingRequest_ctor(object);
    object->unknown000 = BSPathfindingTemporary_PathingRequest_vftable;
    InterlockedIncrement(&object->refCount);
    return object;
}
}   // namespace ns_BSPathfindingTemporary_PathingRequest_ctor

// @f4 0x1407721e0  bspathfinding/BSPathfind.h:76
namespace ns_BSPathfindingTemporary_PathingRequestClosePoint_ctor {
extern unsigned char BSPathfindingTemporary_PathingRequestClosePoint_vftable[];

struct Object
{
    unsigned char* unknown000;
    long refCount;
};

void PathingRequestClosePoint_ctor(void* object);

Object* BSPathfindingTemporary_PathingRequestClosePoint_ctor(Object* object)
{
    PathingRequestClosePoint_ctor(object);
    object->unknown000 = BSPathfindingTemporary_PathingRequestClosePoint_vftable;
    InterlockedIncrement(&object->refCount);
    return object;
}
}   // namespace ns_BSPathfindingTemporary_PathingRequestClosePoint_ctor

// @f4 0x140772210  bspathfinding/BSPathfind.h:76
namespace ns_BSPathfindingTemporary_PathingRequestSafeStraightLine_ctor {
extern unsigned char BSPathfindingTemporary_PathingRequestSafeStraightLine_vftable[];

struct Object
{
    unsigned char* unknown000;
    long refCount;
};

void PathingRequestSafeStraightLine_ctor(void* object);

Object* BSPathfindingTemporary_PathingRequestSafeStraightLine_ctor(Object* object)
{
    PathingRequestSafeStraightLine_ctor(object);
    object->unknown000 = BSPathfindingTemporary_PathingRequestSafeStraightLine_vftable;
    InterlockedIncrement(&object->refCount);
    return object;
}
}   // namespace ns_BSPathfindingTemporary_PathingRequestSafeStraightLine_ctor

// @f4 0x140772240  bscore/BSScrapArray.inl:48
void BSTArray_float_BSScrapArrayAllocator_ctor_Pathfind(void* apThis);

void* BSScrapArray_float_ctor_Pathfind(void* apThis)
{
	BSTArray_float_BSScrapArrayAllocator_ctor_Pathfind(apThis);
	return apThis;
}

// @f4 0x140772260  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSNavmeshInfo_ctor_Pathfind {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSNavmeshInfo_ctor_Pathfind();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSNavmeshInfo_ctor_Pathfind()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSNavmeshInfo_ctor_Pathfind

// @f4 0x140772290  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_BSFastNavmeshEdgeHandle_ctor_uint_Pathfind {
void BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_uint_Pathfind(void* apThis);

void* BSScrapArray_BSFastNavmeshEdgeHandle_ctor_uint(void* apThis)
{
	BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_uint_Pathfind(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_BSFastNavmeshEdgeHandle_ctor_uint_Pathfind

// @f4 0x1407722b0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSFastNavmeshEdgeHandle_ctor_Pathfind {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSFastNavmeshEdgeHandle_ctor_Pathfind();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSFastNavmeshEdgeHandle_ctor_Pathfind()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSFastNavmeshEdgeHandle_ctor_Pathfind

// @f4 0x1407722e0  bscore/BSScrapArray.inl:48
void BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_ctor_uint(void* apThis);

void* BSScrapArray_BSFastNavmeshTriLocation_ctor_uint(void* apThis)
{
	BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_ctor_uint(apThis);
	return apThis;
}

// @f4 0x140772300  bscore/BSTArray.inl:72
namespace ns_BSTArray_float_BSScrapArrayAllocator_ctor_Pathfind {
extern "C" {
    extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
    void __fastcall BSTArrayBase_ctor(void* scrap);
    bool __fastcall BSTArrayBase_InitialReserve(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct Functor {
    void* vtbl;
    void* target;
};

struct Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
Arr* __fastcall Arr::InitCap(uint32_t aiReserveSize, uint32_t aiInitialSize) {
    data = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&size);
    Functor fn;
    fn.vtbl = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    size = 0;
    fn.target = this;
    if (BSTArrayBase_InitialReserve(&size, &fn, (aiReserveSize > aiInitialSize) ? aiReserveSize : aiInitialSize, 4)) {
        if (aiInitialSize != 0) {
            size = aiInitialSize;
        }
    }
    return this;
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_ctor_Pathfind

// @f4 0x140772390  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_ctor_Pathfind {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_ctor_Pathfind();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_ctor_Pathfind()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_ctor_Pathfind

// @f4 0x1407723c0  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_PathingCell {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, aiReserveSize, 0x10);
    return fields;
}
}   // namespace ns_BSTArray_ctor_PathingCell

// @f4 0x140772420  bscore/BSTArray.inl:72
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_uint_Pathfind {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" bool BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

struct BSScrapArrayAllocator {
    uint64_t pScrapHeap;
    uint64_t pBuffer;
    uint32_t uiAllocSize;
    uint32_t unk14;
    uint32_t size;
};

struct Functor {
    void* vtable;
    void* allocator;
};

extern "C" BSScrapArrayAllocator* BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_uint_Pathfind(BSScrapArrayAllocator* self, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    self->pScrapHeap = 0;
    self->pBuffer = 0;
    self->uiAllocSize = 0;
    BSTArrayBase_ctor(&self->size);
    Functor functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t allocCount = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    self->size = 0;
    functor.allocator = self;
    bool ok = BSTArrayBase_InitialReserve(&self->size, &functor, allocCount, 0x18);
    if (ok && aiInitialSize != 0) {
        self->size = aiInitialSize;
    }
    return self;
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_uint_Pathfind

// @f4 0x1407724b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_Pathfind {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_Pathfind();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_Pathfind()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_Pathfind

// @f4 0x1407724e0  bscore/BSTArray.inl:72
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_ctor_Pathfind {
extern "C" {
    extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
    void __fastcall BSTArrayBase_ctor(void* scrap);
    bool __fastcall BSTArrayBase_InitialReserve(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct Functor {
    void* vtbl;
    void* target;
};

struct Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
Arr* __fastcall Arr::InitCap(uint32_t aiReserveSize, uint32_t aiInitialSize) {
    data = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&size);
    Functor fn;
    fn.vtbl = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    size = 0;
    fn.target = this;
    if (BSTArrayBase_InitialReserve(&size, &fn, (aiReserveSize > aiInitialSize) ? aiReserveSize : aiInitialSize, 32)) {
        if (aiInitialSize != 0) {
            size = aiInitialSize;
        }
    }
    return this;
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_ctor_Pathfind

// @f4 0x140772590  bscore/BSTScatterTable.h:1679
void BSTScatterTableBase_ctor_PathingCellInfo(void* apThis);

void* BSTDefaultScatterTable_ctor_PathingCellInfo(void* apThis)
{
	BSTScatterTableBase_ctor_PathingCellInfo(apThis);
	return apThis;
}

// @f4 0x1407725c0  bscore/bsthashmap.h:455
namespace ns_BSTHashMap_ctor_PathingCellInfo {
void BSTScatterTableBase_ctor_PathingCellInfo(void*);

void* BSTHashMap_ctor_PathingCellInfo(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_PathingCellInfo(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMap_ctor_PathingCellInfo

// @f4 0x1407725e0  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_PathingCellInfo {
void BSTScatterTableBase_ctor_PathingCellInfo(void*);

void* BSTHashMapBase_ctor_PathingCellInfo(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_PathingCellInfo(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_PathingCellInfo

// @f4 0x140772600  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_PathingCellInfo {
void BSTScatterTableBase_ctor_PathingCellInfo(void* apThis);

void* BSTScatterTable_ctor_PathingCellInfo(void* apThis)
{
	BSTScatterTableBase_ctor_PathingCellInfo(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_PathingCellInfo

// @f4 0x140772620  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_PathingCellInfo {
extern char BSTScatterTableKernel_deadbeef_PathingCellInfo;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor_PathingCellInfo(Table* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < auiSize) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &BSTScatterTableKernel_deadbeef_PathingCellInfo;
    Entry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (auiSize != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_PathingCellInfo

// @f4 0x140772ad0
namespace ns_PathingCoverLocation_ctor_Pathfind {

// src: PDB 1.10.155
struct PathingCoverLocation
{
    void *__vftable;                // 0x00
    BSPathingLocation CellLoc;      // 0x08
    NiPoint3 LeftVertex;            // 0x38
    NiPoint3 RightVertex;           // 0x44
    NiPoint3 EdgeDirection;         // 0x50
    unsigned __int8 cCoverHeight;   // 0x5c
    bool bStandCover;               // 0x5d
    bool bHigherThanCrouch;         // 0x5e
    bool bLeftEdgeOpen;             // 0x5f
    bool bRightEdgeOpen;            // 0x60
    unsigned __int8 cEdge;          // 0x61
    unsigned __int8 cState;         // 0x62
};

extern const unsigned char PathingCoverLocation_vftable[];
void BSPathingLocation_ctor_2(BSPathingLocation *self, const BSPathingLocation *that);

// PathingCoverLocation::PathingCoverLocation  // src: PDB 1.10.155
PathingCoverLocation *PathingCoverLocation_ctor_Pathfind(PathingCoverLocation *self, const PathingCoverLocation *that)
{
    const BSPathingLocation *thatCell = that != nullptr
        ? (const BSPathingLocation *)((const char *)that + 8)
        : nullptr;
    BSPathingLocation_ctor_2((BSPathingLocation *)((char *)self + 8), thatCell);
    self->__vftable = (void *)PathingCoverLocation_vftable;
    self->LeftVertex.x = that->LeftVertex.x;
    self->LeftVertex.y = that->LeftVertex.y;
    self->LeftVertex.z = that->LeftVertex.z;
    self->RightVertex.x = that->RightVertex.x;
    self->RightVertex.y = that->RightVertex.y;
    self->RightVertex.z = that->RightVertex.z;
    self->EdgeDirection.x = that->EdgeDirection.x;
    self->EdgeDirection.y = that->EdgeDirection.y;
    self->EdgeDirection.z = that->EdgeDirection.z;
    self->cCoverHeight = that->cCoverHeight;
    self->bStandCover = that->bStandCover;
    self->bHigherThanCrouch = that->bHigherThanCrouch;
    self->bLeftEdgeOpen = that->bLeftEdgeOpen;
    self->bRightEdgeOpen = that->bRightEdgeOpen;
    self->cEdge = that->cEdge;
    self->cState = that->cState;
    return self;
}
}   // namespace ns_PathingCoverLocation_ctor_Pathfind

// @f4 0x140772bf0  bspathfinding/BSPathfind.h:92
namespace ns_BSPathfindingTemporary_PathingRequestClosePoint_dtor {
struct Object;
class IValidateGoalFunctor;


struct Object
{
	void** pVtable;
	volatile long u8;
	char pad0c[0x134];
	IValidateGoalFunctor* p140;
	BSPathingLocation k148;
};

class IValidateGoalFunctor
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern void* BSPathfindingTemporary_PathingRequestClosePoint_vftable[];
void BSPathingLocation_dtor(void*);
void PathingRequest_dtor(Object*);

void BSPathfindingTemporary_PathingRequestClosePoint_dtor(Object* apThis)
{
	apThis->pVtable = BSPathfindingTemporary_PathingRequestClosePoint_vftable;
	_InterlockedDecrement(&apThis->u8);
	BSPathingLocation_dtor(&apThis->k148);
	IValidateGoalFunctor* p1402 = apThis->p140;
	if (p1402)
	{
	if (!_InterlockedDecrement(&p1402->u8))
	{
	p1402->V0(1);
	}
	}
	PathingRequest_dtor(apThis);
}
}   // namespace ns_BSPathfindingTemporary_PathingRequestClosePoint_dtor

// @f4 0x140772c50  bspathfinding/BSPathfind.h:92
namespace ns_BSPathfindingTemporary_PathingRequestSafeStraightLine_dtor {
extern "C" void* BSPathfindingTemporary_PathingRequestSafeStraightLine_vftable;
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void PathingRequest_dtor(void* self);


struct Cls {
    void* vtable;
    volatile long refCount;
    uint8_t unk0c[0x134];
    void* ptr140;
    uint8_t unk148[0x148];
};

extern "C" void BSPathfindingTemporary_PathingRequestSafeStraightLine_dtor(Cls* self)
{
    self->vtable = &BSPathfindingTemporary_PathingRequestSafeStraightLine_vftable;
    _InterlockedDecrement(&self->refCount);
    BSPathingLocation_dtor(self->unk148);
    RefCounted* p = static_cast<RefCounted*>(self->ptr140);
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            delete reinterpret_cast<IValidateGoalFunctor*>(p);
        }
    }
    PathingRequest_dtor(self);
}
}   // namespace ns_BSPathfindingTemporary_PathingRequestSafeStraightLine_dtor

// @f4 0x140772cb0
namespace ns_BSScrapArray_float_dtor {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<float, BSScrapArrayAllocator>
struct FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_float_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void FloatArrayScrap::BSScrapArray_float_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_float_dtor

// @f4 0x140772ce0
namespace ns_BSScrapArray_BSFastNavmeshEdgeHandle_dtor {
struct BSFastNavmeshEdgeHandle;  // BSFastNavmeshEdgeHandle
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>
struct BSFastNavmeshEdgeHandleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSFastNavmeshEdgeHandle_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSFastNavmeshEdgeHandleArrayScrap::BSScrapArray_BSFastNavmeshEdgeHandle_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSFastNavmeshEdgeHandle_dtor

// @f4 0x140772d10
namespace ns_BSScrapArray_BSFastNavmeshTriLocation_dtor {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>
struct BSFastNavmeshTriLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSFastNavmeshTriLocation_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSFastNavmeshTriLocationArrayScrap::BSScrapArray_BSFastNavmeshTriLocation_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSFastNavmeshTriLocation_dtor

// @f4 0x140772d40  bscore/BSTArray.inl:155
namespace ns_BSTArray_float_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_float_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_float_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_dtor

// @f4 0x140772d70  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PathingCell {
struct PathingCell {
    virtual void DeleteThis(uint32_t flags);
    uint32_t uiRefCount;
};

struct RefCountedEntry {
    void* key;
    PathingCell* value;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

void BSTArray_dtor_PathingCell(RefCountedArray* array)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedEntry* entry = static_cast<RefCountedEntry*>(array->allocator.data);
            do {
                PathingCell* object = entry->value;
                if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_dtor_PathingCell

// @f4 0x140772df0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_dtor

// @f4 0x140772e20  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_dtor

// @f4 0x140773090
namespace ns_PathingRequestClosePoint_dtor {
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void PathingRequest_dtor(void* self);

struct RefCounted {
    const void* vtable;
    volatile long refCount;
};

extern "C" void PathingRequestClosePoint_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSPathingLocation_dtor(p + 0x148);
    RefCounted* obj = *reinterpret_cast<RefCounted**>(p + 0x140);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*ReleaseFunc)(RefCounted*, int);
            ReleaseFunc func = *reinterpret_cast<ReleaseFunc*>(const_cast<void*>(obj->vtable));
            func(obj, 1);
        }
    }
    PathingRequest_dtor(self);
}
}   // namespace ns_PathingRequestClosePoint_dtor

// @f4 0x1407730e0
namespace ns_PathingRequestSafeStraightLine_dtor {
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void PathingRequest_dtor(void* self);

struct RefCounted {
    const void* vtable;
    volatile long refCount;
};

extern "C" void PathingRequestSafeStraightLine_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSPathingLocation_dtor(p + 0x148);
    RefCounted* obj = *reinterpret_cast<RefCounted**>(p + 0x140);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*ReleaseFunc)(RefCounted*, int);
            ReleaseFunc func = *reinterpret_cast<ReleaseFunc*>(const_cast<void*>(obj->vtable));
            func(obj, 1);
        }
    }
    PathingRequest_dtor(self);
}
}   // namespace ns_PathingRequestSafeStraightLine_dtor

// @f4 0x140773120  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_PathingCell_BSTSmartPointerIntrusiveRefCount_Pathfind {
// A reference-counted object; slot 0 is its deleting destructor.
struct PathingCell {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    PathingCell* object;

    SmartPointer* BSTSmartPointer_operator_assign_PathingCell_BSTSmartPointerIntrusiveRefCount_Pathfind(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_PathingCell_BSTSmartPointerIntrusiveRefCount_Pathfind(const SmartPointer& aRhs)
{
    PathingCell* newObject = aRhs.object;
    PathingCell* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->uiRefCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->uiRefCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PathingCell_BSTSmartPointerIntrusiveRefCount_Pathfind

// @f4 0x140773160  bssystem/BSTSmartPointer.h:175
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_PathingCell_BSTSmartPointerIntrusiveRefCount_Pathfind_2(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_PathingCell_BSTSmartPointerIntrusiveRefCount_Pathfind_2(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}

// @f4 0x1407731a0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_PathingSpace_BSTSmartPointerIntrusiveRefCount {
struct PathingSpace
{
    virtual void GetType();
    virtual void IsEqual();
    virtual void GetFlightMaximumHeightAtPosition();
    virtual void unk18(int mode);

    uint32_t uiRefCount;
};

struct RefSlot
{
    PathingSpace* object;
};

RefSlot* BSTSmartPointer_operator_assign_PathingSpace_BSTSmartPointerIntrusiveRefCount(RefSlot* slot, PathingSpace* apRhs)
{
    PathingSpace* previous = slot->object;

    if (apRhs != previous)
    {
        if (apRhs != 0)
            _InterlockedIncrement((long*)&apRhs->uiRefCount);

        slot->object = apRhs;

        if (previous != 0 && _InterlockedDecrement((long*)&previous->uiRefCount) == 0)
            previous->unk18(1);
    }

    return slot;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PathingSpace_BSTSmartPointerIntrusiveRefCount

// @f4 0x140773690  shared/pathfinding/pathing/Pathfind.cpp:1032
namespace ns_FetchConnectedNavmeshinfoFunctor_BSScrapArrayAllocator_operator_call {
// addr: 0x140773690
// src: Fallout 4 PC_PDB_2019 0x140773690

class BSScrapArrayAllocator;
class BSNavmeshInfo;

struct NavmeshInfoArray {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
    uint32_t pad14;
    BSTArrayBase base;

    const BSNavmeshInfo** GetData() const { return static_cast<const BSNavmeshInfo**>(pBuffer); }

    uint32_t Find(const BSNavmeshInfo* apItem) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i) {
            if (GetData()[i] == apItem)
                index = i;
        }
        return index;
    }

    uint32_t Add(const BSNavmeshInfo* apItem)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(this));
        uint32_t index = base.AddUninitialized(functor, uiBufferSize, sizeof(const BSNavmeshInfo*));
        ::new (&GetData()[index]) const BSNavmeshInfo*(apItem);
        return index;
    }
};

struct FetchConnectedNavmeshinfoFunctor {
    NavmeshInfoArray* pArray;

    uint32_t FetchConnectedNavmeshinfoFunctor_BSScrapArrayAllocator_operator_call(const BSNavmeshInfo& arInfo);
};

uint32_t FetchConnectedNavmeshinfoFunctor::FetchConnectedNavmeshinfoFunctor_BSScrapArrayAllocator_operator_call(const BSNavmeshInfo& arInfo)
{
    uint32_t result = 0;
    if (pArray->Find(&arInfo) == 0xFFFFFFFF) {
        pArray->Add(&arInfo);
        result = 1;
    }
    return result;
}
}   // namespace ns_FetchConnectedNavmeshinfoFunctor_BSScrapArrayAllocator_operator_call

// @f4 0x140773730  shared/pathfinding/pathing/Pathfind.cpp:1032
namespace ns_FetchConnectedNavmeshinfoFunctor_BSTArrayHeapAllocator_operator_call {
class BSNavmeshInfo;

struct NavmeshInfoArray {
    void* data;
    uint32_t capacity;
    uint32_t pad_c;
    uint32_t size;

    const BSNavmeshInfo** GetData() const { return static_cast<const BSNavmeshInfo**>(data); }

    uint32_t Find(const BSNavmeshInfo* apItem) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i) {
            if (GetData()[i] == apItem)
                index = i;
        }
        return index;
    }

    uint32_t Add(const BSNavmeshInfo* apItem)
    {
        BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>((uint8_t*)this + 0x10);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(this));
        uint32_t index = base->AddUninitialized(functor, capacity, sizeof(const BSNavmeshInfo*));
        ::new (&GetData()[index]) const BSNavmeshInfo*(apItem);
        return index;
    }
};

struct FetchConnectedNavmeshinfoFunctor {
    NavmeshInfoArray* pArray;

    uint32_t FetchConnectedNavmeshinfoFunctor_BSTArrayHeapAllocator_operator_call(const BSNavmeshInfo& arInfo);
};

uint32_t FetchConnectedNavmeshinfoFunctor::FetchConnectedNavmeshinfoFunctor_BSTArrayHeapAllocator_operator_call(const BSNavmeshInfo& arInfo)
{
    uint32_t result = 0;
    if (pArray->Find(&arInfo) == 0xFFFFFFFF) {
        pArray->Add(&arInfo);
        result = 1;
    }
    return result;
}
}   // namespace ns_FetchConnectedNavmeshinfoFunctor_BSTArrayHeapAllocator_operator_call

// @f4 0x1407737d0  shared/pathfinding/pathing/Pathfind.cpp:1600
namespace ns_FetchNavmeshInfo_BSScrapArrayAllocator_operator_call {
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                 // 0x00
    void** data;                // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapPtrArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

void* BSNavmesh_QNavmeshInfo(void* value);

int FetchNavmeshInfo_BSScrapArrayAllocator_operator_call(ScrapPtrArray** self, void** aspNavmesh)
{
    void* value = BSNavmesh_QNavmeshInfo(*aspNavmesh);
    ScrapPtrArray* array = *self;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        void** item = array->data + index;
        if (item)
            *item = value;
    }
    return BSContainer::Continue;
}
}   // namespace ns_FetchNavmeshInfo_BSScrapArrayAllocator_operator_call

// @f4 0x140773850  shared/pathfinding/pathing/Pathfind.cpp:1600
namespace ns_FetchNavmeshInfo_BSTArrayHeapAllocator_operator_call {
struct Resolved;
struct SourceItem {
    void* source;
};
Resolved* BSNavmesh_QNavmeshInfo(void* source);

struct ResolvedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ResolveCollector {
    uint32_t FetchNavmeshInfo_BSTArrayHeapAllocator_operator_call(SourceItem* item);

    ResolvedArray* results;
};

// Resolves the item and appends it; always continues.
uint32_t ResolveCollector::FetchNavmeshInfo_BSTArrayHeapAllocator_operator_call(SourceItem* aspNavmesh) {
    Resolved* resolved = BSNavmesh_QNavmeshInfo(aspNavmesh->source);
    ResolvedArray* array = results;
    uint32_t index = array->base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), array->allocator.capacity, sizeof(Resolved*));
    if (index != 0xffffffff) {
        Resolved** slot = static_cast<Resolved**>(array->allocator.data) + index;
        if (slot) {
            *slot = resolved;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_FetchNavmeshInfo_BSTArrayHeapAllocator_operator_call

// @f4 0x1407738d0  shared/pathfinding/pathing/Pathfind.cpp:1574
struct FetchNavmeshPtr_operator_call_BSTArray_Element {
    uint8_t base[8];
    volatile long refCount;
};

struct FetchNavmeshPtr_operator_call_BSTArray_Pointer {
    FetchNavmeshPtr_operator_call_BSTArray_Element* object;
};

struct FetchNavmeshPtr_operator_call_BSTArray_Array {
    FetchNavmeshPtr_operator_call_BSTArray_Pointer* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;
};

// Appends a smart pointer to the heap-allocated array, taking a reference on its object; always reports success.
uint32_t FetchNavmeshPtr_operator_call_BSTArray(FetchNavmeshPtr_operator_call_BSTArray_Array** arrayPointer, const FetchNavmeshPtr_operator_call_BSTArray_Pointer* value)
{
    FetchNavmeshPtr_operator_call_BSTArray_Array* array = *arrayPointer;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff) {
        FetchNavmeshPtr_operator_call_BSTArray_Pointer* slot = &array->data[index];
        if (slot) {
            slot->object = value->object;
            if (value->object) {
                _InterlockedIncrement(&value->object->refCount);
            }
        }
    }
    return 1;
}

// @f4 0x140773940  shared/pathfinding/pathing/Pathfind.cpp:1574
namespace ns_FetchNavmeshPtr_operator_call_BSTObjectArena {
extern "C" void* BSTObjectArena_Reserve_BSNavmesh(void* self);


extern "C" int32_t FetchNavmeshPtr_operator_call_BSTObjectArena(void** self, RefCounted** aspNavmesh)
{
    void* result = BSTObjectArena_Reserve_BSNavmesh(*self);
    if (result != nullptr) {
        RefCounted* value = *aspNavmesh;
        *reinterpret_cast<RefCounted**>(result) = value;
        RefCounted* reloaded = *aspNavmesh;
        if (reloaded != nullptr) {
            _InterlockedIncrement(&reloaded->refCount);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_FetchNavmeshPtr_operator_call_BSTObjectArena

// @f4 0x140773980  shared/pathfinding/navmesh/NavMeshArray.h:127
namespace ns_NavMeshArray_NonDeletedWrapper_operator_call_BSScrapArrayAllocator {
// addr: 0x140773980
// src: Fallout 4 PC_PDB_2019 0x140773980


struct NiRefObject {
    virtual void DeleteThis(int aiFlags);
    long m_uiRefCount;

    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis(1);
    }
};

struct BSNavmesh : NiRefObject {
};

struct TESForm {
    virtual void V00();
    char pad08[0x08];
    uint32_t iFormFlags;
    char pad14[0x28 - 0x14];

    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
};

struct NavMesh : TESForm, BSNavmesh {
};

template <class T>
struct NiPointer {
    T* m_pObject;

    NiPointer(T* apObject) : m_pObject(apObject) {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    template <class U>
    NiPointer(const NiPointer<U>& aspObject) : m_pObject(aspObject.m_pObject) {
        if (aspObject.m_pObject)
            _InterlockedIncrement(&aspObject.m_pObject->m_uiRefCount);
    }
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

struct NavmeshInfo;

// NavMeshInfoMap lookup
NavmeshInfo* BSNavmesh_QNavmeshInfo(BSNavmesh* apNavmesh) throw();

struct InfoArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;

    void Add(NavmeshInfo* item) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(this));
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(void*));
        if (index != 0xFFFFFFFF)
            ::new (&static_cast<NavmeshInfo**>(data)[index]) NavmeshInfo*(item);
    }
};

struct FetchNavmeshInfo {
    InfoArray* pArray;
};

struct NonDeletedWrapper {
    FetchNavmeshInfo* pFunctor;

    uint32_t NavMeshArray_NonDeletedWrapper_operator_call_BSScrapArrayAllocator(const NiPointer<NavMesh>& aspNavmesh) throw();
};

uint32_t NonDeletedWrapper::NavMeshArray_NonDeletedWrapper_operator_call_BSScrapArrayAllocator(const NiPointer<NavMesh>& aspNavmesh) throw()
{
    if (!aspNavmesh.m_pObject->IsDeleted()) {
        NiPointer<BSNavmesh> spNavmesh(aspNavmesh);
        FetchNavmeshInfo* pFetch = pFunctor;
        NavmeshInfo* pInfo = BSNavmesh_QNavmeshInfo(spNavmesh.m_pObject);
        pFetch->pArray->Add(pInfo);
    }
    return BSContainer::Continue;
}
}   // namespace ns_NavMeshArray_NonDeletedWrapper_operator_call_BSScrapArrayAllocator

// @f4 0x140773d90  shared/pathfinding/pathing/Pathfind.cpp:1625
namespace ns_FetchNavmeshPtrIntoScrapMap_operator_call {
class BSNavmesh {
public:
    virtual void Dummy0();
    virtual uint32_t GetHash();
};

struct ScatterTable {
    char pad00[0x20];
    void* entries;                  // 0x20

    void Rehash();
};

struct Inner {
    char pad00[8];
    ScatterTable table;   // 0x08
};

struct Owner {
    Inner* inner;         // 0x00

    uint32_t FetchNavmeshPtrIntoScrapMap_operator_call(BSNavmesh** key);
};

void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t hash, uint32_t seed) throw();
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSNavmesh_Pathfind(ScatterTable* table, void* entries, uint32_t index, uint32_t* hash, BSNavmesh** key, void* out) throw();

uint32_t Owner::FetchNavmeshPtrIntoScrapMap_operator_call(BSNavmesh** key)
{
    bool slot;
    uint32_t hash = (*key)->GetHash();
    ScatterTable* t = &inner->table;
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, hash, 0);
    uint32_t index = result;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSNavmesh_Pathfind(t, t->entries, index, &hash, key, &slot))
        t->Rehash();
    return BSContainer::Continue;
}
}   // namespace ns_FetchNavmeshPtrIntoScrapMap_operator_call

// @f4 0x140773e70
namespace ns_BSPathfindingTemporary_BSPathingSolution_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSPathfindingTemporary_BSPathingSolution_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSPathingSolution_dtor(Object2*, int);

void* BSPathfindingTemporary_BSPathingSolution_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSPathfindingTemporary_BSPathingSolution_vftable;
    Object2* sub = (Object2*)&apArg1->m8;
    _InterlockedDecrement((long*)&sub->m0);
    BSPathingSolution_dtor(sub, apArg2);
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
}   // namespace ns_BSPathfindingTemporary_BSPathingSolution_scalar_deleting_dtor

// @f4 0x140773ee0
namespace ns_BSPathfindingTemporary_PathingRequest_scalar_deleting_dtor {
extern "C" void PathingRequest_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSPathfindingTemporary_PathingRequest_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct BSPathfindingTemporary_PathingRequest {
    void* vtable;
    volatile long refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

extern "C" BSPathfindingTemporary_PathingRequest* BSPathfindingTemporary_PathingRequest_scalar_deleting_dtor(BSPathfindingTemporary_PathingRequest* self, uint32_t flags)
{
    self->vtable = &BSPathfindingTemporary_PathingRequest_vftable;
    _InterlockedDecrement(&self->refCount);
    PathingRequest_dtor(self);
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSPathfindingTemporary_PathingRequest_scalar_deleting_dtor

// @f4 0x140773f50
namespace ns_BSPathfindingTemporary_PathingRequestClosePoint_scalar_deleting_dtor {
// Reference: saved FNV nimaterialcolorcontroller.cpp retained child/base/free lifecycle; target includes self-count decrement and embedded cleanup.
struct IValidateGoalFunctor {virtual ~IValidateGoalFunctor();long count;};inline void Release(IValidateGoalFunctor* p){if(p && !_InterlockedDecrement(&p->count))delete p;}
struct Member {void* field0;void BSPathingLocation_dtor();};struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;extern const unsigned char BSPathfindingTemporary_PathingRequestClosePoint_vftable[];
class PathingRequestClosePoint;
// src: original RTTI BSPathfindingTemporary<PathingRequestClosePoint>. Explicit ABI prefix; member148 extent not asserted.
template<class Request>struct BSPathfindingTemporary {const void* vtable;long references;unsigned fieldc;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
IValidateGoalFunctor* child;Member member;void PathingRequest_dtor();BSPathfindingTemporary* BSPathfindingTemporary_PathingRequestClosePoint_scalar_deleting_dtor(unsigned);};
template<> BSPathfindingTemporary<PathingRequestClosePoint>* BSPathfindingTemporary<PathingRequestClosePoint>::BSPathfindingTemporary_PathingRequestClosePoint_scalar_deleting_dtor(unsigned flags){vtable=BSPathfindingTemporary_PathingRequestClosePoint_vftable;_InterlockedDecrement(&references);member.BSPathingLocation_dtor();Release(child);PathingRequest_dtor();if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(this,false);}return this;}
}   // namespace ns_BSPathfindingTemporary_PathingRequestClosePoint_scalar_deleting_dtor

// @f4 0x140773ff0
namespace ns_BSPathfindingTemporary_scalar_deleting_dtor {
// Sibling family: own task1022; independently checked target instructions, request type and vtable binding.
// Reference: saved FNV nimaterialcolorcontroller.cpp retained child/base/free lifecycle; target includes self-count decrement and embedded cleanup.
struct IValidateGoalFunctor {virtual ~IValidateGoalFunctor();long count;};inline void Release(IValidateGoalFunctor* p){if(p && !_InterlockedDecrement(&p->count))delete p;}
struct Member {void* field0;void BSPathingLocation_dtor();};struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;extern const unsigned char BSPathfindingTemporary_PathingRequestSafeStraightLine_vftable[];
class PathingRequestSafeStraightLine;
// src: original RTTI BSPathfindingTemporary<PathingRequestSafeStraightLine>. Explicit ABI prefix; member148 extent not asserted.
template<class Request>struct BSPathfindingTemporary {const void* vtable;long references;unsigned fieldc;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
IValidateGoalFunctor* child;Member member;void PathingRequest_dtor();BSPathfindingTemporary* BSPathfindingTemporary_scalar_deleting_dtor(unsigned);};
template<> BSPathfindingTemporary<PathingRequestSafeStraightLine>* BSPathfindingTemporary<PathingRequestSafeStraightLine>::BSPathfindingTemporary_scalar_deleting_dtor(unsigned flags){vtable=BSPathfindingTemporary_PathingRequestSafeStraightLine_vftable;_InterlockedDecrement(&references);member.BSPathingLocation_dtor();Release(child);PathingRequest_dtor();if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(this,false);}return this;}
}   // namespace ns_BSPathfindingTemporary_scalar_deleting_dtor

// @f4 0x140774090
namespace ns_BSTEventSink_CellAttachDetachEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_CellAttachDetachEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_CellAttachDetachEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_CellAttachDetachEvent_vftable;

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
}   // namespace ns_BSTEventSink_CellAttachDetachEvent_scalar_deleting_dtor

// @f4 0x1407740e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PathingCellInfo {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

typedef void (*FUN_VTABLE_DTOR)(void*, int);

struct PathingCell {
    void** vtable;
    volatile long refCount;
};

struct BSTScatterTableEntry_scalar_deleting_dtor_PathingCellInfo_Struct {
    uint64_t unk00;
    PathingCell* ptr08;
    uint64_t unk10;
};

extern "C" BSTScatterTableEntry_scalar_deleting_dtor_PathingCellInfo_Struct* BSTScatterTableEntry_scalar_deleting_dtor_PathingCellInfo(BSTScatterTableEntry_scalar_deleting_dtor_PathingCellInfo_Struct* self, int32_t flags)
{
    self->unk10 = 0;
    PathingCell* obj = self->ptr08;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR dtor = reinterpret_cast<FUN_VTABLE_DTOR>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PathingCellInfo

// @f4 0x140774160
namespace ns_BSTTuple_scalar_deleting_dtor_uint64 {
// Releases a held reference-counted object and optionally frees the holder.

extern MemoryManager MemoryManager_Instance_cbuffer;

struct PathingCell
{
    virtual void DeleteThis(unsigned int a_flags);
    long uiRefCount;
};

struct RefHolder
{
    void* owner;
    PathingCell* object;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, unsigned int* a_state);

RefHolder* BSTTuple_scalar_deleting_dtor_uint64(RefHolder* a_this, unsigned int a_flags)
{
    PathingCell* object = a_this->object;
    if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
        object->DeleteThis(1);
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(a_this, false);
    }
    return a_this;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_uint64

// @f4 0x1407741d0
namespace ns_BSPathingCellManager_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint8_t BSPathingCellManager_vftable;
extern "C" uint64_t BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct BSPathingCellManager {
    void* vtable;
};

extern "C" BSPathingCellManager* BSPathingCellManager_scalar_deleting_dtor(BSPathingCellManager* self, uint8_t flags)
{
    self->vtable = &BSPathingCellManager_vftable;
    BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS = 0;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSPathingCellManager_scalar_deleting_dtor

// @f4 0x140774230
namespace ns_Pathing_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Pathing_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Pathing_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Pathing_dtor(apArg1, apArg2);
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
}   // namespace ns_Pathing_scalar_deleting_dtor

// @f4 0x140774290
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t PathingCoverLocation_vftable[];
void BSPathingLocation_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* PathingCoverLocation_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = PathingCoverLocation_vftable;
    BSPathingLocation_dtor(self + 1);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140774360  bscore/BSTArray.inl:602
namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_Add_Pathfind {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_8
{
	unsigned __int64 u0;
};

unsigned int BSTArray_TESObjectCELL_BSScrapArrayAllocator_Add_Pathfind(Object* apThis, Arg1* amValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, capacity2, 8);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = amValue->u0;
	}
	return r0;
}
}   // namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_Add_Pathfind

// @f4 0x1407743c0  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Add_Pathfind {
// src: modding community (Buffout 4 PDB)
class BSNavmeshInfo;

class ScrapHeap;

// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
struct BSNavmeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(BSNavmeshInfo*&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSNavmeshInfoPtrArrayScrap::Add(BSNavmeshInfo*&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshInfo*));
    new (&static_cast<BSNavmeshInfo**>(data)[index]) BSNavmeshInfo*(amValue);
    return index;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Add_Pathfind

// @f4 0x140774420  bscore/BSTArray.inl:602
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Add_Pathfind(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}

// @f4 0x140774480  bscore/BSTArray.inl:584
namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_Add {

// BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>
struct ParentSpaceNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const ParentSpaceNode& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t ParentSpaceNodeArray::Add(const ParentSpaceNode& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ParentSpaceNode));
    if (index != (uint32_t)-1) {
        new (&static_cast<ParentSpaceNode*>(data)[index]) ParentSpaceNode(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_Add

// @f4 0x140774500  bscore/BSTArray.inl:584
namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_Add {
// addr: 0x140774500
// src: public symbol PC_PDB_2019 0x140774500
// BSTArray<TeleportLink,BSTArrayHeapAllocator>::Add(aValue)

struct NiPoint3
{
    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08

    NiPoint3(const NiPoint3& arOther)
        : x(arOther.x), y(arOther.y), z(arOther.z) // member-wise copy
    { }
};

struct TeleportLink
{
    TESObjectREFR* pDoor;                     // 0x00
    NiPoint3 DoorTeleportLocation;     // 0x08
};

struct TeleportLinkArray : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

uint32_t BSTArray_TeleportLink_BSTArrayHeapAllocator_Add(TeleportLinkArray* arr, const TeleportLink& aValue)
{
    uint32_t capacity = arr->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(arr);
    uint32_t index = arr->base.AddUninitialized(functor, capacity, sizeof(TeleportLink));
    if (index != 0xffffffff)
    {
        TeleportLink* element = (TeleportLink*)arr->data + index;
        if (element)
            new (element) TeleportLink(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_Add

// @f4 0x140774580  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// An object with an intrusive reference count at +8.
struct BSNavmesh {
    void* m_unk00;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct EntryPointer8 {
    BSNavmesh* m_object;

    EntryPointer8(const EntryPointer8& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A scrap array of smart pointers.
struct EntryPointerScrapArray : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(const EntryPointer8& a_item);
};

// Appends a copy of a_item; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t EntryPointerScrapArray::BSTArray_Add_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(const EntryPointer8& aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(EntryPointer8));
    if (index != 0xFFFFFFFF)
        new (&static_cast<EntryPointer8*>(data)[index]) EntryPointer8(aValue);
    return index;
}
}   // namespace ns_BSTArray_Add_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x1407745f0  bscore/BSTArray.inl:584
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_Pathfind(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement((&(*value)->refCount));
            }
        }
    }
    return index;
}

// @f4 0x140774660  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_Pathfind {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct Wrapper
{
    RefCounted* unknown000;
};

Wrapper* BSTObjectArena_Reserve_BSNavmesh(TargetObject* object, RefCounted** source);

extern "C" long _InterlockedIncrement(long* addend);

uint32_t BSTObjectArena_Add_Pathfind(TargetObject* object, RefCounted** arElem)
{
    Wrapper* wrapper = BSTObjectArena_Reserve_BSNavmesh(object, arElem);
    if (wrapper != NULL)
    {
        wrapper->unknown000 = *arElem;
        if (*arElem != NULL)
            _InterlockedIncrement(&(*arElem)->refCount);
    }
    return object->unknown038 - 1;
}
}   // namespace ns_BSTObjectArena_Add_Pathfind

// @f4 0x1407746a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_AddUninitialized_Pathfind {
// Element type of the array; only its pointer is ever stored.
struct BSNavmeshInfo;

// A BSTArray of BSNavmeshInfo pointers: the heap block followed by the element count.
struct BSNavmeshInfoArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_AddUninitialized(BSNavmeshInfoArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshInfo*));
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_AddUninitialized_Pathfind

// @f4 0x1407746e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PathingCell {
struct BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCount;  // BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>

// BSTArray<BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>
struct BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_PathingCell

// @f4 0x140774720  bscore/BSTArray.inl:731
namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_AddUninitialized {
struct ParentSpaceNode;  // ParentSpaceNode

// BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>
struct ParentSpaceNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ParentSpaceNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(ParentSpaceNode) */);
}
}   // namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140774760  bscore/BSTArray.inl:731
namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_AddUninitialized {
struct TeleportLink;  // TeleportLink

// BSTArray<TeleportLink, BSTArrayHeapAllocator>
struct TeleportLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TeleportLinkArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(TeleportLink) */);
}
}   // namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407747a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
struct BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>
class ScrapHeap;

// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x1407747e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_Pathfind {
struct BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_Pathfind

// @f4 0x140774820  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_PathingCellInfo {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PathingCellInfo(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PathingCellInfo

// @f4 0x140774890  bscore/BSTArray.inl:1188
namespace ns_BSTArray_float_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_float_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_float_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_Clear

// @f4 0x1407748c0  bscore/BSTArray.inl:1188
// BSTArray_Clear_PathingCell: empties a heap array of keyed entries: when it has a buffer, releases each entry's counted object
// (the last release deletes it), gives the buffer back when asked, and sets the size to 0. The array uses include/
// BSTArray.h; the entry, its counted pointer and the counted object are private stand-ins in own words.

struct CountedObject
{
    virtual ~CountedObject();

    long refCount;
};

// A pointer that holds one reference to its object.
struct CountedPointer
{
    ~CountedPointer()
    {
        CountedObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
            delete released;
    }

    CountedObject* object;
};

struct KeyedEntry
{
    void* key;
    CountedPointer value;
};

struct KeyedEntryArray
{
    void BSTArray_Clear_PathingCell(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void KeyedEntryArray::BSTArray_Clear_PathingCell(bool release)
{
    KeyedEntry* entries = static_cast<KeyedEntry*>(allocator.data);
    if (entries)
    {
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size; ++i)
            entries[i].~KeyedEntry();
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}

// @f4 0x140774940  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Clear

// @f4 0x140774970  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_Clear

// @f4 0x140774a30  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_PathingCellInfo {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_PathingCellInfo(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_PathingCellInfo

// @f4 0x140774ac0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_PathingCell {
struct Entry
{
    uint64_t key;
    RefCountedObject* object;
};

struct EntryArray
{
    Entry* data;
};

void BSTArray_DestructItems_PathingCell(EntryArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* entries = array->data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        RefCountedObject* object = entries[i].object;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
}
}   // namespace ns_BSTArray_DestructItems_PathingCell

// @f4 0x140774b70  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_PathingCellInfo {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_Pathfind(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_Pathfind(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_PathingCellInfo(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_PathingCellInfo

// @f4 0x140774bd0  bscore/BSTScatterTable.h:301
struct FormPair {
    __forceinline bool operator==(const FormPair& rhs) const { return first == rhs.first && second == rhs.second; }

    uint32_t first;
    uint32_t second;
};

struct PairEntry {
    FormPair key;
    void* value;
    PairEntry* next;
};

struct PairMap {
    PairEntry* BSTScatterTableKernel_GetAt_Pathfind_2(PairEntry* entries, uint32_t hash, const FormPair* key);

    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    PairEntry* sentinel;
};

// Finds the entry for key in its hash chain.
PairEntry* PairMap::BSTScatterTableKernel_GetAt_Pathfind_2(PairEntry* entries, uint32_t hash, const FormPair* key) {
    PairEntry* result = 0;
    if (entries) {
        PairEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result;
}

// @f4 0x140774c40  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_PathingCellInfo {
// BSTScatterTableBase_GetAtImpl_PathingCellInfo: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_Pathfind(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_PathingCellInfo(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_PathingCellInfo(void* const& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_Pathfind(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_PathingCellInfo

// @f4 0x140774da0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSNavmesh {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BSNavmesh(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSNavmesh

// @f4 0x140774e00  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_PathingCellInfo {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_PathingCellInfo(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PathingCellInfo

// @f4 0x140774eb0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_PathingCellInfo_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_PathingCellInfo_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_PathingCellInfo_Hash

// @f4 0x140774f50  bscore/BSTArray.inl:1486
namespace ns_BSTArray_float_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_float_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_float_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 4);
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_InitialReserve

// @f4 0x140774f90  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_uint64 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_uint64(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_uint64(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_InitialReserve_uint64

// @f4 0x140774fd0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 24);
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_InitialReserve

// @f4 0x140775010  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 32);
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_InitialReserve

// @f4 0x140775050  bscore/BSTArray.inl:1495
namespace ns_BSTArray_float_BSScrapArrayAllocator_InitialSetup {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor4ByteEntries(uint8_t* fields, uint32_t aiReserveSize, uint32_t aiInitialSize) {
    uint32_t capacity = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x4) && aiInitialSize) {
        entries->size = aiInitialSize;
    }
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_InitialSetup

// @f4 0x1407750b0  bscore/BSTArray.inl:1495
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_InitialSetup {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable, addressed directly
// (the checker compares resolved addresses).
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

// Stand-ins (Q5 flagged until include/ has the classes).
struct Base {
    uint32_t size;          // +0x00
};

class Cls {
public:
    void* unk00;            // +0x00
    void* unk08;            // +0x08
    void* unk10;            // +0x10
    Base f18;      // +0x18

    void BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_InitialSetup(uint32_t a2, uint32_t a3);
};

struct FunctorF {
    void* vtbl;
    void* owner;
};

extern bool BSTArrayBase_InitialReserve(Base*, FunctorF*, uint32_t, uint32_t);

void Cls::BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_InitialSetup(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    FunctorF functor;
    functor.owner = this;
    f18.size = 0;
    functor.vtbl = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t m = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    bool ok = BSTArrayBase_InitialReserve(&f18, &functor, m, 0x18);
    if (ok && aiInitialSize != 0) {
        f18.size = aiInitialSize;
    }
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_InitialSetup

// @f4 0x140775110  bscore/BSTArray.inl:1495
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_InitialSetup {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor20ByteEntries(uint8_t* fields, uint32_t aiReserveSize, uint32_t aiInitialSize) {
    uint32_t capacity = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x20) && aiInitialSize) {
        entries->size = aiInitialSize;
    }
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_InitialSetup

// @f4 0x1407751b0  bscore/BSTArray.inl:745
namespace ns_BSTArray_float_BSScrapArrayAllocator_Insert {
// addr: 0x1407751b0
// src: PC_PDB_2019 0x1407751b0
// src: public symbol name BSTArray<float, BSScrapArrayAllocator>::Insert

class BSScrapArrayAllocator;

// BSTArrayBase::InsertUninitialized
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct FloatScrapArray
{
    bool BSTArray_float_BSScrapArrayAllocator_Insert(uint32_t aiIndex, const float& aValue);

    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

bool FloatScrapArray::BSTArray_float_BSScrapArrayAllocator_Insert(uint32_t aiIndex, const float& aValue)
{
    bool inserted = BSTArrayBase_InsertUninitialized(&base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(this)), data, capacity, aiIndex, sizeof(float));
    if (inserted)
        new (&static_cast<float*>(data)[aiIndex]) float(aValue);
    return inserted;
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_Insert

// @f4 0x140775220  bscore/BSTArray.inl:745
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Insert {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// The engine's array whose storage comes from a scrap heap.  src: reasoned name
class ScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Insert(ScrapArray* array, uint32_t aiIndex, void* const& aValue)
{
    ScrapArrayAllocatorFunctor allocator(array);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, allocator, static_cast<void**>(array->items),
                                  array->capacity, aiIndex, sizeof(void*));
    if (inserted)
    {
        void** slot = static_cast<void**>(array->items) + aiIndex;
        if (slot)
            *slot = aValue;
    }
    return inserted;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Insert

// @f4 0x1407752a0  bscore/BSTArray.inl:745
namespace ns_BSTArray_PathingCoverLocation_BSScrapArrayAllocator_Insert {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void* BSTArray_ConstructItems_PathingCoverLocation(void*, int, int, void*);
unsigned char BSTArrayBase_InsertUninitialized(void*, void*, void*, int, int, int);

int BSTArray_PathingCoverLocation_BSScrapArrayAllocator_Insert(Object* apArg1, int aiIndex, void* aValue)
{
    StackObj30 tmp;
    int value = apArg1->m10;
    void* value2 = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    unsigned char result = BSTArrayBase_InsertUninitialized(&apArg1->m18, &tmp, value2, value, aiIndex, 0x68);
    if (result != 0)
    {
        BSTArray_ConstructItems_PathingCoverLocation(apArg1, aiIndex, 1, aValue);
    }
    return result;
}
}   // namespace ns_BSTArray_PathingCoverLocation_BSScrapArrayAllocator_Insert

// @f4 0x140775330  bscore/BSTArray.inl:1024
namespace ns_BSTArray_float_BSScrapArrayAllocator_InsertUninitialized {
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

uint64_t BSTArray_float_BSScrapArrayAllocator_InsertUninitialized(uint64_t self, uint64_t aiIndex)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    localState1.value2 = self;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((self + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(aiIndex), 4);
    return callResult1;
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_InsertUninitialized

// @f4 0x140775370  bscore/BSTArray.inl:1024
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_InsertUninitialized {
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

uint64_t BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_InsertUninitialized(uint64_t self, uint64_t aiIndex)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    localState1.value2 = self;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((self + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(aiIndex), 8);
    return callResult1;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_InsertUninitialized

// @f4 0x1407753b0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_PathingCoverLocation_BSScrapArrayAllocator_InsertUninitialized {
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

uint64_t BSTArray_PathingCoverLocation_BSScrapArrayAllocator_InsertUninitialized(uint64_t self, uint64_t aiIndex)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    localState1.value2 = self;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((self + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(aiIndex), 0x68);
    return callResult1;
}
}   // namespace ns_BSTArray_PathingCoverLocation_BSScrapArrayAllocator_InsertUninitialized

// @f4 0x1407753f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PathingCell {
struct BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCount;  // BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>

// BSTArray<BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>
struct BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>) */);
}
}   // namespace ns_BSTArray_MoveItems_PathingCell

// @f4 0x140775420  bscore/BSTScatterTable.h:148
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_PathingCellInfo()
{
}

// @f4 0x1407755b0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSNavmesh {
struct Entry {
    uint32_t key;
    uint8_t pad_key[12];
    Entry* next;
};

extern "C" Entry* ScrapHeap_Allocate(void* alloc, size_t size, size_t align);
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSNavmesh_Pathfind_2(void* table, Entry* entries, uint32_t hash, Entry* src);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);

struct ScatterTable {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry* entries;
    void Rehash();
};

static inline Entry* AllocEntries(void* alloc, uint32_t n) {
    return ScrapHeap_Allocate(alloc, sizeof(Entry) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable::Rehash()
{
    uint32_t oldCap = capacity;
    Entry* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry* newEntries = AllocEntries(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSNavmesh_Pathfind_2(this, entries, h, cur);
            }
            ++cur;
        }
        ScrapHeap_Deallocate(alloc, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSNavmesh

// @f4 0x140775680  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_PathingCellInfo {
struct MemoryManager;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_Pathfind_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable::Grow  // src: reasoned
    void Grow();
};

void BSTScatterTable::Grow() {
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
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_Pathfind_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PathingCellInfo

// @f4 0x140775810  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_PathingCellInfo {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_PathingCellInfo(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_PathingCellInfo(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_PathingCellInfo(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_PathingCellInfo

// @f4 0x140775860  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_PathingCellInfo {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_PathingCellInfo(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_PathingCellInfo(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_PathingCellInfo(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_PathingCellInfo

// @f4 0x140775880  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PathingCell {
// A reference-counted object: vtable at +0, count at +8.  src: reasoned name
struct RefObject {
    void** vtable;     // 0x00
    long refCount;     // 0x08
};

// One 0x10-byte element: an unused word and a counted pointer.
// src: reasoned name
struct Element {
    uint8_t pad00[8];   // 0x00
    RefObject* object;  // 0x08
};

// The array: data at +0, capacity at +8, count at +0x10.
// src: reasoned name
struct Array {
    void* data;          // 0x00
    uint32_t capacity;   // 0x08
    uint32_t pad0c;      // 0x0c
    BSTArrayBase base;   // 0x10
};

// Destroys `count` elements at `first` and compacts the tail into the hole.
// src: reasoned name
void BSTArray_RemoveFast_PathingCell(Array* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t tail = self->base.size - aiIndex - aiHowMany;
    uint32_t move = aiHowMany;
    if (tail < aiHowMany)
        move = tail;

    Element* element = &((Element*)self->data)[aiIndex];
    for (uint32_t i = 0; i < aiHowMany; ++i) {
        RefObject* object = element[i].object;
        if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
            delete reinterpret_cast<PathingCell*>(object);
    }

    self->base.MoveItems(self->data, aiIndex, self->base.size - move, move,
                         sizeof(Element));
    self->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_PathingCell

// @f4 0x140775940  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_PathingCellInfo {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_PathingCellInfo(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_PathingCellInfo(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_PathingCellInfo(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_PathingCellInfo

// @f4 0x140775990  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSNavmesh {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_Reserve_BSNavmesh(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BSNavmesh

// @f4 0x140775a70  bscore/BSTArray.inl:451
namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 24);
}
}   // namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140775ab0  bscore/BSTArray.inl:451
namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_TeleportLink_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_TeleportLink_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 24);
}
}   // namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140775af0  bscore/BSTArray.inl:451
namespace ns_BSTArray_PathingCoverLocation_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_PathingCoverLocation_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_PathingCoverLocation_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 104);
}
}   // namespace ns_BSTArray_PathingCoverLocation_BSScrapArrayAllocator_SetAllocSize

// @f4 0x140775b50  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSNavmesh_Pathfind_2 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSNavmesh(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSNavmesh_Pathfind_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSNavmesh(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSNavmesh_Pathfind_2

// @f4 0x140775ca0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_Pathfind_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_PathingCellInfo(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_Pathfind_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PathingCellInfo(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_Pathfind_2

// @f4 0x140775df0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_Pathfind_2 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSNavmesh_Pathfind(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSNavmesh(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_Pathfind_2(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSNavmesh_Pathfind(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSNavmesh(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_Pathfind_2

// @f4 0x140775e80  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_Pathfind_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_Pathfind(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_PathingCellInfo(HashMap* map);

void BSTScatterTableBase_SetAtImpl_Pathfind_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_Pathfind(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_PathingCellInfo(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_Pathfind_2

// @f4 0x142a652c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Pathfind {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Pathfind();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Pathfind() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Pathfind);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Pathfind

// @f4 0x142a652f0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Pathfind()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a65300  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Pathfind {
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Pathfind;
void atexit_atonexit(void *object);

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Pathfind() { atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Pathfind); }
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Pathfind

// @f4 0x142a65310  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Pathfind {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Pathfind();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Pathfind()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Pathfind);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Pathfind

// @f4 0x142a65320  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Pathfind {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Pathfind();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Pathfind()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Pathfind);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Pathfind

// @f4 0x142a65330  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Pathfind {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Pathfind();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Pathfind()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Pathfind);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Pathfind

// @f4 0x142a65340  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Pathfind {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Pathfind();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Pathfind()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Pathfind);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Pathfind

// @f4 0x142a65350  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Pathfind {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Pathfind();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Pathfind()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Pathfind);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Pathfind

// @f4 0x142a65360  bscore/bscoremath.h:47
namespace ns_init_DEG_15_Pathfind {
extern float DEG_1_Pathfind;
extern float DEG_15_Pathfind;

// Derives one global setting from another at startup.
void init_DEG_15_Pathfind()
{
    DEG_15_Pathfind = DEG_1_Pathfind * 15.0f;
}
}   // namespace ns_init_DEG_15_Pathfind

// @f4 0x142a65380  bscore/bscoremath.h:44
extern float DEG_TO_RAD_Pathfind;
extern float DEG_1_Pathfind;

void init_DEG_1_Pathfind()
{
    DEG_1_Pathfind = DEG_TO_RAD_Pathfind;
}

// @f4 0x142a653a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Pathfind[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Pathfind()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Pathfind, 0);
}

// @f4 0x142a653b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_Pathfind {
extern float fHk2BSScaleSC_Pathfind;
extern float fBS2HkScaleSC_Pathfind;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_Pathfind()
{
    fBS2HkScaleSC_Pathfind = 1.0f / fHk2BSScaleSC_Pathfind;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Pathfind

// @f4 0x142a653d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Pathfind {
extern float DEG_15_Pathfind;
extern float fMaxAngleToConsiderForwardC_Pathfind;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Pathfind()
{
    fMaxAngleToConsiderForwardC_Pathfind = DEG_15_Pathfind;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Pathfind

// @f4 0x142a653f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_Pathfind {
extern float DEG_1_Pathfind;
extern float fSmallAngleS_Pathfind;

void init_Movement_Constants_fSmallAngleS_Pathfind()
{
    fSmallAngleS_Pathfind = DEG_1_Pathfind;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Pathfind

// @f4 0x142a65410  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Pathfind {
extern float DEG_1_Pathfind;
extern float fSmallAngleSpeedS_Pathfind;

void init_Movement_Constants_fSmallAngleSpeedS_Pathfind()
{
    fSmallAngleSpeedS_Pathfind = DEG_1_Pathfind;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Pathfind

// @f4 0x142a65430  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_Pathfind {
extern float fBS2HkScaleSC_Pathfind;
extern float vBS2HkScaleSC_Pathfind;
extern float vBS2HkScaleSC_m128_f32_1_Pathfind;
extern float vBS2HkScaleSC_m128_f32_2_Pathfind;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_Pathfind()
{
    vBS2HkScaleSC_Pathfind = fBS2HkScaleSC_Pathfind;
    vBS2HkScaleSC_m128_f32_1_Pathfind = fBS2HkScaleSC_Pathfind;
    vBS2HkScaleSC_m128_f32_2_Pathfind = fBS2HkScaleSC_Pathfind;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Pathfind

// @f4 0x142a65460  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_Pathfind {
extern float fHk2BSScaleSC_Pathfind;
extern float vHk2BSScaleSC_Pathfind;
extern float vHk2BSScaleSC_m128_f32_1_Pathfind;
extern float vHk2BSScaleSC_m128_f32_2_Pathfind;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_Pathfind()
{
    vHk2BSScaleSC_Pathfind = fHk2BSScaleSC_Pathfind;
    vHk2BSScaleSC_m128_f32_1_Pathfind = fHk2BSScaleSC_Pathfind;
    vHk2BSScaleSC_m128_f32_2_Pathfind = fHk2BSScaleSC_Pathfind;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Pathfind

// @f4 0x142bbdf60
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Pathfind {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Pathfind

// @f4 0x142bbdfc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Pathfind {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Pathfind()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Pathfind

// @f4 0x142bbdfd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Pathfind {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Pathfind()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Pathfind

// @f4 0x142bbdfe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Pathfind {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Pathfind()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Pathfind

// @f4 0x142bbdff0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Pathfind {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Pathfind()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Pathfind

// @f4 0x142bbe000
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Pathfind {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Pathfind()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Pathfind

// @f4 0x142bbe010
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Pathfind {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Pathfind()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Pathfind
