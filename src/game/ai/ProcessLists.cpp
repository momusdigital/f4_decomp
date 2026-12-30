// Functions of game/ai/ProcessLists in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include "NiRefObject.h"
#include "Actor.h"
#include "Setting.h"
#include "AIProcess.h"
#include "BSSimpleList.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include <new>
#include <utility>
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include "BSScrapArray.h"
#include <cstdint>
#include "NiPointer.h"
#include <xmmintrin.h>
#include <type_traits>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <string.h>
#include <Windows.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "shared/ArrayCount.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/Bucket.h"
#include "shared/Collector.h"
#include "shared/Form.h"
#include "shared/HandleOwner.h"
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/Member18_Object.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/SearchValue.h"
#include "shared/SortList.h"
#include "shared/Sorter.h"
#include "shared/ValueChainNode.h"
#include "shared/RefBase.h"
#include "shared/SyncQueueObj.h"
#include "shared/HandleRefObject.h"
#include "shared/HandleManager.h"
#include "hkPlanarPrelude.h"
#include "shared/CFilter.h"
#include "shared/ActorHandle.h"
#include "shared/TESObjectWEAP.h"
#include "shared/BSTArrayIterator.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "shared/BSPathingSolution.h"
#include "shared/NiTFlags.h"
#include "fields/ProcessLists.h"
#include "types/BSTempEffect.h"
#include "shared/ReadWriteLock.h"
#include "types/ScrapHeap.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/VATS.h"
#include "types/BGSSaveGameBuffer.h"
#include "types/PositionPlayerEvent.h"
#include "BSTSingletonSDM.h"
#include "types/BGSDialogueBranch.h"
#include "types/TESFaction.h"
#include "types/Crime.h"
#include "types/BSLightingShaderProperty.h"
#include "types/PlayerCamera.h"
#include "NiAVObject.h"
#include "types/MuzzleFlash.h"
#include "enums/BSContainer.h"
#include "enums/DETECTION_PRIORITY.h"
#include "enums/FALLOUT_BEHAVIORS.h"
#include "enums/PROCESS_TYPE.h"
#include "enums/PackageNS.h"

// @f4 0x140f02ca0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* ProcessLists_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140f02cc0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool ProcessLists_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::ProcessLists_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140f02d00  bsmain/BSQueuedResourceCollection.h:216
struct Pair { int value; };

Pair* ProcessLists_lambda_3917b636_ctor(Pair* self, Pair* other)
{
    self->value = other->value;
    return self;
}

// @f4 0x140f02d10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ProcessLists_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ProcessLists_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ProcessLists_lambda_3917b636_operator_call

// @f4 0x140f02d60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ProcessLists_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ProcessLists_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ProcessLists_lambda_4b841932_operator_call

// @f4 0x140f02db0  game/ai/ProcessLists.cpp:209
namespace ns_IMovementControllerNPCFunctor_dtor {
// src: RTTI
class IMovementControllerNPCFunctor
{
public:
    IMovementControllerNPCFunctor() {}
    virtual ~IMovementControllerNPCFunctor();

    void IMovementControllerNPCFunctor_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IMovementControllerNPCFunctor::IMovementControllerNPCFunctor_dtor()
{
    this->IMovementControllerNPCFunctor::IMovementControllerNPCFunctor();
}
}   // namespace ns_IMovementControllerNPCFunctor_dtor

// @f4 0x140f02dd0  game/ai/ProcessLists.cpp:639
namespace ns_ActorRelativeToPlayer_GetNActors {
struct Entry
{
    uint32_t id;
    float value;
};

struct Buffer
{
    Entry entries[64];
};

struct LocalID
{
    uint32_t value;
    LocalID(uint32_t v) : value(v) {}
    LocalID(const LocalID& o) : value(o.value) {}
};

extern uint32_t ActorRelativeToPlayer_uiFront;      // active buffer
extern uint32_t ActorRelativeToPlayer_uiCount[];    // entry count per buffer
extern Buffer ActorRelativeToPlayer_ActorsA[];

uint32_t ActorRelativeToPlayer_GetNActors(uint32_t* apDest, uint32_t auiCount, float afMaxDistance, bool (*apFunc)(const LocalID&))
{
    uint32_t buffer = ActorRelativeToPlayer_uiFront;
    Entry* entry = ActorRelativeToPlayer_ActorsA[buffer].entries;
    uint32_t n = auiCount;
    uint32_t count = ActorRelativeToPlayer_uiCount[buffer];
    if (count < n)
        n = count;
    uint32_t found = 0;
    while (n != 0)
    {
        --n;
        if (!(entry->value < afMaxDistance)) break;
        if (!apFunc || apFunc(LocalID(entry->id)))
        {
            uint32_t i = found++;
            apDest[i] = entry->id;
        }
        ++entry;
    }
    return found;
}
}   // namespace ns_ActorRelativeToPlayer_GetNActors

// @f4 0x140f02e70  game/ai/ProcessLists.cpp:2112
namespace ns_ProcessLists_ctor {
extern "C" __declspec(dllimport) void *__stdcall
CreateSemaphoreA(void *, long, long, const char *);
extern "C" __declspec(dllimport) int __stdcall
QueryPerformanceFrequency(__int64 *);
extern __int64 iPerformanceCounterFrequency;
extern float fRemoveExcessDeadComplexTime_uValue_str;
struct ProcessLists;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
struct MemoryContext {
  volatile unsigned category;
};
extern __declspec(thread) MemoryContext etMemContextS;
template <class T, class Storage> struct BSTSDMTraits {
  typedef T Value;
};
template <class Traits>
struct BSTSingletonSDMBase
    : Traits,
      BSTSingletonSDMOpStaticBuffer<typename Traits::Value> {};
template <class T>
struct BSTSingletonSDM
    : BSTSingletonSDMBase<BSTSDMTraits<T, BSTSingletonSDMOpStaticBuffer<T>>> {
  BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_ProcessLists = static_cast<T *>(this); }
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
template <class T> struct ProcessArray {
  BSTArrayHeapAllocator block;
  BSTArrayBase count;
  ProcessArray() {
    BSTArrayHeapAllocator_ctor(&block);
    BSTArrayBase_ctor(&count);
  }
};
struct ActorHandle {
  unsigned value;
  ActorHandle() : value(0) {}
};
struct TempEffect;
template <class T> struct ProcessList {
  T value;
  void *next;
  ProcessList() : value(), next(0) {}
};
struct ProcessLock {
  volatile BSSpinLock state;
  ProcessLock() {
    state.owningThread = 0;
    state.lockCount = 0;
  }
};
struct BSSemaphore {
  void *handle;
  BSSemaphore(long start, long max) {
    handle = CreateSemaphoreA(0, start, max, 0);
  }
};
struct ProcessLists : BSTEventSink<PositionPlayerEvent>,
                      BSTSingletonSDM<ProcessLists> {
  virtual ~ProcessLists();
  virtual unsigned ProcessEvent(const PositionPlayerEvent &,
                                BSTEventSource<PositionPlayerEvent> *);
  ProcessLists();
  BSSemaphore movementSemaphore;
  float crimeUpdateTimer, removeExcessDeadTimer;
  int numberHighActors, numberFullyEnabledHighActors, crimeNumber;
  ActorHandle statDetect;
  bool runDetection, showDetectionStats, processHigh, processLow;
  bool processMHigh, processMLow, processSchedules, showSubtitle,
      updatingLowList;
  float secondsPassedNoProcess;
  ProcessArray<ActorHandle> high, low, middleHigh, middleLow;
  ProcessArray<ActorHandle> *allProcess[4];
  void *globalCrimes[7];
  ProcessArray<TempEffect *> globalEffects;
  ProcessLock globalLock;
  ProcessArray<TempEffect *> magicEffects;
  ProcessLock magicLock;
  ProcessArray<TempEffect *> interfaceEffects;
  ProcessLock interfaceLock;
  ProcessList<void *> muzzleFlashes;
  ProcessArray<ActorHandle> tempShouldMoves;
  ProcessList<ActorHandle> aliveActors, idleChatterActors, randomDialogueActors;
  ProcessArray<ActorHandle> initPackageLocations;
  ProcessLock packageLock;
  ProcessArray<ActorHandle> initAnimPositions;
  ProcessArray<SyncQueueObj *> syncPositions;
  float playerActionCommentTimer, playerKnockObjectCommentTimer;
  unsigned currentLowActor, currentMiddleHighActor, currentMiddleLowActor;
  bool runSchedules, runMovement, runAnimations, updateActorsInPlayerCell;
};
ProcessLists::ProcessLists()
    : movementSemaphore(0, 40), crimeUpdateTimer(0), numberHighActors(0),
      numberFullyEnabledHighActors(0), crimeNumber(0), runDetection(true),
      showDetectionStats(false), processHigh(true), processLow(true),
      processMHigh(true), processMLow(true), processSchedules(true),
      showSubtitle(false), updatingLowList(false), secondsPassedNoProcess(0),
      globalLock(), magicLock(), interfaceLock(), packageLock(),
      playerActionCommentTimer(0), playerKnockObjectCommentTimer(0),
      currentLowActor(0), currentMiddleHighActor(0), currentMiddleLowActor(0),
      runSchedules(true), runMovement(true), runAnimations(true),
      updateActorsInPlayerCell(false) {
  memset(globalCrimes, 0, sizeof(globalCrimes));
  removeExcessDeadTimer = fRemoveExcessDeadComplexTime_uValue_str;
  allProcess[0] = &high;
  allProcess[1] = &middleHigh;
  allProcess[2] = &middleLow;
  allProcess[3] = &low;
  QueryPerformanceFrequency(&iPerformanceCounterFrequency);
  unsigned previous = etMemContextS.category;
  etMemContextS.category = previous;
}
}   // namespace ns_ProcessLists_ctor

// @f4 0x140f03160  game/ai/ProcessLists.cpp:2129
namespace ns_ProcessLists_dtor {
// src: PC_PDB_2019 0x140f03160

// ProcessLists destructor: frees the seven global crime lists, clears the
// queued lists and the static arrays, then destroys every member array.

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle) throw();

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;

void MemoryManager_UpdateInitState(MemoryManager* heap, int* initState) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

static inline void HeapFree(void* memory)
{
    MemoryManager* heap = &MemoryManager_Instance_cbuffer;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(heap, &MemoryManager_Instance_uiinitFence);
    heap->Deallocate(memory, false);
}

class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();

    uint32_t DecRefCount()
    {
        uint32_t count = _InterlockedDecrement((long*)&refCount);
        if (count == 0)
            DeleteThis();
        return count;
    }

    uint32_t refCount;
};

class SyncQueueObj {
public:
    virtual ~SyncQueueObj() throw();

    uint32_t uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefHandle()
    {
        if ((_InterlockedDecrement((long*)&refCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESForm_ProcessLists_dtor {
public:
    virtual ~TESForm_ProcessLists_dtor();

    void* unk08;
    void* unk10;
    void* unk18;
};

class TESObjectREFR : public TESForm_ProcessLists_dtor, public BSHandleRefObject {
};

struct RefPointer {
    NiRefObject* ptr;

    ~RefPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }
};

struct OwnedPointer {
    SyncQueueObj* ptr;

    ~OwnedPointer()
    {
        SyncQueueObj* object = ptr;
        if (object && _InterlockedDecrement((long*)&object->uiRefCount) == 0)
            delete object;
    }
};

struct RefEntry {
    TESObjectREFR* ref;
    uint64_t unk08;

    ~RefEntry()
    {
        if (ref)
            ref->DecRefHandle();
    }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear()
    {
        T* items = (T*)data;
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            Deallocate();
            size = 0;
        }
    }

    ~BSTArray()
    {
        Clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct DetectionArray_BSTArray_DestructItems_PackageLocationsAwaitingPaths : BSTArrayHeapAllocator, BSTArrayBase {
};

void BSTArray_DestructItems_PackageLocationsAwaitingPaths(DetectionArray_BSTArray_DestructItems_PackageLocationsAwaitingPaths* array, uint32_t first, uint32_t count) throw();

struct Crime {
    uint64_t unk00;
};

void Crime_dtor(Crime* item) throw();

struct ProcessListNode_BSSimpleList_Crime_dtor {
    Crime* item;
    ProcessListNode_BSSimpleList_Crime_dtor* next;
};

void BSSimpleList_Crime_dtor(ProcessListNode_BSSimpleList_Crime_dtor* node) throw();

static inline bool HasItem(const ProcessListNode_BSSimpleList_Crime_dtor* list)
{
    return list->item != 0;
}

struct QueueNode_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor {
    uint32_t count;
    QueueNode_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor* next;

    ~QueueNode_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor();

    static void operator delete(void* memory) { HeapFree(memory); }

    __forceinline void Clear()
    {
        while (next) {
            QueueNode_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor* rest = next->next;
            next->next = 0;
            delete next;
            next = rest;
        }
        count = 0;
    }
};

void BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor(QueueNode_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor* node) throw();

inline QueueNode_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor::~QueueNode_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor()
{
    BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor(this);
}

struct Map_BSSimpleList_MuzzleFlash_dtor {
    void* unk00;
    void* unk08;
};

void BSSimpleList_MuzzleFlash_dtor(Map_BSSimpleList_MuzzleFlash_dtor* map) throw();

struct MapHolder {
    Map_BSSimpleList_MuzzleFlash_dtor map;

    ~MapHolder() { BSSimpleList_MuzzleFlash_dtor(&map); }
};

struct BSSemaphore {
    void* hSemaphore;

    ~BSSemaphore() { CloseHandle(hSemaphore); }
};

template <class Q>
__forceinline void ClearQueue(Q& arQueue)
{
    while (arQueue.next) {
        Q* rest = arQueue.next->next;
        arQueue.next->next = 0;
        delete arQueue.next;
        arQueue.next = rest;
    }
    arQueue.count = 0;
}

extern DetectionArray_BSTArray_DestructItems_PackageLocationsAwaitingPaths PackageLocationsAwaitingPathsA;
extern BSTArray<RefEntry> ProcessListJobs_ActorProcessDataA;
extern BSTArray<uint32_t> ProcessListJobs_MFJobDataA;
extern BSTArray<RefPointer> ProcessListJobs_RagdollVelUpdateDataA;


template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
    virtual int ProcessEvent(const Event& event, void* source) = 0;
};

struct ProcessListsSingleton {
    ~ProcessListsSingleton() { BSTSingletonSDMBase_pinstanceS_ProcessLists = 0; }
};

class ProcessLists : public BSTEventSink<PositionPlayerEvent>, public ProcessListsSingleton {
public:
    virtual ~ProcessLists() throw();
    virtual int ProcessEvent(const PositionPlayerEvent& event, void* source);

    uint64_t unk08;
    BSSemaphore MovementSyncSema;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSTArray<uint32_t> HighActorHandleArray;
    BSTArray<uint32_t> LowActorHandleArray;
    BSTArray<uint32_t> MiddleHighActorHandleArray;
    BSTArray<uint32_t> MiddleLowActorHandleArray;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    ProcessListNode_BSSimpleList_Crime_dtor* GlobalCrimeListArray[7];
    BSTArray<RefPointer> GlobalTempEffectA;
    uint64_t unk110;
    BSTArray<RefPointer> MagicEffectA;
    uint64_t unk130;
    BSTArray<RefPointer> InterfaceEffectA;
    uint64_t unk150;
    MapHolder ReferenceMuzzleFlashList;
    BSTArray<uint32_t> TempShouldMoveArray;
    QueueNode_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor AliveActorList;
    QueueNode_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor IdleChatterActorList;
    QueueNode_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor RandomDialogueActorList;
    BSTArray<uint32_t> InitPackageLocationsQueue;
    uint64_t unk1C8;
    BSTArray<uint32_t> InitAnimPositionQueue;
    BSTArray<OwnedPointer> SyncPositionQueue;
};

ProcessLists::~ProcessLists() throw()
{
    ProcessListNode_BSSimpleList_Crime_dtor** it = GlobalCrimeListArray;
    ProcessListNode_BSSimpleList_Crime_dtor** end = it + 7;
    for (; it != end; ++it) {
        ProcessListNode_BSSimpleList_Crime_dtor* list = *it;
        while (list && list->item) {
            Crime* item = list->item;
            Crime_dtor(item);
            HeapFree(item);
            ProcessListNode_BSSimpleList_Crime_dtor* next = list->next;
            if (next) {
                list->next = next->next;
                list->item = next->item;
                next->next = 0;
                BSSimpleList_Crime_dtor(next);
                HeapFree(next);
            } else {
                list->item = 0;
            }
        }
        if (list) {
            BSSimpleList_Crime_dtor(list);
            HeapFree(list);
        }
    }
    AliveActorList.Clear();
    if (PackageLocationsAwaitingPathsA.data) {
        BSTArray_DestructItems_PackageLocationsAwaitingPaths(&PackageLocationsAwaitingPathsA, 0, PackageLocationsAwaitingPathsA.size);
        PackageLocationsAwaitingPathsA.Deallocate();
        PackageLocationsAwaitingPathsA.size = 0;
    }
    ProcessListJobs_ActorProcessDataA.Clear();
    ProcessListJobs_MFJobDataA.Clear();
    ProcessListJobs_RagdollVelUpdateDataA.Clear();
    IdleChatterActorList.Clear();
}
}   // namespace ns_ProcessLists_dtor

// @f4 0x140f03790  game/ai/ProcessLists.cpp:2168
namespace ns_ProcessLists_AddReferenceUnique {
// src: PC_PDB_2019 0x140f03790


template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(unsigned int h) : m_handle(h) {}
};

typedef BSUntypedPointerHandle<21, 5> ActorHandle;

template <class T, class Handle = ActorHandle>
class BSPointerHandle {
public:
    Handle m_handle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) {}
    ~NiPointer() throw() {}
    NiPointer& operator=(const NiPointer& o) { m_pObject = o.m_pObject; return *this; }
    operator T*() const { return m_pObject; }
};

struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
struct ActorLayout { char m_pad00[0x20]; BSHandleRefObject m_refObject; };
static inline void releaseRefr(Actor* p) throw() {
    BSHandleRefObject* rc = &((ActorLayout*)p)->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle& handle, NiPointer<Actor>& out) throw();
};


template <class T, class Alloc>
unsigned int AddUnique(BSTArray<T, Alloc>& arr, const T& item);
extern "C" BSSpinLock ProcessArraysLock;

enum PROCESS_TYPE { PROCESS_TYPE_DUMMY };

class ProcessLists {
    char m_pad00[0xa0];
    BSTArray<ActorPtrHandle, BSTArrayHeapAllocator >* m_arrays[8];
    char m_pad100[0x536 - 0x100];
public:
    void AddReferenceUnique(ActorPtrHandle ahActor, PROCESS_TYPE aWhichList);
};

// src: PC_PDB_2019 0x140f03790
void ProcessLists::AddReferenceUnique(ActorPtrHandle ahActor, PROCESS_TYPE aWhichList)
{
    ProcessArraysLock.Lock();
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
    struct ActorRef { Actor* p; };
    ActorRef ar = { spactor };
    if (ar.p) {
        AddUnique<ActorPtrHandle, BSTArrayHeapAllocator>(*m_arrays[aWhichList], ahActor);
        releaseRefr(ar.p);
    }
    ProcessArraysLock.Unlock();
}
}   // namespace ns_ProcessLists_AddReferenceUnique

// @f4 0x140f03850  game/ai/ProcessLists.cpp:2151
namespace ns_ProcessLists_AddReference {
template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& r) : uiHandle(r.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& r) const { return uiHandle == r.uiHandle; }
    uint32_t uiHandle;
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
struct HandleArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(const T& item) const
    {
        uint32_t idx = (uint32_t)-1;
        for (uint32_t i = 0; i < size && idx == (uint32_t)-1; ++i)
            if (((T*)data)[i] == item)
                idx = i;
        return idx;
    }
    void Push(const T& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f(this);
        uint32_t idx = AddUninitialized(f, capacity, sizeof(T));
        if (idx != (uint32_t)-1)
        {
            T* p = (T*)data + idx;
            if (p)
                *(uint32_t*)p = item.uiHandle;
        }
    }
};

enum PROCESS_TYPE {};

extern BSSpinLock ProcessArraysLock;

class ProcessLists
{
public:
    void AddReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);

    char pad[0xa0];
    HandleArray<ActorHandle>* AllProcessArrays[4];
};

// src: PC_PDB_2019 0x140f03850
void ProcessLists::AddReference(ActorHandle ahActor, PROCESS_TYPE aWhichList)
{
    ProcessArraysLock.Lock();
    if (AllProcessArrays[aWhichList]->Find(ahActor) == (uint32_t)-1)
        AllProcessArrays[aWhichList]->Push(ahActor);
    ProcessArraysLock.Unlock();
}
}   // namespace ns_ProcessLists_AddReference

// @f4 0x140f03950  game/ai/ProcessLists.cpp:2190
namespace ns_ProcessLists_RemoveReference {
// The engine's global lock guarding the owner's arrays.  src: reasoned name
extern "C" BSSpinLock ProcessArraysLock;

// The global lock's acquire side.  src: traced callee
extern "C" void BSSpinLock_Lock(void* lock, uint32_t flags);

// Removes a run of elements from an int array.  src: traced callee
extern "C" void BSTArray_RemoveFast_Actor(void* array, uint32_t index, uint32_t count);

// One int array: the heap allocator block followed by the shared array base.
// src: reasoned name
struct IntArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// The owner holding one array per index.  src: reasoned name
struct ProcessLists {
    char pad00[0xa0];
    IntArray* arrays[1];              // +0xa0
    void RemoveReference(const int32_t* value, int index);
};

// Removes the first occurrence of a value from one of the owner's indexed
// arrays, under the global lock.  src: reasoned name
void ProcessLists::RemoveReference(const int32_t* ahActor, int aWhichList)
{
    BSSpinLock_Lock(&ProcessArraysLock, 0);

    if (aWhichList < PROCESS_TYPE_COUNT && aWhichList != PROCESS_TYPE_NONE) {
        IntArray* array = arrays[aWhichList];

        int found = -1;
        for (uint32_t i = 0; i < array->base.size; ++i) {
            if (found != -1)
                break;
            if (((int32_t*)array->allocator.data)[i] == *ahActor)
                found = i;
        }

        if (found != -1)
            BSTArray_RemoveFast_Actor(array, found, 1);
    }

    // Release the global lock: the last holder clears the owner as well.
    ProcessArraysLock.Unlock();
}
}   // namespace ns_ProcessLists_RemoveReference

// @f4 0x140f03c50  game/ai/ProcessLists.cpp:940
// Reasoned: an event sink: handles events of kind 4; always continues.
struct ProcessLists_ProcessEvent_Sink
{
    void ProcessLists_RemoveStaleHandles(const int32_t* kind);
    int32_t ProcessLists_ProcessEvent(const int32_t* kind);
};

int32_t ProcessLists_ProcessEvent_Sink::ProcessLists_ProcessEvent(const int32_t* kind)
{
    if (*kind == 4)
        ProcessLists_RemoveStaleHandles(kind);
    return 0;
}

// @f4 0x140f04900  game/ai/ProcessLists.cpp:925
namespace ns_ProcessLists_QueueLowMovementMessage {
class ProcessLists;
extern "C" uint32_t* Actor_GetActorHandle(void* arg, uint32_t* out);
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_Actor(void* queue);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_Actor(void* arg1, void* arg2);
extern "C" void** Actor_QMovementControllerNPC(void* arg);
extern "C" void MovementControllerNPC_ProcessMessages(void* arg);

extern "C" char MovementMessageQueue_Free_QueueA_0;
extern "C" char MovementMessageQueue_Queued_QueueA_0;

// ProcessLists_QueueLowMovementMessage: 117 bytes.
extern "C" void ProcessLists_QueueLowMovementMessage(ProcessLists* self, void* arActor)
{
    (void)self;
    uint32_t value;
    uint32_t* pValue = Actor_GetActorHandle(arActor, &value);
    void* ptr = BSTLocklessQueue_PtrMultiProdCons_Next_Actor(&MovementMessageQueue_Free_QueueA_0);
    if (ptr != nullptr) {
        *(uint32_t*)ptr = *pValue;
        BSTLocklessQueue_PtrMultiProdCons_Add_Actor(&MovementMessageQueue_Queued_QueueA_0, ptr);
        return;
    }

    void** obj = Actor_QMovementControllerNPC(arActor);
    if (*obj != nullptr) {
        MovementControllerNPC_ProcessMessages(*Actor_QMovementControllerNPC(arActor));
    }
}
}   // namespace ns_ProcessLists_QueueLowMovementMessage

// @f4 0x140f049a0  game/ai/ProcessLists.cpp:2274
namespace ns_ProcessLists_UpdateNonHighActors {
// src: PC_PDB_2019 0x140f049a0
// ProcessLists::UpdateNonHighActors (Game/ai/ProcessLists.cpp)

extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	uint32_t GetSize() const { return size; }
};

// BSPointerHandle<Actor> (the handle value)
typedef uint32_t ActorHandle;

class Calendar;
// Calendar::GetHour (not bound by name)
float Calendar_GetHour(Calendar* apCalendar);
// Calendar::pinstanceS
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;

// Counter decremented and event signalled after the list updates (runtime-initialized)
extern long LowListIndex_Active;
extern void* LowListIndex_EndEvent;

class LowListIndex
{
public:
	LowListIndex(float afUnknown, float afHour, bool abSleeping, float afSecondsPassed, unsigned int auiCount);
	static void Reset();

	unsigned int uiIndex;
};

class ProcessLists
{
public:
	enum LevelFlags
	{
		LOW = 1,
		MIDDLE_LOW = 2,
		MIDDLE_HIGH = 4,
	};

	void UpdateNonHighActors(float afSecondsPassed, bool abSleeping, LevelFlags aeFlags);
	void UpdateMiddleHighList(bool abForce);
	void UpdateMiddleLowList(bool abForce);
	void LowMovementMessages();

protected:
	void DoUpdateLowList(bool abForce);

public:
	void* pSinkVtbl00;
	void* pSingleton08;
	void* pMovementSyncSema10;
	float fCrimeUpdateTimer;
	float fRemoveExcessDeadTimer;
	int iNumberHighActors;
	int iNumberFullyEnabledHighActors;
	int iCrimeNumber;
	unsigned int hStatdetect;
	bool bRunDetection;
	bool bShowDetectionStats;
	bool bProcessHigh;
	bool bProcessLow;
	bool bProcessMHigh;
	bool bProcessMLow;
	bool bProcessSche;
	bool bShowSubtitle;
	bool bUpdatingLowList;
	float fSecondsPassedNoProcess;
	BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;
	BSTArray<ActorHandle, BSTArrayHeapAllocator> LowActorHandleArray;
};

void ProcessLists::UpdateNonHighActors(float afSecondsPassed, bool abSleeping, LevelFlags aeFlags)
{
	LowListIndex::Reset();
	// 20.0f
	LowListIndex Indexer(20.0f, Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar), abSleeping, afSecondsPassed, LowActorHandleArray.GetSize());
	if (aeFlags & MIDDLE_HIGH)
		UpdateMiddleHighList(false);
	if (aeFlags & MIDDLE_LOW)
		UpdateMiddleLowList(false);
	if (aeFlags & LOW)
		DoUpdateLowList(false);
	_InterlockedDecrement(&LowListIndex_Active);
	SetEvent(LowListIndex_EndEvent);
	if (aeFlags & LOW)
		LowMovementMessages();
}
}   // namespace ns_ProcessLists_UpdateNonHighActors

// @f4 0x140f04a80  game/ai/ProcessLists.cpp:897
namespace ns_ProcessLists_UpdateLowList {
uint64_t ProcessLists_UpdateMiddleLowList(uint64_t, uint32_t);
uint64_t ProcessLists_DoUpdateLowList(uint64_t, uint32_t);

extern volatile long LowListIndex_Active;
extern uint64_t LowListIndex_StartEvent;
extern uint64_t LowListIndex_EndEvent;

void ProcessLists_UpdateLowList(uint64_t self, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x214);
    if (value1 == 0) {
        return;
    }
    _InterlockedIncrement(&LowListIndex_Active);
    const uint64_t value3 = LowListIndex_StartEvent;
    static_cast<uint32_t>(WaitForSingleObjectEx(reinterpret_cast<void*>(value3), static_cast<DWORD>((static_cast<uint32_t>(arg2) | 0xffffffffu)), static_cast<BOOL>(0)));
    ProcessLists_UpdateMiddleLowList(self, 0);
    ProcessLists_DoUpdateLowList(self, 0);
    _InterlockedDecrement(&LowListIndex_Active);
    const uint64_t value8 = LowListIndex_EndEvent;
    static_cast<uint32_t>(SetEvent(reinterpret_cast<void*>(value8)));
    return;
}
}   // namespace ns_ProcessLists_UpdateLowList

// @f4 0x140f04af0  game/ai/ProcessLists.cpp:914
namespace ns_ProcessLists_UpdateLowListHelp {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" void ProcessLists_DoUpdateLowList(void* self, uint32_t flags);
extern "C" void* LowListIndex_StartEvent;
extern "C" void* LowListIndex_EndEvent;
extern "C" volatile long LowListIndex_Active;

struct ProcessLists {
    uint8_t unk00[0x214];
    uint8_t bRunSchedules;
};

extern "C" void ProcessLists_UpdateLowListHelp(ProcessLists* self)
{
    if (self->bRunSchedules == 0) {
        return;
    }
    _InterlockedIncrement(&LowListIndex_Active);
    WaitForSingleObjectEx(LowListIndex_StartEvent, 0xFFFFFFFFU, 0);
    ProcessLists_DoUpdateLowList(self, 0);
    _InterlockedDecrement(&LowListIndex_Active);
    SetEvent(LowListIndex_EndEvent);
}
}   // namespace ns_ProcessLists_UpdateLowListHelp

// @f4 0x140f05030  game/ai/ProcessLists.cpp:2431
namespace ns_ProcessLists_UpdateActorsMovementImmediate {
template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
    uint32_t bits;
};

template <class T, class Manager> class BSPointerHandleManagerInterface;
template <class T> class NiPointer;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    void GetSmartPointer(NiPointer<T>& result) const;
};

template <class T>
class NiPointer {
public:
    NiPointer() : pointer(nullptr) {}

    T* get() const { return pointer; }

private:
    T* pointer;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T, class Handle>
void BSPointerHandle<T, Handle>::GetSmartPointer(NiPointer<T>& result) const {
    BSPointerHandle copy(*this);
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(copy, result);
}


enum BUMP_TYPE { BUMP_NONE = -1 };

class AIProcess {
public:
    void SetBumped(BUMP_TYPE bumpType);
};

class TESForm {
public:
    virtual ~TESForm();
    uint8_t unknown08[8];
    uint32_t formFlags;
    uint8_t unknown14[12];

    bool IgnoresMovement() const { return (formFlags >> 21) & 1; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class Actor : public TESObjectREFR {
public:
    void UpdateMovement(float delta);

    uint8_t unknown30[0x2a0];
    uint32_t boolFlags;
    bool ProcessesMovement() const { return (boolFlags >> 1) & 1; }
    bool SkipsMovement() const { return (boolFlags >> 9) & 1; }
    uint8_t unknown2d4[0x2c];
    AIProcess* currentProcess;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef const T* const_iterator;
    const_iterator begin() const {
        if (!size)
            return const_iterator();
        return static_cast<const T*>(this->data);
    }
    const_iterator end() const {
        if (!size)
            return const_iterator();
        return static_cast<const T*>(this->data) + size;
    }
};

class ProcessLists {
public:
    void UpdateActorsMovementImmediate(float delta) const;

private:
    uint8_t unknown00[0x40];
    BSTArray<BSPointerHandle<Actor> > highActorHandles;
    uint8_t unknown58[0x1bd];
    bool updateHighActors;
};

// src: PC_PDB_2019 0x140f05030
void ProcessLists::UpdateActorsMovementImmediate(float afDelta) const {
    if (!updateHighActors)
        return;

    auto first = highActorHandles.begin();
    const auto last = highActorHandles.end();
    for (; first != last; ++first) {
        NiPointer<Actor> spactor;
        (*first).GetSmartPointer(spactor);
        if (Actor* actor = spactor.get()) {
            if (!actor->SkipsMovement() && !actor->IgnoresMovement() && actor->ProcessesMovement()) {
                if (AIProcess* process = actor->currentProcess) {
                    process->SetBumped(BUMP_NONE);
                    actor->UpdateMovement(afDelta);
                }
            }
            actor->DecRefCount();
        }
    }
}
}   // namespace ns_ProcessLists_UpdateActorsMovementImmediate

// @f4 0x140f05150  game/ai/ProcessLists.cpp:2451
namespace ns_ProcessLists_UpdateActorsMovementPlayerSleepWait {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }


struct HandleArray
{
    uint32_t* data;     // 0x00
    uint32_t capacity;  // 0x08
    uint32_t pad0c;
    uint32_t size;      // 0x10

    uint32_t* begin() { return size == 0 ? 0 : data; }
    uint32_t* end() { return size == 0 ? 0 : data + size; }
};

class Actor
{
public:
    char pad00[0x20];
    class Handle {
    public:
        virtual void Slot0();
        virtual void DeleteThis() throw();
        volatile long count;
        void DecRefHandle() throw()
        {
            if ((AtomicDecrement(&count) & 0x3ff) == 0)
                DeleteThis();
        }
    } handle;   // 0x20
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t* handle, Actor** out);
// Actor::UpdateLowMovement
void Actor_UpdateLowMovement(Actor* actor, float afDelta);

class ProcessLists
{
public:
    char pad00[0x40];
    HandleArray HighActorHandleArray;     // 0x40
    char pad58[0x215 - 0x58];
    bool bUpdateActorsInPlayerCell;                 // 0x215

    void UpdateActorsMovementPlayerSleepWait(float afDelta) const;
};

// src: PC_PDB_2019 0x140f05150
void ProcessLists::UpdateActorsMovementPlayerSleepWait(float afDelta) const
{
    if (bUpdateActorsInPlayerCell)
    {
        HandleArray& arr = const_cast<HandleArray&>(HighActorHandleArray);
        uint32_t* it = arr.begin();
        uint32_t* last = arr.end();
        for (; it != last; ++it)
        {
            uint32_t hactor = *it;
            Actor* spactor = 0;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&hactor, &spactor);
            Actor* actor = spactor;
            if (actor)
            {
                Actor_UpdateLowMovement(actor, afDelta);
                actor->handle.DecRefHandle();
            }
        }
    }
}
}   // namespace ns_ProcessLists_UpdateActorsMovementPlayerSleepWait

// @f4 0x140f05220  game/ai/ProcessLists.cpp:5230
namespace ns_ProcessLists_Update3DAfterResting {
// The handle-counted base embedded in a reference.
struct BSHandleRefObject {
    virtual void Unk_00();
    virtual void DeleteThis();

    void DecRefHandle() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

struct TESObjectCELL {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;

    bool IsFlag13Set() const { return (flags >> 13) & 1; }
};

struct ActorState {
    virtual void Unk_00();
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
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn();
    virtual void SetWeaponState();
    virtual void DoSetSitSleepState();
    virtual int GetState();
};

struct Record;
bool IsStateByteOne(const void* owner, const Record* record);

struct Ref {
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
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
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D(void* target, bool flag);
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk_8B();
    virtual void* Unk_8C();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk_A1();
    virtual void Unk_A2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk_B3();
    virtual void Unk_B4();
    virtual void Unk_B5();
    virtual void Unk_B6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual bool TryChangeSkyCellActorsProcessLevel();

    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRef;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    TESObjectCELL* baseForm;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t data_pObjectReference;
    uint64_t unkE8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    ActorState component;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t pSinksA_pBuffer;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    void* pCurrentProcess;
};

struct HandleArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern void* tes_2;
extern void* BSTSingletonSDMBase_pinstanceS_ModelLoader;
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(uint32_t* handle, Ref** out);
void AIProcess_CheckforNewPackage(void* manager, Ref* ref, bool flag);
void Actor_ClearPath(Ref* ref);
bool TES_IsCellLoaded(void* owner, TESObjectCELL* form, bool flag);
bool TESObjectCELL_CheckRefWants3D(TESObjectCELL* form, Ref* ref);
void TESObjectCELL_AddReference_TESObjectCELL_Reference(TESObjectCELL* form, Ref* ref, bool flag);
void Actor_InitializeChairBedQuickPosition(Ref* ref);
bool TESObjectREFR_IsCellAttached(Ref* ref);
void AIProcess_InitActorAnimPose(void* manager, Ref* ref);

struct ProcessLists {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t MovementSyncSema;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t HighActorHandleArray_pBuffer;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t LowActorHandleArray_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t MiddleHighActorHandleArray_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t MiddleLowActorHandleArray_pBuffer;
    uint64_t unk90;
    uint64_t unk98;
    HandleArray* lists[4];

    void ProcessLists_Update3DAfterResting();
};

void ProcessLists::ProcessLists_Update3DAfterResting() {
    for (HandleArray* list : lists) {
        if (!list) {
            continue;
        }
        for (uint32_t i = 0; i < list->base.size; ++i) {
            Ref* spactor = nullptr;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(static_cast<uint32_t*>(list->alloc.data) + i, &spactor);
            Ref* ref = spactor;
            if (!ref) {
                continue;
            }
            if (ref->pCurrentProcess) {
                AIProcess_CheckforNewPackage(ref->pCurrentProcess, ref, true);
            }
            Actor_ClearPath(ref);
            TESObjectCELL* base = ref->baseForm;
            if (base && base->IsFlag13Set()) {
                if (ref->TryChangeSkyCellActorsProcessLevel()) {
                    i = 0;
                }
            } else if (ref->Unk_8C() && (!base || !TES_IsCellLoaded(tes_2, base, false))) {
                ref->Set3D(nullptr, true);
            } else if (!ref->Unk_8C() && !IsStateByteOne(BSTSingletonSDMBase_pinstanceS_ModelLoader, reinterpret_cast<const Record*>(ref)) && base &&
                       TES_IsCellLoaded(tes_2, base, true) && TESObjectCELL_CheckRefWants3D(base, ref)) {
                TESObjectCELL_AddReference_TESObjectCELL_Reference(base, ref, false);
                Actor_InitializeChairBedQuickPosition(ref);
                i = 0;
            } else if (ref->Unk_8C() && TESObjectREFR_IsCellAttached(ref) && !IsStateByteOne(BSTSingletonSDMBase_pinstanceS_ModelLoader, reinterpret_cast<const Record*>(ref)) &&
                       ref->pCurrentProcess && ref->component.GetState() == 0) {
                AIProcess_InitActorAnimPose(ref->pCurrentProcess, ref);
            }
            ref->handleRef.DecRefHandle();
        }
    }
}
}   // namespace ns_ProcessLists_Update3DAfterResting

// @f4 0x140f05520  game/ai/ProcessLists.cpp:2228
namespace ns_ProcessLists_UpdateLowProcessStaticGameTimeValues {
// src: imports anonymous namespace 0x140f05520, settings cache refresh.

extern "C" void* BSTSingletonSDMBase_pinstanceS_Calendar;

float Calendar_GetHour(void* setting);
int32_t Calendar_GetYear(void* setting);
int32_t Calendar_GetMonth(void* setting);
int32_t Calendar_GetDay(void* setting);

extern "C" float AIProcess_fCurrentGameHour;
extern "C" int32_t AIProcess_iCurrentGameYear;
extern "C" int32_t AIProcess_eCurrentGameMonth;
extern "C" uint8_t AIProcess_cCurrentGameDay;

void ProcessLists_UpdateLowProcessStaticGameTimeValues()
{
    AIProcess_fCurrentGameHour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
    AIProcess_iCurrentGameYear = Calendar_GetYear(BSTSingletonSDMBase_pinstanceS_Calendar);
    AIProcess_eCurrentGameMonth = Calendar_GetMonth(BSTSingletonSDMBase_pinstanceS_Calendar);
    AIProcess_cCurrentGameDay = (uint8_t)Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar);
}
}   // namespace ns_ProcessLists_UpdateLowProcessStaticGameTimeValues

// @f4 0x140f05d90  game/ai/ProcessLists.cpp:3476
namespace ns_ProcessLists_ProcessInitPackageLocationsQueue {
template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned iBits;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;

template<class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T *pCurrent;
    BSTArrayIterator(T *p) : pCurrent(p) {}
    T &operator*() const { return *pCurrent; }
    BSTArrayIterator &operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayIterator &rhs) const { return pCurrent != rhs.pCurrent; }
};
template<class T> class HandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    T *begin() { return !size ? 0 : static_cast<T *>(data); }
    T *end() { return !size ? 0 : static_cast<T *>(data) + size; }
    T *erase(iterator it) {
        unsigned index = static_cast<unsigned>(it.pCurrent - static_cast<T *>(data));
        if (size == 1) {
            if (data) size = 0;
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
        it.pCurrent = !size ? 0 : static_cast<T *>(data) + index;
        return it.pCurrent;
    }
};
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long refCount;
};
extern void BSPathingSolution_dtor(BSPathingSolution *);
class BSActorPathingMessage {
public:
    unsigned type;
    BSPathingRequest *request;
    BSPathingSolution *solution;
    BSActorPathingMessage();
    ~BSActorPathingMessage() {
        BSPathingSolution *path = solution;
        if (path && !_InterlockedDecrement(&path->refCount)) {
            BSPathingSolution_dtor(path);
            MemoryManager::Instance().Deallocate(path, false);
        }
        BSPathingRequest *pending = request;
        if (pending && !_InterlockedDecrement(&pending->refCount)) delete pending;
    }
};
struct PathingMessageVisitor { BSActorPathingMessage *msg; };
class InitPackageLocationVisitor {};
class ActorPathingQueue;
extern ActorPathingQueue PackageLocationsAwaitingPathsA;
extern void BSTArray_ConditionalRemove_PackageLocationsAwaitingPaths(ActorPathingQueue *, PathingMessageVisitor &, bool);
extern int ProcessLists_lambda_fb826251_operator_call(InitPackageLocationVisitor *, ActorHandle &, bool &);
enum CALENDAR_MONTH {};
class Calendar { public: unsigned GetYear() const; CALENDAR_MONTH GetMonth() const; };
extern Calendar *BSTSingletonSDMBase_pinstanceS_Calendar;
extern float AIProcess_fCurrentGameHour;
extern unsigned AIProcess_iCurrentGameYear;
extern int AIProcess_eCurrentGameMonth;
extern unsigned char AIProcess_cCurrentGameDay;
extern float Calendar_GetHour(const Calendar *);
extern unsigned char Calendar_GetDay(const Calendar *);
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
    unsigned previous;
public:
    MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};
class ProcessLists {
public:
    char processState[0x1b0];
    HandleArray<ActorHandle> InitPackageLocationsQueue;
    BSSpinLock PackageLocationsQueueLock;
    void ProcessInitPackageLocationsQueue() throw(); // Q14: nonthrowing queue processing
};

// src: PC_PDB_2019 0x140f05d90
void ProcessLists::ProcessInitPackageLocationsQueue() throw() {
    MemoryContext context(0x70);
    PackageLocationsQueueLock.Lock();
    AIProcess_fCurrentGameHour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
    AIProcess_iCurrentGameYear = BSTSingletonSDMBase_pinstanceS_Calendar->GetYear();
    AIProcess_eCurrentGameMonth = BSTSingletonSDMBase_pinstanceS_Calendar->GetMonth();
    AIProcess_cCurrentGameDay = Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar);
    BSActorPathingMessage msg;
    PathingMessageVisitor visitor = { &msg };
    BSTArray_ConditionalRemove_PackageLocationsAwaitingPaths(&PackageLocationsAwaitingPathsA, visitor, false);
    InitPackageLocationVisitor init;
    typedef HandleArray<ActorHandle>::iterator Iterator;
    Iterator it = InitPackageLocationsQueue.begin();
    int result = 1;
    while (it != Iterator(InitPackageLocationsQueue.end()) && result == 1) {
        bool remove = false;
        result = ProcessLists_lambda_fb826251_operator_call(&init, *it, remove);
        if (remove) it = InitPackageLocationsQueue.erase(it);
        else ++it;
    }
    PackageLocationsQueueLock.Unlock();
}
}   // namespace ns_ProcessLists_ProcessInitPackageLocationsQueue

// @f4 0x140f06090  game/ai/ProcessLists.cpp:3624
namespace ns_ProcessLists_ProcessSyncPositionQueue {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct ProcessLists {
    uint8_t unk00[0x1c8];
    BSSpinLock lock;
    uint8_t unk1d0[0x18];
    uint8_t sub1e8[8];
    void ProcessSyncPositionQueue();
};

extern "C" void BSTArray_ConditionalRemove_SyncQueueObj(void* sub, uint64_t* out, uint8_t flag);

void ProcessLists::ProcessSyncPositionQueue() {
    LockGuard guard(&lock);
    uint64_t val;
    BSTArray_ConditionalRemove_SyncQueueObj(sub1e8, &val, 1);
}
}   // namespace ns_ProcessLists_ProcessSyncPositionQueue

// @f4 0x140f06100  game/ai/ProcessLists.cpp:3470
namespace ns_ProcessLists_InitPackageLocationsStillWaitingP {
extern uint32_t PackageLocationsAwaitingPathsA_iSize;

bool ProcessLists_InitPackageLocationsStillWaitingP()
{
    return PackageLocationsAwaitingPathsA_iSize != 0;
}
}   // namespace ns_ProcessLists_InitPackageLocationsStillWaitingP

// @f4 0x140f06200  game/ai/ProcessLists.cpp:2626
// src: reasoned - address of subobject at 0x180
void* ProcessLists_GetAliveActorList(void* self)
{
    return (char*)self + 0x180;
}

// @f4 0x140f06210  game/ai/ProcessLists.cpp:2720
namespace ns_ProcessLists_InsertAliveActor {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }
    bool operator!() const { return !kHandle.uiBits; }
    operator bool() const { return kHandle.uiBits != 0; }

    Handle kHandle;
};

// One slot of the handle table: the handle bits (index 0-20, age 21-25, in use 26) and the object.
struct HandleEntry
{
    unsigned int uiBits;
    NiRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // the handle table

// Whether a handle still names a live object.
template <class T>
inline bool IsHandleValid(BSPointerHandle<T> arHandle)
{
    const unsigned int uiHandle = arHandle.kHandle.uiBits;
    const unsigned int uiIndex = uiHandle & 0x1fffff;
    const unsigned int uiEntryBits = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex].uiBits;
    if (!(uiEntryBits & 0x4000000))
        return false;
    if ((uiEntryBits ^ uiHandle) & 0x3e00000)
        return false;
    return (BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex].pObject->GetRefCount() >> 11) == uiIndex;
}

// src: Gamebryo (BSSimpleList: a singly linked list whose head node is held in place)
template <class T>
class BSSimpleList
{
public:
    typedef BSSimpleList* (*CreateNodeFunction)(T, void*);

    // The node that holds the item, or null.
    BSSimpleList* Find(const T& arItem)
    {
        for (BSSimpleList* pNode = this; pNode; pNode = pNode->m_pkNext)
        {
            if (pNode->m_item == arItem)
                return pNode;
        }
        return 0;
    }

    BSSimpleList() : m_item(), m_pkNext(0) {}
    explicit BSSimpleList(const T& arItem) : m_item(arItem), m_pkNext(0) {}

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void* operator new(size_t, void* apWhere) { return apWhere; }

    bool IsEmpty() const { return !m_item; }

    // Puts the item in front; the old head moves into a new second node.
    __forceinline void AddHead(const T& arItem)
    {
        if (!IsEmpty())
        {
            BSSimpleList* pNode = new BSSimpleList(m_item);
            pNode->m_pkNext = m_pkNext;
            m_pkNext = pNode;
            m_item = arItem;
        }
        else
            m_item = arItem;
    }

    T m_item;
    BSSimpleList* m_pkNext;
};

// src: PC_PDB_2019 (ProcessLists, 536 bytes; only the live-actor list is spelled out)
class ProcessLists
{
public:
    void InsertAliveActor(BSPointerHandle<Actor> ahActor);

    char cProcessListsData[0x180];
    BSSimpleList<BSPointerHandle<Actor> > AliveActorList;   // 0x180
    char cProcessListsData2[0x218 - 0x190];
};

// Adds the actor to the list of live actors when its handle is live and it is not listed yet.
// src: PC_PDB_2019 0x140f06210
void ProcessLists::InsertAliveActor(BSPointerHandle<Actor> ahActor)
{
    if (IsHandleValid(ahActor) && !AliveActorList.Find(ahActor) && ahActor)
        AliveActorList.AddHead(ahActor);
}
}   // namespace ns_ProcessLists_InsertAliveActor

// @f4 0x140f06310  game/ai/ProcessLists.cpp:2730
namespace ns_ProcessLists_RemoveAliveActor {
void BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_Remove(unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void ProcessLists_RemoveAliveActor(unsigned __int64 auiArg0, unsigned __int64 ahActor)
{
	BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_Remove(auiArg0 + 0x180, ahActor, 0, 0);
}
}   // namespace ns_ProcessLists_RemoveAliveActor

// @f4 0x140f064f0  game/ai/ProcessLists.cpp:2634
namespace ns_ProcessLists_PopIdleChatterActorList {

typedef BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > ActorHandleList;

template <class T>
class NiPointer
{
public:
    T* m_pObject;   // 0x0
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >&, NiPointer<T>&);
};

// src: PDB 1.10.155 (DIALOGUE_TYPE / DIALOGUE_SUBTYPE)
enum DIALOGUE_TYPE
{
    DT_MISCELLANEOUS = 7
};

enum DIALOGUE_SUBTYPE
{
    DST_MISC_IDLE = 0x68
};

// src: PC_PDB_2019 (AIProcess::ProcessGreet)
bool AIProcess_ProcessGreet_DIALOGUE_TYPE(AIProcess* apProcess, Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype,
                   TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool abFlag7, bool abFlag8,
                   bool abFlag9, bool abFlag10);

// src: PC_PDB_2019 (AIProcess::GetSoundDelay)
float AIProcess_GetSoundDelay(AIProcess* apProcess);

// src: PC_PDB_2019 (AIProcess::SetIdleChatterTimer)
void AIProcess_SetIdleChatterTimer(AIProcess* apProcess, float afTimer);

// src: PC_PDB_2019 (AIProcess::GetIdleChatterTimer)
float AIProcess_GetIdleChatterTimer(AIProcess* apProcess);

// src: PC_PDB_2019 (BSSimpleList<...>::RemoveAll)
void BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll(ActorHandleList* apList, void* apItem, void* apArg);

// src: PDB 1.10.155 (PlayerCharacter derives from Actor; bIdleChatter is bit 0 of the flag byte at 0xe02)
class PlayerCharacter : public Actor
{
public:
    struct ChatterState { unsigned char bIdleChatter : 1; };
    ChatterState& Chatter() { return *reinterpret_cast<ChatterState*>(reinterpret_cast<char*>(this) + 0xe02); }
    bool HasIdleChatter() { return Chatter().bIdleChatter != 0; }
    AIProcess& CurrentProcess() { return *pCurrentProcess; }
};

// src: PDB 1.10.155 (ProcessLists; IdleChatterActorList at 0x190)
class ProcessLists
{
public:
    void PopIdleChatterActorList();

    ActorHandleList& ChatterActors() { return *reinterpret_cast<ActorHandleList*>(reinterpret_cast<char*>(this) + 0x190); }
};

extern NiPointer<PlayerCharacter> pPlayer;   // the player character
extern float appTimer_fDelta;               // appTimer.fDelta
extern SettingT<GameSettingCollection> fTimeBetweenIdleChatter;

// src: PC_PDB_2019 0x140f064f0
void ProcessLists::PopIdleChatterActorList()
{
    ActorHandleList& pIdleChatterActorList = ChatterActors();   // 0x190

    // Q14: keep handle resolution separate from the local ownership of the actor.
    NiPointer<Actor> actor;
    if (pIdleChatterActorList.m_pkNext != nullptr || pIdleChatterActorList.m_item.iBits != 0)
    {
        NiPointer<Actor> spmember;
        spmember.m_pObject = nullptr;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pIdleChatterActorList.m_item, spmember);
        actor.m_pObject = spmember.m_pObject;
        if (actor.m_pObject != nullptr && actor.m_pObject->pCurrentProcess != nullptr && !pPlayer.m_pObject->Chatter().bIdleChatter)
        {
            if (AIProcess_ProcessGreet_DIALOGUE_TYPE(actor.m_pObject->pCurrentProcess, actor.m_pObject, DT_MISCELLANEOUS, DST_MISC_IDLE,
                              nullptr, nullptr, false, false, true, false)
                && AIProcess_GetSoundDelay(actor.m_pObject->pCurrentProcess) >= 0.0f)
            {
                pPlayer.m_pObject->Chatter().bIdleChatter = 1;
                AIProcess_SetIdleChatterTimer(pPlayer.m_pObject->pCurrentProcess, 0.0f);
            }
        }
        ActorHandleList* pNode = pIdleChatterActorList.m_pkNext;
        if (pNode != nullptr)
        {
            pIdleChatterActorList.m_pkNext = pNode->m_pkNext;
            pIdleChatterActorList.m_item.iBits = pNode->m_item.iBits;
            pNode->m_pkNext = nullptr;
            BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll(pNode, nullptr, nullptr);
            MemoryManager::Instance().Deallocate(pNode, false);
        }
        else
        {
            pIdleChatterActorList.m_item.iBits = 0;
        }
        if (actor.m_pObject != nullptr)
            actor.m_pObject->DecRefCount();
    }

    if (pPlayer.m_pObject->HasIdleChatter())
    {
        float fDelta = appTimer_fDelta;
        AIProcess& process = pPlayer.m_pObject->CurrentProcess();
        float fTimer = AIProcess_GetIdleChatterTimer(&process);
        AIProcess_SetIdleChatterTimer(&process, fTimer + fDelta);
        AIProcess* pPlayerProcess = pPlayer.m_pObject->pCurrentProcess;
        float fMaxTimer = fTimeBetweenIdleChatter.Float();
        if (AIProcess_GetIdleChatterTimer(pPlayerProcess) > fMaxTimer)
            pPlayer.m_pObject->Chatter().bIdleChatter = 0;
    }
}
}   // namespace ns_ProcessLists_PopIdleChatterActorList

// @f4 0x140f066d0  game/ai/ProcessLists.cpp:2663
namespace ns_ProcessLists_InsertIdleChatterActorList {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }

    Handle kHandle;
};

// One slot of the handle table: the handle bits (index 0-20, age 21-25, in use 26) and the object.
struct HandleEntry
{
    unsigned int uiBits;
    NiRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // the handle table

// Whether a handle still names a live object.
template <class T>
inline bool IsHandleValid(BSPointerHandle<T> arHandle)
{
    const unsigned int uiHandle = arHandle.kHandle.uiBits;
    const unsigned int uiIndex = uiHandle & 0x1fffff;
    const unsigned int uiEntryBits = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex].uiBits;
    if (!(uiEntryBits & 0x4000000))
        return false;
    if ((uiEntryBits ^ uiHandle) & 0x3e00000)
        return false;
    return (BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex].pObject->GetRefCount() >> 11) == uiIndex;
}

// src: Gamebryo (BSSimpleList: a singly linked list whose head node is held in place)
template <class T>
class BSSimpleList
{
public:
    typedef BSSimpleList* (*CreateNodeFunction)(T, void*);

    // The node that holds the item, or null.
    BSSimpleList* Find(const T& arItem)
    {
        for (BSSimpleList* pNode = this; pNode; pNode = pNode->m_pkNext)
        {
            if (pNode->m_item == arItem)
                return pNode;
        }
        return 0;
    }

    void AddTail(const T& arItem, CreateNodeFunction apCreateNode = 0, void* apData = 0);

    T m_item;
    BSSimpleList* m_pkNext;
};

// src: PC_PDB_2019 (ProcessLists, 536 bytes; only the idle-chatter list is spelled out)
class ProcessLists
{
public:
    void InsertIdleChatterActorList(BSPointerHandle<Actor> ahActor);

    char cProcessListsData[0x190];
    BSSimpleList<BSPointerHandle<Actor> > IdleChatterActorList;     // 0x190
    BSSimpleList<BSPointerHandle<Actor> > RandomDialogueActorList;  // 0x1a0
    char cProcessListsData2[0x218 - 0x1b0];
};

// Adds the actor to the idle-chatter list when its handle is live and it is not there yet.
// src: PC_PDB_2019 0x140f066d0
void ProcessLists::InsertIdleChatterActorList(BSPointerHandle<Actor> ahActor)
{
    if (IsHandleValid(ahActor) && !IdleChatterActorList.Find(ahActor))
        IdleChatterActorList.AddTail(ahActor);
}
}   // namespace ns_ProcessLists_InsertIdleChatterActorList

// @f4 0x140f06760  game/ai/ProcessLists.cpp:2672
namespace ns_ProcessLists_RemoveIdleChatterActorList {
void BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_Remove(unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void ProcessLists_RemoveIdleChatterActorList(unsigned __int64 auiArg0, unsigned __int64 ahActor)
{
	BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_Remove(auiArg0 + 0x190, ahActor, 0, 0);
}
}   // namespace ns_ProcessLists_RemoveIdleChatterActorList

// @f4 0x140f06780  game/ai/ProcessLists.cpp:2677
struct ProcessLists_IsInIdleChatterActorList_Node
{
    uint32_t            item; // 0x00
    ProcessLists_IsInIdleChatterActorList_Node* next; // 0x08
};

// Reasoned: whether the list at 0x190 contains the item.
struct ProcessLists_IsInIdleChatterActorList_Object
{
    bool ProcessLists_IsInIdleChatterActorList(const uint32_t* item) const;

    uint8_t            unk00[0x190];
    ProcessLists_IsInIdleChatterActorList_Node list; // 0x190
};

bool ProcessLists_IsInIdleChatterActorList_Object::ProcessLists_IsInIdleChatterActorList(const uint32_t* item) const
{
    const ProcessLists_IsInIdleChatterActorList_Node* node = &list;
    while (node && node->item != *item)
        node = node->next;
    return node != NULL;
}

// @f4 0x140f068b0  game/ai/ProcessLists.cpp:2700
namespace ns_ProcessLists_InsertRandomDialogueActorList {
class Actor {
public:
    char pad[8];
    unsigned int m_handle;
    bool MatchesIndex(unsigned int index) const {
        return (m_handle >> 11) == index;
    }
};

struct HandleEntry {
    unsigned int flags;
    unsigned int pad;
    Actor* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other)
        : m_handle(other.m_handle) {}
    bool IsValid() const {
        struct Wrap { unsigned int v; } w = { m_handle };
        unsigned int index = w.v & 0x1fffff;
        HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries + index;
        if ((entry->flags & (1u << 26)) == 0)
            return false;
        if (((entry->flags ^ w.v) & 0x3e00000) != 0)
            return false;
        return entry->object->MatchesIndex(index);
    }
};


class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool zeroMemory);
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
    friend class ProcessLists;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSSimpleList<ActorHandle> DialogueList;

struct ListNode {
    ActorHandle m_item;
    ListNode* m_pkNext;
    ListNode(const ActorHandle& item) : m_item(item), m_pkNext(0) {}
};

class ProcessLists {
    char pad[0x1a0];
public:
    DialogueList RandomDialogueActorList;
    void InsertRandomDialogueActorList(ActorHandle ahActor);
};

// src: PC_PDB_2019 0x140f068b0
void ProcessLists::InsertRandomDialogueActorList(ActorHandle ahActor)
{
    if (ahActor.IsValid() && ahActor.m_handle != 0) {
        if (RandomDialogueActorList.m_item.m_handle != 0) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* mem = reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(0x10, 0, false);
            DialogueList* node = reinterpret_cast<DialogueList*>(mem ? new (mem) ListNode(RandomDialogueActorList.m_item) : 0);
            node->m_pkNext = RandomDialogueActorList.m_pkNext;
            RandomDialogueActorList.m_pkNext = node;
            RandomDialogueActorList.m_item = ahActor;
        } else {
            RandomDialogueActorList.m_item = ahActor;
        }
    }
}
}   // namespace ns_ProcessLists_InsertRandomDialogueActorList

// @f4 0x140f069a0  game/ai/ProcessLists.cpp:2707
namespace ns_ProcessLists_RemoveRandomDialogueActorList {
void BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_Remove(unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void ProcessLists_RemoveRandomDialogueActorList(unsigned __int64 auiArg0, unsigned __int64 ahActor)
{
	BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_Remove(auiArg0 + 0x1a0, ahActor, 0, 0);
}
}   // namespace ns_ProcessLists_RemoveRandomDialogueActorList

// @f4 0x140f069c0  game/ai/ProcessLists.cpp:2713
namespace ns_ProcessLists_IsInRandomDialogueActorList {
struct Node
{
    uint32_t value;
    uint8_t unknown004[0x4];
    Node* next;
};

struct ProcessLists
{
    uint8_t unknown000[0x1a0];
    Node RandomDialogueActorList;
    bool IsInRandomDialogueActorList(const uint32_t& value);
};

bool ProcessLists::IsInRandomDialogueActorList(const uint32_t& ahActor)
{
    Node* node = &RandomDialogueActorList;
    if (node != nullptr)
    {
        uint32_t target = ahActor;
        while (node != nullptr && node->value != target)
            node = node->next;
    }
    return node != nullptr;
}
}   // namespace ns_ProcessLists_IsInRandomDialogueActorList

// @f4 0x140f070d0  game/ai/ProcessLists.cpp:2238
namespace ns_ProcessLists_EnableAI {
class ProcessLists;
void ProcessLists_TurnOffMovementinHigh();

void ProcessLists_EnableAI(void *object, bool abEnable) {
  *(static_cast<char *>(object) + 0x214) = abEnable;
  if (abEnable) {
    return;
  }
  ProcessLists_TurnOffMovementinHigh();
}
}   // namespace ns_ProcessLists_EnableAI

// @f4 0x140f070f0  game/ai/ProcessLists.cpp:2248
// Reasoned: flips the flag at 0x214; turning it off runs ProcessLists_TurnOffMovementinHigh.
struct ProcessLists_ToggleAI_Object
{
    void ProcessLists_TurnOffMovementinHigh();
    void ProcessLists_ToggleAI();

    uint8_t unk000[0x214];
    bool    flag; // 0x214
};

void ProcessLists_ToggleAI_Object::ProcessLists_ToggleAI()
{
    flag = !flag;
    if (!flag)
        ProcessLists_TurnOffMovementinHigh();
}

// @f4 0x140f07110  game/ai/ProcessLists.cpp:2256
// Reasoned: flips the flag at 0x215.
struct ProcessLists_ToggleMovement_Object
{
    void ProcessLists_ToggleMovement();

    uint8_t unk000[0x215];
    bool    flag; // 0x215
};

void ProcessLists_ToggleMovement_Object::ProcessLists_ToggleMovement()
{
    flag = !flag;
}

// @f4 0x140f07130  game/ai/ProcessLists.cpp:2263
// Reasoned: flips the flag at 0x216.
struct ProcessLists_ToggleAnimation_Object
{
    void ProcessLists_ToggleAnimation();

    uint8_t unk000[0x216];
    bool    flag; // 0x216
};

void ProcessLists_ToggleAnimation_Object::ProcessLists_ToggleAnimation()
{
    flag = !flag;
}

// @f4 0x140f07150  game/ai/ProcessLists.cpp:6600
namespace ns_ProcessLists_UpdateHighListTargets {
// src: PC_PDB_2019 0x140f07150

class Actor;
class AIProcess;

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(unsigned int h) : m_handle(h) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSUntypedPointerHandle<21, 5> ActorHandle;

template <class T, class Handle = ActorHandle>
class BSPointerHandle {
public:
    Handle m_handle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) {}
    ~NiPointer() throw() {}
    NiPointer& operator=(const NiPointer& o) { m_pObject = o.m_pObject; return *this; }
    operator T*() const { return m_pObject; }
};

typedef struct {
    void** m_vtable;
    volatile long m_refCount;
} ActorRef;

class Actor {
public:
    char m_pad00[0x10];
    unsigned int m_formFlags;
    char m_pad14[0x0c];
    ActorRef m_refObject;
    char m_pad30[0x2a0];
    unsigned int m_actorFlags;
    char m_pad2d4[0x2c];
    AIProcess* m_currentProcess;
};

static inline void releaseRefr(Actor* p) throw() {
    ActorRef* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(ActorRef*))rc->m_vtable[1])(rc);
}

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle& handle, NiPointer<Actor>& out) throw();
};

class AIProcess {
public:
    void ResetTarget(Actor* p) throw();
};

typedef struct {
    ActorPtrHandle* m_data;
    char m_pad08[0x8];
    unsigned int m_size;
    ActorPtrHandle* begin() const { if (!m_size) return 0; return m_data; }
    ActorPtrHandle* end() const { if (!m_size) return 0; return m_data + m_size; }
} ActorHandleArray;

typedef struct { ActorPtrHandle* p; } ItBox;

class ProcessLists {
    char m_pad00[0x40];
    ActorHandleArray m_high;
    char m_pad58[0x536 - 0x58];
public:
    void UpdateHighListTargets();
};

// src: PC_PDB_2019 0x140f07150
void ProcessLists::UpdateHighListTargets()
{
    ItBox it = { m_high.begin() };
    ItBox* pit = &it;
    ActorPtrHandle* itEnd = m_high.end();
    for (; pit->p != itEnd; ++pit->p)
    {
        ActorPtrHandle hactor = *pit->p;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        Actor* p = spactor;
        if (p)
        {
            AIProcess* ai = p->m_currentProcess;
            if (ai)
            {
                unsigned int flagsA = p->m_actorFlags;
                unsigned int flagsB = p->m_formFlags;
                if (!((unsigned char)(flagsA >> 9) & 1) &&
                    !((unsigned char)(flagsB >> 21) & 1) &&
                    ((unsigned char)(flagsA >> 1) & 1))
                    ai->ResetTarget(p);
            }
            releaseRefr(p);
        }
    }
}
}   // namespace ns_ProcessLists_UpdateHighListTargets

// @f4 0x140f093c0  game/ai/ProcessLists.cpp:2207
extern "C" float fSystemTimeClock;

// src: reasoned — getter for a global float
float ProcessLists_GetSystemTimeClock()
{
    return fSystemTimeClock;
}

// @f4 0x140f094e0  game/ai/ProcessLists.cpp:4070
namespace ns_ProcessLists_StopCombatandAlarmonActor {
uint64_t CombatManager_StopCombatWithActor(uint64_t);
uint64_t AIProcess_SetEndAlarm(uint64_t, uint8_t);
uint64_t PlayerCharacter_SetEscaping(uint64_t, uint32_t, uint32_t);
uint64_t AIProcess_SetNumberGuardsArresting(uint64_t, uint32_t);
uint64_t ProcessLists_StopCombatandAlarmonPlayerTeammates(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_CombatManager;
extern uint64_t TESObjectREFR_pPlayerRefr;
extern uint64_t pPlayer_2;

void ProcessLists_StopCombatandAlarmonActor(uint64_t self, uint64_t apActor, bool bNotAlarm)
{
    if (!(apActor == 0)) {
        const uint64_t value271 = BSTSingletonSDMBase_pinstanceS_CombatManager;
        CombatManager_StopCombatWithActor(value271);
        const uint64_t value461 = TESObjectREFR_pPlayerRefr;
        if (!(apActor != value461)) {
            ProcessLists_StopCombatandAlarmonPlayerTeammates(self);
        }
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(apActor + 0x300);
        if (!(value631 == 0)) {
            AIProcess_SetNumberGuardsArresting(value631, 0);
        }
        const uint64_t value821 = pPlayer_2;
        if (!(apActor != value821)) {
            *reinterpret_cast<uint64_t*>(value821 + 0xcf8) = 0;
            const uint64_t value1051 = pPlayer_2;
            *reinterpret_cast<uint8_t*>(value1051 + 0xdff) = (*reinterpret_cast<const uint8_t*>(value1051 + 0xdff) & 0xfb);
            const uint64_t value1221 = pPlayer_2;
            PlayerCharacter_SetEscaping(value1221, 0, 0);
        }
        if (!(static_cast<uint8_t>(static_cast<uint32_t>(bNotAlarm)) != 0)) {
            const uint64_t value1411 = *reinterpret_cast<const uint64_t*>(apActor + 0x300);
            if (!(value1411 == 0)) {
                AIProcess_SetEndAlarm(value1411, 1);
            }
        }
    }
}
}   // namespace ns_ProcessLists_StopCombatandAlarmonActor

// @f4 0x140f095a0  game/ai/ProcessLists.cpp:4033
namespace ns_ProcessLists_StopCombatandAlarmonPlayerTeammates {
// ---- the objects the handle lists point at ------------------------------------------------------------

class Actor;

// The reference-counting base of every object a handle points at: the table pointer at 0x00, the count at
// 0x08, and the count's low 10 bits keeping the handle references.  src: PDB 1.10.155
class NiRefObject {
public:
    virtual ~NiRefObject();      // 0x00
    virtual void DeleteThis();   // 0x08

    volatile long uiRefCount;    // 0x08
};

// src: PDB 1.10.155 (BSHandleRefObject, Constants)
class BSHandleRefObject : public NiRefObject {
public:
    enum Constants {
        REFCOUNT_BITS = 0xA,
        REFCOUNT_MASK = 0x3FF,
    };
};

// Actor's own virtual table: the slot this routine calls.  src: reasoned (call through [rax+0x800])
struct ActorVtbl {
    void* pfnReserved[0x100];                     // 0x000
    void (*StopCombat)(Actor* apActor);           // 0x800
};


// Only the members this routine touches: the handle reference object at 0x20 and the flags word at 0x2D0.
// src: PDB 1.10.155 (Actor : TESObjectREFR, whose bases hold the reference object at 0x20)
class Actor {
public:
    enum {
        kFlagShift_Teammate = 26,   // src: reasoned (bit index of F4SE's Actor::kFlag_Teammate)
    };

    const ActorVtbl* pVtbl;                   // 0x000
    uint8_t pad008[0x18];                     // 0x008
    BSHandleRefObject HandleRefObject;        // 0x020
    uint8_t pad030[0x2A0];                    // 0x030
    NiTFlags<unsigned int, Actor> m_uFlags;   // 0x2D0
};

// ---- handles and smart pointers -----------------------------------------------------------------------

// A handle to an object of type T: an index into the handle manager's table.  src: PDB 1.10.155
template <uint32_t SIZE, uint32_t FREE_LIST_SIZE>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;   // 0x00
};


// A counted pointer to an object.  src: PDB 1.10.155
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}

    T* m_pObject;   // 0x00
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& a_handle, NiPointer<T>& a_smartPointerOut);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// A cursor into the handle lists.  src: PDB 1.10.155 (BSTArrayIterator<ActorHandle> holds pCurrent)
struct ActorHandleIterator {
    const ActorHandle* pCurrent;   // 0x00
};

// BSTArray<ActorHandle, BSTArrayHeapAllocator>: the allocator's block, then the element count.  src: PDB 1.10.155
struct ActorHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    ActorHandleIterator begin() const
    {
        ActorHandleIterator it;
        it.pCurrent = size == 0 ? nullptr : static_cast<const ActorHandle*>(data);
        return it;
    }

    const ActorHandle* end() const
    {
        return size == 0 ? nullptr : static_cast<const ActorHandle*>(data) + size;
    }
};

// ---- the owning class ---------------------------------------------------------------------------------

class ProcessLists {
public:
    void StopCombatandAlarmonPlayerTeammates();
    void StopCombatandAlarmonActor(Actor* apActor, bool abAlarm);

    uint8_t pad000[0x40];                    // 0x000: the bases and the scalar members before the lists
    ActorHandleArray HighActorHandleArray;   // 0x040
};

// ---- the routine --------------------------------------------------------------------------------------

// src: PC_PDB_2019 0x140f095a0
void ProcessLists::StopCombatandAlarmonPlayerTeammates()
{
    ActorHandleIterator it[1];
    it[0] = HighActorHandleArray.begin();
    const ActorHandle* itEnd = HighActorHandleArray.end();

    for (; it[0].pCurrent != itEnd; ++it[0].pCurrent) {
        ActorHandle hactor = *it[0].pCurrent;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);

        Actor* const pActor = spactor.m_pObject;
        if (pActor) {
            const unsigned int uiFlags = pActor->m_uFlags.Flags;
            if ((unsigned char)(uiFlags >> Actor::kFlagShift_Teammate) & 1) {
                StopCombatandAlarmonActor(pActor, false);
                pActor->pVtbl->StopCombat(pActor);
            }

            BSHandleRefObject* const pRefObject = &pActor->HandleRefObject;
            if ((_InterlockedDecrement(&pRefObject->uiRefCount) & BSHandleRefObject::REFCOUNT_MASK) == 0) {
                pRefObject->DeleteThis();
            }
        }
    }
}
}   // namespace ns_ProcessLists_StopCombatandAlarmonPlayerTeammates

// @f4 0x140f09940  game/ai/ProcessLists.cpp:2980
namespace ns_ProcessLists_RemoveActorFromTempChangeList {
struct ProcessLists {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t MovementSyncSema;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t HighActorHandleArray_pBuffer;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t LowActorHandleArray_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t MiddleHighActorHandleArray_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t MiddleLowActorHandleArray_pBuffer;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t GlobalTempEffectA_pBuffer;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t GlobalEffectsLock;
    uint64_t MagicEffectA_pBuffer;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t MagicEffectsLock;
    uint64_t InterfaceEffectA_pBuffer;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t InterfaceEffectsLock;
    uint64_t ReferenceMuzzleFlashList_m_item;
    uint64_t ReferenceMuzzleFlashList_m_pkNext;
    void* TempShouldMoveArray_pBuffer;
    uint32_t TempShouldMoveArray_iAllocSize;
    uint32_t unk174;
    uint32_t TempShouldMoveArray_iSize;
};

struct Actor {
    uint8_t unk00[0x2d0];
    uint32_t flags;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t mode);
uint32_t* TESObjectREFR_GetHandle(void* source, void* out);

extern BSSpinLock TempChangeListLock;

void ProcessLists_RemoveActorFromTempChangeList(ProcessLists* list, Actor* apActor)
{
    BSSpinLock_Lock(&TempChangeListLock, 0);

    uint32_t id;
    uint32_t* found = TESObjectREFR_GetHandle(apActor, &id);

    uint32_t count = list->TempShouldMoveArray_iSize;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (static_cast<uint32_t*>(list->TempShouldMoveArray_pBuffer)[i] == *found)
            index = i;
    }

    if (index != ~0u) {
        if (list->TempShouldMoveArray_iSize == 1) {
            if (list->TempShouldMoveArray_pBuffer != 0)
                list->TempShouldMoveArray_iSize = 0;
        } else {
            list->TempShouldMoveArray_iSize = list->TempShouldMoveArray_iSize;
            BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(&list->TempShouldMoveArray_iSize);
            base->MoveItems(list->TempShouldMoveArray_pBuffer, index, index + 1, list->TempShouldMoveArray_iSize - index - 1, sizeof(uint32_t));
            --list->TempShouldMoveArray_iSize;
        }
    }

    if (apActor != 0)
        apActor->flags &= 0xfffffdff;

    uint32_t previous = TempChangeListLock.lockCount;
    uint32_t remaining = previous - 1;
    if (remaining == 0) {
        TempChangeListLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&TempChangeListLock.lockCount, remaining, previous);
    } else {
        _InterlockedDecrement((long*)&TempChangeListLock.lockCount);
    }
}
}   // namespace ns_ProcessLists_RemoveActorFromTempChangeList

// @f4 0x140f09a60  game/ai/ProcessLists.cpp:2765
namespace ns_ProcessLists_LockTempChangeList {
// The engine's global lock that also stands for the empty reference.
// src: reasoned name
extern "C" BSSpinLock TempChangeListLock;

// The global lock's acquire side.  src: traced callee
extern "C" void BSSpinLock_Lock(void* lock, uint32_t flags);

// The locked reference target: the owner word and the count at 0x04.
// src: reasoned name
struct LockedRef {
    uint32_t owner;  // 0x00
    uint32_t count;  // 0x04
};

// Points the slot at the empty reference, releasing the old target under the
// global lock.
// src: reasoned name
void RefSlot_Clear(void* unused, LockedRef** arLock)
{
    LockedRef* empty = (LockedRef*)&TempChangeListLock;
    if (empty == *arLock)
        return;

    BSSpinLock_Lock(&TempChangeListLock, 0);

    LockedRef* old = *arLock;
    if (old != NULL) {
        uint32_t count = old->count;
        if (count - 1 == 0) {
            old->owner = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&old->count, 0, count);
        } else {
            _InterlockedDecrement((long*)&old->count);
        }
    }

    *arLock = empty;
}
}   // namespace ns_ProcessLists_LockTempChangeList

// @f4 0x140f0a2d0  game/ai/ProcessLists.cpp:3759
namespace ns_ProcessLists_AddtoGlobalCrimeList {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint32_t hPlayer_2;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

void* AllocateDefaultAlignedBytes(uint64_t size) throw();

struct Crime
{
    char pad00[4];
    int32_t ecrime;                   // 0x04
    char pad08[4];
    uint32_t hCriminal;            // 0x0c
};

struct ListNode
{
    Crime* item;           // 0x00
    ListNode* next;       // 0x08

    ListNode() throw() { item = 0; next = 0; }
    explicit ListNode(Crime* i) throw() { next = 0; item = i; }
};


struct ProcessLists
{
    char padc0[0xc0];
    ListNode* lists[7];   // 0xc0

    void ProcessLists_AddtoGlobalCrimeList(Crime* item);
};

void ProcessLists::ProcessLists_AddtoGlobalCrimeList(Crime* apCrime)
{
    if (!apCrime)
        return;
    if (apCrime->hCriminal != hPlayer_2)
        return;
    int32_t slot = apCrime->ecrime;
    if ((uint32_t)slot > 6)
        return;

    ListNode* head = lists[slot];
    if (!head)
    {
        void* memory = AllocateDefaultAlignedBytes(sizeof(ListNode));
        head = memory ? new (memory) ListNode() : 0;
    }
    for (ListNode* node = head; node; node = node->next)
    {
        if (node->item == apCrime)
        {
            lists[apCrime->ecrime] = head;
            return;
        }
    }
    if (head->item)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(sizeof(ListNode), 0, false);
        ListNode* node = memory ? new (memory) ListNode(head->item) : 0;
        node->next = head->next;
        head->next = node;
    }
    head->item = apCrime;
    lists[apCrime->ecrime] = head;
}
}   // namespace ns_ProcessLists_AddtoGlobalCrimeList

// @f4 0x140f0a9b0  game/ai/ProcessLists.cpp:3946
namespace ns_ProcessLists_IsCrimeinGlobalCrimeList {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> CreateHandle(T *) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
inline ActorHandle GetActorHandle(Actor *actor) {
  if (actor && !(actor->refCount & 0x3ff))
    return BSUntypedPointerHandle_21_5_hNull;
  return ActorManager::CreateHandle(actor);
}

namespace PackageNS {
enum CRIME_TYPE { CRIME_TYPE_NONE = -1 };
}

class Crime {
public:
  unsigned iRefCount;
  PackageNS::CRIME_TYPE eCrimeType;
  RefHandle hCrimetarget;
  ActorHandle hCriminal;
  char crimeData[0x48 - 0x10];
  unsigned iCrimeNumber;
  bool DoesActorKnowaboutCrime(ActorHandle) const throw();
};

class ProcessLists {
public:
  char processState[0xc0];
  BSSimpleList<Crime *> *GlobalCrimeListArray[7];
  bool IsCrimeinGlobalCrimeList(Actor *apTarget, Actor *apCriminal,
                                Actor *apAwareCrime,
                                PackageNS::CRIME_TYPE aeType, TESForm *,
                                unsigned int aiCrimeNumber);
};

// src: PC_PDB_2019 0x140f0a9b0
bool ProcessLists::IsCrimeinGlobalCrimeList(Actor *apTarget, Actor *apCriminal,
                                            Actor *apAwareCrime,
                                            PackageNS::CRIME_TYPE aeType,
                                            TESForm *,
                                            unsigned int aiCrimeNumber) {
  if (aeType < ::PackageNS::CRIME_TYPE_STEAL || aeType > ::PackageNS::CRIME_TYPE_COUNT)
    return false;
  BSSimpleList<Crime *> *node = GlobalCrimeListArray[aeType];
  while (node) {
    Crime *crime = node->m_item;
    if (!crime)
      break;
    node = node->m_pkNext;
    if (crime->eCrimeType == aeType) {
      NiPointer<Actor> spcriminal;
      ActorManager::GetSmartPointer(ActorHandle(crime->hCriminal), spcriminal);
      NiPointer<TESObjectREFR> spcrimeRef;
      RefManager::GetSmartPointer(RefHandle(crime->hCrimetarget), spcrimeRef);
      if (spcriminal.ptr == apCriminal &&
          (spcrimeRef.ptr == apTarget || !apTarget) &&
          (aiCrimeNumber == -1 || aiCrimeNumber == crime->iCrimeNumber)) {
        if (!apAwareCrime ||
            crime->DoesActorKnowaboutCrime(GetActorHandle(apAwareCrime)))
          return true;
      }
    }
  }
  return false;
}
}   // namespace ns_ProcessLists_IsCrimeinGlobalCrimeList

// @f4 0x140f0abb0  game/ai/ProcessLists.cpp:3975
namespace ns_ProcessLists_RemoveCrimeGlobalCrimeList {
struct Crime
{
    uint32_t iRefCount;
    int32_t  ecrime; // 0x04
};

struct Handler;
void BSSimpleList_Crime_Remove(Handler* handler, Crime*& item, void* a, void* b);

struct ProcessLists
{
    void ProcessLists_RemoveCrimeGlobalCrimeList(Crime* item);

    uint8_t            unk00[0xc0];
    Handler* handlers[8]; // 0xc0
};

// Hands the item to the handler registered for its type.
void ProcessLists::ProcessLists_RemoveCrimeGlobalCrimeList(Crime* apCrime)
{
    if (apCrime)
    {
        int32_t type = apCrime->ecrime;
        if (type >= 0 && type < 8)
        {
            Handler* handler = handlers[type];
            if (handler)
            {
                BSSimpleList_Crime_Remove(handler, apCrime, NULL, NULL);
            }
        }
    }
}
}   // namespace ns_ProcessLists_RemoveCrimeGlobalCrimeList

// @f4 0x140f0af10  game/ai/ProcessLists.cpp:3775
namespace ns_ProcessLists_IsEnemyFactionofOtherCrime {

class TESBoundObject;

class ProcessLists {
public:
    virtual void VirtualSlot00();

    bool IsEnemyFactionofOtherCrime(TESFaction* apFaction, Crime* apCrime);

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];
};

// src: PC_PDB_2019 0x140f0af10
bool ProcessLists::IsEnemyFactionofOtherCrime(TESFaction* apFaction, Crime* apCrime) {
    bool bEnemy = false;
    BSSimpleList<Crime*>* pList = GlobalCrimeListArray[3];
    if (pList) {
        for (BSSimpleList<Crime*>* pNode = pList; pNode; pNode = pNode->m_pkNext) {
            if (!pNode->m_pkNext && !pNode->m_item) {
                break;
            }
            if (bEnemy) {
                break;
            }
            Crime* pCrime = pNode->m_item;
            if (pCrime != apCrime && pCrime->pCrimeFaction == apFaction) {
                bEnemy = true;
            }
        }
    }
    if (!bEnemy) {
        pList = GlobalCrimeListArray[4];
        if (pList) {
            for (BSSimpleList<Crime*>* pNode = pList; pNode; pNode = pNode->m_pkNext) {
                if (!pNode->m_pkNext && !pNode->m_item) {
                    break;
                }
                if (bEnemy) {
                    break;
                }
                Crime* pCrime = pNode->m_item;
                if (pCrime != apCrime && pCrime->pCrimeFaction == apFaction) {
                    bEnemy = true;
                }
            }
        }
    }
    return bEnemy;
}
}   // namespace ns_ProcessLists_IsEnemyFactionofOtherCrime

// @f4 0x140f0b080  game/ai/ProcessLists.cpp:3906
namespace ns_ProcessLists_GetCrimeinGlobalCrimeList_uint {
struct Crime
{
    char pad00[0x48];
    int32_t iCrimeNumber;                // 0x48
};

struct Node
{
    Crime* item;       // 0x00
    Node* next;       // 0x08
};

class ProcessLists
{
public:
    Crime* ProcessLists_GetCrimeinGlobalCrimeList(int32_t kind, unsigned int key);

    char pad00[0xc0];
    Node* lists[8];   // 0xc0
};

Crime* ProcessLists::ProcessLists_GetCrimeinGlobalCrimeList(int32_t aeType, unsigned int aiCrime)
{
    if ((uint32_t)aeType <= PackageNS::CRIME_TYPE_COUNT)
    {
        Node* node = lists[aeType];
        Crime* result = 0;
        while (node && node->item && !result)
        {
            Crime* item = node->item;
            node = node->next;
            if (item && item->iCrimeNumber == aiCrime)
                result = item;
        }
        return result;
    }
    return 0;
}
}   // namespace ns_ProcessLists_GetCrimeinGlobalCrimeList_uint

// @f4 0x140f0b210  game/ai/ProcessLists.cpp:3988
namespace ns_ProcessLists_GetCrimeIndex {
struct Node {
    uint64_t key;
    Node* next;
};

struct ProcessLists {
    uint8_t unk00[0xC0];
    Node* buckets[1];
};

extern "C" uint16_t ProcessLists_GetCrimeIndex(ProcessLists* self, int32_t aeType, uint64_t apCrime)
{
    uint16_t count = 0;
    Node* node = self->buckets[aeType];
    for (;;) {
        if (node == nullptr) {
            return 0;
        }
        Node* next = node->next;
        if (next == nullptr && node->key == 0) {
            return 0;
        }
        if (apCrime == node->key) {
            return count;
        }
        ++count;
        node = next;
    }
}
}   // namespace ns_ProcessLists_GetCrimeIndex

// @f4 0x140f0b260  game/ai/ProcessLists.cpp:4012
namespace ns_ProcessLists_GetCrimeByIndex {
// A singly linked list node (an empty list is one node with no item).
struct Node
{
    void*           item; // 0x00
    Node* next; // 0x08
};

struct ProcessLists
{
    void* ProcessLists_GetCrimeByIndex(int32_t list, uint16_t index) const;

    uint8_t         unk00[0xc0];
    Node* lists[8]; // 0xc0
};

// Returns the item at the index in one of the lists, or null.
void* ProcessLists::ProcessLists_GetCrimeByIndex(int32_t aeType, uint16_t aiCrimeIndex) const
{
    uint16_t i = 0;
    for (Node* node = lists[aeType]; node; node = node->next)
    {
        if (!node->next && !node->item)
        {
            return NULL;
        }
        if (i == aiCrimeIndex)
        {
            return node->item;
        }
        ++i;
    }
    return NULL;
}
}   // namespace ns_ProcessLists_GetCrimeByIndex

// @f4 0x140f0b670  game/ai/ProcessLists.cpp:3814
namespace ns_ProcessLists_RemoveCrimeFactionCrime {
class TESFaction;struct Crime{unsigned char unknown00[0x60];TESFaction*faction;void Crime_dtor();};typedef BSSimpleList<Crime*>List;void BSSimpleList_Crime_dtor(List*);
extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Heap MemoryManager_Instance_cbuffer;
inline void Free(void*p){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(p,false);}
class ProcessLists{public:unsigned char unknown00[0xc0];List*GlobalCrimeListArray[7];void RemoveCrimeFactionCrime(TESFaction*);};
// src: PC_PDB_2019 0x140f0b670
void ProcessLists::RemoveCrimeFactionCrime(TESFaction*apFaction){List**begin=GlobalCrimeListArray;List**end=begin+7;for(List**entry=begin;entry!=end;++entry){List*head=*entry;List*current=head;while(current){List*next=current->m_pkNext;if(!next&&!current->m_item)break;Crime*crime=current->m_item;if(crime&&crime->faction==apFaction){
 List*following=head->m_pkNext;if(following||head->m_item){List*node=head;List*previous=head;while(node&&node->m_item!=crime){previous=node;node=node->m_pkNext;}if(node){if(node==head){if(following){head->m_pkNext=following->m_pkNext;head->m_item=following->m_item;following->m_pkNext=0;BSSimpleList_Crime_dtor(following);Free(following);}else head->m_item=0;}else{previous->m_pkNext=node->m_pkNext;node->m_pkNext=0;BSSimpleList_Crime_dtor(node);Free(node);}}}crime->Crime_dtor();Free(crime);current=head;}else current=next;}}}
}   // namespace ns_ProcessLists_RemoveCrimeFactionCrime

// @f4 0x140f0c4b0  game/ai/ProcessLists.cpp:1577
namespace ns_ProcessLists_ResetJobs {
struct NiRefObject {
    virtual void Unk_00();
    virtual int DeleteThis();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void DeleteThis();
};

extern unsigned char ProcessListJobs_ActorProcessDataA[];
extern unsigned char ProcessListJobs_ActorProcessDataA_iSize[];
extern unsigned char ProcessListJobs_MFJobDataA[];
extern unsigned char ProcessListJobs_MFJobDataA_iSize[];
extern unsigned char ProcessListJobs_RagdollVelUpdateDataA[];
extern unsigned char ProcessListJobs_RagdollVelUpdateDataA_iSize[];
void LowListIndex_Reset();

void ProcessLists_ResetJobs(void)
{
    unsigned int value;
    __int64 count;
    __int64 ptr;
    __int64 ptr2;
    unsigned int value3;
    __int64 count2;
    __int64 ptr3;
    int interlockedDecrement;
    __int64 cursor = *(__int64*)ProcessListJobs_ActorProcessDataA;
    if (cursor != 0) {
        value = *(int*)ProcessListJobs_ActorProcessDataA_iSize;
        if (value != 0) {
            count = value;
            do {
                ptr = *(__int64*)cursor;
                if (ptr != 0) {
                    ptr2 = ptr + 32;
                    value = (unsigned int)(int)_InterlockedExchangeAdd((long*)((char*)ptr2 + 8), (long)(int)(value | -1)) - 1;
                    if ((value & 1023) == 0) {
                        value = ((NiRefObject*)ptr2)->DeleteThis();
                    }
                }
                cursor = cursor + 16;
                count = count - 1;
            } while (count != 0);
        }
        *(int*)ProcessListJobs_ActorProcessDataA_iSize = 0;
    }
    unsigned int value2 = *(int*)ProcessListJobs_MFJobDataA_iSize;
    __int64 cursor2 = *(__int64*)ProcessListJobs_RagdollVelUpdateDataA;
    *(int*)ProcessListJobs_MFJobDataA_iSize = *(__int64*)ProcessListJobs_MFJobDataA != 0 ? 0 : value2;
    if (cursor2 != 0) {
        value3 = *(int*)ProcessListJobs_RagdollVelUpdateDataA_iSize;
        if (value3 != 0) {
            count2 = value3;
            do {
                ptr3 = *(__int64*)cursor2;
                if (ptr3 != 0) {
                    interlockedDecrement = _InterlockedDecrement((long*)(ptr3 + 8));
                    if (interlockedDecrement == 0) {
                        ((VObject2*)ptr3)->DeleteThis();
                    }
                }
                cursor2 = cursor2 + 8;
                count2 = count2 - 1;
            } while (count2 != 0);
        }
        *(int*)ProcessListJobs_RagdollVelUpdateDataA_iSize = 0;
    }
    LowListIndex_Reset();
}
}   // namespace ns_ProcessLists_ResetJobs

// @f4 0x140f0cc10  game/ai/ProcessLists.cpp:1964
namespace ns_ProcessLists_UpdateClothLOD {
class Actor;
class BSClothExtraData;
class hclBSWorld;
class bhkWorld {
public:
  char physicsState[0x148];
  hclBSWorld *spClothWorld;
};
class TESObjectCELL {
public:
  bhkWorld *GetHavokWorld();
};
class NiAVObject {
public:
  char sceneState[0x108];
  unsigned __int64 m_uFlags;
  bool Flag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  struct Iterator : BSTArrayIteratorBase {
    const T *ptr;
    Iterator(const T *p) : ptr(p) {}
    const T &operator*() const { return *ptr; }
    void operator++() { ++ptr; }
    bool operator!=(const Iterator &other) const { return ptr != other.ptr; }
  };
  const T *First() const { return !size ? 0 : static_cast<const T *>(data); }
  const T *End() const {
    return !size ? 0 : static_cast<const T *>(data) + size;
  }
};
class AIProcess {
public:
  const BSTArray<BSClothExtraData *, BSTArrayHeapAllocator> *
  GetClothExtraDataCache(const Actor &) const;
  BSLightingShaderProperty *GetLightingShaderProperty();
};
struct ActorState {
  struct Methods {
    void *movement[36];
    int (*DoGetSitSleepState)(const ActorState *);
  } *methods;
  unsigned movementFlags;
  unsigned LifeState() const { return (movementFlags >> 17) & 15; }
  bool IsSwimming() const { return DoGetMoveModeBits(0x400); }

protected:
  bool DoGetMoveModeBits(unsigned short) const;
};
class Actor {
public:
  struct Methods {
    void *references[140];
    NiAVObject *(*Get3D)(const Actor *);
    void *fadeNode;
    bool (*Is3rdPersonVisible)(const Actor *);
    void *actorQueries[192 - 143];
    bool (*IsDead)(const Actor *, bool);
  } *methods;
  char referenceState[0xb8 - 8];
  TESObjectCELL *pParentCell;
  char bases[0x128 - 0xc0];
  ActorState state;
  char actorData[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  bool IsKnockedDown() const;
  bool IsKnockedOut() const;
};
class PlayerCharacter : public Actor {};
class VATSCommand {
public:
  long refCount;
  unsigned eAction;
};
extern void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(VATSCommand *);
struct CommandPtr {
  VATSCommand *ptr;
  CommandPtr() : ptr(0) {}
  ~CommandPtr() { BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(ptr); }
};
class VATS {
public:
  char vatsData[0x40];
  unsigned state;
  char commandState[0x90 - 0x44];
  Actor *target;
};
extern bool VATS_GetCurrentAction(const VATS *, CommandPtr &);
extern bool PlayerCamera_QCameraEquals(const PlayerCamera *, unsigned);
extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCharacter *pPlayer_2;
extern float BSShaderManager_St_fTimerValues_4, fmaxFrameDifferenceINIS_ProcessLists;
extern unsigned S49_ProcessLists;
extern float fClothLODDistanceSqr_uValue_str, fClothTimingBudget_uValue_str;
extern unsigned uMaxSimulatedClothCount_uValue_str, uMaxAnimatedClothCount_uValue_str;
extern SettingT<INISettingCollection> bAnimateClothOnSitSleep,
    bAnimateClothOnDown, bAnimateClothOnDead, bAnimateClothOnSwim,
    bSimulateClothDisable, fMaxFrameCounterDifferenceToConsiderVisibleS;
extern float AIProcess_GetEssentialDownTimer(const AIProcess *);
namespace BSClothUtils {
enum BSClothLODLevel { low, high };
}
class BSClothExtraData {
public:
  void SetWorld(hclBSWorld *);
  void SetTargetLODLevel(BSClothUtils::BSClothLODLevel);
  float GetTimingData() const;
};
class ProcessLists {
public:
  void UpdateClothLOD(Actor &, float, float, unsigned &, float &) throw();
};
// src: PC_PDB_2019 0x140f0cc10
void ProcessLists::UpdateClothLOD(Actor &arActor, float aActorDistSqrFromPlayer,
                                  float aInvThreadCount,
                                  unsigned &arClothInstanceCount,
                                  float &arCurrentClothTiming) throw() {
  AIProcess *process = arActor.pCurrentProcess;
  if (!process)
    return;
  const BSTArray<BSClothExtraData *, BSTArrayHeapAllocator> *cache =
      process->GetClothExtraDataCache(arActor);
  if (!cache)
    return;
  NiAVObject *root = arActor.methods->Get3D(&arActor);
  bhkWorld *world =
      arActor.pParentCell ? arActor.pParentCell->GetHavokWorld() : 0;
  bool hasRoot = root != 0;
  bool visible;
  if (world && hasRoot &&
      (!root->Flag(39) || BSTSingletonSDMBase_pinstanceS_VATS->target == &arActor ||
       PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12)))
    visible = true;
  else {
    visible = false;
    if (hasRoot) {
      if (!(S49_ProcessLists & 1)) {
        fmaxFrameDifferenceINIS_ProcessLists = fMaxFrameCounterDifferenceToConsiderVisibleS.uValue.f;
        S49_ProcessLists |= 1;
      }
      BSLightingShaderProperty *property = process->GetLightingShaderProperty();
      if (property && BSShaderManager_St_fTimerValues_4 - property->uiLastAccumTime < fmaxFrameDifferenceINIS_ProcessLists)
        visible = true;
    }
  }
  if (&arActor == TESObjectREFR_pPlayerRefr && visible) {
    CommandPtr spcommand;
    visible =
        pPlayer_2->methods->Is3rdPersonVisible(pPlayer_2) ||
        (BSTSingletonSDMBase_pinstanceS_VATS->state == 1 && VATS_GetCurrentAction(BSTSingletonSDMBase_pinstanceS_VATS, spcommand) &&
         spcommand.ptr->eAction == 9);
  }
  bool nearPlayer = aActorDistSqrFromPlayer < fClothLODDistanceSqr_uValue_str;
  bool animate =
      (bAnimateClothOnSitSleep.uValue.b &&
       arActor.state.methods->DoGetSitSleepState(&arActor.state) != 0) ||
      (bAnimateClothOnDown.uValue.b &&
       (arActor.IsKnockedDown() || arActor.IsKnockedOut() ||
        arActor.state.LifeState() == 7 || AIProcess_GetEssentialDownTimer(process) > 0 ||
        arActor.state.LifeState() == 8)) ||
      (bAnimateClothOnDead.uValue.b &&
       arActor.methods->IsDead(&arActor, false)) ||
      (bAnimateClothOnSwim.uValue.b && arActor.state.IsSwimming()) ||
      bSimulateClothDisable.uValue.b;
  typedef BSTArray<BSClothExtraData *, BSTArrayHeapAllocator>::Iterator
      Iterator;
  Iterator it(cache->First());
  Iterator last(cache->End());
  for (; it != last; ++it) {
    BSClothExtraData *cloth = *it;
    if (!cloth)
      continue;
    enum Level { disabled, reduced, full };
    Level level = disabled;
    if (visible) {
      if (nearPlayer && !animate && arClothInstanceCount < uMaxSimulatedClothCount_uValue_str &&
          arCurrentClothTiming < fClothLODDistanceSqr_uValue_str * 0.5f)
        level = full;
      else if (arClothInstanceCount < uMaxAnimatedClothCount_uValue_str &&
               arCurrentClothTiming < fClothTimingBudget_uValue_str)
        level = reduced;
    }
    hclBSWorld *clothWorld = level && world ? world->spClothWorld : 0;
    cloth->SetWorld(clothWorld);
    if (clothWorld) {
      if (level == full)
        cloth->SetTargetLODLevel(BSClothUtils::high);
      else if (level == reduced)
        cloth->SetTargetLODLevel(BSClothUtils::low);
      arCurrentClothTiming += cloth->GetTimingData() * aInvThreadCount;
      ++arClothInstanceCount;
    }
  }
}
}   // namespace ns_ProcessLists_UpdateClothLOD

// @f4 0x140f0d420  game/ai/ProcessLists.cpp:6003
namespace ns_ProcessLists_SpawnReferenceMuzzleFlash {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();  // MemoryManager::UpdateInitState

static __forceinline void* MemoryManagerAllocate(size_t aSize) throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(aSize, 0, false);
}

template <int A, int B> class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};
template <class T, class H> class BSPointerHandle : public H {
public:
    BSPointerHandle() throw() { this->uiHandle = 0; }
    BSPointerHandle(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; }
    bool operator==(const BSPointerHandle& o) const throw() { return this->uiHandle == o.uiHandle; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class TESObjectREFR {
public:
    ObjectRefHandle GetHandle() throw();
};
extern void TESObjectREFR_SetTargeted(TESObjectREFR* self, bool abVal) throw();  // TESObjectREFR::SetBypassHavokSettleOnLoad

class BGSProjectile;
class Projectile {
public:
    BGSProjectile* GetProjectileBase() const throw();
    char pad00[0x238];
    TESForm* pWeaponSource;
};

class NiLight;
class MuzzleFlash {
public:
    MuzzleFlash(Projectile* apProjectile, TESObjectREFR* apParentRef) throw();
    void Enable() throw();
    static void* operator new(size_t aSize) throw() { return MemoryManagerAllocate(aSize); }
    static void operator delete(void*) throw();
    bool bEnabled, bMPSEnabled, bUpdateLight;
    float fEnableTimer, fDurationTimer;
    NiAVObject* spAVObject;
    NiAVObject* spFireNode;
    NiLight* spLight;
    BGSProjectile* pProjectile;
    TESForm* pWeaponSource;
    ObjectRefHandle hParentReference;
};

template <> class BSSimpleList<MuzzleFlash*> {
public:
    BSSimpleList(MuzzleFlash* item) throw() : m_item(item), m_pkNext(0) {}
    static void* operator new(size_t aSize) throw() { return MemoryManagerAllocate(aSize); }
    static void operator delete(void*) throw();
    bool IsEmpty() const { return !m_pkNext && !m_item; }
    __forceinline void AddHead(MuzzleFlash* item) throw()
    {
        if (m_item) {
            BSSimpleList* pNode = new BSSimpleList(m_item);
            pNode->m_pkNext = m_pkNext;
            m_pkNext = pNode;
        }
        m_item = item;
    }
    MuzzleFlash* m_item;
    BSSimpleList<MuzzleFlash*>* m_pkNext;
};
typedef BSSimpleList<MuzzleFlash*> FlashList;

class ProcessLists {
public:
    char data[0x158];
    FlashList ReferenceMuzzleFlashList;
    void SpawnReferenceMuzzleFlash(Projectile* apProjectile, TESObjectREFR* apParentRef);
};

// src: PC_PDB_2019 0x140f0d420
void ProcessLists::SpawnReferenceMuzzleFlash(Projectile* apProjectile, TESObjectREFR* apParentRef)
{
    if (apParentRef && apProjectile) {
        ObjectRefHandle pparenthandle = apParentRef->GetHandle();
        MuzzleFlash* pFound = 0;
        FlashList* pIter = &ReferenceMuzzleFlashList;
        while (!pFound) {
            if (!pIter || pIter->IsEmpty())
                break;
            MuzzleFlash* pFlash = pIter->m_item;
            if (pFlash) {
                BGSProjectile* pBase = pFlash->pProjectile;
                if (pBase == apProjectile->GetProjectileBase()
                    && pFlash->pWeaponSource == apProjectile->pWeaponSource
                    && pFlash->hParentReference == pparenthandle)
                    pFound = pFlash;
            }
            pIter = pIter->m_pkNext;
        }
        if (!pFound) {
            pFound = new MuzzleFlash(apProjectile, apParentRef);
            TESObjectREFR_SetTargeted(apParentRef, true);
            if (pFound)
                ReferenceMuzzleFlashList.AddHead(pFound);
        }
        if (pFound)
            pFound->Enable();
    }
}
}   // namespace ns_ProcessLists_SpawnReferenceMuzzleFlash

// @f4 0x140f0d5b0  game/ai/ProcessLists.cpp:6040
namespace ns_ProcessLists_UpdateReferenceMuzzleFlashes {
namespace BSJobs {
class JobList;
}
template <> class BSSimpleList<MuzzleFlash *> {
public:
  MuzzleFlash *m_item;
  BSSimpleList<MuzzleFlash *> *m_pkNext;
  bool IsEmpty() const { return !m_pkNext && !m_item; }
  void RemoveAll(void (*apDeallocateFn)(BSSimpleList<MuzzleFlash *> *, void *), void *apArg) throw();
};
namespace ProcessListJobs {
void AddMuzzleFlashJob(BSJobs::JobList &arJobList, MuzzleFlash *apFlash, float afDeltaTime, bool abRemoved) throw();
}
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence) throw();

typedef BSSimpleList<MuzzleFlash *> FlashList;
static __forceinline void FreeNode(FlashList *node) {
  node->m_pkNext = 0;
  node->RemoveAll(0, 0);
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer)->Deallocate(node, false);
}
static __forceinline void RemoveFlash(FlashList *head, MuzzleFlash *ref) {
  if (!head->IsEmpty()) {
    FlashList *node = head;
    FlashList *previous = head;
    while (node) {
      if (node->m_item == ref) {
        if (node == head) {
          FlashList *second = head->m_pkNext;
          if (second) {
            head->m_pkNext = second->m_pkNext;
            head->m_item = second->m_item;
            FreeNode(second);
          } else {
            head->m_item = 0;
          }
        } else {
          previous->m_pkNext = node->m_pkNext;
          FreeNode(node);
        }
        return;
      }
      previous = node;
      node = node->m_pkNext;
    }
  }
}

class ProcessLists {
public:
  char data[0x158];
  FlashList ReferenceMuzzleFlashList;
  void UpdateReferenceMuzzleFlashes(BSJobs::JobList &arJobList, float afDeltaTime);
};

// src: PC_PDB_2019 0x140f0d5b0
void ProcessLists::UpdateReferenceMuzzleFlashes(BSJobs::JobList &arJobList, float afDeltaTime) {
  if (!ReferenceMuzzleFlashList.IsEmpty()) {
    FlashList *pIter = &ReferenceMuzzleFlashList;
    bool bFirst = true;
    while (pIter) {
      MuzzleFlash *pFlash = pIter->m_item;
      if (!bFirst)
        pIter = pIter->m_pkNext;
      bool bRemove = pFlash != 0;
      if (pFlash) {
        bRemove = !pFlash->bEnabled;
        ProcessListJobs::AddMuzzleFlashJob(arJobList, pFlash, afDeltaTime, bRemove);
        if (bRemove)
          RemoveFlash(&ReferenceMuzzleFlashList, pFlash);
      }
      if (!bRemove && bFirst) {
        pIter = pIter->m_pkNext;
        bFirst = false;
      }
    }
  }
}
}   // namespace ns_ProcessLists_UpdateReferenceMuzzleFlashes

// @f4 0x140f0d770  game/ai/ProcessLists.cpp:5969
namespace ns_ProcessLists_RemoveReferenceMuzzleFlash {
template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle() throw() { this->uiHandle = 0; }
  BSPointerHandle(const BSPointerHandle &o) throw() { this->uiHandle = o.uiHandle; }
  bool operator==(const BSPointerHandle &o) const throw() { return this->uiHandle == o.uiHandle; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class TESObjectREFR {
public:
  ObjectRefHandle GetHandle() throw();
};

class MuzzleFlash {
public:
  char pad00[0x38];
  ObjectRefHandle hParentRef;
};
template <> class BSSimpleList<MuzzleFlash *> {
public:
  MuzzleFlash *m_item;
  BSSimpleList<MuzzleFlash *> *m_pkNext;
  bool IsEmpty() const { return !m_pkNext && !m_item; }
  void RemoveAll(void (*apDeallocateFn)(BSSimpleList<MuzzleFlash *> *, void *), void *apArg) throw();
};
namespace DeferredDeleter {
void Add(const MuzzleFlash *apFlash) throw();
}
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence) throw();

typedef BSSimpleList<MuzzleFlash *> FlashList;
static __forceinline void FreeNode(FlashList *node) {
  node->m_pkNext = 0;
  node->RemoveAll(0, 0);
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer)->Deallocate(node, false);
}
static __forceinline void RemoveFlash(FlashList *head, MuzzleFlash *ref) {
  if (!head->IsEmpty()) {
    FlashList *node = head;
    FlashList *previous = head;
    while (node) {
      if (node->m_item == ref) {
        if (node == head) {
          FlashList *second = head->m_pkNext;
          if (second) {
            head->m_pkNext = second->m_pkNext;
            head->m_item = second->m_item;
            FreeNode(second);
          } else {
            head->m_item = 0;
          }
        } else {
          previous->m_pkNext = node->m_pkNext;
          FreeNode(node);
        }
        return;
      }
      previous = node;
      node = node->m_pkNext;
    }
  }
}

class ProcessLists {
public:
  char data[0x158];
  FlashList ReferenceMuzzleFlashList;
  void RemoveReferenceMuzzleFlash(TESObjectREFR *apParentRef);
};

// src: PC_PDB_2019 0x140f0d770
void ProcessLists::RemoveReferenceMuzzleFlash(TESObjectREFR *apParentRef) {
  if (!ReferenceMuzzleFlashList.IsEmpty()) {
    FlashList *pIter = &ReferenceMuzzleFlashList;
    bool bFirst = true;
    ObjectRefHandle pparenthandle = apParentRef->GetHandle();
    while (pIter) {
      MuzzleFlash *pFlash = pIter->m_item;
      if (!bFirst)
        pIter = pIter->m_pkNext;
      if (pFlash && pFlash->hParentRef == pparenthandle) {
        RemoveFlash(&ReferenceMuzzleFlashList, pFlash);
        DeferredDeleter::Add(pFlash);
      } else if (bFirst) {
        pIter = pIter->m_pkNext;
        bFirst = false;
      }
    }
  }
}
}   // namespace ns_ProcessLists_RemoveReferenceMuzzleFlash

// @f4 0x140f0d920  game/ai/ProcessLists.cpp:4406
namespace ns_ProcessLists_AddTempEffect {
extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueAddTempEffect(void*);

void ProcessLists_AddTempEffect()
{
    TaskQueueInterface_QueueAddTempEffect(TaskQueueInterface_pInstance);
}
}   // namespace ns_ProcessLists_AddTempEffect

// @f4 0x140f0d940  game/ai/ProcessLists.cpp:4463
namespace ns_ProcessLists_RemoveTempEffect {
extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueRemoveTempEffect(void*);

void ProcessLists_RemoveTempEffect()
{
    TaskQueueInterface_QueueRemoveTempEffect(TaskQueueInterface_pInstance);
}
}   // namespace ns_ProcessLists_RemoveTempEffect

// @f4 0x140f0db00  game/ai/ProcessLists.cpp:4538
namespace ns_ProcessLists_RemoveParticleTempEffectsFor3D {
class NiAVObject;
extern "C" void BSTArray_ConditionalRemove_lambda_298eee52(void*, void**, int);

struct LockGuard {
    BSSpinLock* m_lock;
    LockGuard(BSSpinLock* lock) : m_lock(lock) {
        m_lock->Lock(0);
    }
    ~LockGuard() {
        if (m_lock) {
            m_lock->Unlock();
        }
    }
};

void ProcessLists_RemoveParticleTempEffectsFor3D(char* self, NiAVObject* apFollow3D) {
    LockGuard lock((BSSpinLock*)(self + 0x110));
    if (apFollow3D && ((fields::ProcessLists *)self)->GlobalTempEffectA_iSize) {
        void* p = &apFollow3D;
        BSTArray_ConditionalRemove_lambda_298eee52(self + 0xf8, &p, 0);
    }
}
}   // namespace ns_ProcessLists_RemoveParticleTempEffectsFor3D

// @f4 0x140f0db90  game/ai/ProcessLists.cpp:4575
namespace ns_ProcessLists_UpdateGlobalEffects {
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();  // kernel32.dll

// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct TempEffectArray : BSTArrayHeapAllocator, BSTArrayBase {};

// The callback passed to ConditionalRemove: a pointer to the captured delta time.  // src: PDB 1.10.155
struct UpdateAndRemoveFunctor {
    float* deltaTime;
};

// The allocator callback object used by BSTArrayBase::SetAllocSize.
struct AllocatorFunctor {
    const unsigned char* vftable;
    void* allocator;
};

extern "C" {
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ConditionalRemove  // src: PDB 1.10.155
void BSTArray_ConditionalRemove_lambda_c12dc436(TempEffectArray* array, UpdateAndRemoveFunctor* functor, char clearRemoved);

// BSTArrayBase::SetAllocSize  // src: PDB 1.10.155
void BSTArrayBase_SetAllocSize(BSTArrayBase* base, AllocatorFunctor& functor, uint32_t allocSize, uint32_t size, uint32_t itemSize);
}

// ProcessLists  // src: PDB 1.10.155
struct ProcessLists {
    char pad0[0xf8];                    // 0x000
    TempEffectArray GlobalTempEffectA;  // 0x0f8
    BSSpinLock GlobalEffectsLock;       // 0x110

    void UpdateGlobalEffects(float afDeltaTime);  // src: PDB 1.10.155
};

// ProcessLists::UpdateGlobalEffects  // src: PDB 1.10.155
void ProcessLists::UpdateGlobalEffects(float afDeltaTime)
{
    float updater = afDeltaTime;
    unsigned long currentThreadId = GetCurrentThreadId();

    if (this->GlobalEffectsLock.owningThread == currentThreadId)
    {
        _InterlockedIncrement((long*)&this->GlobalEffectsLock.lockCount);
    }
    else
    {
        bool acquired = _InterlockedCompareExchange((long*)&this->GlobalEffectsLock.lockCount, 1, 0) == 0;
        if (!acquired)
            return;
        this->GlobalEffectsLock.owningThread = currentThreadId;
        _mm_mfence();
    }

    TempEffectArray* effects = &this->GlobalTempEffectA;
    UpdateAndRemoveFunctor functor;
    functor.deltaTime = &updater;
    BSTArray_ConditionalRemove_lambda_c12dc436(effects, &functor, 1);

    uint32_t iSize = effects->size;
    uint32_t iAllocSize = effects->capacity;
    if (iAllocSize >= 2 * iSize)
    {
        AllocatorFunctor arFunctor;
        arFunctor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        arFunctor.allocator = effects;
        BSTArrayBase_SetAllocSize(effects, arFunctor, iAllocSize, iSize, 8u);
    }

    uint32_t lockCount = this->GlobalEffectsLock.lockCount;
    uint32_t newCount = lockCount - 1;
    if (newCount == 0)
    {
        this->GlobalEffectsLock.owningThread = newCount;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&this->GlobalEffectsLock.lockCount, newCount, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&this->GlobalEffectsLock.lockCount);
    }
}
}   // namespace ns_ProcessLists_UpdateGlobalEffects

// @f4 0x140f0dc80  game/ai/ProcessLists.cpp:4587
namespace ns_ProcessLists_UpdateMagicEffects {
extern uint32_t (__stdcall *const imp_GetCurrentThreadId)();

void BSTArray_ConditionalRemove_lambda_c12dc436(void* array, float* const* value, bool always);
void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t size, uint32_t itemSize);

extern uint8_t ReferenceEffect_bUpdating;
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct ValueList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ProcessLists {
    uint8_t pad0[0x118];
    ValueList MagicEffectA;
    BSSpinLock lock;
    void UpdateMagicEffects(float afDeltaTime);
};

// src: PC_PDB_2019 0x140f0dc80
void ProcessLists::UpdateMagicEffects(float afDeltaTime)
{
    float updater = afDeltaTime;
    const uint32_t tid = imp_GetCurrentThreadId();
    if (lock.owningThread == tid)
    {
        _InterlockedIncrement((long*)&lock.lockCount);
    }
    else
    {
        const bool acquired = _InterlockedCompareExchange((long*)&lock.lockCount, 1, 0) == 0;
        if (acquired)
        {
            lock.owningThread = tid;
            _mm_mfence();
        }
        else
        {
            return;
        }
    }

    ReferenceEffect_bUpdating = 1;

    ValueList* list = &MagicEffectA;
    float* valuePtr = &updater;
    BSTArray_ConditionalRemove_lambda_c12dc436(list, &valuePtr, true);

    const uint32_t size = list->base.size;
    if (list->allocator.capacity >= size * 2)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list->allocator);
        BSTArrayBase_SetAllocSize(&list->base, functor, list->allocator.capacity, size, 8);
    }

    lock.Unlock();
    ReferenceEffect_bUpdating = 0;
}
}   // namespace ns_ProcessLists_UpdateMagicEffects

// @f4 0x140f0dd80  game/ai/ProcessLists.cpp:4601
namespace ns_ProcessLists_UpdateInterfaceTempEffects {
// A heap-backed pointer array in the engine's array layout: the heap allocator
// first, then the element count.  src: reasoned name
struct PointerArray
{
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// The owner of the pointer array and the spin lock that guards it.
// src: reasoned name
struct ProcessLists
{
    char pad00[0x138];   // +0x000
    PointerArray InterfaceEffectA;  // +0x138
    BSSpinLock lock;     // +0x150
};

extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t mode);
extern "C" void BSTArray_ConditionalRemove_lambda_c12dc436(PointerArray* array, const float** key, bool remove);
extern "C" bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                              uint32_t capacity, uint32_t count, uint32_t itemSize);

// Releases the lock, handing the owning-thread field to the last holder.
// src: reasoned name (the layout matches BSSpinLock.h)
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0)
    {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds the spin lock for the duration of the call.  src: reasoned name
struct ScopedLock
{
    explicit ScopedLock(BSSpinLock* lock)
        : m_pLock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }

    ~ScopedLock()
    {
        if (m_pLock)
            Unlock(m_pLock);
    }

    BSSpinLock* m_pLock;
};

// Removes the entries matching the value from the guarded array and shrinks the
// backing store when it is at least twice the used size.  src: reasoned name
extern "C" void ProcessLists_UpdateInterfaceTempEffects(ProcessLists* self, float value)
{
    float v = value;
    ScopedLock guard(&self->lock);

    const float* key = &v;
    PointerArray* array = &self->InterfaceEffectA;
    BSTArray_ConditionalRemove_lambda_c12dc436(array, &key, true);

    if (array->allocator.capacity >= 2 * array->base.size)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        BSTArrayBase_SetAllocSize(&array->base, functor, array->allocator.capacity,
                      array->base.size, sizeof(void*));
    }
}
}   // namespace ns_ProcessLists_UpdateInterfaceTempEffects

// @f4 0x140f0de40  game/ai/ProcessLists.cpp:4655
namespace ns_ProcessLists_SuspendReferenceTempEffects_BSPointerHandle {
// addr: 0x140f0de40

// src: PC_PDB_2019 0x140f0de40
// src: public symbol name, PC_PDB_2019 0x140f0de40 ProcessLists::SuspendReferenceTempEffects
// ProcessLists::SuspendReferenceTempEffects: suspend every reference effect of this reference.

struct RefHandle_140f0de40 {
    RefHandle_140f0de40(const RefHandle_140f0de40& other) throw() : m_Handle(other.m_Handle) {}
    bool operator==(const RefHandle_140f0de40& other) const { return m_Handle == other.m_Handle; }
    uint32_t m_Handle;
};

class ReferenceEffect {
public:
    virtual void Unk_000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk_018();
    virtual void Unk_020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual void Get3D();
    virtual void GetManagerHandlesSaveLoad();
    virtual void GetClearWhenCellIsUnloaded();
    virtual int GetType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame();
    virtual void IsInterfaceEffect();
    virtual void SetInterfaceEffect();
    virtual void GetStackable();
    virtual void GetStackableMatch();
    virtual void Push();
    virtual void Pop();
    virtual void HandleDeferredDeleteImpl();
    virtual void Init();
    virtual void Suspend();

    unsigned char ucUnused08[0x30];
    RefHandle_140f0de40 hTarget;
};


class TempEffectArray_140f0de40 {
public:
    class Iterator_140f0de40 {
    public:
        Iterator_140f0de40(ReferenceEffect** apPtr) : pPtr(apPtr) {}
        ReferenceEffect*& operator*() const { return *pPtr; }
        Iterator_140f0de40& operator++() { ++pPtr; return *this; }
        bool operator!=(const Iterator_140f0de40& arOther) const { return pPtr != arOther.pPtr; }
        ReferenceEffect** pPtr;
    };
    ReferenceEffect** data;
    uint32_t uiCapacity;
    uint32_t uiUnused;
    uint32_t size;
    bool empty() const { return size == 0; }
    Iterator_140f0de40 begin() { return empty() ? 0 : data; }
    Iterator_140f0de40 end() { return empty() ? 0 : data + size; }
};

class ProcessLists {
public:
    void ProcessLists_SuspendReferenceTempEffects_BSPointerHandle(RefHandle_140f0de40 ahReference);

    unsigned char ucUnused[0x118];
    TempEffectArray_140f0de40 MagicEffectA;
    BSSpinLock MagicEffectsLock;
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;

// Suspends one effect when it is a reference effect on the captured reference.
struct SuspendIfReference_140f0de40 {
    explicit SuspendIfReference_140f0de40(const RefHandle_140f0de40& arRef) throw() : hRef(arRef) {}
    void operator()(ReferenceEffect* apEffect) const
    {
        if (apEffect && (apEffect->GetType() == 9 || apEffect->GetType() == 10) && apEffect->hTarget == hRef)
            apEffect->Suspend();
    }
    RefHandle_140f0de40 hRef;
};

void ProcessLists::ProcessLists_SuspendReferenceTempEffects_BSPointerHandle(RefHandle_140f0de40 ahReference) throw()
{
    if (ahReference.m_Handle != BSUntypedPointerHandle_21_5_hNull)
    {
        SuspendIfReference_140f0de40 functor(ahReference);
        BSAutoLock<BSSpinLock> lock(MagicEffectsLock);
        TempEffectArray_140f0de40::Iterator_140f0de40 it = MagicEffectA.begin();
        TempEffectArray_140f0de40::Iterator_140f0de40 itEnd = MagicEffectA.end();
        for (; it != itEnd; ++it)
        {
            if (*it)
                functor(*it);
        }
    }
}
}   // namespace ns_ProcessLists_SuspendReferenceTempEffects_BSPointerHandle

// @f4 0x140f0df50  game/ai/ProcessLists.cpp:4643
namespace ns_ProcessLists_SuspendReferenceTempEffects {
struct TESObjectREFR;
struct Local10;

struct TESObjectREFR
{
	char pad00[0x28];
	unsigned int u28;
};

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void*);
void ProcessLists_SuspendReferenceTempEffects_BSPointerHandle(unsigned __int64, void*);

void ProcessLists_SuspendReferenceTempEffects(unsigned __int64 auiArg0, TESObjectREFR* apArg1)
{
	Local10 kLocal10;
	if (apArg1)
	{
	unsigned int v0;
	if (!(apArg1->u28 & 0x3ff))
	{
	v0 = BSUntypedPointerHandle_21_5_hNull;
	}
	else
	{
	BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&kLocal10);
	v0 = kLocal10.u0;
	}
	kLocal10.u0 = v0;
	ProcessLists_SuspendReferenceTempEffects_BSPointerHandle(auiArg0, &kLocal10);
	}
}
}   // namespace ns_ProcessLists_SuspendReferenceTempEffects

// @f4 0x140f0e2a0  game/ai/ProcessLists.cpp:4619
namespace ns_ProcessLists_GetTempEffect {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Query
{
    uint32_t id;
    uint32_t tag;
    void* pad08;
    void* result;
};

struct Table
{
    char storage[0x18];
};

struct ProcessLists
{
    char pad00[0xf8];
    Table GlobalTempEffectA;      // 0xf8
    BSSpinLock secondaryLock;       // 0x110
    Table MagicEffectA;        // 0x118
    BSSpinLock primaryLock;         // 0x130

    void* ProcessLists_GetTempEffect(uint32_t id) throw();
};

void BSTArray_ForEach_NiPointer_BSTempEffect_FindTempEffectFunctor_ProcessLists_2(Table* table, Query* query) throw();
void BSTArray_ForEach_NiPointer_BSTempEffect_FindTempEffectFunctor_ProcessLists(Table* table, Query* query) throw();

void* ProcessLists::ProcessLists_GetTempEffect(uint32_t auiEffectID) throw()
{
    Query functor;
    functor.id = auiEffectID;
    functor.tag = BSUntypedPointerHandle_21_5_hNull;
    functor.pad08 = 0;
    functor.result = 0;
    {
        BSAutoLock guard(&primaryLock);
        BSTArray_ForEach_NiPointer_BSTempEffect_FindTempEffectFunctor_ProcessLists_2(&MagicEffectA, &functor);
    }
    if (!functor.result)
    {
        functor.result = 0;
        BSAutoLock guard(&secondaryLock);
        BSTArray_ForEach_NiPointer_BSTempEffect_FindTempEffectFunctor_ProcessLists(&GlobalTempEffectA, &functor);
    }
    return functor.result;
}
}   // namespace ns_ProcessLists_GetTempEffect

// @f4 0x140f0e380  game/ai/ProcessLists.cpp:4667
namespace ns_ProcessLists_DetachTempEffects {
extern void BSSpinLock_Lock(BSSpinLock *, const char *);
struct LockGuard {
  BSSpinLock *lock;
  explicit LockGuard(BSSpinLock &target) : lock(&target) {
    BSSpinLock_Lock(lock, 0);
  }
  LockGuard &operator=(LockGuard &&rhs) {
    if (rhs.lock != lock) {
      std::swap(lock, rhs.lock);
    }
    return *this;
  }
  void unlock() {
    if (lock) {
      long count = lock->lockCount;
      long remaining = count - 1;
      if (remaining == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long *)&lock->lockCount, remaining, count);
      } else {
        _InterlockedDecrement((long *)&lock->lockCount);
      }
    }
  }
};

struct BSTempEffect;
struct EffectMethods {
  void (*destruct)(BSTempEffect *);
  void (*deleteThis)(BSTempEffect *);
  void (*objectMethods[40])();
  void (*detach)(BSTempEffect *);
};
struct BSTempEffect {
  EffectMethods *methods;
  long refCount;
};
struct EffectPointer {
  BSTempEffect *object;
  void release() {
    BSTempEffect *p = object;
    if (p && !_InterlockedDecrement(&p->refCount))
      p->methods->deleteThis(p);
  }
};
struct TempEffectArray {
  struct Iterator {
    EffectPointer *cursor;
    Iterator() : cursor(0) {}
    Iterator(EffectPointer *p) : cursor(p) {}
    Iterator &operator=(EffectPointer *p) {
      cursor = p;
      return *this;
    }
    EffectPointer &operator*() const { return *cursor; }
    bool operator!=(const Iterator &that) const {
      return cursor != that.cursor;
    }
    Iterator &operator++() {
      ++cursor;
      return *this;
    }
  };
  BSTArrayHeapAllocator allocator;
  BSTArrayBase storage;
  EffectPointer *data() const {
    return static_cast<EffectPointer *>(allocator.data);
  }
  bool empty() const { return !storage.size; }
  void end(Iterator &out) const { out = empty() ? 0 : data() + storage.size; }
  void clearStorage() {
    EffectPointer *first = data();
    if (first) {
      unsigned count = storage.size;
      if (count) {
        size_t left = count;
        do {
          first->release();
          ++first;
        } while (--left);
      }
      allocator.Deallocate();
      storage.size = 0;
    }
  }
  Iterator begin() const { return empty() ? 0 : data(); }
};
struct ProcessLists {
  void DetachTempEffects(bool immediate);
  char state[0xf8];
  TempEffectArray globalTempEffects;
  BSSpinLock globalEffectsLock;
  TempEffectArray magicEffects;
  BSSpinLock magicEffectsLock;
  TempEffectArray interfaceEffects;
  BSSpinLock interfaceEffectsLock;
};
struct EffectManager;
extern EffectManager *TaskQueueInterface_pInstance;
extern void TaskQueueInterface_QueueDetachTempEffect(EffectManager *, BSTempEffect *);
extern void TaskQueueInterface_QueueRemoveAllDecals(EffectManager *, bool);
void ProcessLists::DetachTempEffects(bool abImmediate) {
  LockGuard lock(globalEffectsLock);
  {
    auto &&it = globalTempEffects.begin();
    TempEffectArray::Iterator last;
    globalTempEffects.end(last);
    for (; it != last; ++it) {
      BSTempEffect *effect = (*it).object;
      if (effect) {
        if (abImmediate)
          effect->methods->detach(effect);
        else
          TaskQueueInterface_QueueDetachTempEffect(TaskQueueInterface_pInstance, effect);
      }
    }
    globalTempEffects.clearStorage();
  }
  {
    LockGuard next(magicEffectsLock);
    lock = std::move(next);
    next.unlock();
  }
  {
    auto &&it = magicEffects.begin();
    TempEffectArray::Iterator last;
    magicEffects.end(last);
    for (; it != last; ++it) {
      BSTempEffect *effect = (*it).object;
      if (effect) {
        if (abImmediate)
          effect->methods->detach(effect);
        else
          TaskQueueInterface_QueueDetachTempEffect(TaskQueueInterface_pInstance, effect);
      }
    }
    magicEffects.clearStorage();
  }
  TaskQueueInterface_QueueRemoveAllDecals(TaskQueueInterface_pInstance, true);
  lock.unlock();
}
}   // namespace ns_ProcessLists_DetachTempEffects

// @f4 0x140f0e5d0  game/ai/ProcessLists.cpp:4681
namespace ns_ProcessLists_Accumulate1stPersonEffects {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Mgr {
    uint8_t unk00[0xf8];
    uint8_t sub_f8[0x18];
    BSSpinLock lock;
};

extern "C" {
extern Mgr* BSTSingletonSDMBase_pinstanceS_ProcessLists;
void BSTArray_ForEach_lambda_3d53259c(void* sub, void** arg);
}

void ProcessLists_Accumulate1stPersonEffects(void* arg) {
    Mgr* mgr = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    void* local = arg;
    LockGuard guard(&mgr->lock);
    BSTArray_ForEach_lambda_3d53259c(mgr->sub_f8, &local);
}
}   // namespace ns_ProcessLists_Accumulate1stPersonEffects

// @f4 0x140f0e650  game/ai/ProcessLists.cpp:4859
// Does nothing (an empty override or callback).
void ProcessLists_PrintActorsInDialog()
{
}

// @f4 0x140f0f090  game/ai/ProcessLists.cpp:6552
namespace ns_ProcessLists_AlertGuardsToPlayerResistingArrest {
class TESFaction;
struct NiRefObject
{
    virtual void Dummy0();
    virtual void Destroy() throw();
    volatile long refCount;
};

class TESObjectREFR
{
public:
    uint64_t field000;
    uint64_t field008;
    uint64_t field010;
    uint64_t field018;
    NiRefObject holder;     // 0x20
    uint64_t field030;
    uint64_t field038;
    uint64_t field040;
    uint64_t field048;
    uint64_t field050;
    uint64_t field058;
    uint64_t field060;
    uint64_t field068;
    uint64_t field070;
    uint64_t field078;
    uint64_t field080;
    uint64_t field088;
    uint64_t field090;
    uint64_t field098;
    uint64_t field0A0;
    uint64_t field0A8;
    uint64_t field0B0;
    uint64_t field0B8;
    uint64_t field0C0;
    uint64_t field0C8;
    uint64_t field0D0;
    uint64_t field0D8;
    uint64_t field0E0;
    uint64_t field0E8;
    uint64_t field0F0;
    uint64_t field0F8;
    uint64_t field100;
    uint64_t field108;
    uint64_t field110;
    uint64_t field118;
    uint64_t field120;
    uint64_t field128;
    uint64_t field130;
    uint64_t field138;
    uint64_t field140;
    uint64_t field148;
    uint64_t field150;
    uint64_t field158;
    uint64_t field160;
    uint64_t field168;
    uint64_t field170;
    uint64_t field178;
    uint64_t field180;
    uint64_t field188;
    uint64_t field190;
    uint64_t field198;
    uint64_t field1A0;
    uint64_t field1A8;
    uint64_t field1B0;
    uint64_t field1B8;
    uint64_t field1C0;
    uint64_t field1C8;
    uint64_t field1D0;
    uint64_t field1D8;
    uint64_t field1E0;
    uint64_t field1E8;
    uint64_t field1F0;
    uint64_t field1F8;
    uint64_t field200;
    uint64_t field208;
    uint64_t field210;
    uint64_t field218;
    uint64_t field220;
    uint64_t field228;
    uint64_t field230;
    uint64_t field238;
    uint64_t field240;
    uint64_t field248;
    uint64_t field250;
    uint64_t field258;
    uint64_t field260;
    uint64_t field268;
    uint64_t field270;
    uint64_t field278;
    uint64_t field280;
    uint64_t field288;
    uint64_t field290;
    uint64_t field298;
    uint64_t field2A0;
    uint64_t field2A8;
    uint64_t field2B0;
    uint64_t field2B8;
    uint64_t field2C0;
    uint64_t field2C8;
    uint32_t flags;                 // 0x2d0

    bool IsFlagged() const { return (flags >> 30) & 1; }
};

struct ConstIter { explicit ConstIter(uint32_t* q) : p(q) {} ~ConstIter() {} uint32_t* p; };
struct Iter : ConstIter { explicit Iter(uint32_t* q) : ConstIter(q) {} };

struct ProcessLists
{
    uint64_t field000;
    uint64_t field008;
    uint64_t MovementSyncSema;
    uint64_t field018;
    uint64_t field020;
    uint64_t field028;
    uint64_t field030;
    uint64_t field038;
    uint32_t* HighActorHandleArray_pBuffer;                 // 0x40
    uint64_t field048;
    uint32_t HighActorHandleArray_iSize;                  // 0x50

    uint32_t* begin() { return HighActorHandleArray_iSize == 0 ? 0 : HighActorHandleArray_pBuffer; }
    uint32_t* end() { return HighActorHandleArray_iSize == 0 ? 0 : HighActorHandleArray_pBuffer + HighActorHandleArray_iSize; }

    void ProcessLists_AlertGuardsToPlayerResistingArrest(TESFaction* target);
};

extern void* pPlayer_2;

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t* handle, TESObjectREFR** out) throw();
void* Actor_GetCrimeTrackingFaction(TESObjectREFR* refr) throw();
int Actor_RequestDetectionLevel(TESObjectREFR* refr, void* player, int mode) throw();
void Actor_StartCombat(TESObjectREFR* refr, void* player, int flag) throw();

void ProcessLists::ProcessLists_AlertGuardsToPlayerResistingArrest(TESFaction* apFaction)
{
    Iter it(begin());
    uint32_t* last = end();
    for (; it.p != last; ++it.p)
    {
        uint32_t hactor = *it.p;
        TESObjectREFR* spactor = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&hactor, &spactor);
        TESObjectREFR* refr = spactor;
        if (refr)
        {
            if (refr->IsFlagged() && Actor_GetCrimeTrackingFaction(refr) == apFaction)
            {
                if (Actor_RequestDetectionLevel(refr, pPlayer_2, DETECTION_PRIORITY_NORMAL) > 0)
                    Actor_StartCombat(refr, pPlayer_2, 0);
            }
            NiRefObject* h = &refr->holder;
            if (((_InterlockedExchangeAdd(&h->refCount, -1) - 1) & 0x3ff) == 0)
                h->Destroy();
        }
    }
}
}   // namespace ns_ProcessLists_AlertGuardsToPlayerResistingArrest

// @f4 0x140f0f410  game/ai/ProcessLists.cpp:5925
namespace ns_ProcessLists_ClearCachedFactionFightReactions {
// addr: 0x140f0f410
// src: PC_PDB_2019 0x140f0f410
// ProcessLists::ClearCachedFactionFightReactions (Game/ai/ProcessLists.cpp): every
// high-process actor and the player forget their cached faction fight reactions.

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (TESForm, reduced)
class LocalTESForm
{
public:
    virtual ~LocalTESForm();

    char unk08[0x20 - 0x08];
};

// src: PC_PDB_2019 (Actor, reduced: the handle reference count base sits at +0x20, low 10 bits of the count are references)
class Actor : public LocalTESForm, public NiRefObject
{
};


// src: modding community (NiPointer<Actor>)
struct ActorPtr
{
    Actor* m_pObject;
};

// src: PC_PDB_2019 (ProcessLists, reduced to the field this function reads)
struct ProcessLists
{
    char unk00[0x40];
    ActorHandle* HighActorHandleArray_pBuffer;   // 40
    uint64_t highActorCapacity;                // 48
    uint32_t HighActorHandleArray_iSize;                   // 50
    void ClearCachedFactionFightReactions() const;
};

extern Actor* pPlayer_2;   // the player singleton

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& arHandle, ActorPtr& arSmartPointer);
// Actor::ClearCachedFactionFightReaction
void Actor_ClearCachedFactionFightReaction_bool(Actor* apActor, bool abUnused);

void ProcessLists::ClearCachedFactionFightReactions() const
{
    ActorHandle* it = !HighActorHandleArray_iSize ? 0 : HighActorHandleArray_pBuffer;
    ActorHandle* last = !HighActorHandleArray_iSize ? 0 : HighActorHandleArray_pBuffer + HighActorHandleArray_iSize;
    for (; it != last; ++it) {
        ActorHandle hactor = *it;
        ActorPtr spactor;
        spactor.m_pObject = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hactor, spactor);
        Actor* pActor = spactor.m_pObject;
        if (pActor) {
            Actor_ClearCachedFactionFightReaction_bool(pActor, false);
            NiRefObject* pRef = pActor;
            if ((_InterlockedDecrement(&pRef->m_uiRefCount) & 0x3ff) == 0)
                pRef->DeleteThis();
        }
    }
    Actor_ClearCachedFactionFightReaction_bool(pPlayer_2, false);
}
}   // namespace ns_ProcessLists_ClearCachedFactionFightReactions

// @f4 0x140f0f740  game/ai/ProcessLists.cpp:6079
// Does nothing (an empty override or callback).
void ProcessLists_CleanUpHandleListsAndMaps()
{
}

// @f4 0x140f0f750  game/ai/ProcessLists.cpp:4936
namespace ns_ProcessLists_SaveGame {
// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t auiValue, uint32_t auiPosition);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class Crime
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019
class ProcessLists
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    uint8_t pad000[0x18];                               // 00 event sink, singleton, MovementSyncSema
    float fCrimeUpdateTimer;                            // 18
    float fRemoveExcessDeadTimer;                       // 1c
    int32_t iNumberHighActors;                          // 20
    int32_t iNumberFullyEnabledHighActors;              // 24
    int32_t iCrimeNumber;                               // 28
    uint8_t pad02c[0xc0 - 0x2c];
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];      // c0
    uint8_t pad0f8[0x200 - 0xf8];
    float fPlayerActionCommentTimer;                    // 200
    float fPlayerKnockObjectCommentTimer;               // 204
};

// src: PC_PDB_2019 0x140f0f750
void ProcessLists::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(fPlayerActionCommentTimer);
    apSaveGameBuffer->Write(fPlayerKnockObjectCommentTimer);
    apSaveGameBuffer->Write(fCrimeUpdateTimer);
    apSaveGameBuffer->Write(iCrimeNumber);
    BSSimpleList<Crime*>** ppList = GlobalCrimeListArray;
    BSSimpleList<Crime*>** const ppEnd = ppList + 7;
    for (; ppList != ppEnd; ++ppList) {
        const BSSimpleList<Crime*>* pList = *ppList;
        uint32_t uiCount = 0;
        const uint32_t uiPosition = apSaveGameBuffer->StartVariableSizedValue();
        for (const BSSimpleList<Crime*>* pNode = pList; pNode; pNode = pNode->m_pkNext) {
            if (pNode->m_item) {
                pNode->m_item->SaveGame(apSaveGameBuffer);
                ++uiCount;
            }
        }
        apSaveGameBuffer->SaveVariableSizedValue(uiCount, uiPosition);
    }
}
}   // namespace ns_ProcessLists_SaveGame

// @f4 0x140f0f8a0  game/ai/ProcessLists.cpp:4955
namespace ns_ProcessLists_LoadGame {

extern MemoryManager MemoryManager_Instance_cbuffer;     // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;          // its initialization fence (2 = ready)

// src: reasoned name (the singleton accessor, inlined)
struct MemoryManagerAccess : MemoryManager
{
    static __forceinline MemoryManager& Get()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer;
    }
};


// src: PC_PDB_2019
class Crime
{
public:
    Crime* Crime_ctor_AlarmPackage();     // Crime::Crime (out of line)
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x88];
};

// src: reasoned name (initialises a new list node, inlined)
template <class T>
__forceinline BSSimpleList<T>* InitNode(void* apMemory, T aItem)
{
    BSSimpleList<T>* pNode = static_cast<BSSimpleList<T>*>(apMemory);
    pNode->m_item = aItem;
    pNode->m_pkNext = 0;
    return pNode;
}

// src: reasoned name (pushes an item to the front of a BSSimpleList, inlined)
template <class T>
__forceinline void PushFront(BSSimpleList<T>& arList, T aItem)
{
    if (aItem) {
        if (arList.m_item) {
            void* pMemory = MemoryManagerAccess::Get().Allocate(sizeof(BSSimpleList<T>), 0, false);
            BSSimpleList<T>* pNode = pMemory ? InitNode(pMemory, arList.m_item) : 0;
            pNode->m_pkNext = arList.m_pkNext;
            arList.m_pkNext = pNode;
            arList.m_item = aItem;
            return;
        }
        arList.m_item = aItem;
    }
}

// src: PC_PDB_2019
class ProcessLists
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad000[0x18];                               // 00 event sink, singleton, MovementSyncSema
    float fCrimeUpdateTimer;                            // 18
    float fRemoveExcessDeadTimer;                       // 1c
    int32_t iNumberHighActors;                          // 20
    int32_t iNumberFullyEnabledHighActors;              // 24
    int32_t iCrimeNumber;                               // 28
    uint8_t pad02c[0xc0 - 0x2c];
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];      // c0
    uint8_t pad0f8[0x200 - 0xf8];
    float fPlayerActionCommentTimer;                    // 200
    float fPlayerKnockObjectCommentTimer;               // 204
};

// src: PC_PDB_2019 0x140f0f8a0
void ProcessLists::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->LoadDataEndian(&fPlayerActionCommentTimer, sizeof(float), sizeof(float));
    apLoadGameBuffer->LoadDataEndian(&fPlayerKnockObjectCommentTimer, sizeof(float), sizeof(float));
    apLoadGameBuffer->LoadDataEndian(&fCrimeUpdateTimer, sizeof(float), sizeof(float));
    apLoadGameBuffer->LoadDataEndian(&iCrimeNumber, sizeof(int32_t), sizeof(int32_t));
    BSSimpleList<Crime*>** ppList = GlobalCrimeListArray;
    BSSimpleList<Crime*>** const ppEnd = ppList + 7;
    for (; ppList != ppEnd; ++ppList) {
        const uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
        if (uiCount) {
            void* pMemory = MemoryManagerAccess::Get().Allocate(sizeof(BSSimpleList<Crime*>), 0, false);
            *ppList = pMemory ? InitNode<Crime*>(pMemory, 0) : 0;
            for (uint32_t i = 0; i < uiCount; ++i) {
                void* pCrimeMemory = MemoryManagerAccess::Get().Allocate(sizeof(Crime), 0, false);
                Crime* pCrime = pCrimeMemory ? static_cast<Crime*>(pCrimeMemory)->Crime_ctor_AlarmPackage() : 0;
                pCrime->LoadGame(apLoadGameBuffer);
                PushFront(**ppList, pCrime);
            }
        }
    }
}
}   // namespace ns_ProcessLists_LoadGame

// @f4 0x140f0fa90  game/ai/ProcessLists.cpp:4974
void ProcessLists_CalculateAliveActorList();

void ProcessLists_InitLoadGame(void)
{
    ProcessLists_CalculateAliveActorList();
    return;
}

// @f4 0x140f0faa0  game/ai/ProcessLists.cpp:4981
namespace ns_ProcessLists_Revert {
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char * apInstanceBuffer, unsigned int * apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void * apMem, bool abAlignmentRequired);
class MemoryManager {
public:
    static void Free(void* mem) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), mem, false);
    }
};
class Crime {
public:
    ~Crime();
    static void operator delete(void* ptr) { MemoryManager::Free(ptr); }
};
typedef BSSimpleList<Crime*> CrimeList;
extern void BSSimpleList_Crime_dtor(CrimeList*);
class CrimeListNode : public CrimeList {
public:
    ~CrimeListNode() { BSSimpleList_Crime_dtor(this); }
    static void operator delete(void* mem) { MemoryManager::Free(mem); }
};
class BGSLoadGameBuffer;
class ProcessLists {
    char processingState[0x28];
    unsigned iCrimeNumber;
    char actorHandles[0x94];
    CrimeListNode* GlobalCrimeListArray[7];
    char effectsAndQueues[0x108];
    float fPlayerActionCommentTimer, fPlayerKnockObjectCommentTimer;
    int iCurrentLowActor, iCurrentMiddleHighActor, iCurrentMiddleLowActor;
public:
    void Revert(BGSLoadGameBuffer*);
};

// src: PC_PDB_2019 0x140f0faa0
void ProcessLists::Revert(BGSLoadGameBuffer*)
{
    fPlayerActionCommentTimer = fPlayerKnockObjectCommentTimer = 0.0f;
    iCrimeNumber = 0;
    for (auto& list : GlobalCrimeListArray) {
        while (list && list->m_item) {
            delete list->m_item;
            CrimeList* head = list;
            CrimeList* next = head->m_pkNext;
            if (next) {
                head->m_pkNext = next->m_pkNext;
                head->m_item = next->m_item;
                next->m_pkNext = nullptr;
                BSSimpleList_Crime_dtor(next);
                MemoryManager::Free(next);
            } else {
                head->m_item = nullptr;
            }
        }
        delete list;
        list = nullptr;
    }
    iCurrentLowActor = 0;
    iCurrentMiddleHighActor = 0;
    iCurrentMiddleLowActor = 0;
}
}   // namespace ns_ProcessLists_Revert

// @f4 0x140f0fc20  game/ai/ProcessLists.cpp:5106
namespace ns_ProcessLists_SaveTempEffects {
class BSTempEffect;


class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiVersion);
    void SaveData(const uint32_t* apData, uint32_t auiSize, uint32_t auiVersion)
    {
        if (auiSize == sizeof(uint32_t))
        {
            uint32_t uiValue = *apData;
            uint32_t uiNewPosition = uiBufferPosition + auiSize;
            if (uiNewPosition > uiBufferSize)
                ExpandBuffer(uiNewPosition);
            *reinterpret_cast<uint32_t*>(pBuffer + uiBufferPosition) = uiValue;
            uiBufferPosition = uiNewPosition;
        }
        else
        {
            SaveDataEndian(apData, auiSize, sizeof(uint32_t), auiVersion);
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiBufferPosition;
};

class BGSDecalManager
{
public:
    void SaveAllDecals(BGSSaveGameBuffer* apSaveGameBuffer);
};
extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
extern uint32_t BSTempEffect_uiNextID;

typedef BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> TempEffectArray;

namespace
{
    void ConditionedSaveGameArray(BGSSaveGameBuffer* apSaveGameBuffer, TempEffectArray& arArray);
}


template <class T, template <class> class Policy = BSAutoLockDefaultPolicy>
class ScopedLock : public Policy<T>
{
public:
    explicit ScopedLock(T& lock) throw() : pLock(&lock) { Policy<T>::Lock(*pLock); }
    ~ScopedLock() throw() { if (pLock) Policy<T>::Unlock(*pLock); }
    ScopedLock& operator=(ScopedLock&& arOther) throw()
    {
        if (arOther.pLock != pLock)
            std::swap(pLock, arOther.pLock);
        return *this;
    }

    T* pLock;
};


class ProcessLists
{
public:
    // src: PC_PDB_2019 0x140f0fc20
    void SaveTempEffects(BGSSaveGameBuffer* apSaveGameBuffer) throw();

    char pad_0000[0xf8];
    TempEffectArray GlobalTempEffectA;
    BSSpinLock GlobalEffectsLock;
    TempEffectArray MagicEffectA;
    BSSpinLock MagicEffectsLock;
    TempEffectArray InterfaceEffectA;
    BSSpinLock InterfaceEffectsLock;
};


// src: PC_PDB_2019 0x140f0fc20
void ProcessLists::SaveTempEffects(BGSSaveGameBuffer* apSaveGameBuffer) throw()
{
    BSTSingletonSDMBase_pinstanceS_BGSDecalManager->SaveAllDecals(apSaveGameBuffer);
    const uint32_t uinextID = BSTempEffect_uiNextID;
    apSaveGameBuffer->SaveData(&uinextID, 4, 0);

    ScopedLock<BSSpinLock> lock(GlobalEffectsLock);
    ConditionedSaveGameArray(apSaveGameBuffer, GlobalTempEffectA);
    lock = ScopedLock<BSSpinLock>(MagicEffectsLock);
    ConditionedSaveGameArray(apSaveGameBuffer, MagicEffectA);
    lock = ScopedLock<BSSpinLock>(InterfaceEffectsLock);
    ConditionedSaveGameArray(apSaveGameBuffer, InterfaceEffectA);
}
}   // namespace ns_ProcessLists_SaveTempEffects

// @f4 0x140f107f0  game/ai/ProcessLists.cpp:6305
namespace ns_ProcessLists_GetActorsWithinRangeOfReference {
class ProcessLists;
// ProcessLists_GetActorsWithinRangeOfReference: releases the referenced objects held by an array wrapper,
// then forwards the remaining state to ProcessLists_GetActorsWithinRangeOfPoint_GetActorsbyPtrFunctor.

struct SubObj {
    void** vtable;
    volatile long refCount;
};

struct Elem {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    SubObj sub;
};

struct ArrayWrap {
    void* unk00;
    Elem** data;
    void* unk10;
    unsigned int count;
};

static inline bool HasItems(const ArrayWrap& a) { return a.count != 0; }

void ProcessLists_GetActorsWithinRangeOfPoint_GetActorsbyPtrFunctor(void* a1, char* a2, float a3, ArrayWrap** a4);

void ProcessLists_GetActorsWithinRangeOfReference(void* pThis, char* apReference, float afRadius, ArrayWrap& aRetArray)
{
    if (!apReference)
        return;

    Elem** arr = aRetArray.data;
    if (arr) {
        unsigned int count = aRetArray.count;
        for (unsigned int i = 0; i < count; ++i) {
            Elem* node = *arr;
            if (node) {
                SubObj* s = &node->sub;
                if ((_InterlockedDecrement(&s->refCount) & 0x3FF) == 0)
                    ((void (**)(SubObj*))s->vtable)[1](s);
            }
            ++arr;
        }
        aRetArray.count = 0;
    }

    ArrayWrap* functor = &aRetArray;
    ProcessLists_GetActorsWithinRangeOfPoint_GetActorsbyPtrFunctor(pThis, apReference + 0xd0, afRadius, &functor);
}
}   // namespace ns_ProcessLists_GetActorsWithinRangeOfReference

// @f4 0x140f108a0  game/ai/ProcessLists.cpp:6321
namespace ns_ProcessLists_GetActorsWithinRangeOfPointFilter_Actor {
class ProcessLists;
// ProcessLists_GetActorsWithinRangeOfPointFilter_Actor: empties a scrap array of counted reference pointers (each element destroyed, releasing its
// reference; the buffer is kept) and hands it, together with the fifth argument, to ProcessLists_GetActorsWithinRangeOfPoint_GetActorsbyPtrFunctorFilter along with the
// first three arguments. References keep their BSHandleRefObject part at +0x20 (CommonLibF4 TESObjectREFRs.h: the
// count in the low 10 bits); the array follows CommonLibF4 BSTArray.h (BSScrapArrayAllocator by RTTI); the pointer,
// the array, the pair and the remaining arguments are private stand-ins in own words.

class FormPart
{
public:
    virtual ~FormPart();

    uint8_t unknown008[0x18];
};


class Reference : public FormPart, public BSHandleRefObject
{
};

class ReferencePointer
{
public:
    ~ReferencePointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    Reference* _ptr;
};

// src: RTTI (class name); fields after CommonLibF4 BSTArray.h
class BSScrapArrayAllocator
{
public:
    uint8_t unknown000[0x8];
    void* _data;
    uint32_t _capacity;
};

struct ReferenceArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct ArrayAndValue
{
    ReferenceArray* array;
    void* value;
};

void ProcessLists_GetActorsWithinRangeOfPoint_GetActorsbyPtrFunctorFilter(void* first, void* second, float third, ArrayAndValue* arrayAndValue);

void ProcessLists_GetActorsWithinRangeOfPointFilter_Actor(void* first, void* arCenter, float afRadius, ReferenceArray& aRetArray, void* arFilter)
{
    if (aRetArray.allocator._data)
    {
        ReferencePointer* elements = static_cast<ReferencePointer*>(aRetArray.allocator._data);
        uint32_t size = aRetArray.base.size;
        for (uint32_t i = 0; i < size; ++i)
            elements[i].~ReferencePointer();
        aRetArray.base.size = 0;
    }
    ArrayAndValue functor = { &aRetArray, arFilter };
    ProcessLists_GetActorsWithinRangeOfPoint_GetActorsbyPtrFunctorFilter(first, arCenter, afRadius, &functor);
}
}   // namespace ns_ProcessLists_GetActorsWithinRangeOfPointFilter_Actor

// @f4 0x140f10960  game/ai/ProcessLists.cpp:6333
namespace ns_ProcessLists_GetActorsWithinRangeOfPointFilter_TESObjectREFR {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct ObjectReference
{
    void* dispatch;
    uint64_t objectFlags;
    void* owner;
    void* extraData;
    NiRefObject referenceCount;
};

struct ReferencePointer
{
    ObjectReference* object;

    ~ReferencePointer()
    {
        if (object)
        {
            object->referenceCount.Release();
        }
    }
};

struct ReferenceArray
{
    void* allocator;
    ReferencePointer* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    __forceinline void Clear()
    {
        ReferencePointer* entry = entries;
        if (entry)
        {
            const uint32_t size = count;
            if (size)
            {
                size_t remaining = size;
                do
                {
                    entry->~ReferencePointer();
                    ++entry;
                } while (--remaining);
            }
            count = 0;
        }
    }
};

struct ReferenceSearch;
struct Point3;
struct ReferenceFilter;
struct CollectReferences
{
    ReferenceArray* results;
    ReferenceFilter* filter;
};

void ProcessLists_GetActorsWithinRangeOfPoint_GetActorsAsREFRsbyPtrFunctorFilter(ReferenceSearch* search, const Point3& center, float radius,
                  const CollectReferences& visitor);

void ProcessLists_GetActorsWithinRangeOfPointFilter_TESObjectREFR(ReferenceSearch* search, const Point3& arCenter, float afRadius,
                  ReferenceArray* aRetArray, ReferenceFilter* arFilter)
{
    aRetArray->Clear();
    const CollectReferences functor = { aRetArray, arFilter };
    ProcessLists_GetActorsWithinRangeOfPoint_GetActorsAsREFRsbyPtrFunctorFilter(search, arCenter, afRadius, functor);
}
}   // namespace ns_ProcessLists_GetActorsWithinRangeOfPointFilter_TESObjectREFR

// @f4 0x140f10a20  game/ai/ProcessLists.cpp:6347
uint64_t ProcessLists_GetActorsWithinRangeOfPoint_GetClosestActorPtrFunctor(float, uint64_t, uint64_t, uint64_t);

extern float real_7f7fffff;

uint64_t ProcessLists_GetClosestActorWithinRangeOfPoint(uint64_t self, uint64_t arCenter, uint64_t afRadius, uint64_t arOutActor)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
    };
    LocalHelperState1 localState1;
    const float value1 = real_7f7fffff;
    localState1.value1 = arOutActor;
    localState1.value2 = value1;
    const uint64_t callResult1 = ProcessLists_GetActorsWithinRangeOfPoint_GetClosestActorPtrFunctor(value1, arCenter, afRadius, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}

// @f4 0x140f10a50  game/ai/ProcessLists.cpp:6358
namespace ns_ProcessLists_GetActorsWithinRangeOfPoint_BSScrapArray {

class TESFileArray;

class ScrapHeap;


template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

namespace {
template <class Allocator> struct GetActorsbyPtrFunctor;
template <> struct GetActorsbyPtrFunctor<BSScrapArrayAllocator> {
    BSScrapArray<NiPointer<Actor> >& actors;
};
}

class ProcessLists {
public:
    void GetActorsWithinRangeOfPoint(const NiPoint3& center, float radius, BSScrapArray<NiPointer<Actor> >& actors) const;

private:
    void ProcessLists_GetActorsWithinRangeOfPoint_GetActorsbyPtrFunctor(const NiPoint3& center, float radius, GetActorsbyPtrFunctor<BSScrapArrayAllocator>& functor) const;
};

// src: PC_PDB_2019 0x140f10a50
void ProcessLists::GetActorsWithinRangeOfPoint(const NiPoint3& arCenter, float afRadius, BSScrapArray<NiPointer<Actor> >& arRetArray) const
{
    NiPointer<Actor>* actor = arRetArray.GetData();
    if (actor) {
        if (uint32_t count = arRetArray.size) {
            size_t remaining = count;
            do {
                actor->~NiPointer<Actor>();
                ++actor;
            } while (--remaining);
        }
        arRetArray.size = 0;
    }
    GetActorsbyPtrFunctor<BSScrapArrayAllocator> functor = { arRetArray };
    ProcessLists_GetActorsWithinRangeOfPoint_GetActorsbyPtrFunctor(arCenter, afRadius, functor);
}
}   // namespace ns_ProcessLists_GetActorsWithinRangeOfPoint_BSScrapArray

// @f4 0x140f10af0  game/ai/ProcessLists.cpp:6375
namespace ns_ProcessLists_GetMovementState {
class ProcessLists;

struct Object
{
	char pad00[0x1a];
	uint8_t type;               // 0x1a
	char pad1b[0x20 - 0x1b];
	RefBase ref;      // 0x20
	char pad30[0x128 - 0x30];
	char payload[1];            // 0x128
};

Object* TESForm_GetFormByNumericID(uint32_t id) throw();

void* ProcessLists_GetMovementState(const ProcessLists* self, uint32_t aID)
{
	void* result = 0;
	Object* object = TESForm_GetFormByNumericID(aID);
	if (object && object->type == 0x41)
	{
		_InterlockedIncrement((long*)&object->ref.refCount);
		result = object->payload;
		RefBase* ref = &object->ref;
		if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0)
			ref->Destroy();
	}
	return result;
}
}   // namespace ns_ProcessLists_GetMovementState

// @f4 0x140f10b50  game/ai/ProcessLists.cpp:6398
namespace ns_ProcessLists_ForOneMovementController {
class ProcessLists;
struct Object;
struct Object2;
struct MovementControllerNPC;
struct IMovementControllerFunctor;
struct NiRefObject;

struct Object
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x5];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    int m28; // +0x28
};

struct Object2
{
    MovementControllerNPC* m0; // +0x0
};

struct MovementControllerNPC
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};

struct IMovementControllerFunctor
{
    virtual void vf0();
    virtual void vf1(void*);
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


Object* TESForm_GetFormByNumericID(int, int, void*);
Object2* Actor_QMovementControllerNPC(Object*);

void ProcessLists_ForOneMovementController(const ProcessLists* apArg1, unsigned int aID, IMovementControllerFunctor& arFunctor)
{
    Object* result = (Object*)(TESForm_GetFormByNumericID(aID, aID, &arFunctor));
    if (result != 0 && result->m1a == 0x41)
    {
        _InterlockedIncrement((long*)&result->m28);
        Object2* result2 = Actor_QMovementControllerNPC(result);
        MovementControllerNPC* value4 = result2->m0;
        if (result2->m0 != 0)
        {
            void* value3 = result2->m0;
            _InterlockedIncrement((long*)&result2->m0->uiRefCount);
            value4 = (MovementControllerNPC*)value3;
        }
        if (value4 != 0)
        {
            arFunctor.vf1(value4);
            if (_InterlockedDecrement((long*)&value4->uiRefCount) == 0)
            {
                value4->vf0(-1 + 2);
            }
        }
        NiRefObject* sub = (NiRefObject*)&result->m20;
        long result5 = _InterlockedDecrement((long*)&sub->m_uiRefCount);
        if (((result5) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
    }
}
}   // namespace ns_ProcessLists_ForOneMovementController

// @f4 0x140f10bf0  game/ai/ProcessLists.cpp:6450
namespace ns_ProcessLists_ForEachMovementController_IMovementControllerFunctor {
extern const void* const MovementControllerAIAdapter_vftable[];
struct MovementControllerAIAdapter { const void* const* vtable; void* controller; };
void ProcessLists_ForEachMovementController(void* self, MovementControllerAIAdapter* adapter);
void RunWithAIAdapter(void* self, void* arFunctor) { MovementControllerAIAdapter adapter; adapter.vtable = MovementControllerAIAdapter_vftable; adapter.controller = arFunctor; ProcessLists_ForEachMovementController(self, &adapter); }
}   // namespace ns_ProcessLists_ForEachMovementController_IMovementControllerFunctor

// @f4 0x140f10c20  game/ai/ProcessLists.cpp:6460
namespace ns_ProcessLists_ForEachMovementController_IMovementControllerNPCFunctor {
struct MovementControllerNPC;

struct IMovementControllerNPCFunctor
{
    virtual void unknown();
    virtual void operator()(MovementControllerNPC* controller);
};

struct MovementControllerNPC
{
    virtual void Destroy(int flag);
    long refCount;
};


struct Actor
{
    char pad[0x20];
    HandleRefObject handleRef;
};

struct MovementControllerResult
{
    MovementControllerNPC* pPtr;
};

struct ActorHandle
{
    uint32_t bits;
};

struct ActorSmartPointer
{
    Actor* object;
};

ActorSmartPointer* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle* handle, ActorSmartPointer* out);
MovementControllerResult* Actor_QMovementControllerNPC(Actor* actor);

struct HandleCursor
{
    uint32_t* ptr;
};

struct ActorHandleArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    bool empty() const { return base.size == 0; }
    uint32_t* begin() const { return empty() ? 0 : static_cast<uint32_t*>(allocator.data); }
    uint32_t* end() const { return empty() ? 0 : static_cast<uint32_t*>(allocator.data) + base.size; }
};

struct ProcessLists
{
    char pad[0x40];
    ActorHandleArray HighActorHandleArray;

    void ForEachMovementController(IMovementControllerNPCFunctor& arFunctor) const; // src: PC_PDB_2019 0x140f10c20
};

void ProcessLists::ForEachMovementController(IMovementControllerNPCFunctor& arFunctor) const
{
    HandleCursor cursor;
    cursor.ptr = HighActorHandleArray.begin();
    uint32_t* v6 = HighActorHandleArray.end();
    for (; cursor.ptr != v6; ++cursor.ptr)
    {
        ActorHandle hactor;
        ActorSmartPointer spotherActor;
        hactor.bits = *cursor.ptr;
        spotherActor.object = nullptr;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&hactor, &spotherActor);
        if (spotherActor.object != nullptr)
        {
            MovementControllerResult* result = Actor_QMovementControllerNPC(spotherActor.object);
            MovementControllerNPC* pPtr = result->pPtr;
            if (result->pPtr != nullptr)
                _InterlockedIncrement(&pPtr->refCount);
            if (pPtr != nullptr)
            {
                arFunctor.operator()(pPtr);
                if (_InterlockedDecrement(&pPtr->refCount) == 0)
                    pPtr->Destroy(1);
            }
            HandleRefObject* ref = &spotherActor.object->handleRef;
            if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
}
}   // namespace ns_ProcessLists_ForEachMovementController_IMovementControllerNPCFunctor

// @f4 0x140f11020  game/ai/ProcessLists.cpp:6515
namespace ns_ProcessLists_QInInitPackageLocationQueue {
struct ProcessLists
{
    uint8_t unk00[0x1b0];
    uint32_t* InitPackageLocationsQueue_pBuffer;
    uint8_t unk1b8[8];
    uint32_t InitPackageLocationsQueue_iSize;
    bool QInInitPackageLocationQueue(const uint32_t* value) const;
};

bool ProcessLists::QInInitPackageLocationQueue(const uint32_t* ahActor) const
{
    uint32_t count = InitPackageLocationsQueue_iSize;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i)
    {
        if (InitPackageLocationsQueue_pBuffer[i] == *ahActor)
            index = i;
    }
    return index != ~0u;
}
}   // namespace ns_ProcessLists_QInInitPackageLocationQueue

// @f4 0x140f11090  game/ai/ProcessLists.cpp:6520
namespace ns_ProcessLists_QInInitAnimationPositionQueue {
struct ProcessLists
{
    uint8_t unk000[0x1d0];
    uint32_t* InitAnimPositionQueue_pBuffer;
    uint8_t unk1d8[8];
    uint32_t InitAnimPositionQueue_iSize;
    bool QInInitAnimationPositionQueue(const uint32_t* value) const;
};

bool ProcessLists::QInInitAnimationPositionQueue(const uint32_t* ahActor) const
{
    uint32_t count = InitAnimPositionQueue_iSize;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i)
    {
        if (InitAnimPositionQueue_pBuffer[i] == *ahActor)
            index = i;
    }
    return index != ~0u;
}
}   // namespace ns_ProcessLists_QInInitAnimationPositionQueue

// @f4 0x140f112c0  game/ai/ProcessLists.cpp:2425
namespace ns_ProcessLists_ActorAndProcess_ctor {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void* self, void* obj);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct ActorAndProcess {
    void* spActor;
    void* pProcess;
    uint32_t fDelta;
};

extern "C" ActorAndProcess* ProcessLists_ActorAndProcess_ctor(ActorAndProcess* self)
{
    uint32_t v = BSUntypedPointerHandle_21_5_hNull;
    self->spActor = nullptr;
    uint32_t local = v;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&local, self);
    self->pProcess = nullptr;
    self->fDelta = 0;
    return self;
}
}   // namespace ns_ProcessLists_ActorAndProcess_ctor

// @f4 0x140f11390  game/ai/ProcessLists.cpp:4413
namespace ns_ProcessLists_AddTempEffectNow {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

// Holds a spin lock for the scope; the release clears the owner on the last level.
struct SpinLockGuard
{
    explicit SpinLockGuard(BSSpinLock* l) : lock(l)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// Reference whose kind and flag come from virtual calls.
class BSTempEffect
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual int GetKind();      // slot 47
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual bool IsPrimary();   // slot 51
};

// Locked list of references.
struct ReferenceList
{
    BSTempEffect** data;
    uint32_t capacity;  // 0x08
    uint32_t pad0c;
    uint32_t size;      // 0x10
    uint32_t pad14;
};

void BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Clear(ReferenceList* list, bool force) throw();
void BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Add_BSTempEffect(ReferenceList* list, BSTempEffect* reference) throw();

// Tracks references in three lists, each with its own lock.
struct ProcessLists
{
    uint8_t unk000[0xf8];
    ReferenceList GlobalTempEffectA;          // 0x0f8
    BSSpinLock othersLock;         // 0x110
    ReferenceList MagicEffectA;       // 0x118
    BSSpinLock secondaryLock;      // 0x130
    ReferenceList primary;         // 0x138
    BSSpinLock primaryLock;        // 0x150

    void ProcessLists_AddTempEffectNow(BSTempEffect* reference);
};

void ProcessLists_ForEachMagicTempEffect_PushMatchingEffectsFunctor(ProcessLists* tracker, BSTempEffect** reference) throw();

// Adds the reference to the list matching its kind.
void ProcessLists::ProcessLists_AddTempEffectNow(BSTempEffect* reference)
{
    if (!reference)
        return;
    int kind = reference->GetKind();
    if (kind >= 8 && kind <= 11)
    {
        if (reference->IsPrimary())
        {
            SpinLockGuard guard(&primaryLock);
            if (primary.size)
                BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Clear(&primary, true);
            BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Add_BSTempEffect(&primary, reference);
        }
        else
        {
            SpinLockGuard guard(&secondaryLock);
            BSTempEffect* added = reference;
            ProcessLists_ForEachMagicTempEffect_PushMatchingEffectsFunctor(this, &added);
            BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Add_BSTempEffect(&MagicEffectA, reference);
        }
    }
    else
    {
        SpinLockGuard guard(&othersLock);
        BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Add_BSTempEffect(&GlobalTempEffectA, reference);
    }
}
}   // namespace ns_ProcessLists_AddTempEffectNow

// @f4 0x140f114a0  game/ai/ProcessLists.cpp:4470
namespace ns_ProcessLists_RemoveTempEffectNow {
// src: PC_PDB_2019 0x140f114a0

namespace {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct BSTempEffect {
    virtual void V00();
    uint32_t GetType() {
        void** vtbl = *reinterpret_cast<void***>(this);
        typedef uint32_t (*Fn)(BSTempEffect*);
        return reinterpret_cast<Fn>(vtbl[0x178 / 8])(this);
    }
    bool V198() {
        void** vtbl = *reinterpret_cast<void***>(this);
        typedef bool (*Fn)(BSTempEffect*);
        return reinterpret_cast<Fn>(vtbl[0x198 / 8])(this);
    }
};

struct EffectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    int32_t Find(BSTempEffect* p) const {
        int32_t found = -1;
        uint32_t count = size;
        for (uint32_t i = 0; i < count && found == -1; ++i) {
            if (static_cast<BSTempEffect**>(data)[i] == p) {
                found = static_cast<int32_t>(i);
            }
        }
        return found;
    }
};
}  // namespace

extern "C" {
void BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Remove(EffectArray*, int32_t, uint32_t);
void ProcessLists_ForEachMagicTempEffect_PopMatchingEffectsFunctor(void*, BSTempEffect**);
}

class ProcessLists {
public:
    uint8_t u00[0xF8];
    EffectArray GlobalTempEffectA;
    BSSpinLock GlobalEffectsLock;
    EffectArray MagicEffectA;
    BSSpinLock MagicEffectsLock;
    EffectArray InterfaceEffectA;
    BSSpinLock InterfaceEffectsLock;

    void RemoveTempEffect(BSTempEffect* apEffect);
};

void ProcessLists::RemoveTempEffect(BSTempEffect* apEffect) {
    if (!apEffect) {
        return;
    }
    uint32_t t = apEffect->GetType();
    if (t >= 8 && t <= 11) {
        if (apEffect->V198()) {
            LockGuard guard(&InterfaceEffectsLock);
            EffectArray* arr = &InterfaceEffectA;
            int32_t idx = -1;
            uint32_t count = arr->size;
            for (uint32_t i = 0; i < count && idx == -1; ++i) {
                if (static_cast<BSTempEffect**>(arr->data)[i] == apEffect) {
                    idx = static_cast<int32_t>(i);
                }
            }
            if (idx != -1) {
                BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Remove(arr, idx, 1);
            }
        } else {
            LockGuard guard(&MagicEffectsLock);
            EffectArray* arr = &MagicEffectA;
            int32_t idx = -1;
            uint32_t count = arr->size;
            for (uint32_t i = 0; i < count && idx == -1; ++i) {
                if (static_cast<BSTempEffect**>(arr->data)[i] == apEffect) {
                    idx = static_cast<int32_t>(i);
                }
            }
            if (idx != -1) {
                BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Remove(arr, idx, 1);
                BSTempEffect* tmp = apEffect;
                ProcessLists_ForEachMagicTempEffect_PopMatchingEffectsFunctor(this, &tmp);
            }
        }
    } else {
        LockGuard guard(&GlobalEffectsLock);
        EffectArray* arr = &GlobalTempEffectA;
        int32_t idx = -1;
        uint32_t count = arr->size;
        for (uint32_t i = 0; i < count && idx == -1; ++i) {
            if (static_cast<BSTempEffect**>(arr->data)[i] == apEffect) {
                idx = static_cast<int32_t>(i);
            }
        }
        if (idx != -1) {
            BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Remove(arr, idx, 1);
        }
    }
}
}   // namespace ns_ProcessLists_RemoveTempEffectNow

// @f4 0x140f118b0  game/ai/ProcessLists.cpp:4755
namespace ns_ProcessLists_CountFullyEnabledHighProcessActors {
// Counts the fully enabled high-process actors held by a process list.


// The raw bits of a pointer handle.  src: PDB 1.10.155 (BSUntypedPointerHandle<0x15, 5>)
template <uint32_t HandleBits, uint32_t HandleCount>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};


// A counted pointer.  src: PDB 1.10.155
template <class T>
class NiPointer {
public:
    NiPointer() : p(0) {}

    T* p;
};

// Resolves a handle to a counted pointer.  src: PDB 1.10.155
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<0x15, 5>>& handle, NiPointer<T>& out);
};

// The reference count of a handle-referenced object.  src: PDB 1.10.155 (NiRefObject)
class NiRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

// The polymorphic part of the actor class whose virtual slot 0xC0 is tested below.
class ActorBaseVtbl {
public:
    virtual void Unk000(); virtual void Unk001(); virtual void Unk002(); virtual void Unk003();
    virtual void Unk004(); virtual void Unk005(); virtual void Unk006(); virtual void Unk007();
    virtual void Unk008(); virtual void Unk009(); virtual void Unk010(); virtual void Unk011();
    virtual void Unk012(); virtual void Unk013(); virtual void Unk014(); virtual void Unk015();
    virtual void Unk016(); virtual void Unk017(); virtual void Unk018(); virtual void Unk019();
    virtual void Unk020(); virtual void Unk021(); virtual void Unk022(); virtual void Unk023();
    virtual void Unk024(); virtual void Unk025(); virtual void Unk026(); virtual void Unk027();
    virtual void Unk028(); virtual void Unk029(); virtual void Unk030(); virtual void Unk031();
    virtual void Unk032(); virtual void Unk033(); virtual void Unk034(); virtual void Unk035();
    virtual void Unk036(); virtual void Unk037(); virtual void Unk038(); virtual void Unk039();
    virtual void Unk040(); virtual void Unk041(); virtual void Unk042(); virtual void Unk043();
    virtual void Unk044(); virtual void Unk045(); virtual void Unk046(); virtual void Unk047();
    virtual void Unk048(); virtual void Unk049(); virtual void Unk050(); virtual void Unk051();
    virtual void Unk052(); virtual void Unk053(); virtual void Unk054(); virtual void Unk055();
    virtual void Unk056(); virtual void Unk057(); virtual void Unk058(); virtual void Unk059();
    virtual void Unk060(); virtual void Unk061(); virtual void Unk062(); virtual void Unk063();
    virtual void Unk064(); virtual void Unk065(); virtual void Unk066(); virtual void Unk067();
    virtual void Unk068(); virtual void Unk069(); virtual void Unk070(); virtual void Unk071();
    virtual void Unk072(); virtual void Unk073(); virtual void Unk074(); virtual void Unk075();
    virtual void Unk076(); virtual void Unk077(); virtual void Unk078(); virtual void Unk079();
    virtual void Unk080(); virtual void Unk081(); virtual void Unk082(); virtual void Unk083();
    virtual void Unk084(); virtual void Unk085(); virtual void Unk086(); virtual void Unk087();
    virtual void Unk088(); virtual void Unk089(); virtual void Unk090(); virtual void Unk091();
    virtual void Unk092(); virtual void Unk093(); virtual void Unk094(); virtual void Unk095();
    virtual void Unk096(); virtual void Unk097(); virtual void Unk098(); virtual void Unk099();
    virtual void Unk100(); virtual void Unk101(); virtual void Unk102(); virtual void Unk103();
    virtual void Unk104(); virtual void Unk105(); virtual void Unk106(); virtual void Unk107();
    virtual void Unk108(); virtual void Unk109(); virtual void Unk110(); virtual void Unk111();
    virtual void Unk112(); virtual void Unk113(); virtual void Unk114(); virtual void Unk115();
    virtual void Unk116(); virtual void Unk117(); virtual void Unk118(); virtual void Unk119();
    virtual void Unk120(); virtual void Unk121(); virtual void Unk122(); virtual void Unk123();
    virtual void Unk124(); virtual void Unk125(); virtual void Unk126(); virtual void Unk127();
    virtual void Unk128(); virtual void Unk129(); virtual void Unk130(); virtual void Unk131();
    virtual void Unk132(); virtual void Unk133(); virtual void Unk134(); virtual void Unk135();
    virtual void Unk136(); virtual void Unk137(); virtual void Unk138(); virtual void Unk139();
    virtual void Unk140(); virtual void Unk141(); virtual void Unk142(); virtual void Unk143();
    virtual void Unk144(); virtual void Unk145(); virtual void Unk146(); virtual void Unk147();
    virtual void Unk148(); virtual void Unk149(); virtual void Unk150(); virtual void Unk151();
    virtual void Unk152(); virtual void Unk153(); virtual void Unk154(); virtual void Unk155();
    virtual void Unk156(); virtual void Unk157(); virtual void Unk158(); virtual void Unk159();
    virtual void Unk160(); virtual void Unk161(); virtual void Unk162(); virtual void Unk163();
    virtual void Unk164(); virtual void Unk165(); virtual void Unk166(); virtual void Unk167();
    virtual void Unk168(); virtual void Unk169(); virtual void Unk170(); virtual void Unk171();
    virtual void Unk172(); virtual void Unk173(); virtual void Unk174(); virtual void Unk175();
    virtual void Unk176(); virtual void Unk177(); virtual void Unk178(); virtual void Unk179();
    virtual void Unk180(); virtual void Unk181(); virtual void Unk182(); virtual void Unk183();
    virtual void Unk184(); virtual void Unk185(); virtual void Unk186(); virtual void Unk187();
    virtual void Unk188(); virtual void Unk189(); virtual void Unk190(); virtual void Unk191();
};

// The actor's AI process, embedded at actor + 0x128.
class ActorState {
public:
    virtual void Unk000(); virtual void DoGetNumericID(); virtual void DoGetPathingLocation(); virtual void DoGetLocation();
    virtual void DoGetEulerAngles(); virtual void DoGetMovementSpeed(); virtual void DoGetAnimationSpeed(); virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed(); virtual void DoGetMovementRotation(); virtual void DoGetCurrentMaxSpeeds(); virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth(); virtual void DoGetMovementLength(); virtual void DoGetMovementHeight(); virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight(); virtual void DoGetPathingRadius(); virtual void DoMakeDefaultMovementParameters(); virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain(); virtual void DoGetCharacterState(); virtual void DoGetUseVelocityObstacles(); virtual void DoGetCollisionFilter();
    virtual void DoCanRotate(); virtual void DoUpdatePathingRequest(); virtual void DoGetFaceTargetSource(); virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop(); virtual void DoGetMaxAngles(); virtual void DoGetLookingLocation(); virtual void DoGetSprinting();
    virtual void DoIsHovering(); virtual void SetWeaponMagicDrawn(); virtual void SetWeaponState(); virtual void DoSetSitSleepState();

    virtual int GetState();
};

class Actor : public ActorBaseVtbl {
public:
    // Slot 0xC0 of the actor vtable.
    virtual bool IsDead(bool notify);

    bool IsDisabled() const { return ((flags10 >> 11) & 1) != 0; }
    bool IsHighProcess() const { return ((flags2d0 >> 1) & 1) != 0; }
    bool IsFullyEnabled() const { return ((flags43c >> 8) & 1) != 0; }

    uint8_t pad08[8];       // 0x08
    uint32_t flags10;       // 0x10
    uint8_t pad14[0xC];     // 0x14
    NiRefObject refObject;    // 0x20
    uint8_t pad30[0xF8];    // 0x30
    ActorState process;   // 0x128
    uint32_t flags130;      // 0x130
    uint8_t pad134[0x19C];  // 0x134
    uint32_t flags2d0;      // 0x2D0
    uint8_t pad2d4[0x168];  // 0x2D4
    uint32_t flags43c;      // 0x43C
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<0x15, 5>> ActorHandle;

// The handle array of a process list; data at + 0x00 and size at + 0x10.
struct ProcessHandleArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ActorHandle* begin() const { return base.size == 0 ? 0 : static_cast<ActorHandle*>(allocator.data); }
    ActorHandle* end() const { return base.size == 0 ? 0 : static_cast<ActorHandle*>(allocator.data) + base.size; }
};

struct ProcessLists {
    uint8_t pad00[0x24];                  // 0x00
    uint32_t fullyEnabledHighActorCount;  // 0x24
    uint8_t pad28[0x18];                  // 0x28
    ProcessHandleArray highActorHandles;  // 0x40
    void CountFullyEnabledHighProcessActors();
};

void ProcessLists::CountFullyEnabledHighProcessActors()
{
    fullyEnabledHighActorCount = 0;

    ActorHandle* it = highActorHandles.begin();
    ActorHandle* end = highActorHandles.end();
    while (it != end) {
        ActorHandle hactor = *it;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        Actor* actor = spactor.p;
        if (actor) {
            if (!actor->IsDisabled()
                && !actor->IsDead(false)
                && (actor->flags130 & 0x1E0000) != 0x60000
                && actor->process.GetState() != 7
                && actor->IsHighProcess()
                && actor->IsFullyEnabled())
            {
                ++fullyEnabledHighActorCount;
            }
            actor->refObject.DecRefCount();
        }
        ++it;
    }
}
}   // namespace ns_ProcessLists_CountFullyEnabledHighProcessActors

// @f4 0x140f119e0  game/ai/AIProcess.h:1380
namespace ns_ProcessLists_lambda_f5655330_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ProcessLists_lambda_f5655330_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ProcessLists_lambda_f5655330_operator_call

// @f4 0x140f11a10  game/ai/AIProcess.h:1395
namespace ns_ProcessLists_lambda_f2daada6_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ProcessLists_lambda_f2daada6_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ProcessLists_lambda_f2daada6_operator_call

// @f4 0x140f12200  game/ai/ProcessLists.cpp:598
namespace ns_ActorRelativeToPlayer_Find {
struct Entry
{
    uint32_t id;
    float distSq;
};

extern uint32_t ActorRelativeToPlayer_uiFront;
extern uint32_t ActorRelativeToPlayer_uiCount[];
extern Entry ActorRelativeToPlayer_ActorsA[][64];

bool ActorRelativeToPlayer_Find(const uint32_t* ahHandle, uint32_t auiCount, float radius, bool (*apFunc)(uint32_t*))
{
    uint32_t buf = ActorRelativeToPlayer_uiFront;
    float r2 = radius * radius;
    Entry* e = ActorRelativeToPlayer_ActorsA[buf];
    uint32_t count = ActorRelativeToPlayer_uiCount[buf];
    uint32_t i = 0;
    while (count != 0) {
        --count;
        if (i >= auiCount || !(r2 >= e->distSq)) break;
        bool ok = true;
        if (apFunc) {
            uint32_t tmp = e->id;
            ok = apFunc(&tmp);
        }
        if (ok) {
            if (e->id == *ahHandle) return true;
            ++i;
        }
        ++e;
    }
    return false;
}
}   // namespace ns_ActorRelativeToPlayer_Find

// @f4 0x140f123b0  game/ai/ProcessLists.cpp:1287
namespace ns_TestVisibility {
// src: PC_PDB_2019 0x140f123b0

// The node classes this visibility test walks are not part of the shared headers, so the part
// of them it needs is declared here.

class NiNode;

// The room-visibility service the test falls back to.
extern void* appMain;

// A global switch that turns the fade check off while the game is loading.
extern bool BSFadeNode_bFadeEnabled;

class Main
{
public:
    bool IsRoomVisible(NiNode* apNode);

    static Main* GetSingleton()
    {
        return (Main*)appMain;
    }
};

// A scene object: the virtual table, the parent link, the transforms and the flag word.
class NiAVObject
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();

    // The object this one belongs to, or null for the root of the scene.
    virtual NiAVObject* GetOwner();

    unsigned __int64 m_reserved[4];       // 0x08, the name and property block
    NiNode* m_pkParent;                   // 0x28
    unsigned char m_transform[0xd8];      // 0x30, the transforms and the world bound
    unsigned __int64 m_uFlags;            // 0x108
    unsigned char m_tail[0x90];           // 0x110, the render state of derived objects
    float m_fFadeAmount;                  // 0x1a0
};

// An object is visible when it is not switched off, when the object owning it is not fading in
// and when the owning object's fade has not finished; otherwise the room test decides.
bool TestVisibility(NiAVObject* apObject)
{
    if (apObject)
    {
        bool isSwitchedOn = ((apObject->m_uFlags >> 14) & 1) == 1;
        if (isSwitchedOn)
        {
            NiAVObject* pOwner = apObject->GetOwner();
            if (pOwner)
            {
                bool ownerIsFadingIn = ((pOwner->m_uFlags >> 15) & 1) == 1;
                if (!ownerIsFadingIn && BSFadeNode_bFadeEnabled && pOwner->m_fFadeAmount <= 0.0f)
                    return false;
            }
        }
        return Main::GetSingleton()->IsRoomVisible(apObject->m_pkParent);
    }
    return false;
}
}   // namespace ns_TestVisibility

// @f4 0x140f12420  game/ai/ProcessLists.cpp:1484
namespace ns_ProcessListJobs_Clear {
namespace ProcessListJobs { void Clear(bool abTF); }

extern uint64_t ProcessListJobs_ActorProcessDataA;
extern uint32_t ProcessListJobs_ActorProcessDataA_iSize;
extern uint64_t ProcessListJobs_MFJobDataA;
extern uint32_t ProcessListJobs_MFJobDataA_iSize;
extern uint64_t ProcessListJobs_RagdollVelUpdateDataA;
extern uint32_t ProcessListJobs_RagdollVelUpdateDataA_iSize;
void BSTArrayHeapAllocator_Deallocate(uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

inline uint32_t decref_38(int64_t * v2, int64_t * v5)
{
    uint32_t count = _InterlockedDecrement((long *)&*v2);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v5 + 8))(v5);
    }
    return count;
}

// src: PC_PDB_2019 0x140f12420
void ProcessListJobs::Clear(bool abTF)
{
    int64_t *v2;
    int64_t v4;
    int64_t *v5;
    int64_t *v6;
    uint64_t v7;

    if (ProcessListJobs_ActorProcessDataA != (uint64_t)((int64_t *)0x0)) {
        if (ProcessListJobs_ActorProcessDataA_iSize != 0) {
            v7 = (uint64_t)ProcessListJobs_ActorProcessDataA_iSize;
            v6 = (int64_t *)(ProcessListJobs_ActorProcessDataA);
            do {
                v4 = *v6;
                if (v4 != 0) {
                    DecRefCount((uint8_t *)(v4 + 0x20));
                }
                v6 = v6 + 2;
                v7 = v7 - 1;
            } while (v7 != 0);
        }
        if (abTF) {
            BSTArrayHeapAllocator_Deallocate((uint8_t *)&ProcessListJobs_ActorProcessDataA);
        }
        ProcessListJobs_ActorProcessDataA_iSize = 0;
    }
    if (ProcessListJobs_MFJobDataA != 0) {
        if (abTF) {
            BSTArrayHeapAllocator_Deallocate((uint8_t *)&ProcessListJobs_MFJobDataA);
        }
        ProcessListJobs_MFJobDataA_iSize = 0;
    }
    if (ProcessListJobs_RagdollVelUpdateDataA != (uint64_t)((int64_t *)0x0)) {
        if (ProcessListJobs_RagdollVelUpdateDataA_iSize != 0) {
            v7 = (uint64_t)ProcessListJobs_RagdollVelUpdateDataA_iSize;
            v6 = (int64_t *)(ProcessListJobs_RagdollVelUpdateDataA);
            do {
                v5 = (int64_t *)*v6;
                if (v5 != (int64_t *)0x0) {
                    v2 = v5 + 1;
                    decref_38(v2, v5);
                }
                v6 = v6 + 1;
                v7 = v7 - 1;
            } while (v7 != 0);
        }
        if (abTF) {
            BSTArrayHeapAllocator_Deallocate((uint8_t *)&ProcessListJobs_RagdollVelUpdateDataA);
        }
        ProcessListJobs_RagdollVelUpdateDataA_iSize = 0;
    }
    return;
}
}   // namespace ns_ProcessListJobs_Clear

// @f4 0x140f12530  game/ai/ProcessLists.cpp:1495
namespace ns_ProcessListJobs_ActorProcessJob {
struct ActorProcessData
{
    void* spActor;        // 0x00
    float fDelta;     // 0x08
    bool bRunMovement;         // 0x0c
};
extern ActorProcessData* ProcessListJobs_ActorProcessDataA;       // the job data, one entry per actor
void ProcessListJobs_ActorProcessData_Process(ActorProcessData* job);

// Job function: the argument is the index of the job data.
void ProcessListJobs_ActorProcessJob(void* apData)
{
    ProcessListJobs_ActorProcessData_Process(&ProcessListJobs_ActorProcessDataA[static_cast<unsigned int>(reinterpret_cast<uintptr_t>(apData))]);
}
}   // namespace ns_ProcessListJobs_ActorProcessJob

// @f4 0x140f12550  game/ai/ProcessLists.cpp:1505
namespace ns_ProcessListJobs_ActorSGUpdateJob {
class ProcessLists
{
public:
    static void UpdateActorAnimScenegraph(const NiPointer<Actor>& actor);
};
struct ActorUpdateJob
{
    NiPointer<Actor> actor;     // 0x00
    float timeStep;             // 0x08
    bool moves;                 // 0x0c
};
extern ActorUpdateJob* ProcessListJobs_ActorProcessDataA;       // the job data, one entry per actor

// Job function: the argument is the index of the job data.
void ProcessListJobs_ActorSGUpdateJob(void* apData)
{
    ProcessLists::UpdateActorAnimScenegraph(ProcessListJobs_ActorProcessDataA[static_cast<unsigned int>(reinterpret_cast<uintptr_t>(apData))].actor);
}
}   // namespace ns_ProcessListJobs_ActorSGUpdateJob

// @f4 0x140f12570  game/ai/ProcessLists.cpp:1515
namespace ns_ProcessListJobs_MuzzleFlashJob {
class MuzzleFlash;
namespace ProcessListJobs {
class MFJobData
{
public:
    void Process();

    MuzzleFlash* muzzleFlash;   // 0x00
    float timeStep;             // 0x08
    bool visible;               // 0x0c
};
}
extern ProcessListJobs::MFJobData* ProcessListJobs_MFJobDataA;       // the job data, one entry per muzzle flash

// Job function of ProcessListJobs::AddMuzzleFlashJob: the argument is the index of the job data.
void ProcessListJobs_MuzzleFlashJob(void* apData)
{
    ProcessListJobs_MFJobDataA[static_cast<unsigned int>(reinterpret_cast<uintptr_t>(apData))].Process();
}
}   // namespace ns_ProcessListJobs_MuzzleFlashJob

// @f4 0x140f12590  game/ai/ProcessLists.cpp:1525
namespace ns_ProcessListJobs_RagdollVelocityUpdateJob {
uint64_t hknpBSWorld_DeferPhysicsCommands(uint8_t);
uint64_t bhkUtilFunctions_UpdateBodyVelocities(uint64_t, uint32_t);

extern uint64_t ProcessListJobs_RagdollVelUpdateDataA;

uint64_t ProcessListJobs_RagdollVelocityUpdateJob(uint64_t apData)
{
    hknpBSWorld_DeferPhysicsCommands(1);
    const uint64_t value161 = ProcessListJobs_RagdollVelUpdateDataA;
    const uint64_t value251 = *reinterpret_cast<const uint64_t*>(value161 + (static_cast<uint64_t>(static_cast<uint32_t>(apData)) * 8));
    bhkUtilFunctions_UpdateBodyVelocities(value251, 0);
    return hknpBSWorld_DeferPhysicsCommands(static_cast<uint8_t>(0));
}
}   // namespace ns_ProcessListJobs_RagdollVelocityUpdateJob

// @f4 0x140f12780  game/ai/ProcessLists.cpp:1594
namespace ns_ProcessLists_lambda_50f535b0_operator_call {
// Vtable of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>.  // src: PDB 1.10.155
extern "C" const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
// Vtable of BSTArrayBase::IAllocatorFunctor.  // src: PDB 1.10.155
extern "C" const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];


// BSHandleRefObject embedded at TESObjectREFR+0x20.  // src: CommonLibF4
struct BSHandleRefObject
{
    void* vftable;
    long m_uiRefCount; // +8
};

struct TESObjectREFRWithRef
{
    char pad[0x20];
    BSHandleRefObject refObject;
};

// ProcessListJobs::ActorProcessData  // src: PDB 1.10.155
struct ActorProcessData
{
    TESObjectREFR* spActor;         // +0
    float fDelta;                   // +8
    unsigned char bRunMovement;     // +0xc
};

// BSTArray<ProcessListJobs::ActorProcessData,BSTArrayHeapAllocator>  // src: PDB 1.10.155
extern "C" ActorProcessData* ProcessListJobs_ActorProcessDataA; // pBuffer
extern "C" unsigned ProcessListJobs_ActorProcessDataA_iAllocSize;          // iAllocSize
extern "C" BSTArrayBase ProcessListJobs_ActorProcessDataA_iSize;      // BSTArrayBase subobject

// Allocator callback value passed to BSTArrayBase::AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctorStorage
{
    const void* vftable;
    ActorProcessData** owner;
};

extern "C" VATS* BSTSingletonSDMBase_pinstanceS_VATS;         // src: PDB 1.10.155
extern "C" float appTimer_fDelta;         // appTimer.fDelta, src: PDB 1.10.155

struct JobListSlot
{
    void* m_pObject;
};

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
extern "C" unsigned int BSTArrayBase_AddUninitialized(void* base, void* functor, unsigned int allocSize, unsigned int elemSize);
// ProcessListJobs::ActorProcessJob / ActorSGUpdateJob  // src: PDB 1.10.155
extern "C" void ProcessListJobs_ActorProcessJob();
extern "C" void ProcessListJobs_ActorSGUpdateJob();
// VATS::GetUpdateMult  // src: PDB 1.10.155
extern "C" float VATS_GetUpdateMult(VATS* vats, const TESObjectREFR* refr);
// BSJobs::JobList::AddJob  // src: PDB 1.10.155
extern "C" void BSJobs_JobList_AddJob(void* jobList, void* job, uint64_t index, void* arg);

// <lambda>::operator()  // src: PDB 1.10.155
void ProcessLists_lambda_50f535b0_operator_call(JobListSlot* arActor, const TESObjectREFR** a2)
{
    AllocatorFunctorStorage functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.owner = &ProcessListJobs_ActorProcessDataA;

    unsigned int index = BSTArrayBase_AddUninitialized(&ProcessListJobs_ActorProcessDataA_iSize, &functor, ProcessListJobs_ActorProcessDataA_iAllocSize, 0x10u);

    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if (index != 0xFFFFFFFFu)
    {
        ActorProcessData* fresh = &ProcessListJobs_ActorProcessDataA[index];
        if (fresh != nullptr)
        {
            fresh->spActor = nullptr;
            fresh->fDelta = 0.0f;
            fresh->bRunMovement = 0;
        }
    }

    ActorProcessData* data = &ProcessListJobs_ActorProcessDataA[index];
    TESObjectREFR* newActor = (TESObjectREFR*)*a2;
    TESObjectREFR* oldActor = data->spActor;

    if (oldActor != newActor)
    {
        if (newActor != nullptr)
            _InterlockedIncrement(&(newActor)->m_uiRefCount);
        data->spActor = newActor;

        if (oldActor != nullptr)
        {
            BSHandleRefObject* ref = &((TESObjectREFRWithRef*)oldActor)->refObject;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            {
                typedef void (*ReleaseFn)(BSHandleRefObject*);
                ((ReleaseFn)((void**)ref->vftable)[1])(ref);
            }
        }
    }

    float scale = appTimer_fDelta;
    float result = scale * VATS_GetUpdateMult(BSTSingletonSDMBase_pinstanceS_VATS, *a2);
    data->fDelta = result;

    Actor* actor = (Actor*)arActor[0].m_pObject;
    data->bRunMovement = *(unsigned char*)((char*)actor + 0x215);

    BSJobs_JobList_AddJob(arActor[1].m_pObject, (void*)&ProcessListJobs_ActorProcessJob, index, nullptr);
    BSJobs_JobList_AddJob(arActor[2].m_pObject, (void*)&ProcessListJobs_ActorSGUpdateJob, index, nullptr);
}
}   // namespace ns_ProcessLists_lambda_50f535b0_operator_call

// @f4 0x140f128f0  game/ai/ProcessLists.cpp:1612
namespace ns_ProcessLists_lambda_8375d86d_operator_call {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement((long*)&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement((long*)&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct TESObjectCELL {
    uint8_t unk00[0x44];
    uint8_t cellState;
};

struct ProcessData {
    uint8_t unk00[0x28];
    void* target;
};

class TESFileArray;
class TESForm {
public:
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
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
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    TESFileArray* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool IsDeleted() const { return (flags >> 5) & 1; }
    bool IsDisabled() const { return (flags >> 11) & 1; }
};

class TESObjectREFR : public TESForm {
public:
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual ProcessData* GetProcessData();

    BSHandleRefObject handleRefObject;
    uint8_t unk30[0xb8 - 0x30];
    TESObjectCELL* parentCell;
};

class Actor : public TESObjectREFR {
public:
    uint8_t unkC0[0x300 - 0xc0];
    void* currentProcess;
};

struct SmartPtr {
    TESObjectREFR* ptr;
};

template <class T> struct NiPointer {
    T* ptr;
};

struct ActorCollector {
    void Collect(Actor* actor);

    void* handleList;
    void* actors;
};

struct FlagSetter {
    bool* result;
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

__declspec(noalias) bool ResolveHandle(const uint32_t* handle, SmartPtr& result);
bool Actor_ShouldAIProcessActor(Actor* actor);
bool TESObjectREFR_GetEditorDead(Actor* actor);
int Actor_GetProcessLevel(Actor* actor);
bool Actor_IsOnMount(Actor* actor);
const uint32_t* AIProcess_GetFollowTarget(void* process, uint32_t* handle);
const uint32_t* Actor_GetActorHandle(Actor* actor, uint32_t* handle);
void BSTObjectArena_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_Main(void* list, const uint32_t* handle);
void ProcessLists_lambda_50f535b0_operator_call(void* array, const NiPointer<Actor>& actor);
bool Actor_IsBeingRidden(Actor* actor);
void TESObjectREFR_ForEachInteraction_lambda_4ce17ca0(Actor* actor, void* list);
bool AIProcess_QUpdateEditorDeadActorModel(void* process);
bool AIProcess_QEditorDeadActorActive(void* process);
void* AIProcess_GetClothExtraDataCache(void* process, Actor* actor);
void BSTArray_BSClothExtraData_BSTArrayHeapAllocator_ForEach_lambda_6a25d20a(void* group, FlagSetter* setter);

__forceinline void ActorCollector::Collect(Actor* actor)
{
    if (!TESObjectREFR_GetEditorDead(actor)) {
        bool handled = false;
        if (Actor_GetProcessLevel(actor) == 0) {
            if (Actor_IsOnMount(actor)) {
                return;
            }
            if (actor->currentProcess) {
                uint32_t handle;
                const uint32_t* processHandle = AIProcess_GetFollowTarget(actor->currentProcess, &handle);
                SmartPtr ref;
                ref.ptr = 0;
                ResolveHandle(processHandle, ref);
                TESObjectREFR* refr = ref.ptr;
                if (refr) {
                    Actor* other = refr->formType == 0x41 ? static_cast<Actor*>(refr) : 0;
                    if (other && Actor_GetProcessLevel(other) == 0) {
                        handled = true;
                        uint32_t actorHandle;
                        BSTObjectArena_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_Main(this->handleList, Actor_GetActorHandle(actor, &actorHandle));
                    }
                    refr->handleRefObject.DecRef();
                }
            }
            if (handled) {
                return;
            }
        }
        NiPointer<Actor> pointer;
        pointer.ptr = actor;
        actor->handleRefObject.IncRef();
        ProcessLists_lambda_50f535b0_operator_call(this->actors, pointer);
        actor->handleRefObject.DecRef();
        if (Actor_IsBeingRidden(actor)) {
            TESObjectREFR_ForEachInteraction_lambda_4ce17ca0(actor, this->handleList);
        }
    } else {
        if (actor->currentProcess) {
            bool add;
            if (AIProcess_QUpdateEditorDeadActorModel(actor->currentProcess) || AIProcess_QEditorDeadActorActive(actor->currentProcess)) {
                add = true;
            } else {
                add = false;
                void* group = AIProcess_GetClothExtraDataCache(actor->currentProcess, actor);
                if (group) {
                    FlagSetter setter;
                    setter.result = &add;
                    BSTArray_BSClothExtraData_BSTArrayHeapAllocator_ForEach_lambda_6a25d20a(group, &setter);
                }
                if (!add) {
                    return;
                }
            }
            NiPointer<Actor> pointer;
            pointer.ptr = actor;
            actor->handleRefObject.IncRef();
            ProcessLists_lambda_50f535b0_operator_call(this->actors, pointer);
            actor->handleRefObject.DecRef();
        }
    }
}

uint32_t ProcessLists_lambda_8375d86d_operator_call(ActorCollector* collector, TESForm* form)
{
    Actor* actor = form->formType == 0x41 ? static_cast<Actor*>(form) : 0;
    if (actor->parentCell && actor->parentCell->cellState == 8 && !actor->IsDeleted() &&
        !actor->IsDisabled() && actor != TESObjectREFR_pPlayerRefr && Actor_ShouldAIProcessActor(actor) &&
        actor->GetProcessData() && actor->GetProcessData()->target) {
        collector->Collect(actor);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ProcessLists_lambda_8375d86d_operator_call

// @f4 0x140f12be0  game/ai/ProcessLists.cpp:1684
namespace ns_ProcessLists_lambda_6a25d20a_operator_call {
uint64_t BSClothExtraData_HasWorld(uint64_t);

bool ProcessLists_lambda_6a25d20a_operator_call(uint64_t self, uint64_t apClothExtra)
{
    if (!(apClothExtra == 0)) {
        const uint64_t callResult171 = BSClothExtraData_HasWorld(apClothExtra);
        if (!(static_cast<uint8_t>(callResult171) == 0)) {
            const uint64_t value261 = *reinterpret_cast<const uint64_t*>(self);
            *reinterpret_cast<uint8_t*>(value261) = 1;
        }
    }
    const uint64_t value321 = *reinterpret_cast<const uint64_t*>(self);
    const uint8_t value371 = *reinterpret_cast<const uint8_t*>(value321);
    return value371 == static_cast<uint8_t>(0);
}
}   // namespace ns_ProcessLists_lambda_6a25d20a_operator_call

// @f4 0x140f12ee0  game/ai/ProcessLists.cpp:1758
namespace ns_ProcessLists_lambda_bd804c1c_operator_call {


struct bhkNPCollisionObject;

// bhkNPCollisionObject::GetCollisionFilterInfo / bhkNPCollisionObject::GetAabb
// src: PDB 1.10.155
CFilter* bhkNPCollisionObject_GetCollisionFilterInfo(bhkNPCollisionObject* apCollisionObject, CFilter* apFilter);
void bhkNPCollisionObject_GetAabb(bhkNPCollisionObject* apCollisionObject, hkAabb* apAabb);

// Visitor that merges the bounds of a collision object into an accumulated box.
// src: PDB 1.10.155
struct NPBoundsUnionVisitor
{
    hkAabb* m_pBounds;

    int operator()(bhkNPCollisionObject* apCollisionObject) const;
};

int NPBoundsUnionVisitor::operator()(bhkNPCollisionObject* apCollisionObject) const
{
    CFilter filter;
    if ((bhkNPCollisionObject_GetCollisionFilterInfo(apCollisionObject, &filter)->uiFilter & 0x7F) != 0x1E)
    {
        hkAabb bodyAabb;
        bhkNPCollisionObject_GetAabb(apCollisionObject, &bodyAabb);
        hkAabb* bounds = m_pBounds;
        bounds->m_min.m_quad = _mm_min_ps(bounds->m_min.m_quad, bodyAabb.m_min.m_quad);
        bounds->m_max.m_quad = _mm_max_ps(bounds->m_max.m_quad, bodyAabb.m_max.m_quad);
    }
    return 0;
}
}   // namespace ns_ProcessLists_lambda_bd804c1c_operator_call

// @f4 0x140f12f70  game/ai/ProcessLists.cpp:1883
namespace ns_ProcessLists_lambda_918b3694_operator_call {
// src: PC_PDB_2019 0x140f12f70

namespace {

class TESObjectREFR;
class TESObjectCELL;
class AIProcess;
class NiAVObject;
class Actor;

struct NiPoint3
{
	NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	NiPoint3() : x(0), y(0), z(0) {}
	float x;
	float y;
	float z;

	float& operator[](int aiIndex)
	{
		return (&x)[aiIndex];
	}

	const float& operator[](int aiIndex) const
	{
		return (&x)[aiIndex];
	}
};

// src: PDB 1.10.155
struct __declspec(align(16)) NiPoint3A : NiPoint3
{
	NiPoint3A(float ax, float ay, float az) : NiPoint3(ax, ay, az) {}
	NiPoint3A() : NiPoint3() {}
	NiPoint3A(const NiPoint3& arOther) : NiPoint3(arOther) {}
	float SqrLength() const  // src: PDB 1.10.155 (0x140026950)
	{
		__m128 kLanes = _mm_mul_ps(*reinterpret_cast<const __m128*>(this),
			*reinterpret_cast<const __m128*>(this));
		__m128 kSwapped = _mm_shuffle_ps(kLanes, kLanes, _MM_SHUFFLE(2, 1, 2, 1));
		kLanes = _mm_add_ss(kLanes, kSwapped);
		kSwapped = _mm_shuffle_ps(kSwapped, kSwapped, _MM_SHUFFLE(1, 1, 1, 1));
		return _mm_cvtss_f32(_mm_add_ss(kLanes, kSwapped));
	}
};

class NiAVObject
{
public:
	unsigned char gap_000[0x28];
	NiAVObject* m_pkParent;
};

struct TESObjectREFR_vtbl
{
	void* gap_000[0x8c];
	NiAVObject* (__fastcall* Get3D)(TESObjectREFR* apThis);
};

class BSScrapArrayAllocator
{
public:
	void* scrapHeap;
	void* data;
	uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class TESObjectCELL
{
public:
	unsigned char gap_000[0x44];
	unsigned char cCellState;
};

class TESObjectREFR
{
public:
	TESObjectREFR_vtbl* vftable;
	const void* pSourceFileArray;
	unsigned int iFormFlags;
	unsigned int iFormID;
	unsigned short sInGameFormFlags;
	unsigned char cFormType;
	unsigned char gap_01b[0xb8 - 0x1b];
	TESObjectCELL* pParentCell;
	unsigned char gap_0c0[0xd0 - 0xc0];
	NiPoint3 Location;

	bool GetEditorDead() const;  // src: PDB 1.10.155

	bool IsDeleted() const  // src: reasoned
	{
		return ((iFormFlags >> 5) & 1) != 0;
	}

	bool IsDisabled() const  // src: reasoned
	{
		return ((iFormFlags >> 11) & 1) != 0;
	}
};

class Actor : public TESObjectREFR
{
public:
	unsigned char gap_0e0[0x300 - 0xe0];
	AIProcess* pCurrentProcess;
};

class BSClothExtraData
{
};

class AIProcess
{
public:
	const BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>*
		GetClothExtraDataCache(const Actor& arActor) const;  // src: PDB 1.10.155
};

struct ActorDistance
{
	Actor* pActor;
	float fDistanceSq;
};

struct ActorRangeContext
{
	const NiPoint3* pPoint;
	BSTArray<ActorDistance, BSScrapArrayAllocator>* pList;
};

struct ScrapAllocatorFunctor
{
	const void** vtable;
	BSScrapArrayAllocator* allocator;
};

extern "C" const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
}

extern "C" bool TESObjectREFR_GetEditorDead(void* apObject);
extern "C" const BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>* AIProcess_GetClothExtraDataCache(void* apProcess, void* apActor);
extern "C" uint32_t BSTArrayBase_AddUninitialized(void* apBase, void* apFunctor, uint32_t auiCapacity, uint32_t auiElementSize);

int ProcessLists_lambda_918b3694_operator_call(ActorRangeContext* apContext, TESObjectREFR* arRef)
{
	Actor* pActor = nullptr;
	if (arRef->cFormType == 0x41)
		pActor = static_cast<Actor*>(arRef);

	TESObjectCELL* pParentCell = pActor->pParentCell;
	if (TESObjectREFR_GetEditorDead(pActor) && pParentCell != nullptr && pParentCell->cCellState == 8)
	{
		if (!pActor->IsDeleted() && !pActor->IsDisabled())
		{
			if (pActor->vftable->Get3D(pActor) != nullptr
				&& pActor->vftable->Get3D(pActor)->m_pkParent != nullptr)
			{
				AIProcess* pProcess = pActor->pCurrentProcess;
				if (pProcess != nullptr)
				{
					const BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>* pCache =
						AIProcess_GetClothExtraDataCache(pProcess, pActor);
					if (pCache != nullptr && pCache->size > 0)
					{
						BSTArray<ActorDistance, BSScrapArrayAllocator>* pList = apContext->pList;
						const uint32_t uiCapacity = pList->capacity;
						struct F2 { float x, y; } f;
						f.x = apContext->pPoint->x - pActor->Location.x;
						f.y = apContext->pPoint->y - pActor->Location.y;
						NiPoint3A delta;
						delta.x = f.x;
						delta.z = apContext->pPoint->z - pActor->Location.z;
						delta.y = f.y;
						float fDistanceSq = delta.SqrLength();

						ScrapAllocatorFunctor functor;
						functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
						functor.allocator = pList;
						uint32_t index = BSTArrayBase_AddUninitialized(reinterpret_cast<char*>(pList) + 0x18, &functor, uiCapacity, sizeof(ActorDistance));
						ActorDistance* pSlot = static_cast<ActorDistance*>(pList->data) + index;
						if (pSlot != nullptr)
						{
							pSlot->fDistanceSq = fDistanceSq;
							pSlot->pActor = pActor;
						}
					}
				}
			}
		}
	}

	return BSContainer::Continue;
}
}   // namespace ns_ProcessLists_lambda_918b3694_operator_call

// @f4 0x140f13b80  game/ai/ProcessLists.cpp:3611
namespace ns_ProcessLists_lambda_2cd66446_operator_call {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    __forceinline void DecRefHandle() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

struct TESObjectREFR {
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[5];
    BSHandleRefObject handleRef;
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t& handle, TESObjectREFR*& out);
int32_t Actor_InitializeChairBedQuickPosition(TESObjectREFR* ref);

struct AliveCheckFunctor {
    uint32_t ProcessLists_lambda_2cd66446_operator_call(const uint32_t& handle, uint8_t* alive);
};

// Reports whether the referenced actor is not dead (state 2).
uint32_t AliveCheckFunctor::ProcessLists_lambda_2cd66446_operator_call(const uint32_t& ahActor, uint8_t* alive) {
    uint32_t value = 0;
    TESObjectREFR* out = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ahActor, out);
    TESObjectREFR* ref = out;
    if (!ref || Actor_InitializeChairBedQuickPosition(ref) != 2) {
        value = 1;
    }
    *alive = static_cast<uint8_t>(value);
    if (ref) {
        ref->handleRef.DecRefHandle();
    }
    return BSContainer::Continue;
}
}   // namespace ns_ProcessLists_lambda_2cd66446_operator_call

// @f4 0x140f13c40  game/ai/ProcessLists.cpp:3627
struct StateObject
{
    virtual void unk00();
    virtual int unk08();
};

int32_t ProcessLists_lambda_060480bd_operator_call(void* context, StateObject** holder, uint8_t* result)
{
    StateObject* state = *holder;
    if (state != 0)
    {
        if (state->unk08() == 1)
        {
            *result = 0;
            return 1;
        }
    }
    *result = 1;
    return 1;
}

// @f4 0x140f13c80  game/ai/ProcessLists.cpp:3630
struct VirtualObject {
  virtual void U00();
  virtual int Type();
};

int32_t ProcessLists_lambda_060480bd_helper_func_cdecl(void *object, uint8_t *output) {
  VirtualObject *nested = *static_cast<VirtualObject **>(object);
  if (nested && nested->Type() == 1) {
    *output = 0;
    return 1;
  }
  *output = 1;
  return 1;
}

// @f4 0x140f13ce0  game/ai/ProcessLists.cpp:4543
namespace ns_ProcessLists_lambda_298eee52_operator_call {
// src: PC_PDB_2019 0x140f13ce0 (declaration types; members are read and written at byte offsets)

void DeferredDeleter_Add_BSTempEffect(uint8_t*);

uint32_t ProcessLists_lambda_298eee52_operator_call(uint64_t self, uint8_t* peffect, uint64_t abRemove)
{
    uint64_t h20;
    uint64_t v0;
    uint8_t* v1;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t interlockedDecrement;
    t0 = *(uint64_t*)(peffect);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x178))(t0);
    if (((uint32_t)r2 == 4)) {
        t3 = *(uint64_t*)(peffect);
        if ((t3 != (uint64_t)0)) {
            if ((*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x98) == *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self)))) {
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30) != (uint64_t)0)) {
                    ((void (*)(uint64_t, uint8_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30)) + 0x168))(*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30), (uint8_t)0x1);
                }
                *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x18) = (uint64_t)0;
                h20 = t3;
                _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
                DeferredDeleter_Add_BSTempEffect((uint8_t*)&h20);
                t4 = h20;
                if ((t4 != (uint64_t)0)) {
                    interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
                    if ((interlockedDecrement == 0)) {
                        ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))();
                    }
                }
                *(uint8_t*)((uint8_t*)(uint8_t*)abRemove) = (uint8_t)0x1;
            }
            v0 = t3;
        } else {
            v0 = (uint64_t)0;
        }
        v1 = (uint8_t*)v0;
    } else {
        v1 = peffect;
    }
    return BSContainer::Continue;
}
}   // namespace ns_ProcessLists_lambda_298eee52_operator_call

// @f4 0x140f13da0  game/ai/ProcessLists.cpp:4682
namespace ns_ProcessLists_lambda_3d53259c_operator_call {
typedef uint64_t (*MemberCallback_16)(uint64_t);
typedef uint64_t (*MemberCallback_2d)(uint64_t);
uint64_t BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_Add_NiAVObject(uint64_t, uint64_t);

uint32_t ProcessLists_lambda_3d53259c_operator_call(uint64_t self, uint64_t aspTempEffect)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(aspTempEffect);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(value131);
    const uint64_t callResult221 = (*reinterpret_cast<const MemberCallback_16*>(value191 + 0x178))(value131);
    if (!(static_cast<uint32_t>(callResult221) != 5)) {
        const uint64_t value331 = *reinterpret_cast<const uint64_t*>(aspTempEffect);
        const uint8_t value361 = *reinterpret_cast<const uint8_t*>(value331 + 0x42);
        if (!(value361 == 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value331);
            const uint64_t callResult451 = (*reinterpret_cast<const MemberCallback_2d*>(value421 + 0x160))(value331);
            if (!(callResult451 == 0)) {
                const uint64_t value561 = *reinterpret_cast<const uint64_t*>(self);
                BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_Add_NiAVObject(value561, callResult451);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ProcessLists_lambda_3d53259c_operator_call

// @f4 0x140f13f20  game/ai/ProcessLists.cpp:5715
namespace ns_CheckCanComment {
// Reference-counted part embedded in a game object; the last release destroys it through slot 1.
struct NiRefObject
{
    virtual void Slot00();
    virtual void Destroy();
    uint32_t m_uiRefCount;
};

struct ActorState
{
    virtual void Slot00();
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
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn();
    virtual void SetWeaponState();
    virtual void DoSetSitSleepState();
    virtual int GetKind();
};

struct Actor
{
    virtual void Slot00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot05();
    virtual void Slot06();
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
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot32();
    virtual void Slot33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Slot4C();
    virtual void Slot4D();
    virtual bool CheckA();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Slot70();
    virtual void Slot71();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Slot8B();
    virtual void Slot8C();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void SlotA1();
    virtual void SlotA2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void SlotB3();
    virtual void SlotB4();
    virtual void SlotB5();
    virtual void SlotB6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool CheckB(uint32_t flags);
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual bool CheckC();
    // offset 0x08 .. 0x20
    uint64_t SourceFiles;
    uint64_t unk010;
    uint64_t unk018;
    NiRefObject part;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t pParentCell;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t data_pObjectReference;
    uint64_t unk0E8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    ActorState kind;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint32_t m_uFlags;
    uint32_t fUpdateTargetTimer;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    const uint8_t* const* pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController;
    uint64_t pInitialPackage;
    uint64_t pCombatController;
    uint64_t pVendorFaction;
    uint64_t AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t AVStorage_AVLock;
    uint64_t pExclusiveBranch;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t AddedSpellsA_ExtendedBuffer_Core_Buffer;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t pCastPowerItems;
    uint64_t pSelectedPower;
    uint64_t pRace;
    uint64_t pPerks;
    uint64_t spBiped;
    uint64_t unk430;
    uint32_t PerkArrayLock_uiLock;
    uint32_t uiFlags;
};

bool HasOptionalByteAt10Offset570(const uint8_t* const* bytes);
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* source, Actor** out);
bool Actor_GetCommandState(Actor* object);
int Actor_RequestDetectionLevel(Actor* object, void* key, uint32_t index);
bool Actor_ShouldSkipFallOutBehavior(Actor* object, uint32_t index);
extern void* pPlayer_2;

bool CheckCanComment(void* ahHandle)
{
    Actor* spact = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ahHandle, &spact);
    Actor* object = spact;
    bool result;
    if (object && object->pCurrentProcess && !object->CheckB(0) && !object->CheckC() && !Actor_GetCommandState(object)
        && object->kind.GetKind() != 7 && Actor_RequestDetectionLevel(object, pPlayer_2, DETECTION_PRIORITY_NORMAL) > 0
        && !(bool)((object->m_uFlags >> 26) & 1) && !object->CheckA() && !HasOptionalByteAt10Offset570(object->pCurrentProcess)
        && !Actor_ShouldSkipFallOutBehavior(object, FALLOUT_BEHAVIORS_REACTION_TO_PLAYER_ACTIONS) && (bool)((object->uiFlags >> 13) & 1))
        result = true;
    else
        result = false;
    if (object)
    {
        NiRefObject* part = &object->part;
        if (((uint32_t)_InterlockedExchangeAdd((long*)&part->m_uiRefCount, -1) - 1 & 0x3ff) == 0)
            part->Destroy();
    }
    return result;
}
}   // namespace ns_CheckCanComment

// @f4 0x140f14060  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ProcessLists_lambda_3a66876b_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool ProcessLists_lambda_3a66876b_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_ProcessLists_lambda_3a66876b_operator_call

// @f4 0x140f140e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ProcessLists_lambda_ec284cac_operator_call {
struct TargetObject;
// Registry of objects by id (contents opaque here).
struct ObjectRegistry
{
    uint8_t data[8];
};

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(ObjectRegistry* registry, TargetObject* object, uint32_t id);

// Global manager that owns the registry.
struct RegistryManager
{
    uint8_t pad000[0x200];
    ObjectRegistry registry;  // 0x200
};

extern RegistryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

// Visitor that passes each visited object to the registry with a fixed id.
struct RegisterVisitor
{
    uint32_t id;

    bool ProcessLists_lambda_ec284cac_operator_call(TargetObject** object);
};

// Hands the object (if any) to the registry and keeps visiting.
bool RegisterVisitor::ProcessLists_lambda_ec284cac_operator_call(TargetObject** aHandle)
{
    if (*aHandle)
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->registry, *aHandle, id);
    return false;
}
}   // namespace ns_ProcessLists_lambda_ec284cac_operator_call

// @f4 0x140f14170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ProcessLists_lambda_d45bae11_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ProcessLists_lambda_d45bae11_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ProcessLists_lambda_d45bae11_operator_call

// @f4 0x140f14190  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ProcessLists_lambda_d45bae11_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool ProcessLists_lambda_d45bae11_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ProcessLists_lambda_d45bae11_helper_func_cdecl

// @f4 0x140f141e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ProcessLists_lambda_b59614ef_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ProcessLists_lambda_b59614ef_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ProcessLists_lambda_b59614ef_operator_call

// @f4 0x140f14230  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ProcessLists_lambda_b59614ef_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ProcessLists_lambda_b59614ef_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ProcessLists_lambda_b59614ef_helper_func_cdecl

// @f4 0x140f14310  game/ai/AIProcess.h:1441
namespace ns_ProcessLists_lambda_68461e95_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int ProcessLists_lambda_68461e95_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_ProcessLists_lambda_68461e95_operator_call

// @f4 0x140f14350  game/ai/AIProcess.h:1453
namespace ns_ProcessLists_lambda_17872bff_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int ProcessLists_lambda_17872bff_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_ProcessLists_lambda_17872bff_operator_call

// @f4 0x140f144a0  game/ai/ProcessLists.cpp:328
namespace ns_ProcessLists_lambda_d8d3e44b_operator_call {
// src: reasoned name (unlink/release helper of the referral handle family).

extern "C" int DeferredDeleter_Add_BSTempEffect(void** slot);

struct BSTempEffect
{
    virtual void Slot000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot018();
    virtual void Slot020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual void Get3D();
    virtual void GetManagerHandlesSaveLoad();
    virtual bool Release();  // 0x170

    uint8_t m_auPad08[0x10];  // 0x08
    void* pCell;         // 0x18
};

struct OwnerId
{
    void* m_pId;  // 0x00
};

struct ReferralContext
{
    OwnerId* m_pOwnerId;  // 0x00
};

int ProcessLists_lambda_d8d3e44b_operator_call(ReferralContext* context, BSTempEffect** peffect, bool* abRemove)
{
    bool result = true;
    BSTempEffect* handle = *peffect;
    if (handle)
    {
        if (handle->pCell == context->m_pOwnerId->m_pId)
        {
            handle->pCell = 0;
            result = handle->Release();
        }
        else
        {
            result = false;
        }
    }
    *abRemove = result;
    if (result && *peffect)
        DeferredDeleter_Add_BSTempEffect((void**)peffect);
    return BSContainer::Continue;
}
}   // namespace ns_ProcessLists_lambda_d8d3e44b_operator_call

// @f4 0x140f14520  game/ai/ProcessLists.cpp:328
namespace ns_ProcessLists_lambda_c12dc436_operator_call {
uint64_t UpdateAndRemoveFunctor_operator_call(uint64_t, uint64_t);
uint64_t DeferredDeleter_Add_BSTempEffect(uint64_t);

uint32_t ProcessLists_lambda_c12dc436_operator_call(uint64_t self, uint64_t peffect, uint64_t abRemove)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(peffect);
    const uint64_t callResult1 = UpdateAndRemoveFunctor_operator_call(value1, value2);
    *reinterpret_cast<uint8_t*>(abRemove) = static_cast<uint8_t>(callResult1);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(peffect);
    if (value5 == 0) {
        return BSContainer::Continue;
    }
    DeferredDeleter_Add_BSTempEffect(peffect);
    return BSContainer::Continue;
}
}   // namespace ns_ProcessLists_lambda_c12dc436_operator_call

// @f4 0x140f14590  game/ai/AIProcess.h:1441
namespace ns_ProcessLists_lambda_cd5992cc_operator_call {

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

uint32_t ProcessLists_lambda_cd5992cc_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_ProcessLists_lambda_cd5992cc_operator_call

// @f4 0x140f145d0  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_ProcessListJobs {
struct Entry {
    __forceinline Entry(void* form, float weight, bool flag) : weight(weight), form(form), flag(flag) {}

    void* form;
    float weight;
    bool flag;
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_ProcessListJobs(void* form, float weight, bool flag);
};

// Appends an entry.
uint32_t EntryArray::BSTArray_Add_ProcessListJobs(void* aP0, float aP1, bool aP2) {
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, cap, sizeof(Entry));
    if (index != 0xffffffff) {
        new (&static_cast<Entry*>(data)[index]) Entry(aP0, aP1, aP2);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ProcessListJobs

// @f4 0x140f14650  bscore/BSTArray.inl:629
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_Add_NiPointer_Actor {
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void* storage;
    uint32_t capacity;
};

struct ReferenceCount;
struct ReferenceMethods
{
    void (*Destroy)(ReferenceCount*);
    void (*DeleteThis)(ReferenceCount*);
};

struct ReferenceCount
{
    ReferenceMethods* methods;
    long packedCount;

    void Release()
    {
        if (!(_InterlockedDecrement(&packedCount) & 0x3ff))
            methods->DeleteThis(this);
    }
};

struct PreviewObject
{
    uint8_t objectState[0x20];
    ReferenceCount references;
};

struct PreviewPointer
{
    PreviewObject* object;

    explicit PreviewPointer(PreviewObject* target) : object(target) {}
    PreviewPointer(const PreviewPointer& source) : object(source.object) {}

    void AddReference()
    {
        if (object)
            _InterlockedIncrement(&object->references.packedCount);
    }

    void Release()
    {
        if (object)
            object->references.Release();
    }
};

struct PreviewArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase count;
};

uint32_t BSTArray_Actor_BSScrapArrayAllocator_Add_NiPointer_Actor(PreviewArray* array, PreviewPointer* aP0)
{
    const uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    const uint32_t index = array->count.AddUninitialized(allocator, capacity, sizeof(PreviewPointer));
    if (index != uint32_t(-1))
    {
        PreviewObject* object = aP0->object;
        PreviewPointer value(object);
        value.AddReference();
        PreviewPointer* entries = static_cast<PreviewPointer*>(array->allocator.storage);
        new (entries + index) PreviewPointer(object);
        if (object)
            object->references.Release();
    }
    aP0->Release();
    return index;
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_Add_NiPointer_Actor

// @f4 0x140f14710  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_NiPointer_TESObjectREFR {
struct ScrapHeap;


// Handle-counted part of a tracked object: reference count in the low ten bits of a flags word.
class NiRefObject
{
public:
    virtual ~NiRefObject();    // vtable slot 0
    virtual void DeleteThis();     // vtable slot 1

    volatile long refCountAndFlags;    // +0x08

    void IncRef() { _InterlockedIncrement(&refCountAndFlags); }
    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCountAndFlags, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// Tracked object: the counted part sits behind 0x20 bytes of object data.
class TrackedObject
{
public:
    void* unknown00;             // +0x00
    void* unknown08;             // +0x08
    void* unknown10;             // +0x10
    void* unknown18;             // +0x18
    NiRefObject counted;     // +0x20
};

// BSTArray<TrackedObject*, BSScrapArrayAllocator>: allocator at +0, element count at +0x18.
class TrackedArray : BSScrapArrayAllocator
{
public:
    BSTArrayBase base;    // +0x18

    uint32_t BSTArray_Add_NiPointer_TESObjectREFR(TrackedObject** value);
};

// Stores the counted pointer in a new element and hands its reference over to the array.
uint32_t TrackedArray::BSTArray_Add_NiPointer_TESObjectREFR(TrackedObject** aP0)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(TrackedObject*));
    if (index != (uint32_t)-1) {
        TrackedObject* object = *aP0;
        if (object)
            object->counted.IncRef();
        TrackedObject** slot = reinterpret_cast<TrackedObject**>(data) + index;
        if (slot != nullptr) {
            *slot = object;
            if (object)
                object->counted.IncRef();
        }
        if (object)
            object->counted.DecRef();
    }
    if (*aP0)
        (*aP0)->counted.DecRef();
    return index;
}
}   // namespace ns_BSTArray_Add_NiPointer_TESObjectREFR

// @f4 0x140f147e0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSTArray {
// src: PC_PDB_2019 0x140f147e0


template <int ID, int Version>
class BSUntypedPointerHandle
{
public:
    uint32_t m_value;
};

template <class T, class U>
class BSPointerHandle : public U
{
public:
    bool operator==(BSPointerHandle const& arOther) const
    {
        return m_value == arOther.m_value;
    }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

typedef BSTArray<ActorHandle, BSTArrayHeapAllocator> ActorHandleArray;

template <class T, class Allocator>
uint32_t FindIndex(BSTArray<T, Allocator> const& arArray, T const& arValue)
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.base.size && index == uint32_t(-1); ++i)
    {
        if (static_cast<T*>(arArray.allocator.data)[i] == arValue)
            index = i;
    }
    return index;
}

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> allocator(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(allocator, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
            *pEntry = arValue;
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    uint32_t index = FindIndex(arArray, arValue);
    if (index == uint32_t(-1))
        index = AppendValue(arArray, arValue);
    return index;
}

template unsigned int AddUnique<ActorHandle, BSTArrayHeapAllocator>(
    ActorHandleArray& arArray, ActorHandle const& arValue);
}   // namespace ns_AddUnique_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSTArray

// @f4 0x140f14890  bscore/bstarrayalg.h:351
namespace ns_AddUnique_SyncQueueObj {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

class Element;

// A BSTArray of NiPointer<Element>: data, capacity, then the array base holding the size.
class PointerArray
{
public:
	struct Allocator
	{
		NiPointer<Element>* m_data;    // 00
		unsigned int m_capacity;    // 08
	};

	Allocator m_allocator;          // 00 (the heap allocator: data and capacity, padded to 16 bytes)
	unsigned int m_size;        // 10

	unsigned int Find(const NiPointer<Element>& a_object) const
	{
		unsigned int result = 0xFFFFFFFF;
		for (unsigned int i = 0; i < m_size && result == 0xFFFFFFFF; ++i) {
			if (m_allocator.m_data[i].m_object == a_object.m_object) {
				result = i;
			}
		}
		return result;
	}

	unsigned int BSTArray_Add_SyncQueueObj(const NiPointer<Element>& a_object);
	unsigned int AddUnique_SyncQueueObj(const NiPointer<Element>& a_object);
};

// Adds the pointer unless the array already holds it; returns its index either way.
unsigned int PointerArray::AddUnique_SyncQueueObj(const NiPointer<Element>& arValue)
{
	unsigned int index = Find(arValue);
	if (index == 0xFFFFFFFF) {
		index = BSTArray_Add_SyncQueueObj(arValue);
	}
	return index;
}
}   // namespace ns_AddUnique_SyncQueueObj

// @f4 0x140f14a00  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_lambda_0877561c {
// src: PC_PDB_2019 0x140f14a00


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
};

template <class T1, class T2>
struct BSTTuple {
	T1 first;
	T2 second;
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct ActorScoreFunctor {
	int operator()(const BSTTuple<Actor*, float>& arLeft, const BSTTuple<Actor*, float>& arRight) const
	{
		if (arLeft.second > arRight.second)
			return 1;
		return arLeft.second < arRight.second ? -1 : 0;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSTTuple<Actor*, float>, ActorScoreFunctor, BSScrapArrayAllocator>(BSTArray<BSTTuple<Actor*, float>, BSScrapArrayAllocator>&, const ActorScoreFunctor&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_lambda_0877561c

// @f4 0x140f14be0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_lambda_0877561c {
uint32_t ArrayPartitionRecursive_lambda_0877561c(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_lambda_0877561c(Sorter* arArray, void* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_lambda_0877561c(arArray, arFunctor, aiLowIndex, aiHighIndex);
            if (pivot != 0)
                ArrayQuickSortRecursive_lambda_0877561c(arArray, arFunctor, aiLowIndex, pivot - 1);
            if (pivot >= arArray->count - 1)
                break;
            aiLowIndex = pivot + 1;
        } while (aiLowIndex < aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_0877561c

// @f4 0x140f14c90  game/ai/ProcessLists.cpp:326
namespace ns_ClearEffectsIf_RemoveMatchingCellFunctor {
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase*, void*, uint32_t, uint32_t, uint32_t);
extern void BSTArray_ConditionalRemove_lambda_d8d3e44b(uint8_t*, void* const*, bool);
// src: REASONED from the removal call and half-full capacity test.
void RemoveEntryAndShrink(uint8_t* fields, void* functor) {
    void* selected = functor;
    BSTArray_ConditionalRemove_lambda_d8d3e44b(fields, &selected, true);
    auto* storage = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    auto* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    const uint32_t count = entries->size;
    const uint32_t capacity = storage->capacity;
    if (capacity >= count * 2) {
        const void* callback[] = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, fields};
        BSTArrayBase_SetAllocSize(entries, callback, capacity, count, 8);
    }
}
}   // namespace ns_ClearEffectsIf_RemoveMatchingCellFunctor

// @f4 0x140f14cf0  game/ai/ProcessLists.cpp:326
namespace ns_ClearEffectsIf_UpdateAndRemoveFunctor {
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase*, void*, uint32_t, uint32_t, uint32_t);
extern void BSTArray_ConditionalRemove_lambda_c12dc436(uint8_t*, void* const*, bool);
// src: REASONED from the removal call and half-full capacity test.
void RemoveEntryAndShrink(uint8_t* fields, void* functor) {
    void* selected = functor;
    BSTArray_ConditionalRemove_lambda_c12dc436(fields, &selected, true);
    auto* storage = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    auto* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    const uint32_t count = entries->size;
    const uint32_t capacity = storage->capacity;
    if (capacity >= count * 2) {
        const void* callback[] = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, fields};
        BSTArrayBase_SetAllocSize(entries, callback, capacity, count, 8);
    }
}
}   // namespace ns_ClearEffectsIf_UpdateAndRemoveFunctor

// @f4 0x140f14ec0  bscore/BSTArray.h:614
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTArray_ConditionalRemove_lambda_14823080 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x140f14ec0 (the function's name and parameters)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and layout names of the stand-in types)


template <class T, class TAllocator>
class BSTArray;

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template BSTArrayConstIterator: member, protected constructor, copy constructor, destructor, operator!=, operator*, operator++)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayConstIterator(const BSTArrayConstIterator& arOther) : pCurrent(arOther.pCurrent) {}
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: base, protected constructor, copy constructor, destructor, operator*, operator++)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

protected:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}

public:
    template <class TArrayAllocator>
    BSTArrayIterator(const BSTArray<T, TArrayAllocator>& arArray, unsigned int auiIndex) : BSTArrayConstIterator<T>(0)
    {
        this->pCurrent = arArray.size == 0 ? 0 : static_cast<T*>(const_cast<void*>(arArray.QBuffer())) + auiIndex;
    }
    BSTArrayIterator(const BSTArrayIterator& arOther) : BSTArrayConstIterator<T>(arOther) {}
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: begin, end, RemoveAt, RemoveFast, Remove, Clear, ConditionalRemove, private GetIndex)
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : this->QBuffer()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIter)
    {
        const unsigned int uiIndex = GetIndex(aIter);
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(*this, uiIndex);
    }

    void RemoveFast(unsigned int auiIndex, unsigned int auiCount)
    {
        unsigned int uiMove = size - auiIndex - auiCount;
        uiMove = uiMove < auiCount ? uiMove : auiCount;
        MoveItems(this->QBuffer(), auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aIter)
    {
        const unsigned int uiIndex = GetIndex(aIter);
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(*this, uiIndex);
    }

    void Remove(unsigned int auiIndex, unsigned int auiCount)
    {
        if (auiCount == size)
        {
            Clear(false);
        }
        else
        {
            MoveItems(this->QBuffer(), auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

    template <class TFunctor>
    void ConditionalRemove(const TFunctor& aFunctor, bool abRemoveFast);

private:
    unsigned int GetIndex(BSTArrayIterator<T> aIter) { return static_cast<unsigned int>(&(*aIter) - static_cast<T*>(this->QBuffer())); }
};


// ours: a descriptive name for the handle table's entry (the PDB has no such type); its flags word and object pointer are read from the game's instructions and unproven
struct BSPointerHandleEntryStandIn
{
    bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
    unsigned int QAge() const { return uiFlags & 0x3e00000; }
    unsigned int IsInUse() const { return uiFlags & 0x4000000; }

    unsigned int uiFlags;
    BSHandleRefObject* pObject;
};

// The handle table (src: PDB 1.10.155), read through its placeholder.
extern BSPointerHandleEntryStandIn BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (class template BSPointerHandleManagerInterface: the static IsValid, with the game's own body)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool IsValid(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > aHandle)
    {
        unsigned int uiIndex = aHandle.iBits & 0x1fffff;
        unsigned int uiAge = aHandle.iBits & 0x3e00000;
        const BSPointerHandleEntryStandIn& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        if (!rEntry.IsValid(uiAge))
            return false;

        return (rEntry.pObject->m_uiRefCount >> 11) == uiIndex;
    }
};


// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda itself; its parameters)
class lambda_148230801d3d009e2122a3816ada04b4
{
public:
    BSContainer::ForEachResult operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& handle, bool& abRemove) const
    {
        abRemove = !BSPointerHandleManagerInterface<Actor, HandleManager>::IsValid(handle);
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 0x140f14ec0 (BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove over the lambda)
template <>
template <>
void BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>::ConditionalRemove<lambda_148230801d3d009e2122a3816ada04b4>(const lambda_148230801d3d009e2122a3816ada04b4& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > iter(*this, 0);
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >(*this, size) && eResult == BSContainer::Continue)
    {
        bool bRemove = false;

        eResult = aFunctor(*iter, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
            {
                unsigned int uiMoveCount = 1;
                unsigned int uiIndex = static_cast<unsigned int>(&(*iter) - static_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(QBuffer()));
                unsigned int uiTail = size - uiIndex - 1;
                if (uiTail < uiMoveCount)
                    uiMoveCount = uiTail;
                MoveItems(QBuffer(), uiIndex, size - uiMoveCount, uiMoveCount, sizeof(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >));
                --size;
                iter = BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >(*this, uiIndex);
            }
            else
            {
                unsigned int uiIndex = static_cast<unsigned int>(&(*iter) - static_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(QBuffer()));
                if (size == 1)
                {
                    if (QBuffer())
                        size = 0;
                }
                else
                {
                    MoveItems(QBuffer(), uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >));
                    --size;
                }
                iter = BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >(*this, uiIndex);
            }
        }
        else
        {
            ++iter;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_14823080
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140f153f0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_PackageLocationsAwaitingPaths {
namespace
{
// src: PC_PDB_2019, with element size inferred from the iterator stride.
struct PackageLocationsAwaitingPaths
{
    std::aligned_storage<24, 8>::type storage;
};
}

// src: PC_PDB_2019
namespace BSContainer
{
enum ForEachResult
{
    Continue = 1
};
}

// src: PC_PDB_2019, with the iterator operations inferred from the array traversal.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    BSTArrayIterator(void* const& buffer, uint32_t count)
        : item(count == 0 ? 0 : static_cast<T*>(buffer) + count) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    T& operator*() const { return *item; }
    void operator++() { ++item; }
    T* GetPointer() const { return item; }
    void Reset(T* next) { item = next; }

private:
    T* item;
};

// src: PC_PDB_2019, anonymous predicate with inferred arguments.
struct PackageLocationPredicate;
BSContainer::ForEachResult ProcessLists_lambda_461d7bad_operator_call(const PackageLocationPredicate&, PackageLocationsAwaitingPaths&, bool&);

// src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);

private:
    void DestructItems(uint32_t index, uint32_t count);
    T* GetBuffer() const { return static_cast<T*>(this->data); }
};

// src: PC_PDB_2019 0x140f153f0
template <>
template <>
void BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::ConditionalRemove(
    const PackageLocationPredicate& aFunctor, bool abRemoveFast)
{
    typedef PackageLocationsAwaitingPaths Item;
    BSTArrayIterator<Item> item(size == 0 ? 0 : GetBuffer());
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (item != BSTArrayIterator<Item>(this->data, size)
        && result == BSContainer::Continue)
    {
        bool bshouldDelete = false;
        result = ProcessLists_lambda_461d7bad_operator_call(aFunctor, *item, bshouldDelete);
        if (bshouldDelete)
        {
            if (abRemoveFast)
            {
                const uint32_t index = static_cast<uint32_t>(item.GetPointer() - GetBuffer());
                const uint32_t remaining = size - index - 1;
                const uint32_t count = remaining < 1 ? remaining : 1;
                DestructItems(index, 1);
                MoveItems(GetBuffer(), index, size - count, count, sizeof(Item));
                --size;
                item.Reset(size == 0 ? 0 : GetBuffer() + index);
            }
            else
            {
                const uint32_t index = static_cast<uint32_t>(item.GetPointer() - GetBuffer());
                if (size == 1)
                {
                    if (GetBuffer())
                    {
                        DestructItems(0, 1);
                        size = 0;
                    }
                }
                else
                {
                    DestructItems(index, 1);
                    MoveItems(GetBuffer(), index, index + 1, size - index - 1, sizeof(Item));
                    --size;
                }
                item.Reset(size == 0 ? 0 : GetBuffer() + index);
            }
        }
        else
        {
            ++item;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_PackageLocationsAwaitingPaths

// @f4 0x140f155f0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_c12dc436 {

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (pointer)
            pointer->DecRefCount();
    }

    T* pointer; // src: reasoned from the smart pointer's single stored reference
};

// src: PC_PDB_2019 0x140f155f0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: reasoned from the element pointer returned by the array
    class Iterator
    {
    public:
        Iterator() : item(0) {}
        explicit Iterator(T* item) : item(item) {}

        bool operator!=(const Iterator& other) const { return item != other.item; }
        T& operator*() const { return *item; }
        void operator++() { ++item; }

        T* item;
    };

    class IteratorRange
    {
    public:
        IteratorRange(const BSTArray& array, const Iterator& curr)
            : current(curr.item),
              end(array.size == 0 ? 0 : static_cast<T*>(array.data) + array.size)
        {}
        ~IteratorRange() {}

        bool HasMore() const { return current != end; }

        T* current;
        T* end;
    };

    Iterator GetIterator(uint32_t index, const Iterator* position = 0)
    {
        if (position)
            return *position;
        if (size == 0)
            return Iterator();
        return Iterator(static_cast<T*>(this->data) + index);
    }

    // src: PC_PDB_2019 0x140188550
    void Remove(uint32_t index, uint32_t count);

};

typedef BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> EffectArray;

struct UpdateAndRemoveFunctor; // src: PC_PDB_2019 0x140f196a0
bool UpdateAndRemoveFunctor_operator_call(const UpdateAndRemoveFunctor* functor, BSTempEffect* effect);
void DeferredDeleter_Add_BSTempEffect(NiPointer<BSTempEffect>& effect);

struct EffectRemovalPredicate // src: reasoned from the captured predicate
{
    const UpdateAndRemoveFunctor* functor;

    bool operator()(const NiPointer<BSTempEffect>& effect) const
    {
        return UpdateAndRemoveFunctor_operator_call(functor, effect.pointer);
    }
};

// src: PC_PDB_2019 0x140f155f0
void BSTArray_ConditionalRemove_lambda_c12dc436(EffectArray* effects, const EffectRemovalPredicate& aFunctor, bool abRemoveFast)
{
    EffectArray::Iterator curr = effects->GetIterator(0);
    while (true && EffectArray::IteratorRange(*effects, effects->GetIterator(0, &curr)).HasMore())
    {
        if (aFunctor(*curr))
        {
            if ((*curr).pointer)
                DeferredDeleter_Add_BSTempEffect(*curr);

            if (abRemoveFast)
            {
                NiPointer<BSTempEffect>* items = static_cast<NiPointer<BSTempEffect>*>(effects->data);
                uint32_t index = static_cast<uint32_t>(curr.item - items);
                uint32_t countFromEnd = effects->size - index - 1;
                countFromEnd = countFromEnd < 1 ? countFromEnd : 1;
                items[index].~NiPointer();
                effects->MoveItems(effects->data, index, effects->size - countFromEnd,
                    countFromEnd, sizeof(*items));
                --effects->size;
                curr = effects->GetIterator(index);
            }
            else
            {
                uint32_t index = static_cast<uint32_t>(
                    curr.item - static_cast<NiPointer<BSTempEffect>*>(effects->data));
                effects->Remove(index, 1);
                curr = effects->GetIterator(index);
            }
        }
        else
        {
            ++curr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_c12dc436

// @f4 0x140f15770  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_af77669a {
typedef uint32_t ReferenceHandle;
struct ActorUpdateVisitor;

enum VisitResult
{
    Stop = 0,
    Continue = 1
};

VisitResult ProcessLists_lambda_af77669a_operator_call(ActorUpdateVisitor* visitor, const ReferenceHandle* handle, bool* erase);
void BSTArrayBase_MoveItems(uint32_t* count, ReferenceHandle* entries, uint32_t destination,
                   uint32_t source, uint32_t moveCount, uint32_t elementSize);

struct HandleIterator
{
    ReferenceHandle* current;

    explicit HandleIterator(ReferenceHandle* entry) throw() : current(entry) {}
    ~HandleIterator() throw() {}

    bool operator!=(const HandleIterator& other) const throw()
    {
        return current != other.current;
    }
};

struct ActorHandleArray
{
    ReferenceHandle* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    ReferenceHandle* At(uint32_t index)
    {
        if (!count)
            return 0;
        return entries + index;
    }

    bool EraseUnordered(uint32_t index)
    {
        const uint32_t tail = count - index - 1;
        const uint32_t moved = tail < 1 ? tail : 1;
        BSTArrayBase_MoveItems(&count, entries, index, count - moved, moved, sizeof(*entries));
        return --count != 0;
    }

    bool EraseOrdered(uint32_t index)
    {
        if (count == 1)
        {
            if (entries)
                count = 0;
        }
        else
        {
            BSTArrayBase_MoveItems(&count, entries, index, index + 1, count - index - 1, sizeof(*entries));
            --count;
        }
        return count != 0;
    }

    void BSTArray_ConditionalRemove_lambda_af77669a(ActorUpdateVisitor* visitor, bool unordered);
};

void ActorHandleArray::BSTArray_ConditionalRemove_lambda_af77669a(ActorUpdateVisitor* aFunctor, bool abRemoveFast)
{
    bool bshouldDelete;
    HandleIterator iterator(At(0));
    VisitResult result = Continue;

    while (iterator != HandleIterator(At(count)) && result == Continue)
    {
        bshouldDelete = false;
        result = ProcessLists_lambda_af77669a_operator_call(aFunctor, iterator.current, &bshouldDelete);
        if (bshouldDelete)
        {
            const uint32_t index = static_cast<uint32_t>(iterator.current - entries);
            if (abRemoveFast)
            {
                if (!EraseUnordered(index))
                {
                    iterator.current = 0;
                    continue;
                }
            }
            else if (!EraseOrdered(index))
            {
                iterator.current = 0;
                continue;
            }
            iterator.current = entries + index;
        }
        else
        {
            ++iterator.current;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_af77669a

// @f4 0x140f15a80  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_fb826251 {
extern "C" int ProcessLists_lambda_fb826251_operator_call(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter {
    uint32_t* ptr;
    UInt32EndIter(const UInt32Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array::ForEachRemovable(void* aFunctor, bool abRemoveFast) {
    bool bshouldDelete = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter(this).ptr && result == 1) {
        bshouldDelete = false;
        result = ProcessLists_lambda_fb826251_operator_call(aFunctor, it, &bshouldDelete);
        if (bshouldDelete) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_fb826251

// @f4 0x140f15dc0  bscore/bstarrayalg.h:220
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}

// @f4 0x140f15e10  bscore/bstarrayalg.h:197
int32_t Find_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor_HandleManager(const void* self, const uint64_t* val, uint32_t startIdx) {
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

// @f4 0x140f15e60  bscore/bstarrayalg.h:197
namespace ns_Find_BSTSmartPointer_SyncQueueObj_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_BSTSmartPointer_SyncQueueObj_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_BSTSmartPointer_SyncQueueObj_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor

// @f4 0x140f15eb0  bscore/bstarrayalg.h:220
struct SearchArray
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_BSTSmartPointer_SyncQueueObj_BSTSmartPointerIntrusiveRefCount_BSTArray(SearchArray* array, SearchValue* target)
{
    int found = -1;
    for (uint32_t i = 0; i < array->count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found;
}

// @f4 0x140f15f00  bscore/bstarrayalg.h:197
namespace ns_Find_BSTempEffect {
// A searchable registry: an array of tracked pointers plus the entry count.
struct Registry {
    void** entries;         // +0x00
    void* pad08;            // +0x08
    unsigned int count;     // +0x10
};

// Finds the first entry equal to *keyPtr, searching from start; returns its index or -1.
int Find_BSTempEffect(Registry* arArray, void** arValue, unsigned int aiStartIndex) {
    int result = -1;
    for (unsigned int i = aiStartIndex; i < arArray->count && result == -1; i++) {
        if (arArray->entries[i] == *arValue) {
            result = (int)i;
        }
    }
    return result;
}
}   // namespace ns_Find_BSTempEffect

// @f4 0x140f15f50  bscore/bstarrayalg.h:220
namespace ns_Find_NiPointer_BSTempEffect_BSTArrayHeapAllocator_BSTempEffect {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_NiPointer_BSTempEffect_BSTArrayHeapAllocator_BSTempEffect(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_BSTempEffect_BSTArrayHeapAllocator_BSTempEffect

// @f4 0x140f15fa0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_DetachTempEffectFunctor {
struct BSTempEffect {
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual void Unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Initialize();
    virtual void Attach();
    virtual void Update();  // +0x150
};

extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueDetachTempEffect(void* manager, BSTempEffect* item);

struct ItemIterator_BSTArray_ForEach_DetachTempEffectFunctor {
    ItemIterator_BSTArray_ForEach_DetachTempEffectFunctor(BSTempEffect** item) : item(item) {}
    bool operator!=(const ItemIterator_BSTArray_ForEach_DetachTempEffectFunctor& other) const { return item != other.item; }
    void operator++() { ++item; }
    BSTempEffect* operator*() const { return *item; }

    BSTempEffect** item;
};

struct ItemArray_BSTArray_ForEach_DetachTempEffectFunctor : BSTArrayHeapAllocator, BSTArrayBase {
    ItemIterator_BSTArray_ForEach_DetachTempEffectFunctor begin() { return size == 0 ? 0 : (BSTempEffect**)data; }
    ItemIterator_BSTArray_ForEach_DetachTempEffectFunctor end() { return size == 0 ? 0 : (BSTempEffect**)data + size; }
};

uint32_t BSTArray_ForEach_DetachTempEffectFunctor(ItemArray_BSTArray_ForEach_DetachTempEffectFunctor* items, bool* functor)
{
    ItemIterator_BSTArray_ForEach_DetachTempEffectFunctor it = items->begin();
    ItemIterator_BSTArray_ForEach_DetachTempEffectFunctor last = items->end();
    for (; it != last; ++it) {
        BSTempEffect* item = *it;
        if (item) {
            if (*functor) {
                item->Update();
            } else {
                TaskQueueInterface_QueueDetachTempEffect(TaskQueueInterface_pInstance, item);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_DetachTempEffectFunctor

// @f4 0x140f16020  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_NiPointer_BSTempEffect_FindTempEffectFunctor_ProcessLists {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

enum TEMP_EFFECT_TYPE { };

// Only the fields and the virtual slot used by this function are named.
class BSTempEffect {
public:
    virtual ~BSTempEffect();
    virtual void UnknownVirtual8();   // placeholder slot
    virtual const void* GetRTTI() const;
    virtual void UnknownVirtual18();   // placeholder slot
    virtual void UnknownVirtual20();   // placeholder slot
    virtual void UnknownVirtual28();   // placeholder slot
    virtual void UnknownVirtual30();   // placeholder slot
    virtual void UnknownVirtual38();   // placeholder slot
    virtual void UnknownVirtual40();   // placeholder slot
    virtual void UnknownVirtual48();   // placeholder slot
    virtual void UnknownVirtual50();   // placeholder slot
    virtual void UnknownVirtual58();   // placeholder slot
    virtual void UnknownVirtual60();   // placeholder slot
    virtual void UnknownVirtual68();   // placeholder slot
    virtual void UnknownVirtual70();   // placeholder slot
    virtual void UnknownVirtual78();   // placeholder slot
    virtual void UnknownVirtual80();   // placeholder slot
    virtual void UnknownVirtual88();   // placeholder slot
    virtual void UnknownVirtual90();   // placeholder slot
    virtual void UnknownVirtual98();   // placeholder slot
    virtual void UnknownVirtualA0();   // placeholder slot
    virtual void UnknownVirtualA8();   // placeholder slot
    virtual void UnknownVirtualB0();   // placeholder slot
    virtual void UnknownVirtualB8();   // placeholder slot
    virtual void UnknownVirtualC0();   // placeholder slot
    virtual void UnknownVirtualC8();   // placeholder slot
    virtual void UnknownVirtualD0();   // placeholder slot
    virtual void UnknownVirtualD8();   // placeholder slot
    virtual void UnknownVirtualE0();   // placeholder slot
    virtual void UnknownVirtualE8();   // placeholder slot
    virtual void UnknownVirtualF0();   // placeholder slot
    virtual void UnknownVirtualF8();   // placeholder slot
    virtual void UnknownVirtual100();   // placeholder slot
    virtual void UnknownVirtual108();   // placeholder slot
    virtual void UnknownVirtual110();   // placeholder slot
    virtual void UnknownVirtual118();   // placeholder slot
    virtual void UnknownVirtual120();   // placeholder slot
    virtual void UnknownVirtual128();   // placeholder slot
    virtual void UnknownVirtual130();   // placeholder slot
    virtual void UnknownVirtual138();   // placeholder slot
    virtual void UnknownVirtual140();   // placeholder slot
    virtual void UnknownVirtual148();   // placeholder slot
    virtual void UnknownVirtual150();   // placeholder slot
    virtual bool Update(float afTime);
    virtual void UnknownVirtual160();   // placeholder slot
    virtual void UnknownVirtual168();   // placeholder slot
    virtual void UnknownVirtual170();   // placeholder slot
    virtual TEMP_EFFECT_TYPE GetType() const;   // slot 0x178; name guessed (BSTempEffect returns 7, this code tests 9)

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint32_t uiEffectID;    // name guessed: the id the functor looks for
    uint32_t uiUnknown2C;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint32_t uiUnknown38;   // meaning unknown
    uint32_t uiUnknown3C;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    void* pUnknownB8;       // meaning unknown
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace {
struct FindTempEffectFunctor {
    uint32_t uiEffectID;
    uint32_t uiUnknown04;        // compared with BSTempEffect +0x38; meaning unknown
    void* pUnknown08;            // compared with BSTempEffect +0xB8; meaning unknown
    BSTempEffect* pFound;

    BSContainer::ForEachResult operator()(BSTempEffect* apEffect)
    {
        if (apEffect) {
            if (apEffect->uiEffectID == uiEffectID
                || (apEffect->GetType() == 9 && apEffect->uiUnknown38 == uiUnknown04 && apEffect->pUnknownB8 == pUnknown08))
                pFound = apEffect;
        }
        return pFound == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};
}


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor)
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (current != last) {
            eResult = functor(*current);
            if (eResult != BSContainer::kContinue)
                break;
            ++current;
        }
        return eResult;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (current != last) {
            eResult = functor(*current);
            if (eResult != BSContainer::kContinue)
                break;
            ++current;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x140f16020
template BSContainer::ForEachResult BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ForEach<FindTempEffectFunctor>(FindTempEffectFunctor& functor);
}   // namespace ns_BSTArray_ForEach_NiPointer_BSTempEffect_FindTempEffectFunctor_ProcessLists

// @f4 0x140f160e0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_NiPointer_BSTempEffect_FindTempEffectFunctor_ProcessLists_2 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

enum TEMP_EFFECT_TYPE { };

// Only the fields and the virtual slot used by this function are named.
class BSTempEffect {
public:
    virtual ~BSTempEffect();
    virtual void UnknownVirtual8();   // placeholder slot
    virtual const void* GetRTTI() const;
    virtual void UnknownVirtual18();   // placeholder slot
    virtual void UnknownVirtual20();   // placeholder slot
    virtual void UnknownVirtual28();   // placeholder slot
    virtual void UnknownVirtual30();   // placeholder slot
    virtual void UnknownVirtual38();   // placeholder slot
    virtual void UnknownVirtual40();   // placeholder slot
    virtual void UnknownVirtual48();   // placeholder slot
    virtual void UnknownVirtual50();   // placeholder slot
    virtual void UnknownVirtual58();   // placeholder slot
    virtual void UnknownVirtual60();   // placeholder slot
    virtual void UnknownVirtual68();   // placeholder slot
    virtual void UnknownVirtual70();   // placeholder slot
    virtual void UnknownVirtual78();   // placeholder slot
    virtual void UnknownVirtual80();   // placeholder slot
    virtual void UnknownVirtual88();   // placeholder slot
    virtual void UnknownVirtual90();   // placeholder slot
    virtual void UnknownVirtual98();   // placeholder slot
    virtual void UnknownVirtualA0();   // placeholder slot
    virtual void UnknownVirtualA8();   // placeholder slot
    virtual void UnknownVirtualB0();   // placeholder slot
    virtual void UnknownVirtualB8();   // placeholder slot
    virtual void UnknownVirtualC0();   // placeholder slot
    virtual void UnknownVirtualC8();   // placeholder slot
    virtual void UnknownVirtualD0();   // placeholder slot
    virtual void UnknownVirtualD8();   // placeholder slot
    virtual void UnknownVirtualE0();   // placeholder slot
    virtual void UnknownVirtualE8();   // placeholder slot
    virtual void UnknownVirtualF0();   // placeholder slot
    virtual void UnknownVirtualF8();   // placeholder slot
    virtual void UnknownVirtual100();   // placeholder slot
    virtual void UnknownVirtual108();   // placeholder slot
    virtual void UnknownVirtual110();   // placeholder slot
    virtual void UnknownVirtual118();   // placeholder slot
    virtual void UnknownVirtual120();   // placeholder slot
    virtual void UnknownVirtual128();   // placeholder slot
    virtual void UnknownVirtual130();   // placeholder slot
    virtual void UnknownVirtual138();   // placeholder slot
    virtual void UnknownVirtual140();   // placeholder slot
    virtual void UnknownVirtual148();   // placeholder slot
    virtual void UnknownVirtual150();   // placeholder slot
    virtual bool Update(float afTime);
    virtual void UnknownVirtual160();   // placeholder slot
    virtual void UnknownVirtual168();   // placeholder slot
    virtual void UnknownVirtual170();   // placeholder slot
    virtual TEMP_EFFECT_TYPE GetType() const;   // slot 0x178; name guessed (BSTempEffect returns 7, this code tests 9)

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint32_t uiEffectID;    // name guessed: the id the functor looks for
    uint32_t uiUnknown2C;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint32_t uiUnknown38;   // meaning unknown
    uint32_t uiUnknown3C;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    void* pUnknownB8;       // meaning unknown
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace {
struct FindTempEffectFunctor {
    uint32_t uiEffectID;
    uint32_t uiUnknown04;        // compared with BSTempEffect +0x38; meaning unknown
    void* pUnknown08;            // compared with BSTempEffect +0xB8; meaning unknown
    BSTempEffect* pFound;

    BSContainer::ForEachResult operator()(BSTempEffect* apEffect)
    {
        if (apEffect) {
            if (apEffect->uiEffectID == uiEffectID
                || (apEffect->GetType() == 9 && apEffect->uiUnknown38 == uiUnknown04 && apEffect->pUnknownB8 == pUnknown08))
                pFound = apEffect;
        }
        return pFound == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};
}


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor)
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (current != last) {
            eResult = functor(*current);
            if (eResult != BSContainer::kContinue)
                break;
            ++current;
        }
        return eResult;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (current != last) {
            eResult = functor(*current);
            if (eResult != BSContainer::kContinue)
                break;
            ++current;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x140f160e0
template BSContainer::ForEachResult BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ForEach<FindTempEffectFunctor>(FindTempEffectFunctor& functor) const;
}   // namespace ns_BSTArray_ForEach_NiPointer_BSTempEffect_FindTempEffectFunctor_ProcessLists_2

// @f4 0x140f161a0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_PopMatchingEffectsFunctor {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual void Get3D();
    virtual void GetManagerHandlesSaveLoad();
    virtual void GetClearWhenCellIsUnloaded();
    virtual void GetType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame();
    virtual void IsInterfaceEffect();
    virtual void SetInterfaceEffect();
    virtual bool CanPop();                          // 53
    virtual bool MatchesTarget(const void* target); // 54
    virtual void Push();
    virtual void Pop();                             // 56
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace
{
    // Pops every effect that matches the functor's target.
    struct PopMatchingEffectsFunctor
    {
        BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& entry)
        {
            BSTempEffect* effect = entry.m_pObject;
            if (effect && effect->CanPop() && effect->MatchesTarget(target))
            {
                effect->Pop();
            }
            return BSContainer::kContinue;
        }

        const void* target;
    };
}

class TempEffectArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef NiPointer<BSTempEffect> value_type;

    struct const_iterator
    {
        const_iterator(const value_type* p) : ptr(p) {}
        const value_type& operator*() const { return *ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const const_iterator& o) const { return ptr != o.ptr; }

        const value_type* ptr;
    };

    const_iterator begin() const
    {
        const value_type* first = 0;
        if (size)
            first = static_cast<const value_type*>(data);
        return const_iterator(first);
    }

    const_iterator end() const
    {
        const value_type* last = 0;
        if (size)
            last = static_cast<const value_type*>(data) + size;
        return const_iterator(last);
    }

    BSContainer::ForEachResult BSTArray_ForEach_PopMatchingEffectsFunctor(PopMatchingEffectsFunctor& functor) const;
};
// Visits every effect in the array until the functor asks to stop.
BSContainer::ForEachResult TempEffectArray::BSTArray_ForEach_PopMatchingEffectsFunctor(PopMatchingEffectsFunctor& functor) const
{
    for (const NiPointer<BSTempEffect>& entry : *this)
    {
        if (functor(entry) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_PopMatchingEffectsFunctor

// @f4 0x140f16230  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_PushMatchingEffectsFunctor {
// A temporary effect attached to the process lists.  src: PDB 1.10.155
struct BSTempEffect {
    void** vtable;  // +0x00
};

// The closure that pushes the effects matching one effect.  src: PDB 1.10.155
struct PushMatchingEffectsFunctor {
    BSTempEffect* pEffect;  // +0x00
};

// BSTArray<T, Allocator>: the allocator's block first, the element count second.
// src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data;
        }
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data + size;
        }
        return p;
    }
};

typedef bool(__fastcall* IsActiveFn)(BSTempEffect*);
typedef bool(__fastcall* MatchesFn)(BSTempEffect*, BSTempEffect*);
typedef void(__fastcall* PushFn)(BSTempEffect*);

// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::PushMatchingEffectsFunctor>
// src: PC_PDB_2019 0x140f16230
__int64 BSTArray_ForEach_PushMatchingEffectsFunctor(BSTArray<BSTempEffect*, BSTArrayHeapAllocator>* pArray,
                      PushMatchingEffectsFunctor* functor)
{
    BSTempEffect** pBuffer = pArray->begin();
    BSTempEffect** pEnd = pArray->end();
    for (; pBuffer != pEnd; ++pBuffer) {
        BSTempEffect* pEffect = *pBuffer;
        if (pEffect != nullptr
            && ((IsActiveFn)pEffect->vtable[0x1a8 / 8])(pEffect)
            && ((MatchesFn)pEffect->vtable[0x1b0 / 8])(pEffect, functor->pEffect)) {
            // The matching effect adds itself to the list the functor collects.
            BSTempEffect*& rPushedEffect = pEffect;
            ((PushFn)rPushedEffect->vtable[0x1b8 / 8])(rPushedEffect);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_PushMatchingEffectsFunctor

// @f4 0x140f162c0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_SuspendReferenceTempEffectFunctor {
// An object held by pointer in the array; the class is not identified yet.
class ReferenceEffect {
public:
    virtual void Unk00();  // src: reasoned name
    virtual void DeleteThis();  // src: reasoned name
    virtual void GetRTTI();  // src: reasoned name
    virtual void Unk03();  // src: reasoned name
    virtual void Unk04();  // src: reasoned name
    virtual void IsSwitchNode();  // src: reasoned name
    virtual void IsFadeNode();  // src: reasoned name
    virtual void IsMultiBoundNode();  // src: reasoned name
    virtual void IsGeometry();  // src: reasoned name
    virtual void IsTriStrips();  // src: reasoned name
    virtual void IsTriShape();  // src: reasoned name
    virtual void IsDynamicTriShape();  // src: reasoned name
    virtual void IsSegmentedTriShape();  // src: reasoned name
    virtual void IsSubIndexTriShape();  // src: reasoned name
    virtual void IsNiGeometry();  // src: reasoned name
    virtual void IsNiTriBasedGeom();  // src: reasoned name
    virtual void IsNiTriShape();  // src: reasoned name
    virtual void IsParticlesGeom();  // src: reasoned name
    virtual void IsParticleSystem();  // src: reasoned name
    virtual void IsLinesGeom();  // src: reasoned name
    virtual void IsLight();  // src: reasoned name
    virtual void IsBhkNiCollisionObject();  // src: reasoned name
    virtual void IsBhkBlendCollisionObject();  // src: reasoned name
    virtual void IsBhkRigidBody();  // src: reasoned name
    virtual void IsBhkLimitedHingeConstraint();  // src: reasoned name
    virtual void IsbhkNPCollisionObject();  // src: reasoned name
    virtual void CreateClone();  // src: reasoned name
    virtual void LoadBinary();  // src: reasoned name
    virtual void LinkObject();  // src: reasoned name
    virtual void RegisterStreamables();  // src: reasoned name
    virtual void SaveBinary();  // src: reasoned name
    virtual void IsEqual();  // src: reasoned name
    virtual void ProcessClone();  // src: reasoned name
    virtual void PostLinkObject();  // src: reasoned name
    virtual void StreamCanSkip();  // src: reasoned name
    virtual void GetStreamableRTTI();  // src: reasoned name
    virtual void GetBlockAllocationSize();  // src: reasoned name
    virtual void GetGroup();  // src: reasoned name
    virtual void SetGroup();  // src: reasoned name
    virtual void IsNiControllerManager();  // src: reasoned name
    virtual void Initialize();  // src: reasoned name
    virtual void Attach();  // src: reasoned name
    virtual void Detach();  // src: reasoned name
    virtual void Update();  // src: reasoned name
    virtual void Get3D();  // src: reasoned name
    virtual void GetManagerHandlesSaveLoad();  // src: reasoned name
    virtual void GetClearWhenCellIsUnloaded();  // src: reasoned name
    virtual int GetKind();  // src: reasoned name
    virtual void SaveGame();  // src: reasoned name
    virtual void LoadGame();  // src: reasoned name
    virtual void FinishLoadGame();  // src: reasoned name
    virtual void IsInterfaceEffect();  // src: reasoned name
    virtual void SetInterfaceEffect();  // src: reasoned name
    virtual void GetStackable();  // src: reasoned name
    virtual void GetStackableMatch();  // src: reasoned name
    virtual void Push();  // src: reasoned name
    virtual void Pop();  // src: reasoned name
    virtual void HandleDeferredDeleteImpl();  // src: reasoned name
    virtual void Init();  // src: reasoned name
    virtual void Stop();  // src: reasoned name

    uint64_t unk08;
    uint64_t unk10;
    uint64_t pCell;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pController;
    uint32_t hTarget;  // src: reasoned name
};


// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin()
    {
        T* first = 0;
        if (size) {
            first = static_cast<T*>(this->data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last = 0;
        if (size) {
            last = static_cast<T*>(this->data) + size;
        }
        return BSTArrayIterator<T>(last);
    }
};

// Stops every object of kind 9 or 10 in the array whose owner matches.
int BSTArray_ForEach_SuspendReferenceTempEffectFunctor(BSTArray<ReferenceEffect*, BSTArrayHeapAllocator>* objects, const uint32_t* functor)
{
    for (BSTArrayIterator<ReferenceEffect*> it = objects->begin(), last = objects->end(); it != last; ++it) {
        ReferenceEffect* object = *it;
        if (object && (object->GetKind() == 9 || object->GetKind() == 10) && object->hTarget == *functor) {
            object->Stop();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_SuspendReferenceTempEffectFunctor

// @f4 0x140f16360  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_3d53259c {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A reference-counted object returned by a temporary effect; its count sits at 0x08.  src: RTTI (NiRefObject)
class Unknown_Object {
public:
    virtual ~Unknown_Object();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    uint32_t refCount;
};

// A NiPointer<Unknown_Object>.
class Unknown_ObjectPtr {
public:
    Unknown_ObjectPtr(Unknown_Object* object) : object(object)
    {
        if (object) {
            object->IncRefCount();
        }
    }

    Unknown_Object* object;
};

// A temporary visual effect.  src: RTTI (BSTempEffect)
class BSTempEffect {
public:
    virtual ~BSTempEffect();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual Unknown_Object* Get3D();
    virtual void GetManagerHandlesSaveLoad();
    virtual void GetClearWhenCellIsUnloaded();
    virtual int GetType();

    uint32_t refCount;
    uint64_t unk10;
    uint64_t pCell;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t sp3D_m_pObject;
    uint64_t pFilename;
    uint8_t bUseDebrisCounter;
    uint8_t bForceDelete;
    bool b1stPerson;
};

// A NiPointer<BSTempEffect>.
class Unknown_EffectPtr {
public:
    BSTempEffect* operator->() const { return object; }

    BSTempEffect* object;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_EffectPtr* item) : item(item) {}
    Unknown_EffectPtr& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_EffectPtr* item;
};

// A BSTArray<NiPointer<Unknown_Object>> on the heap allocator.
class Unknown_ObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(Unknown_Object* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_ObjectPtr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (static_cast<Unknown_ObjectPtr*>(data) + index) Unknown_ObjectPtr(item);
        }
    }
};

// The lambda's capture: the array, by reference.
struct Unknown_Lambda {
    Unknown_ObjectArray* objects;
};

// BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1
};

// A BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140f16360
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin() const
    {
        Unknown_EffectPtr* first = nullptr;
        if (size) {
            first = static_cast<Unknown_EffectPtr*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        Unknown_EffectPtr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_EffectPtr*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // BSTArray<NiPointer<BSTempEffect>>::ForEach<lambda>  src: PC_PDB_2019 0x140f16360
    Unknown_Result BSTArray_ForEach_lambda_3d53259c(const Unknown_Lambda& functor) const;
};

// Collects the objects of the effects of type 5 that have the flag at 0x42 set.
Unknown_Result Unknown_Array::BSTArray_ForEach_lambda_3d53259c(const Unknown_Lambda& functor) const
{
    for (auto& effect : *this) {
        if (effect->GetType() == 5 && effect->b1stPerson) {
            Unknown_Object* object = effect->Get3D();
            if (object) {
                functor.objects->Add(object);
            }
        }
    }
    return kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_3d53259c

// @f4 0x140f16500  shared/extradata/ExtraDataObjects.h:3379
namespace ns_ExtraInteraction_ForEach_lambda_4ce17ca0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct ExtraInteraction {
    char unk00[0x18];
    char part[8];  // 18
    void ForEach(void* argument);
};

void BSTArray_ForEach_lambda_4ce17ca0(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction::ForEach(void* arFunctor)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_4ce17ca0(part, arFunctor);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_4ce17ca0

// @f4 0x140f16570  bscore/BSTArray.h:712
namespace ns_BSTArray_BSClothExtraData_BSTArrayHeapAllocator_ForEach_lambda_6a25d20a {
struct CollisionObject;

struct CollisionObjectArray
{
    CollisionObject** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    CollisionObject** Begin() const { return !size ? 0 : entries; }
    CollisionObject** End() const { return !size ? 0 : entries + size; }
};

bool BSClothExtraData_HasWorld(CollisionObject* object);

enum VisitResult { Stop, Continue };

struct CollisionVisitor
{
    bool* found;

    VisitResult Visit(CollisionObject* object) const
    {
        if (object && BSClothExtraData_HasWorld(object))
            *found = true;
        return *found ? Stop : Continue;
    }
};

VisitResult BSTArray_BSClothExtraData_BSTArrayHeapAllocator_ForEach_lambda_6a25d20a(const CollisionObjectArray* objects, const CollisionVisitor& functor)
{
    CollisionObject** current = objects->Begin();
    CollisionObject** end = objects->End();
    VisitResult result = Continue;
    for (; current != end; ++current)
    {
        result = functor.Visit(*current);
        if (result != Continue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BSClothExtraData_BSTArrayHeapAllocator_ForEach_lambda_6a25d20a

// @f4 0x140f16620  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_CountSavedTempEffectsVisitor {
class BSTempEffect
{
public:
    virtual void unknown000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual void Get3D();
    virtual bool GetManagerHandlesSaveLoad();
};

class Object
{
public:
    BSTempEffect** items;
    uint8_t DeleteThis[0x8];
    uint32_t count;
};

uint32_t BSTArray_ForEach_CountSavedTempEffectsVisitor(Object* object, uint32_t* functor)
{
    BSTempEffect** current = object->count == 0 ? 0 : object->items;
    BSTempEffect** end = object->count == 0 ? 0 : object->items + object->count;
    for (; current != end; ++current)
    {
        if ((*current)->GetManagerHandlesSaveLoad())
            ++*functor;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_CountSavedTempEffectsVisitor

// @f4 0x140f16680  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_FinishLoadTempEffectVisitor {
struct Slot;
struct BSTempEffect;
struct FinishLoadTempEffectVisitor;

struct Slot
{
    BSTempEffect* m0; // +0x0
};

struct BSTempEffect
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual void Get3D();
    virtual unsigned char GetManagerHandlesSaveLoad();
    virtual void GetClearWhenCellIsUnloaded();
    virtual void GetType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame(void*);
};

struct FinishLoadTempEffectVisitor
{
    void* pLoadGameBuffer; // +0x0
};

struct Array
{
    Slot** data;       // +0x0
    uint32_t capacity; // +0x8
    uint32_t reserved; // +0xc
    uint32_t size;     // +0x10
    bool empty() const { return size == 0; }
    Slot** begin() const { return empty() ? 0 : data; }
    Slot** end() const { return empty() ? 0 : data + size; }
};

int BSTArray_ForEach_FinishLoadTempEffectVisitor(Array* apArg1, FinishLoadTempEffectVisitor* functor)
{
    Slot* begin = (Slot*)apArg1->begin();
    Slot* end = (Slot*)apArg1->end();
    if (begin != end)
    {
        do
        {
            if (begin->m0->GetManagerHandlesSaveLoad() != 0)
            {
                begin->m0->FinishLoadGame(functor->pLoadGameBuffer);
            }
            begin = (Slot*)((uint8_t*)begin + 8);
        } while (begin != end);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_FinishLoadTempEffectVisitor

// @f4 0x140f166f0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_SaveTempEffectVisitor {


namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef T* iterator;

    uint32_t QSize() const { return size; }
    bool IsEmpty() const { return size == 0; }
    iterator begin() { return IsEmpty() ? 0 : (T*)this->data; }
    iterator end() { return IsEmpty() ? 0 : (T*)this->data + QSize(); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace {
    struct SaveTempEffectVisitor {
        BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& spEffect)
        {
            if (spEffect->GetManagerHandlesSaveLoad()) {
                unsigned int uiType = spEffect->GetType();
                pBuffer->SaveDataEndian(&uiType, 4, 4, 0);
                spEffect->SaveGame(pBuffer);
            }
            return BSContainer::Continue;
        }

        BGSSaveGameBuffer* pBuffer;
    };
}

// src: PC_PDB_2019 0x140f166f0
template <>
template <>
BSContainer::ForEachResult BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ForEach<SaveTempEffectVisitor>(SaveTempEffectVisitor& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    iterator pIter = begin();
    iterator pEnd = end();
    for (; pIter != pEnd; ++pIter) {
        eResult = functor(*pIter);
        if (eResult == BSContainer::Stop) {
            break;
        }
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_SaveTempEffectVisitor

// @f4 0x140f167a0  game/ai/ProcessLists.h:504
namespace ns_ProcessLists_ForEachGlobalEffect_lambda_3d53259c {
// The guarded body of the owner, immediately before its spin lock.
// src: reasoned name
struct ProcessLists {
    unsigned char unknown000[0xf8];
    unsigned char body[0x18];  // 0xf8
    BSSpinLock lock;           // 0x110
    void ForEachGlobalEffect(void* argument);
};

// Takes the lock.  src: traced callee
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t mode);
// Reloads the body from the new argument.  src: traced callee
extern "C" void BSTArray_ForEach_lambda_3d53259c(void* body, void* argument);

// Releases the lock, handing the owning-thread field to the last holder.
// src: reasoned name (the layout matches BSSpinLock.h)
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0)
    {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds the spin lock for the duration of the call.  src: reasoned name
struct ScopedLock
{
    explicit ScopedLock(BSSpinLock* lock)
        : m_pLock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }

    ~ScopedLock()
    {
        if (m_pLock)
            Unlock(m_pLock);
    }

    BSSpinLock* m_pLock;
};

// Reloads the owner's body under its lock.  src: reasoned name
void ProcessLists::ForEachGlobalEffect(void* aVisitor)
{
    ScopedLock guard(&lock);
    BSTArray_ForEach_lambda_3d53259c(&body, aVisitor);
}
}   // namespace ns_ProcessLists_ForEachGlobalEffect_lambda_3d53259c

// @f4 0x140f16a00  shared/tesforms/world/TESObjectREFR.h:709
namespace ns_TESObjectREFR_ForEachInteraction_lambda_4ce17ca0 {
struct Registry;
struct RegistryEntry;

class BSExtraData;
struct ExtraInteraction
{
    void* dispatch;
    BSExtraData* pNext;
    uint64_t recordFlags;
    Registry* InteractionsA_pBuffer;
};

struct RegistryKey
{
    uint64_t value;
};

extern uint32_t ExtraInteraction_Lock;
extern long ExtraInteraction_Lock_uiLockCount;

ExtraInteraction* TESObjectREFR_GetInteractionExtra(uint32_t ownerId);
void BSSpinLock_Lock(uint32_t* ownerThread, int32_t spinCount);
void BSTArray_ForEach_lambda_4ce17ca0(Registry** registry, const RegistryKey* key);

void TESObjectREFR_ForEachInteraction_lambda_4ce17ca0(uint32_t ownerId, RegistryKey aFunc)
{
    ExtraInteraction* owner = TESObjectREFR_GetInteractionExtra(ownerId);
    if (owner)
    {
        BSSpinLock_Lock(&ExtraInteraction_Lock, 0);
        BSTArray_ForEach_lambda_4ce17ca0(&owner->InteractionsA_pBuffer, &aFunc);
        const long depth = ExtraInteraction_Lock_uiLockCount;
        const long remaining = depth - 1;
        if (remaining == 0)
        {
            ExtraInteraction_Lock = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&ExtraInteraction_Lock_uiLockCount, remaining, depth);
        }
        else
        {
            _InterlockedDecrement(&ExtraInteraction_Lock_uiLockCount);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInteraction_lambda_4ce17ca0

// @f4 0x140f16a70  game/ai/ProcessLists.h:486
namespace ns_ProcessLists_ForEachMagicTempEffect_FindTempEffectFunctor {
struct BSSpinLock
{
    volatile long ownerThread;
    volatile long depth;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);

struct Record;

struct RecordList
{
    Record* entries;
    uint32_t capacity;
    uint32_t count;
    void* allocator;
};

void BSTArray_ForEach_NiPointer_BSTempEffect_FindTempEffectFunctor_ProcessLists_2(RecordList* list, const Record& record);

struct ProcessLists
{
    uint8_t recordState[0x118];
    RecordList MagicEffectA;
    BSSpinLock MagicEffectsLock;
    void ForEachMagicTempEffect(const Record& record);
};

struct LockScope
{
    BSSpinLock* lock;

    void Enter(BSSpinLock& target)
    {
        lock = &target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long depth = lock->depth;
            const long remaining = depth - 1;
            if (!remaining)
            {
                lock->ownerThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, remaining, depth);
            }
            else
            {
                _InterlockedDecrement(&lock->depth);
            }
        }
    }
};

void ProcessLists::ForEachMagicTempEffect(const Record& aVisitor)
{
    LockScope scope;
    scope.Enter(MagicEffectsLock);
    BSTArray_ForEach_NiPointer_BSTempEffect_FindTempEffectFunctor_ProcessLists_2(&MagicEffectA, aVisitor);
    scope.Leave();
}
}   // namespace ns_ProcessLists_ForEachMagicTempEffect_FindTempEffectFunctor

// @f4 0x140f16c70  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_LoadedReferenceMap_ForEachRef_lambda_8375d86d {

void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);

struct ReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock& target)
    {
        lock = &target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct EntryVisitor;
struct EntryMap;

struct LoadedReferenceMap
{
    ReadWriteLock lock;
    uint64_t version;

    EntryMap* Entries() { return reinterpret_cast<EntryMap*>(this + 1); }

    void LoadedReferenceMap_ForEachRef_lambda_8375d86d(EntryVisitor* visitor);
};

void BSTScatterTableBase_ForEachImpl_lambda_f4f4805a(EntryMap* entries, EntryVisitor* const& visitor);

void LoadedReferenceMap::LoadedReferenceMap_ForEachRef_lambda_8375d86d(EntryVisitor* arFunctor)
{
    ReadScope scope;
    scope.Enter(lock);
    EntryVisitor* callback = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_f4f4805a(Entries(), callback);
    scope.Leave();
}
}   // namespace ns_LoadedReferenceMap_ForEachRef_lambda_8375d86d

// @f4 0x140f16cb0  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_LoadedReferenceMap_ForEachRef_lambda_918b3694 {
class LockedKeyCollection;
class KeyTable;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl_lambda_d8eb4181(KeyTable* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable(LockedKeyCollection* collection, uintptr_t arFunctor)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = arFunctor;
    KeyTable* table = reinterpret_cast<KeyTable*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl_lambda_d8eb4181(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEachRef_lambda_918b3694

// @f4 0x140f16cf0  shared/tesforms/world/TESObjectCELL.h:798
namespace ns_TESObjectCELL_ForEachReference_ChangeProcessLevelFunctor {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
int ChangeProcessLevelFunctor_operator_call(void* context, void* entry);

struct TESObjectCELL {
    uint8_t field_00[0x70];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
    uint8_t field_84[0x3c];
    BSSpinLock lock;
    int ForEachReference(void* context);
};

int TESObjectCELL::ForEachReference(void* aFunc)
{
    BSSpinLock* lock = &this->lock;
    BSSpinLock_Lock(lock, NULL);

    int result = 1;
    for (uint32_t i = entryCount.size - 1; static_cast<int>(i) >= 0 && result == 1; --i) {
        void** entries = static_cast<void**>(this->entries.data);
        result = ChangeProcessLevelFunctor_operator_call(aFunc, &entries[i]);
    }

    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_ChangeProcessLevelFunctor

// @f4 0x140f16d90  shared/tesforms/world/TESObjectCELL.h:798
namespace ns_TESObjectCELL_ForEachReference_ProcessActorsAnimationPoseFunctor {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
int ProcessActorsAnimationPoseFunctor_operator_call(void* context, void* entry);

struct TESObjectCELL {
    uint8_t field_00[0x70];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
    uint8_t field_84[0x3c];
    BSSpinLock lock;
    int ForEachReference(void* context);
};

int TESObjectCELL::ForEachReference(void* aFunc)
{
    BSSpinLock* lock = &this->lock;
    BSSpinLock_Lock(lock, NULL);

    int result = 1;
    for (uint32_t i = entryCount.size - 1; static_cast<int>(i) >= 0 && result == 1; --i) {
        void** entries = static_cast<void**>(this->entries.data);
        result = ProcessActorsAnimationPoseFunctor_operator_call(aFunc, &entries[i]);
    }

    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_ProcessActorsAnimationPoseFunctor

// @f4 0x140f16e30  game/ai/ProcessLists.cpp:6143
namespace ns_ProcessLists_GetActorsWithinRangeOfPoint_GetActorsAsREFRsbyPtrFunctorFilter {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }
  NiPoint3A operator-(const NiPoint3A &other) const {
    return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
  }
  float lengthSquared() const { return x * x + y * y + z * z; }
};
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long references;
  void release() throw() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};
struct TESObjectREFR : TESForm, BSHandleRefObject {
  char referenceState[0x90];
  NiPoint3A angle, position;
};
struct Actor : TESObjectREFR {};
struct ActorPtr {
  Actor *ptr;
  ActorPtr(Actor *actor) : ptr(actor) {
    if (ptr)
      _InterlockedIncrement(&ptr->references);
  }
  ~ActorPtr() throw() {
    if (ptr)
      ptr->release();
  }

private:
  ActorPtr(const ActorPtr &);
  ActorPtr &operator=(const ActorPtr &);
};
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &, Actor *&) throw();
extern Actor *pPlayer_2;
struct ActorHandles : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  const ActorHandle *begin() const {
    return empty() ? 0 : static_cast<ActorHandle *>(data);
  }
  const ActorHandle *end() const {
    return empty() ? 0 : static_cast<ActorHandle *>(data) + size;
  }
};
struct ProcessLists {
  char processTimersAndFlags[0x40];
  ActorHandles highActors;
};
struct GetActorsFilter {
  virtual ~GetActorsFilter();
  virtual bool accepts(Actor *) const throw();
};
struct CollectedActors;
struct RetainedActor {
  Actor *ptr;
};
// The collection consumes the retained argument on both success and failure.
extern unsigned int BSTArray_Add_NiPointer_TESObjectREFR(CollectedActors *,
                                  RetainedActor *actor) throw();
struct ActorSearch {
  CollectedActors *output;
  const GetActorsFilter *predicate;
  void consider(Actor *const &actor) const throw() {
    Actor *tested = actor;
    if (predicate->accepts(tested)) {
      RetainedActor owned;
      if (tested)
        _InterlockedIncrement(&tested->references);
      owned.ptr = actor;
      BSTArray_Add_NiPointer_TESObjectREFR(output, &owned);
    }
  }
};
void ProcessLists_GetActorsWithinRangeOfPoint_GetActorsAsREFRsbyPtrFunctorFilter(ProcessLists &lists, const NiPoint3 &center, float radius,
                   ActorSearch &aVisitor) {
  for (ActorHandle handle : lists.highActors) {
    Actor *resolved = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, resolved);
    Actor *current = resolved;
    if (current) {
      float distance = (current->position - NiPoint3A(center)).lengthSquared();
      if (!(distance >= radius * radius) &&
          aVisitor.predicate->accepts(current)) {
        _InterlockedIncrement(&current->references);
        RetainedActor selected;
        current = resolved;
        selected.ptr = current;
        BSTArray_Add_NiPointer_TESObjectREFR(aVisitor.output, &selected);
      }
      current->release();
    }
  }
  Actor *player = pPlayer_2;
  float distance = (player->position - NiPoint3A(center)).lengthSquared();
  if (!(distance >= radius * radius)) {
    ActorPtr selected(player);
    aVisitor.consider(selected.ptr);
  }
}
}   // namespace ns_ProcessLists_GetActorsWithinRangeOfPoint_GetActorsAsREFRsbyPtrFunctorFilter

// @f4 0x140f17050  game/ai/ProcessLists.cpp:6143
namespace ns_ProcessLists_GetActorsWithinRangeOfPoint_GetActorsbyPtrFunctor {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }
  NiPoint3A operator-(const NiPoint3A &other) const {
    return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
  }
  float lengthSquared() const { return x * x + y * y + z * z; }
};
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long references;
  void release() throw() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};
struct TESObjectREFR : TESForm, BSHandleRefObject {
  char referenceState[0x90];
  NiPoint3A angle, position;
};
struct Actor : TESObjectREFR {};
struct ActorPtr {
  Actor *ptr;
  ActorPtr(Actor *actor) : ptr(actor) {
    if (ptr)
      _InterlockedIncrement(&ptr->references);
  }
  ~ActorPtr() throw() {
    if (ptr)
      ptr->release();
  }

private:
  ActorPtr(const ActorPtr &);
  ActorPtr &operator=(const ActorPtr &);
};
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &, Actor *&) throw();
extern Actor *pPlayer_2;
struct ActorHandles : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  const ActorHandle *begin() const {
    return empty() ? 0 : static_cast<ActorHandle *>(data);
  }
  const ActorHandle *end() const {
    return empty() ? 0 : static_cast<ActorHandle *>(data) + size;
  }
};

extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];
struct BSScrapArrayAllocator {
  ScrapHeap* scrapHeap;
  ActorPtr* data;
  unsigned capacity;
};
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase*, void*, unsigned, unsigned) throw();
struct ScrapFunctor {
  const void* const* vtable;
  BSScrapArrayAllocator* allocator;
};
template<class Allocator>
struct CollectedActors : Allocator {
  BSTArrayBase arrayBase;
  ActorPtr* appendSlot() {
    ScrapFunctor functor = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this };
    unsigned index = BSTArrayBase_AddUninitialized(&arrayBase, &functor, this->capacity, sizeof(ActorPtr));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    return index == unsigned(-1) ? 0 : &this->data[index];
  }
};
namespace {
template<class Allocator>
struct GetActorsbyPtrFunctor {
  CollectedActors<Allocator>& output;
};
}
struct ProcessLists {
  char processTimersAndFlags[0x40];
  ActorHandles highActors;
  template<class Visitor> void GetActorsWithinRangeOfPoint(const NiPoint3& arCenter, float afRadius, Visitor& aVisitor) const;
};
template<>
// src: PC_PDB_2019 0x140f17050
void ProcessLists::GetActorsWithinRangeOfPoint(const NiPoint3& arCenter, float afRadius,
                      GetActorsbyPtrFunctor<BSScrapArrayAllocator>& aVisitor) const {
  for (ActorHandle hactor : highActors) {
    Actor* spotherActor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hactor, spotherActor);
    Actor* current = spotherActor;
    if (current) {
      const NiPoint3A delta = current->position - NiPoint3A(arCenter);
      const float xSquared = delta.x * delta.x;
      float distance = xSquared + delta.y * delta.y + delta.z * delta.z;
      if (!(distance >= afRadius * afRadius)) {
        ActorPtr* slot = aVisitor.output.appendSlot();
        if (slot) {
          new (slot) ActorPtr(current);
          current = spotherActor;
          slot->ptr = current;
        }
      }
      current->release();
    }
  }
  Actor* player = pPlayer_2;
  float distance = (player->position - NiPoint3A(arCenter)).lengthSquared();
  if (!(distance >= afRadius * afRadius)) {
    ActorPtr selected(player);
    ActorPtr* slot = aVisitor.output.appendSlot();
    if (slot) {
      new (slot) ActorPtr(selected.ptr);
      slot->ptr = selected.ptr;
    }
  }
}
}   // namespace ns_ProcessLists_GetActorsWithinRangeOfPoint_GetActorsbyPtrFunctor

// @f4 0x140f17820  bscore/bstarrayalg.h:305
// A flat table of pointers with its element count at +0x18.  src: reasoned name
struct PointerTable {
    uint8_t pad00[0x08];   // +0x00
    void** items;          // +0x08
    uint8_t pad10[0x08];   // +0x10
    uint32_t count;        // +0x18
};

// Reports whether the table holds an entry equal to *key.  src: reasoned name
bool PointerTable_Contains(PointerTable* self, void** key)
{
    uint32_t count = self->count;
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
        if (self->items[i] == *key)
            index = i;
    }
    return index != 0xFFFFFFFF;
}

// @f4 0x140f17880  bscore/bstarrayalg.h:310
// Fixed-size pointer table with an inline element count.
struct SearchTable {
    void* unk00;
    const void** entries;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t count;
};

// Returns whether the table holds the given value.
bool SearchTableContains(const SearchTable* table, const void* value)  // src: reasoned name
{
    int found = -1;
    uint32_t i;
    for (i = 0; i < table->count && found == -1; ++i) {
        if (table->entries[i] == *reinterpret_cast<const void* const*>(value)) {
            found = static_cast<int>(i);
        }
    }
    return found != -1;
}

// @f4 0x140f178e0  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_BSTTuple_Actor_float_lambda_0877561c_BSScrapArrayAllocator {
uint32_t ArrayPartitionRecursive_lambda_0877561c(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_lambda_0877561c(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_BSTTuple_Actor_float_lambda_0877561c_BSScrapArrayAllocator(SortList* arArray, void* arFunctor)
{
    uint32_t count = arArray->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_lambda_0877561c(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_lambda_0877561c(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->count - 1)
                ArrayQuickSortRecursive_lambda_0877561c(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_BSTTuple_Actor_float_lambda_0877561c_BSScrapArrayAllocator

// @f4 0x140f17960  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_bd804c1c {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int ProcessLists_lambda_bd804c1c_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_bd804c1c(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = ProcessLists_lambda_bd804c1c_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_bd804c1c(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_bd804c1c

// @f4 0x140f17a70  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTTuple_Actor_float_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<Actor*,float>>: a BSTArray<BSTTuple<Actor*,float>, BSScrapArrayAllocator>.
class BSTTupleActorFloatScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleActorFloatScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleActorFloatScrapArray* BSTTupleActorFloatScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 16  /* sizeof(BSTTuple<Actor*,float>) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_Actor_float_ctor_uint

// @f4 0x140f17ae0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTTuple_Actor_bhkNPCollisionObject_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<Actor*,bhkNPCollisionObject*>>: a BSTArray<BSTTuple<Actor*,bhkNPCollisionObject*>, BSScrapArrayAllocator>.
class BSTTupleActorBhkNPCollisionObjectScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleActorBhkNPCollisionObjectScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleActorBhkNPCollisionObjectScrapArray* BSTTupleActorBhkNPCollisionObjectScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 16  /* sizeof(BSTTuple<Actor*,bhkNPCollisionObject*>) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_Actor_bhkNPCollisionObject_ctor

// @f4 0x140f17bd0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<Actor*,float>, BSScrapArrayAllocator>
class BSTTupleActorFloatScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleActorFloatScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleActorFloatScrapBSTArray* BSTTupleActorFloatScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 16  /* sizeof(BSTTuple<Actor*,float>) */);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_ctor_uint

// @f4 0x140f17c40  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<Actor*,bhkNPCollisionObject*>, BSScrapArrayAllocator>
class BSTTupleActorBhkNPCollisionObjectScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleActorBhkNPCollisionObjectScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleActorBhkNPCollisionObjectScrapBSTArray* BSTTupleActorBhkNPCollisionObjectScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 16  /* sizeof(BSTTuple<Actor*,bhkNPCollisionObject*>) */);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_ctor

// @f4 0x140f17cb0  bscore/BSTArray.inl:56
namespace ns_BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_ctor {
// One element of the array: two words.  src: reasoned name
struct ArrayEntry
{
    void* key;
    void* value;
};

// BSTArray<ArrayEntry, BSTArrayHeapAllocator>
struct EntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array with room for capacity elements.
EntryArray* BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_ctor(EntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(ArrayEntry));
    return array;
}
}   // namespace ns_BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_ctor

// @f4 0x140f17d10  bscore/BSTArray.inl:56
namespace ns_BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_ctor {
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
}   // namespace ns_BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_ctor

// @f4 0x140f17d70  bscore/BSTArray.inl:43
namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_ctor

// @f4 0x140f17d90  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_SyncQueueObj {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_SyncQueueObj(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_SyncQueueObj

// @f4 0x140f17e70  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSPointerHandle {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSPointerHandle(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSPointerHandle

// @f4 0x140f18070
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_Actor {
void BSTLocklessQueue_ObjQueueBase_ctor_Actor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_Actor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_Actor(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_Actor

// @f4 0x140f18260  bscore/bstlocklessqueue.h:193
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x4000];
    uint32_t count4000;
    char unknown4004[0x7c];
    uint32_t count4080;
    char unknown4084[0x7c];
    uint32_t count4100;
    char unknown4104[0x7c];
    uint32_t count4180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_Actor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_Actor()
{
    memset(data, 0, sizeof(data));
    count4000 = 0;
    count4100 = 0;
    count4080 = 0;
    count4180 = 0;
    return this;
}

// @f4 0x140f182b0  game/ai/ProcessLists.cpp:2540
namespace ns_ChangeProcessLevelFunctor_ctor {
struct ChangeProcessLevelFunctor;

struct ChangeProcessLevelFunctor
{
	unsigned __int64 ActorForTempchange_pScrapHeap;
	unsigned __int64 ActorForTempchange_pBuffer;
	unsigned int ActorForTempchange_uiAllocSize;
	char pad14[0x4];
	Member18_Object k18;
	unsigned char bStartOver;
	unsigned char bForceLastTimeSeen;
	unsigned char bChangeLevel;
};

void BSTArrayBase_ctor(void*);

ChangeProcessLevelFunctor* ChangeProcessLevelFunctor_ctor(ChangeProcessLevelFunctor* apThis, bool abChangeLevel, bool abForceLastSeenTime)
{
	apThis->ActorForTempchange_pScrapHeap = 0;
	apThis->ActorForTempchange_pBuffer = 0;
	apThis->ActorForTempchange_uiAllocSize = 0;
	BSTArrayBase_ctor(&apThis->k18);
	apThis->bForceLastTimeSeen = (unsigned char)((unsigned char)abForceLastSeenTime);
	apThis->bStartOver = 0;
	apThis->bChangeLevel = (unsigned char)((unsigned char)abChangeLevel);
	return apThis;
}
}   // namespace ns_ChangeProcessLevelFunctor_ctor

// @f4 0x140f18400  game/ai/ProcessLists.cpp:696
namespace ns_LowListIndex_ctor_float {
// BSPrecisionTimer::fFrequencyMS  // src: PDB 1.10.155
extern float BSPrecisionTimer_fFrequencyMS;

// LowListIndex static state  // src: PDB 1.10.155
extern float LowListIndex_Hour;         // Hour
extern float LowListIndex_Delta;         // Delta
extern unsigned char LowListIndex_bSleeping; // bSleeping
extern unsigned char LowListIndex_bTimeout; // bTimeout
extern long LowListIndex_Active;          // Active
extern unsigned __int64 LowListIndex_Timer; // Timer.iStartTime
extern unsigned __int64 LowListIndex_Timer_iTargetTime; // Timer.iTargetTime
extern unsigned LowListIndex_Timer_uiUpdateCount;      // Timer.uiUpdateCount
extern unsigned char LowListIndex_Timer_bStopped; // Timer.bStopped
extern unsigned LowListIndex_Wrapper;      // Wrapper.Index.Value
extern unsigned LowListIndex_Wrapper_Start;      // Wrapper.Start
extern unsigned LowListIndex_Wrapper_Count;      // Wrapper.Count
extern unsigned __int64 LowListIndex_StartEvent; // StartEvent.hEvent

// BSPrecisionTimer::GetTimer  // src: PDB 1.10.155
unsigned __int64 BSPrecisionTimer_GetTimer(void);

extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);

// LowListIndex::LowListIndex  // src: PDB 1.10.155
char* LowListIndex_ctor_float(char* thisPtr, float aTimeout, float aHour, bool abSleeping, float aDelta, unsigned int aCount)
{
    LowListIndex_Timer_uiUpdateCount = 0;
    LowListIndex_Timer_bStopped = 0;
    LowListIndex_Timer = BSPrecisionTimer_GetTimer();
    LowListIndex_Timer_iTargetTime = (__int64)(float)(BSPrecisionTimer_fFrequencyMS * aTimeout);
    _InterlockedIncrement(&LowListIndex_Active);

    unsigned int start = LowListIndex_Wrapper_Start;
    LowListIndex_Hour = aHour;
    LowListIndex_Delta = aDelta;
    if (LowListIndex_Wrapper_Start >= aCount)
        start = 0;
    LowListIndex_Wrapper_Count = aCount;
    LowListIndex_Wrapper = 0;
    LowListIndex_bSleeping = abSleeping;
    LowListIndex_bTimeout = 0;
    LowListIndex_Wrapper_Start = start;
    SetEvent((void*)LowListIndex_StartEvent);
    return thisPtr;
}
}   // namespace ns_LowListIndex_ctor_float

// @f4 0x140f184d0  game/ai/ProcessLists.cpp:682
namespace ns_LowListIndex_ctor_ProcessLists {
class LowListIndex;
extern long LowListIndex_Active;
extern HANDLE LowListIndex_StartEvent;

void* LowListIndex_ctor_ProcessLists(LowListIndex* object)
{
    InterlockedIncrement(&LowListIndex_Active);
    WaitForSingleObjectEx(LowListIndex_StartEvent, 0xffffffff, FALSE);
    return object;
}
}   // namespace ns_LowListIndex_ctor_ProcessLists

// @f4 0x140f18640
namespace ns_BSScrapArray_BSTTuple_Actor_float_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTTuple_Actor_float_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTTuple_Actor_float_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTTuple_Actor_float_dtor

// @f4 0x140f18670
namespace ns_BSScrapArray_BSTTuple_Actor_bhkNPCollisionObject_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTTuple_Actor_bhkNPCollisionObject_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTTuple_Actor_bhkNPCollisionObject_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTTuple_Actor_bhkNPCollisionObject_dtor

// @f4 0x140f186a0  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_Actor_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_Actor_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_Actor_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_Actor_dtor

// @f4 0x140f18740  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_MuzzleFlash_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_MuzzleFlash_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_MuzzleFlash_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_MuzzleFlash_dtor

// @f4 0x140f187e0  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor {
// Memory manager state used by the block deallocator.
extern unsigned char MemoryManager_Instance_cbuffer[];  // MemoryManager singleton storage
extern unsigned int MemoryManager_Instance_uiinitFence;     // allocator initialization fence

void MemoryManager_UpdateInitState(void* apManager, unsigned int* apInitFence);
void MemoryManager_Deallocate(void* apManager, void* apBlock, bool abFree);

// BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> stored in each node.  // src: PDB 1.10.155
struct BSSimpleListItem  // src: PDB 1.10.155
{
    unsigned int iBits;
};

// Singly linked list node holding one pointer handle.  // src: PDB 1.10.155
struct BSSimpleList  // src: PDB 1.10.155
{
    BSSimpleListItem m_item;
    BSSimpleList* m_pkNext;
};

// Destroys the chain hanging off the head node and clears the head's item.
void BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor(BSSimpleList* apList)
{
    while (apList->m_pkNext)
    {
        BSSimpleList* pNext = apList->m_pkNext->m_pkNext;
        apList->m_pkNext->m_pkNext = nullptr;

        BSSimpleList* pNode = apList->m_pkNext;
        if (pNode)
        {
            BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor(pNode);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pNode, false);
        }

        apList->m_pkNext = pNext;
    }

    apList->m_item.iBits = 0;
}
}   // namespace ns_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor

// @f4 0x140f18880  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_dtor

// @f4 0x140f188b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_dtor

// @f4 0x140f188e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_dtor {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

struct Reference
{
    uint8_t           unk00[0x20];
    BSHandleRefObject handleRef; // 0x20
};

struct Item
{
    Reference* reference; // 0x00
    uint64_t             unk08;
};

void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

struct Array : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_dtor();
};

// Destructor: releases every item's reference and frees the storage.
void Array::BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_dtor()
{
    if (data)
    {
        Item* item = static_cast<Item*>(data);
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
                if (item->reference)
                {
                    BSHandleRefObject* counted = &item->reference->handleRef;
                    if (((_InterlockedExchangeAdd(&counted->refCount, -1) - 1) & 0x3FF) == 0)
                    {
                        counted->DeleteThis();
                    }
                }
                ++item;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_dtor

// @f4 0x140f18960  bscore/BSTArray.inl:155
namespace ns_BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_dtor {
struct ProcessListJobs_MFJobData;  // ProcessListJobs::MFJobData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ProcessListJobs::MFJobData, BSTArrayHeapAllocator>
struct ProcessListJobs_MFJobDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ProcessListJobs_MFJobDataArray::BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_dtor

// @f4 0x140f189a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_dtor {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_DestructItems_PackageLocationsAwaitingPaths(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_dtor(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		BSTArray_DestructItems_PackageLocationsAwaitingPaths(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	BSTArrayBase_dtor(&apThis->kBase);
	BSTArrayHeapAllocator_dtor(&apThis->kAlloc);
}
}   // namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_dtor

// @f4 0x140f189e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_SyncQueueObj {
struct SyncQueueObj
{
    virtual ~SyncQueueObj();

    volatile long refCount; // 0x08
};

void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

// An array of counted pointers.
struct Array : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_dtor_SyncQueueObj();
};

// Destructor: releases every element and frees the storage.
void Array::BSTArray_dtor_SyncQueueObj()
{
    if (data)
    {
        SyncQueueObj** element = static_cast<SyncQueueObj**>(data);
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
            SyncQueueObj* object = *element;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
            {
                delete object;
            }
                ++element;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_SyncQueueObj

// @f4 0x140f18ae0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaScrapAlloc {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor_BSPointerHandle(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_dtor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaScrapAlloc

// @f4 0x140f18c70
namespace ns_ChangeProcessLevelFunctor_dtor {
struct ChangeProcessLevelFunctor {
    void* ActorForTempchange_pScrapHeap;
    void* ActorForTempchange_pBuffer;
    uint32_t ActorForTempchange_uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void ChangeProcessLevelFunctor_dtor();
};

void BSScrapArrayAllocator_Deallocate(ChangeProcessLevelFunctor* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void ChangeProcessLevelFunctor::ChangeProcessLevelFunctor_dtor()
{
    if (ActorForTempchange_pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_ChangeProcessLevelFunctor_dtor

// @f4 0x140f18cf0
namespace ns_PackageLocationsAwaitingPaths_dtor {
struct BSActorPathingMessageQueue {
    volatile long refCount;
};

struct PathingRequestClosePoint {
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;
};

struct PackageLocationsAwaitingPaths {
    void* unk00;
    PathingRequestClosePoint* spRequest;
    BSActorPathingMessageQueue* spMessageQueue;
};

void BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue* entry, uint32_t flags);

// Drops the holder's references to its string entry and its object.
void PackageLocationsAwaitingPaths_dtor(PackageLocationsAwaitingPaths* holder)
{
    BSActorPathingMessageQueue* entry = holder->spMessageQueue;
    if (entry && _InterlockedDecrement(&entry->refCount) == 0)
        BSActorPathingMessageQueue_scalar_deleting_dtor(entry, 1);
    PathingRequestClosePoint* object = holder->spRequest;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis(1);
}
}   // namespace ns_PackageLocationsAwaitingPaths_dtor

// @f4 0x140f18d80  bscore/bsautolock.h:118
// Holds a locked BSSpinLock pointer; assigning a different lock locks the new one and releases the old one.
struct LockRef
{
    LockRef* BSAutoLock_BSSpinLock_BSAutoLockDefaultPolicy_operator_assign(BSSpinLock* newLock);

    BSSpinLock* lock;
};

LockRef* LockRef::BSAutoLock_BSSpinLock_BSAutoLockDefaultPolicy_operator_assign(BSSpinLock* newLock)
{
    if (newLock != lock)
    {
        newLock->Lock();
        if (lock)
            lock->Unlock();
        lock = newLock;
    }
    return this;
}

// @f4 0x140f19090  game/ai/ProcessLists.cpp:6265
namespace ns_GetActorsAsREFRsbyPtrFunctorFilter_BSScrapArrayAllocator_operator_call {
class GetActorsFilter {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t IsValid(uint64_t) = 0;
};
uint64_t BSTArray_Add_NiPointer_TESObjectREFR(uint64_t, uint64_t);
struct InterlockedWord4At28 {
    uint8_t precedingFields[40];
    volatile long value;
};

uint64_t GetActorsAsREFRsbyPtrFunctorFilter_BSScrapArrayAllocator_operator_call(uint64_t self, uint64_t aspActor)
{
    uint64_t outputValue1;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(aspActor);
    const uint64_t callResult261 = reinterpret_cast<GetActorsFilter*>(value131)->IsValid(value231);
    if (static_cast<uint8_t>(callResult261) == 0) {
        return callResult261;
    } else {
        const uint64_t value331 = *reinterpret_cast<const uint64_t*>(aspActor);
        if (!(value331 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At28*>(value331)->value);
        }
        const uint64_t value451 = *reinterpret_cast<const uint64_t*>(self);
        outputValue1 = value331;
        const uint64_t callResult581 = BSTArray_Add_NiPointer_TESObjectREFR(value451, reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult581;
    }
}
}   // namespace ns_GetActorsAsREFRsbyPtrFunctorFilter_BSScrapArrayAllocator_operator_call

// @f4 0x140f190f0  game/ai/ProcessLists.cpp:6245
namespace ns_GetActorsbyPtrFunctorFilter_BSScrapArrayAllocator_operator_call {
extern "C" void BSTArray_NiPointer_Actor_BSScrapArrayAllocator_Add(void* self, void* arg);

struct Obj {
    void* unk00;
    void* unk08;
};

struct Vtbl {
    void* unk00;
    bool (*fn08)(void* self, void* arg);
};

extern "C" void GetActorsbyPtrFunctorFilter_BSScrapArrayAllocator_operator_call(Obj* self, void* aspActor)
{
    void* inner = self->unk08;
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(inner);
    void* a = *reinterpret_cast<void**>(aspActor);
    if (vtbl->fn08(inner, a)) {
        BSTArray_NiPointer_Actor_BSScrapArrayAllocator_Add(self->unk00, aspActor);
    }
}
}   // namespace ns_GetActorsbyPtrFunctorFilter_BSScrapArrayAllocator_operator_call

// @f4 0x140f19130  game/ai/ProcessLists.cpp:2543
namespace ns_ChangeProcessLevelFunctor_operator_call {
// src: PC_PDB_2019 0x140f19130

namespace
{
struct TopicRefCounted { void** vtable; long refCount; };
struct Topic {
    void* vtable;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t marker;
    uint8_t unk1b;
    uint8_t unk1c;
    uint8_t unk1d;
    uint8_t unk1e;
    uint8_t unk1f;
    TopicRefCounted ref;
    uint64_t pad[0x5a];
    void* unk300;
};
struct Context { uint64_t unk00, unk08, unk10, unk18; uint8_t flag20, flag21, flag22; };
struct CheckResult { uint8_t unk00; };
struct QueryResult { uint8_t unk00; };
struct FoundRef { Topic* topic; };
struct Sink;

extern Topic* pPlayer_2;
extern Topic* TESObjectREFR_pPlayerRefr;
extern Sink* BSTSingletonSDMBase_pinstanceS_ProcessLists;

void Actor_SetLastSeenTime(Topic*, unsigned int);
bool Actor_ChangeProcessLevel_bool(Topic*, CheckResult*, bool, uint32_t);
void Actor_MovetoLow(Topic*, int);
int Actor_GetCurrentProcessType(Topic*);
void* Actor_GetActorHandle(Topic*, QueryResult*);
void ProcessLists_RemoveReference(Sink*, void*, int);
void Actor_DeleteCurrentProcess(Topic*);
void BSTArray_Actor_BSScrapArrayAllocator_Add_NiPointer_Actor(Context*, FoundRef*);
}

int ChangeProcessLevelFunctor_operator_call(Context* context, Topic** handle)
{
    int result = 1;
    CheckResult checkResult;
    QueryResult queryResult;
    FoundRef foundRef;

    Topic* candidate = *handle;
    if (candidate != 0)
    {
        Topic* found = candidate->marker == 0x41 ? candidate : 0;
        if (found != 0)
        {
            _InterlockedIncrement(&found->ref.refCount);
            if (context->flag21)
                Actor_SetLastSeenTime(found, 0xffffffffu);

            if (context->flag22)
            {
                uint32_t flags = found->flags;
                uint8_t bits = (uint8_t)(flags >> 5);
                if ((bits & result) != 0 || ((uint8_t)(flags >> 11) & result) != 0)
                {
                    if (found->unk300 != 0)
                    {
                        Actor_MovetoLow(found, 0);
                        Sink* sink = BSTSingletonSDMBase_pinstanceS_ProcessLists;
                        int code = Actor_GetCurrentProcessType(found);
                        void* data = Actor_GetActorHandle(found, &queryResult);
                        ProcessLists_RemoveReference(sink, data, code);
                        Actor_DeleteCurrentProcess(found);
                    }
                }
                else
                {
                    if (found != pPlayer_2 && found->unk300 != 0)
                    {
                        if (!Actor_ChangeProcessLevel_bool(found, &checkResult, result != 0, 0))
                        {
                            result = 0;
                            context->flag20 = true;
                        }
                    }
                }
            }
            else
            {
                if (found != TESObjectREFR_pPlayerRefr)
                {
                    _InterlockedIncrement(&found->ref.refCount);
                    foundRef.topic = found;
                    BSTArray_Actor_BSScrapArrayAllocator_Add_NiPointer_Actor(context, &foundRef);
                }
            }

            TopicRefCounted* ref = &found->ref;
            uint32_t previous = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
            if ((previous & 0x3ff) == 0)
                ((void (*)(TopicRefCounted*))ref->vtable[1])(ref);
        }
    }
    return result;
}
}   // namespace ns_ChangeProcessLevelFunctor_operator_call

// @f4 0x140f19280  game/ai/ProcessLists.cpp:5021
namespace ns_CountSavedTempEffectsVisitor_operator_call {
struct Arg1;
class BSTempEffect;
struct Object;

struct Arg1
{
	BSTempEffect* p0;
};

class BSTempEffect
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual void IsGeometry();
	virtual void IsTriStrips();
	virtual void IsTriShape();
	virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape();
	virtual void IsSubIndexTriShape();
	virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape();
	virtual void IsParticlesGeom();
	virtual void IsParticleSystem();
	virtual void IsLinesGeom();
	virtual void IsLight();
	virtual void IsBhkNiCollisionObject();
	virtual void IsBhkBlendCollisionObject();
	virtual void IsBhkRigidBody();
	virtual void IsBhkLimitedHingeConstraint();
	virtual void IsbhkNPCollisionObject();
	virtual void CreateClone();
	virtual void LoadBinary();
	virtual void LinkObject();
	virtual void RegisterStreamables();
	virtual void SaveBinary();
	virtual void IsEqual();
	virtual void ProcessClone();
	virtual void PostLinkObject();
	virtual void StreamCanSkip();
	virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize();
	virtual void GetGroup();
	virtual void SetGroup();
	virtual void IsNiControllerManager();
	virtual void Initialize();
	virtual void Attach();
	virtual void Detach();
	virtual void Update();
	virtual void Get3D();
	virtual unsigned char GetManagerHandlesSaveLoad();
};

struct Object
{
	unsigned int u0;
};

unsigned int CountSavedTempEffectsVisitor_operator_call(Object* apThis, Arg1* arItem)
{
	unsigned char r0 = arItem->p0->GetManagerHandlesSaveLoad();
	if ((unsigned char)r0)
	{
	++apThis->u0;
	}
	return BSContainer::Continue;
}
}   // namespace ns_CountSavedTempEffectsVisitor_operator_call

// @f4 0x140f192b0  game/ai/ProcessLists.cpp:434
namespace ns_DetachTempEffectFunctor_operator_call {
extern "C" void TaskQueueInterface_QueueDetachTempEffect(void* self);
extern "C" void* TaskQueueInterface_pInstance;

struct Vtbl {
    uint8_t unk00[0x150];
    void* (__fastcall* fn150)(void* self);
};

struct Obj {
    Vtbl* vtable;
};

extern "C" int DetachTempEffectFunctor_operator_call(uint8_t* self, Obj* apEffect)
{
    if (apEffect != nullptr) {
        if (*self != 0) {
            apEffect->vtable->fn150(apEffect);
            return BSContainer::Continue;
        }
        TaskQueueInterface_QueueDetachTempEffect(TaskQueueInterface_pInstance);
    }
    return BSContainer::Continue;
}
}   // namespace ns_DetachTempEffectFunctor_operator_call

// @f4 0x140f192f0  game/ai/ProcessLists.cpp:363
namespace ns_FindTempEffectFunctor_operator_call {
typedef uint64_t (*MemberCallback_28)(uint64_t);

uint64_t FindTempEffectFunctor_operator_call(uint64_t arg1, uint64_t apEffect)
{
    if (!(apEffect == 0)) {
        const uint32_t value211 = *reinterpret_cast<const uint32_t*>(arg1);
        const uint32_t value231 = *reinterpret_cast<const uint32_t*>(apEffect + 0x28);
        if (!(value231 != value211)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x10) = apEffect;
        } else {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(apEffect);
            const uint64_t callResult401 = (*reinterpret_cast<const MemberCallback_28*>(value341 + 0x178))(apEffect);
            if (!(static_cast<uint32_t>(callResult401) != 9)) {
                const uint32_t value511 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
                const uint32_t value541 = *reinterpret_cast<const uint32_t*>(apEffect + 0x38);
                if (!(value541 != value511)) {
                    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                    const uint64_t value631 = *reinterpret_cast<const uint64_t*>(apEffect + 0xb8);
                    if (!(value631 != value591)) {
                        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = apEffect;
                    }
                }
            }
        }
    }
    const uint64_t value831 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return static_cast<uint8_t>(value831 == static_cast<uint64_t>(0));
}
}   // namespace ns_FindTempEffectFunctor_operator_call

// @f4 0x140f19350  game/ai/ProcessLists.cpp:5072
struct Cls_rdi {
    void* ptr;
};

struct Cls_rbx {
    void* ptr;
};

extern "C" int FinishLoadTempEffectVisitor_operator_call(Cls_rdi* a, Cls_rbx* b)
{
    void* obj = b->ptr;
    void** vtbl = *reinterpret_cast<void***>(obj);
    typedef bool (*Fn168)(void*);
    bool result = reinterpret_cast<Fn168>(vtbl[0x168 / 8])(obj);
    if (result) {
        void* obj2 = b->ptr;
        void* arg = a->ptr;
        void** vtbl2 = *reinterpret_cast<void***>(obj2);
        typedef void (*Fn190)(void*, void*);
        reinterpret_cast<Fn190>(vtbl2[0x190 / 8])(obj2, arg);
    }
    return 1;
}

// @f4 0x140f193e0  game/ai/ProcessLists.cpp:6432
namespace ns_MovementControllerAIAdapter_operator_call {
// MovementControllerAIAdapter_operator_call: calls virtual function 1 of the object held at +0x08.
// src: reasoned (name unknown)
class IMovementControllerFunctor {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object {
    uint64_t unk00;  // 00
    IMovementControllerFunctor* inner;  // 08

    void MovementControllerAIAdapter_operator_call();
};

void Object::MovementControllerAIAdapter_operator_call()
{
    inner->Unk01();
}
}   // namespace ns_MovementControllerAIAdapter_operator_call

// @f4 0x140f193f0  game/ai/ProcessLists.cpp:264
struct Cls {
    void* vtable;
};

extern "C" int PopMatchingEffectsFunctor_operator_call(Cls* self, Cls* other)
{
    if (other != nullptr) {
        typedef bool (*Fn1a8)(void*);
        if (reinterpret_cast<Fn1a8>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other->vtable) + 0x1a8))(other)) {
            typedef bool (*Fn1b0)(void*, void*);
            if (reinterpret_cast<Fn1b0>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other->vtable) + 0x1b0))(other, self->vtable)) {
                typedef void (*Fn1c0)(void*);
                reinterpret_cast<Fn1c0>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other->vtable) + 0x1c0))(other);
            }
        }
    }
    return 1;
}

// @f4 0x140f19540  game/ai/ProcessLists.cpp:242
namespace ns_PushMatchingEffectsFunctor_operator_call {
typedef uint64_t (*MemberCallback_1b)(uint64_t);
typedef uint64_t (*MemberCallback_2e)(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback_3e)(uint64_t);

uint32_t PushMatchingEffectsFunctor_operator_call(uint64_t arg1, uint64_t apEffect)
{
    if (!(apEffect == 0)) {
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(apEffect);
        const uint64_t callResult271 = (*reinterpret_cast<const MemberCallback_1b*>(value211 + 0x1a8))(apEffect);
        if (!(static_cast<uint8_t>(callResult271) == 0)) {
            const uint64_t value371 = *reinterpret_cast<const uint64_t*>(apEffect);
            const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t callResult461 = (*reinterpret_cast<const MemberCallback_2e*>(value371 + 0x1b0))(apEffect, value401);
            if (!(static_cast<uint8_t>(callResult461) == 0)) {
                const uint64_t value561 = *reinterpret_cast<const uint64_t*>(apEffect);
                (*reinterpret_cast<const MemberCallback_3e*>(value561 + 0x1b8))(apEffect);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PushMatchingEffectsFunctor_operator_call

// @f4 0x140f195d0  game/ai/ProcessLists.cpp:5045
namespace ns_SaveTempEffectVisitor_operator_call {
typedef uint64_t (*MemberCallback_16)(uint64_t);
typedef uint64_t (*MemberCallback_26)(uint64_t);
uint64_t BGSSaveGameBuffer_SaveDataEndian(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);
typedef uint64_t (*MemberCallback_57)(uint64_t, uint64_t);

uint32_t SaveTempEffectVisitor_operator_call(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(value131);
    const uint64_t callResult221 = (*reinterpret_cast<const MemberCallback_16*>(value191 + 0x168))(value131);
    if (!(static_cast<uint8_t>(callResult221) == 0)) {
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t value351 = *reinterpret_cast<const uint64_t*>(value321);
        const uint64_t callResult381 = (*reinterpret_cast<const MemberCallback_26*>(value351 + 0x178))(value321);
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1);
        outputValue1 = static_cast<uint32_t>(callResult381);
        BGSSaveGameBuffer_SaveDataEndian(value441, reinterpret_cast<uintptr_t>(&outputValue1), 4, 4, 0);
        const uint64_t value781 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t value811 = *reinterpret_cast<const uint64_t*>(value781);
        const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg1);
        (*reinterpret_cast<const MemberCallback_57*>(value811 + 0x180))(value781, value841);
    }
    return BSContainer::Continue;
}
}   // namespace ns_SaveTempEffectVisitor_operator_call

// @f4 0x140f19640  game/ai/ProcessLists.cpp:410
namespace ns_SuspendReferenceTempEffectFunctor_operator_call {
struct ReferenceEffect
{
    virtual void v00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v03();
    virtual void v04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void Initialize(); virtual void Attach(); virtual void Detach(); virtual void Update();
    virtual void Get3D(); virtual void GetManagerHandlesSaveLoad(); virtual void GetClearWhenCellIsUnloaded();
    virtual int GetType();
    virtual void SaveGame(); virtual void LoadGame(); virtual void FinishLoadGame(); virtual void IsInterfaceEffect();
    virtual void SetInterfaceEffect(); virtual void GetStackable(); virtual void GetStackableMatch(); virtual void Push();
    virtual void Pop(); virtual void HandleDeferredDeleteImpl(); virtual void Init();
    virtual void Action();
    char pad[0x38 - 8];
    int hTarget;
};

struct Closure
{
    int target;
};

int SuspendReferenceTempEffectFunctor_operator_call(Closure* c, ReferenceEffect* apEffect)
{
    if (apEffect && (apEffect->GetType() == 9 || apEffect->GetType() == 10) && apEffect->hTarget == c->target)
        apEffect->Action();
    return BSContainer::Continue;
}
}   // namespace ns_SuspendReferenceTempEffectFunctor_operator_call

// @f4 0x140f197e0
namespace ns_BSSimpleList_Actor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSSimpleList_Actor_RemoveAll(void*, int, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSSimpleList_Actor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSSimpleList_Actor_RemoveAll(apArg1, 0, 0);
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
}   // namespace ns_BSSimpleList_Actor_scalar_deleting_dtor

// @f4 0x140f19840
namespace ns_BSSimpleList_MuzzleFlash_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSSimpleList_MuzzleFlash_RemoveAll(void*, int, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSSimpleList_MuzzleFlash_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSSimpleList_MuzzleFlash_RemoveAll(apArg1, 0, 0);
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
}   // namespace ns_BSSimpleList_MuzzleFlash_scalar_deleting_dtor

// @f4 0x140f198a0
namespace ns_BSSimpleList_scalar_deleting_dtor_Actor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll(void*, int, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSSimpleList_scalar_deleting_dtor_Actor(void* apArg1, int apArg2)
{
    BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll(apArg1, 0, 0);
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
}   // namespace ns_BSSimpleList_scalar_deleting_dtor_Actor

// @f4 0x140f19900
namespace ns_BSTSmartPointer_scalar_deleting_dtor_SyncQueueObj {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTSmartPointer_scalar_deleting_dtor_SyncQueueObj(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_SyncQueueObj

// @f4 0x140f19970
namespace ns_ProcessListJobs_ActorProcessData_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

typedef void (*FUN_VTABLE_DTOR)(void*);

struct Actor {
    void** vtable;
    volatile long refCount;
};

struct ActorProcessData {
    Actor* spActor;
};

extern "C" ActorProcessData* ProcessListJobs_ActorProcessData_scalar_deleting_dtor(ActorProcessData* self, int flags)
{
    Actor* obj = self->spActor;
    if (obj != nullptr) {
        Actor* base = reinterpret_cast<Actor*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR dtor =
                reinterpret_cast<FUN_VTABLE_DTOR>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_ProcessListJobs_ActorProcessData_scalar_deleting_dtor

// @f4 0x140f199f0
namespace ns_IMovementFormIDManager_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

extern char IMovementFormIDManager_vftable[];
extern char* BSTSingletonExplicit_IMovementFormIDManager_QinstancePtr_pInstanceS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* IMovementFormIDManager_scalar_deleting_dtor(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<char**>(arg0) = IMovementFormIDManager_vftable;
    BSTSingletonExplicit_IMovementFormIDManager_QinstancePtr_pInstanceS = 0;
    if ((arg1 & 1) != 0) {
        int value1 = MemoryManager_Instance_uiinitFence;
        if (value1 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace ns_IMovementFormIDManager_scalar_deleting_dtor

// @f4 0x140f19a50
namespace ns_MovementControllerAIAdapter_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

class IMovementControllerNPCFunctor
{
public:
    virtual ~IMovementControllerNPCFunctor() {}
    virtual void Invoke() = 0;
};

class MovementControllerAIAdapter : public IMovementControllerNPCFunctor
{
public:
    virtual ~MovementControllerAIAdapter() {}
    virtual void Invoke() {}
};

MovementControllerAIAdapter* MovementControllerAIAdapter_scalar_deleting_dtor(MovementControllerAIAdapter* adapter, unsigned int flags)
{
    adapter->IMovementControllerNPCFunctor::~IMovementControllerNPCFunctor();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, adapter, false);
    }
    return adapter;
}
}   // namespace ns_MovementControllerAIAdapter_scalar_deleting_dtor

// @f4 0x140f19aa0
namespace ns_PackageLocationsAwaitingPaths_scalar_deleting_dtor {
struct PackageLocationsAwaitingPaths;
struct BSActorPathingMessageQueue;
struct PathingRequestClosePoint;

struct PackageLocationsAwaitingPaths
{
    uint8_t pad0[0x8];
    PathingRequestClosePoint* spRequest_pPtr; // +0x8
    BSActorPathingMessageQueue* spMessageQueue; // +0x10
};

struct BSActorPathingMessageQueue
{
    int uiRefCount; // +0x0
};

struct PathingRequestClosePoint
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSActorPathingMessageQueue_scalar_deleting_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PackageLocationsAwaitingPaths_scalar_deleting_dtor(PackageLocationsAwaitingPaths* apArg1, int apArg2)
{
    if (apArg1->spMessageQueue != 0)
    {
        void* value = apArg1->spMessageQueue;
        if (_InterlockedDecrement((long*)&apArg1->spMessageQueue->uiRefCount) == 0)
        {
            BSActorPathingMessageQueue_scalar_deleting_dtor(value, 1);
        }
    }
    if (apArg1->spRequest_pPtr != 0)
    {
        PathingRequestClosePoint* value2 = apArg1->spRequest_pPtr;
        if (_InterlockedDecrement((long*)&apArg1->spRequest_pPtr->uiRefCount) == 0)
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
}   // namespace ns_PackageLocationsAwaitingPaths_scalar_deleting_dtor

// @f4 0x140f19b30
namespace ns_ProcessListMovementInterface_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

class IMovementFormIDManager;
extern IMovementFormIDManager* BSTSingletonExplicit_IMovementFormIDManager_QinstancePtr_pInstanceS;

class IMovementFormIDManager
{
public:
    virtual ~IMovementFormIDManager() throw()
    {
        BSTSingletonExplicit_IMovementFormIDManager_QinstancePtr_pInstanceS = 0;
    }

    IMovementFormIDManager* ProcessListMovementInterface_scalar_deleting_dtor(uint32_t flags);
};

IMovementFormIDManager* IMovementFormIDManager::ProcessListMovementInterface_scalar_deleting_dtor(uint32_t flags)
{
    this->IMovementFormIDManager::~IMovementFormIDManager();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ProcessListMovementInterface_scalar_deleting_dtor

// @f4 0x140f19b90
namespace ns_ProcessLists_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ProcessLists;

void ProcessLists_dtor(ProcessLists* object);  // ProcessLists's destructor

// src: RTTI (slot 0 of ProcessLists's vtable, .?AVProcessLists@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ProcessLists* object, unsigned int flags)
{
    ProcessLists_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ProcessLists_scalar_deleting_dtor

// @f4 0x140f19c00  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Add {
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
	unsigned int u8;
};

struct Elem2_8
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
};

unsigned int BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Add(Object* apThis, Arg1* amValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, capacity2, 0x10);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = amValue->u0;
	v1->u8 = amValue->u8;
	}
	return r0;
}
}   // namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Add

// @f4 0x140f19c60  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_Add {
// The same machine code as BSTArray<`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData,BSScrapArrayAllocator>::Add(`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData&&) (0x1403d7ac0); the declarations below are named after that copy's types.

// `TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData {
    TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData(const TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData, BSScrapArrayAllocator>
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_Add(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap::BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_Add(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData));
    new (&static_cast<TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData*>(data)[index]) TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData(amValue);
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_Add

// @f4 0x140f19cc0  bscore/BSTArray.inl:616
namespace ns_BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_Add {

// NiPointer<Actor>: one raw pointer member; its default constructor clears it.
// src: PDB 1.10.155
struct NiPointer
{
    Actor* pObject;
};

// ProcessListJobs::ActorProcessData  src: PDB 1.10.155
struct ActorProcessData
{
    NiPointer spActor;
    float fDelta;
    bool bRunMovement;
};

// BSTArray<ProcessListJobs::ActorProcessData, BSTArrayHeapAllocator>: the heap block, then the element count.
// src: PDB 1.10.155
struct ActorProcessArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<ProcessListJobs::ActorProcessData, BSTArrayHeapAllocator>::Add  src: PDB 1.10.155
uint32_t BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_Add(ActorProcessArray* this_)
{
    uint32_t allocSize = this_->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&this_->allocator);
    uint32_t index = this_->base.AddUninitialized(functor, allocSize, sizeof(ActorProcessData));
    if (index != 0xFFFFFFFFu)
    {
        ActorProcessData* element = &((ActorProcessData*)this_->allocator.data)[index];
        if (element)
        {
            element->spActor.pObject = 0;
            element->fDelta = 0.0f;
            element->bRunMovement = false;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_Add

// @f4 0x140f19d20  bscore/BSTArray.inl:584
namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_Add {
struct PathingRequestClosePoint
{
    void* pad00;
    uint32_t uiRefCount;      // 0x08
};

struct BSActorPathingMessageQueue
{
    uint32_t uiRefCount;      // 0x00
};

struct PtrA
{
    PtrA(const PtrA& other) : ptr(other.ptr)
    {
        if (other.ptr)
            _InterlockedIncrement((long*)&other.ptr->uiRefCount);
    }
    PathingRequestClosePoint* ptr;
};

struct PtrB
{
    PtrB(const PtrB& other) : ptr(other.ptr)
    {
        if (other.ptr)
            _InterlockedIncrement((long*)&other.ptr->uiRefCount);
    }
    BSActorPathingMessageQueue* ptr;
};

struct PackageLocationsAwaitingPaths
{
    PackageLocationsAwaitingPaths(const PackageLocationsAwaitingPaths& other) : id(other.id), first(other.first), second(other.second) {}

    uint32_t id;                        // 0x00
    PtrA first;               // 0x08
    PtrB second;              // 0x10
};

struct Array : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

uint32_t BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_Add(Array* array, const PackageLocationsAwaitingPaths* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t capacity = array->capacity;
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(PackageLocationsAwaitingPaths));
    if (index != 0xffffffff)
        new ((PackageLocationsAwaitingPaths*)array->data + index) PackageLocationsAwaitingPaths(*aValue);
    return index;
}
}   // namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_Add

// @f4 0x140f19db0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_SyncQueueObj {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_SyncQueueObj(CountedArray* array, Counted** aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
            if (*aValue) {
                _InterlockedIncrement((&(*aValue)->refCount));
            }
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_SyncQueueObj

// @f4 0x140f19e20  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Add {


// BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>
struct BSTempEffectNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<BSTempEffect>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTempEffectNiPtrArray::Add(const NiPointer<BSTempEffect>& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<BSTempEffect>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<BSTempEffect>*>(data)[index]) NiPointer<BSTempEffect>(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Add

// @f4 0x140f19e90  bscore/BSTObjectArena.h:185
void* BSTObjectArena_Reserve_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaScrapAlloc(void*, void*);

int BSTObjectArena_Add_ProcessLists(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaScrapAlloc(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}

// @f4 0x140f19ec0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_Actor {
struct LockFreeQueue {
    void* items[0x800];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_Actor(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_Actor(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7ff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7ff] = apElement;
    long tail = writeTail;
    if (items[tail & 0x7ff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7ff]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_Actor

// @f4 0x140f19f90  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_MuzzleFlash_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_MuzzleFlash_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_MuzzleFlash_AddHead

// @f4 0x140f1a030  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_AddHead {
extern "C" uint64_t MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;

extern "C" void* MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);

struct Node
{
    uint32_t value;
    uint32_t unk04;
    Node* next;
};

struct SourceValue
{
    uint32_t value;
};

typedef Node* (*Callback)(uint32_t* value, void* arg);

void BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_AddHead(Node* object, SourceValue* source, Callback apAllocateFn, void* apArg)
{
    uint32_t initial = source->value;

    if (initial == 0)
        return;

    uint32_t currentValue = object->value;
    if (currentValue == 0)
    {
        object->value = source->value;
        return;
    }

    Node* node;
    if (apAllocateFn != 0)
    {
        uint32_t local = currentValue;
        node = apAllocateFn(&local, apArg);
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        node = (Node*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
        if (node != 0)
        {
            node->value = object->value;
            (&node->next)[0] = 0;
        }
        else
            node = 0;
    }

    node->next = object->next;
    object->next = node;
    object->value = source->value;
}
}   // namespace ns_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_AddHead

// @f4 0x140f1a0d0  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_Actor_AddTail {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode {
    explicit ListNode(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode* next;  // 08

    void BSSimpleList_Actor_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_Actor_AddTail(void* const& value, ListNode* (*apAllocateFn)(void* value, void* apArg), void* apArg)
{
    if (value == NULL)
    {
        return;
    }
    ListNode* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (apAllocateFn != NULL)
        {
            node->next = apAllocateFn(value, apArg);
            return;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ListNode), 0, false);
        node->next = memory ? new (memory) ListNode(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace ns_BSSimpleList_Actor_AddTail

// @f4 0x140f1a1a0  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_AddTail {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// A handle to an actor (BSPointerHandle<Actor>).  src: PC_PDB_2019 (class name)
class ActorHandle {
public:
    ActorHandle() {}
    ActorHandle(const ActorHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    operator bool() const { return uiHandle != 0; }

    uint32_t uiHandle;
};

typedef BSSimpleList<ActorHandle> ActorHandleList;
typedef ActorHandleList* (*ActorHandleListCreateFunc)(ActorHandle aItem, void* apArg);

// A list node made here for a new tail item: BSSimpleList<BSPointerHandle<Actor>>'s layout with its item constructor.
struct ActorHandleNode {
    explicit ActorHandleNode(const ActorHandle& arItem) : m_item(arItem), m_pkNext(nullptr) {}

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    ActorHandle m_item;
    ActorHandleList* m_pkNext;
};

// BSSimpleList<BSPointerHandle<Actor>>::AddTail
// src: PC_PDB_2019 0x140f1a1a0
void BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_AddTail(ActorHandleList* apList, const ActorHandle& item, ActorHandleListCreateFunc apAllocateFn, void* apArg)
{
    if (!item) {
        return;
    }

    ActorHandleList* pTail = apList;
    while (pTail->m_pkNext) {
        pTail = pTail->m_pkNext;
    }

    if (pTail->m_item) {
        if (apAllocateFn) {
            pTail->m_pkNext = apAllocateFn(item, apArg);
        } else {
            pTail->m_pkNext = reinterpret_cast<ActorHandleList*>(new ActorHandleNode(item));
        }
    } else {
        pTail->m_item = item;
    }
}
}   // namespace ns_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_AddTail

// @f4 0x140f1a280  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_AddUninitialized {
struct BSTTupleActorFloat;  // BSTTuple<Actor*,float>
class ScrapHeap;

// BSTArray<BSTTuple<Actor*,float>, BSScrapArrayAllocator>
struct BSTTupleActorFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleActorFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<Actor*,float>) */);
}
}   // namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140f1a2c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_Actor_bhkNPCollisionObject {
struct BSTTupleActorBhkNPCollisionObject;  // BSTTuple<Actor*,bhkNPCollisionObject*>
class ScrapHeap;

// BSTArray<BSTTuple<Actor*,bhkNPCollisionObject*>, BSScrapArrayAllocator>
struct BSTTupleActorBhkNPCollisionObjectArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleActorBhkNPCollisionObjectArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<Actor*,bhkNPCollisionObject*>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_Actor_bhkNPCollisionObject

// @f4 0x140f1a300  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ActorProcessData {
struct ProcessListJobs_ActorProcessData;  // ProcessListJobs::ActorProcessData

// BSTArray<ProcessListJobs::ActorProcessData, BSTArrayHeapAllocator>
struct ProcessListJobs_ActorProcessDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ProcessListJobs_ActorProcessDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(ProcessListJobs::ActorProcessData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_ActorProcessData

// @f4 0x140f1a340  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MFJobData {
struct ProcessListJobs_MFJobData;  // ProcessListJobs::MFJobData

// BSTArray<ProcessListJobs::MFJobData, BSTArrayHeapAllocator>
struct ProcessListJobs_MFJobDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ProcessListJobs_MFJobDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(ProcessListJobs::MFJobData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_MFJobData

// @f4 0x140f1a380  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PackageLocationsAwaitingPaths {
struct Anonymous_namespace_PackageLocationsAwaitingPaths;  // `anonymous_namespace'::PackageLocationsAwaitingPaths

// BSTArray<`anonymous_namespace'::PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>
struct Anonymous_namespace_PackageLocationsAwaitingPathsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_PackageLocationsAwaitingPathsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(`anonymous_namespace'::PackageLocationsAwaitingPaths) */);
}
}   // namespace ns_BSTArray_AddUninitialized_PackageLocationsAwaitingPaths

// @f4 0x140f1a3c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SyncQueueObj {
struct BSTSmartPointerSyncQueueObjBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerSyncQueueObjBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerSyncQueueObjBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_SyncQueueObj

// @f4 0x140f1a400  bscore/bstlocklessqueue.h:358
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_Actor {
struct Message
{
    uint32_t value;
};

struct __declspec(align(128)) QueueCursor
{
    uint32_t position;
};

struct MessageQueue
{
    Message* slots[2048];
    QueueCursor reservedRead;
    QueueCursor completedRead;
    QueueCursor publishedWrite;
    QueueCursor reservedWrite;
};

struct Dispatcher
{
    std::aligned_storage<0x1000, 128>::type dispatcherState;
    MessageQueue pendingMessages;
    MessageQueue freeMessages;
};

Message* BSTLocklessQueue_PtrMultiProdCons_Next_Actor(MessageQueue* queue);
void BSTLocklessQueue_PtrMultiProdCons_Add_Actor(MessageQueue* queue, Message* message);

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_Actor(Dispatcher* dispatcher, const Message& apObj)
{
    Message* slot = BSTLocklessQueue_PtrMultiProdCons_Next_Actor(&dispatcher->freeMessages);
    if (!slot)
        return false;

    *slot = apObj;
    BSTLocklessQueue_PtrMultiProdCons_Add_Actor(&dispatcher->pendingMessages, slot);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_Actor

// @f4 0x140f1a460  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_BSPointerHandle_TESObjectREFR {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BSPointerHandle_TESObjectREFR

// @f4 0x140f1a4d0  game/ai/ProcessLists.cpp:769
namespace ns_LowListIndex_CheckTime {
extern "C" uint64_t BSPrecisionTimer_GetTimer();
extern "C" uint64_t LowListIndex_Timer;
extern "C" uint64_t LowListIndex_Timer_iTargetTime;
extern "C" uint8_t LowListIndex_bTimeout;

extern "C" uint8_t LowListIndex_CheckTime(bool abCheckTime)
{
    if (abCheckTime) {
        int64_t delta = (int64_t)(BSPrecisionTimer_GetTimer() - LowListIndex_Timer);
        LowListIndex_bTimeout = (delta > (int64_t)LowListIndex_Timer_iTargetTime) ? 1 : 0;
    }
    return LowListIndex_bTimeout;
}
}   // namespace ns_LowListIndex_CheckTime

// @f4 0x140f1a510  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Clear

// @f4 0x140f1a540  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_Clear

// @f4 0x140f1a570  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_Clear {
// A handle-counted object: the low ten bits of the count at +8 are the references.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	volatile long refCount;

	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
			DeleteThis();
	}
};

// The object the array points at; its handle-counted base sits at +0x20.
struct FormBase
{
	virtual ~FormBase();

	void* unk08;
	void* unk10;
	void* unk18;
};

struct Reference : FormBase, NiRefObject
{
};

// A counted pointer to a reference.
struct ReferencePtr
{
	~ReferencePtr()
	{
		if (object)
			object->DecRef();
	}

	Reference* object;
};

// A 16-byte entry: a counted pointer to a reference and an 8-byte value.
struct ReferenceEntry
{
	ReferencePtr object;
	uint64_t value;
};

// An array of 16-byte entries led by a counted pointer (the allocator's block at +0, the count at +0x10).
struct ReferencePtrArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	void BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_Clear(bool a_freeMemory);
};

// Drops every element and empties the array; frees the block too when asked.
void ReferencePtrArray::BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_Clear(bool abFreeMemory)
{
	ReferenceEntry* items = static_cast<ReferenceEntry*>(allocator.data);
	if (items)
	{
		uint32_t count = base.size;
		for (uint32_t i = 0; i < count; ++i)
			items[i].~ReferenceEntry();
		if (abFreeMemory)
			allocator.Deallocate();
		base.size = 0;
	}
}
}   // namespace ns_BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_Clear

// @f4 0x140f1a600  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_Clear {
struct ProcessListJobs_MFJobData;  // ProcessListJobs::MFJobData

// BSTArray<ProcessListJobs::MFJobData, BSTArrayHeapAllocator>
struct ProcessListJobs_MFJobDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ProcessListJobs_MFJobDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_Clear

// @f4 0x140f1a630  bscore/BSTArray.inl:1188
// BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_Clear: empties a heap array: when it has a buffer, destroys its elements (BSTArray_DestructItems_PackageLocationsAwaitingPaths over the whole
// range), gives the buffer back when asked, and sets the size to 0. The array uses include/ BSTArray.h; the owning
// struct is a private stand-in in own words.

struct ElementArray
{
    void BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_Clear(bool release);
    void BSTArray_DestructItems_PackageLocationsAwaitingPaths(uint32_t first, uint32_t count);   // destroys a range of elements

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ElementArray::BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_Clear(bool release)
{
    if (allocator.data)
    {
        BSTArray_DestructItems_PackageLocationsAwaitingPaths(0, base.size);
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}

// @f4 0x140f1a670  bscore/BSTArray.inl:1188
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_SyncQueueObj(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}

// @f4 0x140f1a6f0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaScrapAlloc {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_BSPointerHandle_TESObjectREFR(ObjectArena* arena, bool abFreeMemory)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, abFreeMemory);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (abFreeMemory) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaScrapAlloc

// @f4 0x140f1a840  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_Actor {
// BSTLocklessQueue_PtrMultiProdCons_Clear_Actor: clears the object's 0x4000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_Actor();

    uint64_t       table[0x800];  // 0
    Bucket buckets[4];    // 4000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_Actor()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_Actor

// @f4 0x140f1a880  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaScrapAlloc {
struct Page {
    uint32_t items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;
};

extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

// src: reasoned name
void ChunkQueue_PopFrontItem(ChunkQueue* q, bool abFreeMemory)
{
    q->curItem += 1;
    Page* cur = q->head;
    if (q->curItem >= reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(cur) + 0x80)) {
        Page* next = cur->next;
        if (cur == q->tail) {
            q->tailNext = &q->head;
            q->headPtr = 0;
            q->curItem = 0;
            q->tail = 0;
        } else {
            q->curItem = next->items;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(q, cur);
        } else {
            cur->next = q->freeList;
            q->freeList = q->head;
        }
        q->head = next;
    }
    --q->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaScrapAlloc

// @f4 0x140f1a9a0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_ProcessListJobs {
class NiRefObject {
public:
    virtual void Unk00();
    virtual void Destroy();
    volatile long refs;     // 0x08
    void Release() { if ((_InterlockedExchangeAdd(&refs, -1) - 1 & 0x3ff) == 0) Destroy(); }
};

struct Holder {
    char pad[0x20];
    NiRefObject iface;
};

struct Slot {
    Holder* holder;
    void* extra;
    ~Slot() { if (holder) holder->iface.Release(); }
};

struct Arr {
    Slot* data;
};

void BSTArray_DestructItems_ProcessListJobs(Arr* arr, uint32_t aiStartIndex, uint32_t aiCount) {
    Slot* it = arr->data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i, ++it)
        it->~Slot();
}
}   // namespace ns_BSTArray_DestructItems_ProcessListJobs

// @f4 0x140f1aa00  bscore/BSTArray.inl:1452
namespace ns_BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_DestructItems

// @f4 0x140f1ab10  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_SyncQueueObj {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems_SyncQueueObj(RefObjectPtrArray* a_array, uint32_t aiStartIndex, uint32_t aiCount)
{
    NiRefObject** iter = a_array->data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_SyncQueueObj

// @f4 0x140f1abb0  game/ai/ProcessLists.cpp:6121
namespace ns_ProcessListMovementInterface_ForEachMovementController {
class ProcessListMovementInterface;
// The movement controller global.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// The adapter's virtual table.  src: symbol map
extern "C" char MovementControllerAIAdapter_vftable[];

// Applies the adapter to the controller.  src: reasoned name
extern "C" void ProcessLists_ForEachMovementController(void* aController, void* aAdapter);

// The AI adapter record.  src: reasoned name
struct Adapter
{
    void* m_pVtbl;  // 0x00
    void* m_pArg;   // 0x08
};

// Applies the movement controller adapter.
// src: reasoned name
void ProcessListMovementInterface_ForEachMovementController(const ProcessListMovementInterface* self, void* arFunctor)
{
    Adapter adapter;
    adapter.m_pVtbl = MovementControllerAIAdapter_vftable;
    adapter.m_pArg = arFunctor;
    ProcessLists_ForEachMovementController(BSTSingletonSDMBase_pinstanceS_ProcessLists, &adapter);
}
}   // namespace ns_ProcessListMovementInterface_ForEachMovementController

// @f4 0x140f1abe0  game/ai/ProcessLists.cpp:6117
namespace ns_ProcessListMovementInterface_ForOneMovementController {
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
void ProcessLists_ForOneMovementController(void*);

void ProcessListMovementInterface_ForOneMovementController()
{
    ProcessLists_ForOneMovementController(BSTSingletonSDMBase_pinstanceS_ProcessLists);
}
}   // namespace ns_ProcessListMovementInterface_ForOneMovementController

// @f4 0x140f1abf0  game/ai/Actor.h:1890
namespace ns_Actor_ForceLastSeenTime {
struct Actor {
    char m_pad[0x478];
    int iLastSeenTime;
    void ForceLastSeenTime(unsigned int v);
};

void Actor::ForceLastSeenTime(unsigned int aiTime) { iLastSeenTime = aiTime; }
}   // namespace ns_Actor_ForceLastSeenTime

// @f4 0x140f1ac00  bscore/bstlocklessqueue.h:352
namespace ns_BSTLocklessQueue_ObjQueueBase_FreeObject_BSPointerHandle {
struct Object;

struct Object
{
    uint8_t pad0[0x5200];
    unsigned char m8; // +0x8
};

void BSTLocklessQueue_PtrMultiProdCons_Add_Actor(void*);

void BSTLocklessQueue_ObjQueueBase_FreeObject_BSPointerHandle(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_Actor(&apArg1->m8);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_FreeObject_BSPointerHandle

// @f4 0x140f1ac10  game/ai/custompackages/AlarmPackage.h:90
uint32_t *Crime_GetCrimeStamp(const void *object, uint32_t *destination) {
  const char *bytes = static_cast<const char *>(object);
  *destination = *reinterpret_cast<const uint32_t *>(bytes + 0x54);
  return destination;
}

// @f4 0x140f1ac20  shared/tempeffects/BSTempEffectParticle.h:79
// src: reasoned - read qword at offset 0x98
long long BSTempEffectParticle_GetFollowObject(void* self)
{
    return *(long long*)((char*)self + 0x98);
}

// @f4 0x140f1ac30  bscore/BSTArray.inl:865
namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_GetIndex {
typedef uint8_t Entry[24];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count18ByteEntriesFrom0To0(const Entry* const* start, const Entry* const* aWhere) {
    return aWhere[0] - start[0];
}
}   // namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_GetIndex

// @f4 0x140f1ac60  bscore/BSTArray.inl:865
int64_t BSTArray_GetIndex_SyncQueueObj(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}

// @f4 0x140f1ac70  bscore/BSSimpleList.inl:80
void* BSSimpleList_Actor_GetItem(void* value)
{
    return value;
}

// @f4 0x140f1ac80  bscore/BSSimpleList.inl:80
void* BSSimpleList_MuzzleFlash_GetItem(void* value)
{
    return value;
}

// @f4 0x140f1ac90  game/ai/ProcessLists.cpp:6113
namespace ns_ProcessListMovementInterface_GetMovementState {
class ProcessListMovementInterface;

struct Object
{
	char pad00[0x1a];
	uint8_t type;               // 0x1a
	char pad1b[0x20 - 0x1b];
	RefBase ref;      // 0x20
	char pad30[0x128 - 0x30];
	char payload[1];            // 0x128
};

Object* TESForm_GetFormByNumericID(uint32_t id) throw();

void* ProcessListMovementInterface_GetMovementState(const ProcessListMovementInterface* self, uint32_t aID)
{
	void* result = 0;
	Object* object = TESForm_GetFormByNumericID(aID);
	if (object && object->type == 0x41)
	{
		_InterlockedIncrement((long*)&object->ref.refCount);
		result = object->payload;
		RefBase* ref = &object->ref;
		if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0)
			ref->Destroy();
	}
	return result;
}
}   // namespace ns_ProcessListMovementInterface_GetMovementState

// @f4 0x140f1ad70  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_InitialReserve

// @f4 0x140f1adb0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_Actor_bhkNPCollisionObject {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_Actor_bhkNPCollisionObject(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_Actor_bhkNPCollisionObject(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_InitialReserve_Actor_bhkNPCollisionObject

// @f4 0x140f1adf0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_ProcessListJobs {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_ProcessListJobs(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_ProcessListJobs(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_InitialReserve_ProcessListJobs

// @f4 0x140f1ae30  bscore/BSTArray.inl:1486
namespace ns_BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140f1aed0  game/ai/ProcessLists.cpp:6127
namespace ns_ProcessListMovementInterface_IsPlayerWaiting {
extern void* pPlayer_2;
void PlayerCharacter_IsSleepingorResting(void*);

void ProcessListMovementInterface_IsPlayerWaiting()
{
    PlayerCharacter_IsSleepingorResting(pPlayer_2);
}
}   // namespace ns_ProcessListMovementInterface_IsPlayerWaiting

// @f4 0x140f1aee0  bscore/BSSimpleList.inl:218
struct ListEntry {
    void* data;
    ListEntry* next;
};

int BSSimpleList_Crime_ItemsInList(ListEntry* entry)
{
    int count = 0;
    while (entry != nullptr)
    {
        if (entry->data != nullptr)
        {
            count++;
        }
        entry = entry->next;
    }
    return count;
}

// @f4 0x140f1af00  bscore/BSTArray.inl:1478
namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_MoveItems {
struct Anonymous_namespace_PackageLocationsAwaitingPaths;  // `anonymous_namespace'::PackageLocationsAwaitingPaths

// BSTArray<`anonymous_namespace'::PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>
struct Anonymous_namespace_PackageLocationsAwaitingPathsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_PackageLocationsAwaitingPathsArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 24  /* sizeof(`anonymous_namespace'::PackageLocationsAwaitingPaths) */);
}
}   // namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_MoveItems

// @f4 0x140f1af30  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_SyncQueueObj {
struct BSTSmartPointerSyncQueueObjBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerSyncQueueObjBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerSyncQueueObjBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_MoveItems_SyncQueueObj

// @f4 0x140f1afa0  bscore/bstlocklessqueue.h:289
struct RingQueueCursor {
    __declspec(align(128)) volatile long sequence;
};

struct PointerRingQueue {
    static const uint32_t capacity = 2048;
    void* slots[capacity];
    RingQueueCursor readClaimed;
    RingQueueCursor readCompleted;
    RingQueueCursor writeCompleted;
};

// src: reasoned name from claiming a readable ring slot and advancing the completed reads.
void* PopPointerRingQueue(PointerRingQueue* queue)
{
    const uint32_t slotMask = PointerRingQueue::capacity - 1;
    long claimed = queue->readClaimed.sequence;
    while (claimed != queue->writeCompleted.sequence) {
        const long next = static_cast<long>(static_cast<uint32_t>(claimed) + 1);
        if (_InterlockedCompareExchange(&queue->readClaimed.sequence, next, claimed) == claimed) {
            const uint32_t index = static_cast<uint32_t>(claimed) & slotMask;
            void*& slot = queue->slots[index];
            void* item = slot;
            slot = nullptr;

            long completed = queue->readCompleted.sequence;
            while (!queue->slots[static_cast<uint32_t>(queue->readCompleted.sequence) & slotMask]) {
                if (queue->readCompleted.sequence == queue->readClaimed.sequence) {
                    break;
                }
                const long nextCompleted = static_cast<long>(static_cast<uint32_t>(completed) + 1);
                if (_InterlockedCompareExchange(&queue->readCompleted.sequence, nextCompleted, completed) != completed) {
                    break;
                }
                completed = queue->readCompleted.sequence;
            }
            return item;
        }
        claimed = queue->readClaimed.sequence;
    }

    return nullptr;
}

// @f4 0x140f1b060  game/ai/ProcessLists.cpp:719
namespace ns_LowListIndex_Next {
extern bool LowListIndex_bTimeout;
extern long LowListIndex_Wrapper;
extern uint32_t LowListIndex_Wrapper_Start;
extern uint32_t LowListIndex_Wrapper_Count;

bool LowListIndex_Next(uint32_t& arIndex)
{
    if (LowListIndex_bTimeout)
        return false;

    const uint32_t reservedCount = static_cast<uint32_t>(_InterlockedIncrement(&LowListIndex_Wrapper));
    const uint32_t capacity = LowListIndex_Wrapper_Count;
    const bool reserved = reservedCount <= capacity;
    if (reserved)
        arIndex = (LowListIndex_Wrapper_Start - 1 + reservedCount) % capacity;
    else
        _InterlockedDecrement(&LowListIndex_Wrapper);
    return reserved;
}
}   // namespace ns_LowListIndex_Next

// @f4 0x140f1b0c0  bscore/BSTObjectArena.h:66
// src: reasoned - address of subobject at 0x80
void* BSTObjectArena_PageEnd_BSPointerHandle(void* self)
{
    return (char*)self + 0x80;
}

// @f4 0x140f1b0d0  bscore/BSTObjectArena.h:68
// src: reasoned - address of subobject at 0x80
void* BSTObjectArena_PageEndT_BSPointerHandle(void* self)
{
    return (char*)self + 0x80;
}

// @f4 0x140f1b0e0  game/ai/ProcessLists.cpp:1412
namespace ns_ProcessListJobs_ActorProcessData_Process {
struct ActorProcessData;
class Actor;

struct ActorProcessData
{
	Actor* spActor;
	float fDelta;
	unsigned char bRunMovement;
    Actor* Process(unsigned int auiArg1);
};

class Actor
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
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void V50();
	virtual void V51();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual void GetFormEditorID();
	virtual void SetFormEditorID();
	virtual void IsParentForm();
	virtual void IsParentFormTree();
	virtual void IsFormTypeChild();
	virtual void LoopingActivate();
	virtual void Activate();
	virtual void SetFormID();
	virtual void GetObjectTypeName();
	virtual void QAvailableInGame();
	virtual void GetObjectTemplate();
	virtual void GetPreviewTransform();
	virtual void GetSoundTagComponent();
	virtual void GetFilledSlots();
	virtual void GetFilledSlotsImpl();
	virtual void GetDesirability();
	virtual void Predestroy();
	virtual void PreModelLoaderQueueing();
	virtual void V76();
	virtual void V77();
	virtual void IsTalking();
	virtual void ForceEditorLocation();
	virtual void Update3DPosition();
	virtual void UpdateSoundCallBack();
	virtual void SetDialoguewithPlayer();
	virtual void AddDynamicIdleCRC();
	virtual void GetPreviousDynamicIdleCRCS();
	virtual void GetFullLODRef();
	virtual void SetFullLODRef();
	virtual void GetSequencer();
	virtual void QCanUpdateSync();
	virtual void GetAllowPromoteToPersistent();
	virtual void DoesFloat();
	virtual void CheckForCurrentAliasPackage();
	virtual void GetCurrentScene();
	virtual void SetCurrentScene();
	virtual void UpdateInDialogue();
	virtual void GetExclusiveBranch();
	virtual void SetExclusiveBranch();
	virtual void StopCurrentDialogue();
	virtual void FadeCurrentDialogue();
	virtual void PauseCurrentDialogue();
	virtual void ResumeCurrentDialogue();
	virtual void SetActorCause();
	virtual void GetActorCause();
	virtual void GetActorWidthOrRefDiameter();
	virtual void GetActorHeightOrRefBound();
	virtual void GetStartingAngle();
	virtual void GetStartingLocation();
	virtual void SetStartingPosition();
	virtual void UpdateRefLight();
	virtual void RemoveItem();
	virtual void AddWornOutfitImpl();
	virtual void AddWornItem();
	virtual void V112();
	virtual void V113();
	virtual void SetEquipStateLocked();
	virtual void SendContainerChangedEvent();
	virtual void UnequipArmorFromSlot();
	virtual void RemoveAllObjectsWorn();
	virtual void PostRemoveWornObject();
	virtual void Set3DUpdateFlag();
	virtual void ClearAll3DUpdateFlags();
	virtual void AdjustItemWeight();
	virtual void AddObjecttoContainer();
	virtual void GetLookingAtLocation();
	virtual void GetMagicCaster();
	virtual void GetMagicTarget();
	virtual void IsChild();
	virtual void GetTemplateActorBase();
	virtual void SetTemplateActorBase();
	virtual void GetFaceNodeSkinned();
	virtual void GetFaceNode();
	virtual void ClampToGround();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual void Load3D();
	virtual void Release3DRelatedData();
	virtual void Set3D();
	virtual void ShouldBackgroundClone();
	virtual void IsReadyForAttach();
	virtual void V139();
	virtual void V140();
	virtual void GetFullyLoaded3D();
	virtual void Is3rdPersonVisible();
	virtual void PopulateGraphProjectsToLoad();
	virtual void GetTESModel();
	virtual void GetVisualsRace();
	virtual void GetPhysicsTransform();
	virtual void GetBoundMin();
	virtual void GetBoundMax();
	virtual void GetBehaviorRootNameOverrides();
	virtual void GetBehaviorRootNameReplacement();
	virtual void GetBehaviorRootData();
	virtual void OnHeadInitialized();
	virtual void InitNonNPCAnimation();
	virtual void CheckAndFixSkinAndBoneOrder();
	virtual void ModifyAnimationUpdateData();
	virtual void ShouldSaveAnimationOnUnloading();
	virtual void ShouldSaveAnimationOnSaving();
	virtual void ShouldPerformRevert();
	virtual void UpdateAnimation(float);
	char pad08[0x2f8];
	unsigned __int64 pCurrentProcess;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ProcessLists;
void AIProcess_SetBumped(unsigned __int64, unsigned int);
void Actor_UpdateMovement(Actor*, float);
void Actor_UpdatePickNodes(Actor*);
void ProcessLists_RunActorUpdate(unsigned __int64, Actor*, unsigned int, float);
Actor* Actor_UpdateMagic(Actor*, float);

Actor*ActorProcessData::Process(unsigned int auiArg1)
{
	Actor* v0 = spActor;
	if (v0)
	{
	unsigned __int64 u3002 = v0->pCurrentProcess;
	if (u3002)
	{
	if (bRunMovement)
	{
	AIProcess_SetBumped(u3002, (unsigned int)auiArg1 | 0xffffffff);
	Actor_UpdateMovement(spActor, fDelta);
	}
	spActor->UpdateAnimation(fDelta);
	Actor_UpdatePickNodes(spActor);
	ProcessLists_RunActorUpdate(BSTSingletonSDMBase_pinstanceS_ProcessLists, spActor, 0, 0.0f);
	return Actor_UpdateMagic(spActor, 0.0f);

	}
	}
	return v0;
}
}   // namespace ns_ProcessListJobs_ActorProcessData_Process

// @f4 0x140f1b160  game/ai/ProcessLists.cpp:1461
namespace ns_ProcessListJobs_MFJobData_Process {
struct NiRefObject {
    virtual void s0();
    virtual __int64 s1();
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(__int64, __int64);
__int64 DeferredDeleter_Add_MuzzleFlash(__int64);
__int64 MuzzleFlash_Update(__int64, float, __int64);
static __forceinline void Help_1(unsigned int& v1052, __int64& t9, __int64& v1051, __int64& v1029)
{
    v1052 = (unsigned int)((int)(-1));
    t9 = (__int64)((__int64)&*(int*)((char*)(v1051) + 8));
    v1029 = (unsigned int)_InterlockedDecrement((long*)(t9));
}

__int64 ProcessListJobs_MFJobData_Process(__int64 self)
{
    __int64 v1003;

    __int64 v1005;
    unsigned int v1006;

    int v_lh0;
    __int64 v1007;
    __int64 v1021;
    __int64 v1022;

    __int64 v1024;
    __int64 v1029;
    __int64 v1038;
    __int64 v1051;
    unsigned int v1052;
    __int64 v1054;

    unsigned int t11;
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(self))));
    __int64 v1004;
    v1004 = (__int64)((__int64)(self));
    v1005 = (__int64)((__int64)&v_lh0);
    v1006 = (unsigned int)(*(int*)(56 + (char*)(v1003)));
    {
      __int64 pparentref;
    pparentref = (__int64)((__int64)0);
    v_lh0 = (int)(v1006);
    v1007 = (__int64)((__int64)&pparentref);
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2((__int64)(v1005), (__int64)(v1007));
    v1021 = (__int64)(pparentref);
    }
    v1022 = (__int64)(*(__int64*)((char*)(v1004)));
    float v1023;
    v1023 = (float)(*(float*)((char*)(v1004) + 8));
    v1024 = (__int64)(v1021);
    v1029 = (__int64)MuzzleFlash_Update((__int64)(v1022), (float)(v1023), (__int64)(v1024));
    if ((unsigned char)*(unsigned char*)((char*)(v1004) + 12) != (unsigned char)0) {
        v1038 = (__int64)(*(__int64*)((char*)(v1004)));
        v1029 = (__int64)DeferredDeleter_Add_MuzzleFlash((__int64)(v1038));
    }
    if (v1021 != (__int64)0) {
        __int64 t9;
        v1051 = (__int64)(v1021 + (__int64)32);
        Help_1(v1052, t9, v1051, v1029);
        t11 = (unsigned int)((int)(v1029) & (unsigned int)1023);
        if (t11 == (unsigned int)0) {
            v1054 = (__int64)(*(__int64*)((char*)(v1051)));
            v1029 = (__int64)((NiRefObject*)(v1051))->s1();
        }
    }
    return (__int64)(v1029);
}
}   // namespace ns_ProcessListJobs_MFJobData_Process

// @f4 0x140f1b390  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_MuzzleFlash_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_MuzzleFlash_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_MuzzleFlash_Remove(ListNode* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (apDeallocateFn)
                apDeallocateFn(second, apArg);
            else
            {
                BSSimpleList_MuzzleFlash_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (apDeallocateFn)
            apDeallocateFn(node, apArg);
        else
        {
            BSSimpleList_MuzzleFlash_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_MuzzleFlash_Remove

// @f4 0x140f1b4c0  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_Remove {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// A handle to an actor (BSPointerHandle<Actor>).  src: PC_PDB_2019 (class name)
class ActorHandle {
public:
    ActorHandle() : uiHandle(0) {}

    bool operator==(const ActorHandle& arRhs) const { return uiHandle == arRhs.uiHandle; }
    bool operator!=(const ActorHandle& arRhs) const { return uiHandle != arRhs.uiHandle; }
    operator bool() const { return uiHandle != 0; }

    uint32_t uiHandle;
};

typedef BSSimpleList<ActorHandle> ActorHandleList;
typedef void (*ActorHandleListFunc)(ActorHandleList* apNode, void* apArg);

// BSSimpleList<BSPointerHandle<Actor>>::RemoveAll (bound in the shared symbol map)
void BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll(ActorHandleList* apList, ActorHandleListFunc apFunc, void* apArg);

// BSSimpleList<BSPointerHandle<Actor>>::RemoveAll (bound in the shared symbol map)
void BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll(ActorHandleList* apList, ActorHandleListFunc apFunc, void* apArg);

// Frees a node taken out of the list: through the caller's function, or by emptying and deleting it.
static inline void FreeNode(ActorHandleList* apNode, ActorHandleListFunc apFunc, void* apArg)
{
    if (apFunc) {
        apFunc(apNode, apArg);
    } else {
        BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll(apNode, nullptr, nullptr);
        MemoryManager::GetSingleton().Deallocate(apNode, false);
    }
}

// BSSimpleList<BSPointerHandle<Actor>>::Remove
// src: PC_PDB_2019 0x140f1b4c0
void BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_Remove(ActorHandleList* apList, const ActorHandle& item, ActorHandleListFunc apDeallocateFn, void* apArg)
{
    if (!item) {
        return;
    }
    if (!apList->m_pkNext && !apList->m_item) {
        return;
    }

    ActorHandleList* pPrev = apList;
    ActorHandleList* pNode = apList;
    for (; pNode; pPrev = pNode, pNode = pNode->m_pkNext) {
        if (pNode->m_item == item) {
            break;
        }
    }
    if (!pNode) {
        return;
    }

    if (pNode == apList) {
        ActorHandleList* pNext = apList->m_pkNext;
        if (pNext) {
            apList->m_pkNext = pNext->m_pkNext;
            apList->m_item = pNext->m_item;
            pNext->m_pkNext = nullptr;
            if (apDeallocateFn) {
                apDeallocateFn(pNext, apArg);
            } else {
                BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll(pNext, nullptr, nullptr);
                MemoryManager::GetSingleton().Deallocate(pNext, false);
            }
        } else {
            apList->m_item = ActorHandle();
        }
    } else {
        pPrev->m_pkNext = pNode->m_pkNext;
        pNode->m_pkNext = nullptr;
        if (apDeallocateFn) {
            apDeallocateFn(pNode, apArg);
        } else {
            BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll(pNode, nullptr, nullptr);
            MemoryManager::GetSingleton().Deallocate(pNode, false);
        }
    }
}
}   // namespace ns_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_Remove

// @f4 0x140f1b5f0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_Remove {
extern void BSTArray_DestructItems_PackageLocationsAwaitingPaths(uint8_t*, uint32_t, uint32_t);

// src: REASONED destroys the selected elements before moving the survivors and updating the count.
void DestroyAndEraseRangeOfItemSize18(uint8_t* fields, uint32_t aiIndex, uint32_t aiHowMany) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    if (aiHowMany == entries->size) {
        if (heap->data) {
            BSTArray_DestructItems_PackageLocationsAwaitingPaths(fields, 0, entries->size);
            entries->size = 0;
        }
        return;
    }
    BSTArray_DestructItems_PackageLocationsAwaitingPaths(fields, aiIndex, aiHowMany);
    uint32_t remaining = entries->size - aiIndex - aiHowMany;
    entries->MoveItems(heap->data, aiIndex, aiIndex + aiHowMany, remaining, 0x18);
    entries->size -= aiHowMany;
}
}   // namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_Remove

// @f4 0x140f1b680  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_SyncQueueObj {
struct SyncQueueObj {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t uiRefCount;
};

struct RefArray {
    SyncQueueObj** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(SyncQueueObj* object)
{
    if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void BSTArray_Remove_SyncQueueObj(RefArray* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == array->base.size) {
        SyncQueueObj** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        SyncQueueObj** item = array->data + aiIndex;
        if (aiHowMany != 0) {
            for (uint64_t remaining = aiHowMany; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, aiIndex, aiIndex + aiHowMany, array->base.size - aiIndex - aiHowMany, 8);
        array->base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_SyncQueueObj

// @f4 0x140f1b770  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_Actor_RemoveAll {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

// Singly linked list node: the head node is embedded, the rest are heap nodes.
struct SimpleList
{
    typedef void (*DisposeFunc)(SimpleList* node, void* context);

    void* item;
    SimpleList* next;

    void BSSimpleList_Actor_RemoveAll(DisposeFunc dispose, void* context);
};

// Unlinks every node after the head, handing each to the dispose callback or freeing it, then clears the head item.
void SimpleList::BSSimpleList_Actor_RemoveAll(DisposeFunc apDeallocateFn, void* apArg)
{
    while (next)
    {
        SimpleList* following = next->next;
        next->next = 0;
        if (apDeallocateFn)
        {
            apDeallocateFn(next, apArg);
        }
        else
        {
            SimpleList* node = next;
            if (node)
            {
                node->BSSimpleList_Actor_RemoveAll(0, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
            }
        }
        next = following;
    }
    item = 0;
}
}   // namespace ns_BSSimpleList_Actor_RemoveAll

// @f4 0x140f1b840  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_MuzzleFlash_RemoveAll {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSSimpleList_MuzzleFlash_RemoveAll(void** self, void (*apDeallocateFn)(void*, void*), void* apArg) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (apDeallocateFn != nullptr) {
                apDeallocateFn(self[1], apArg);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_MuzzleFlash_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace ns_BSSimpleList_MuzzleFlash_RemoveAll

// @f4 0x140f1b910  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct ListNode;
typedef void (*NodeCallback)(ListNode* node, void* context);

struct ListNode {
    void BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll(NodeCallback callback, void* context);

    uint32_t count;
    ListNode* next;
};

// Detaches every node, handing each to the callback or destroying it.
void ListNode::BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll(NodeCallback apDeallocateFn, void* apArg) {
    while (next) {
        ListNode* after = next->next;
        next->next = 0;
        if (apDeallocateFn) {
            apDeallocateFn(next, apArg);
        } else {
            ListNode* node = next;
            if (node) {
                node->BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll(0, 0);
                GetMemoryManager().Deallocate(node, false);
            }
        }
        next = after;
    }
    count = 0;
}
}   // namespace ns_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll

// @f4 0x140f1b9d0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_RemoveAt {
// An element of 24 bytes.
struct Entry18
{
	uint64_t m_value00;
	uint64_t m_value08;
	uint64_t m_value10;
};

// An iterator over the array: a pointer to the element.
struct EntryIterator
{
	EntryIterator(Entry18* a_entry) : m_entry(a_entry) {}

	Entry18* m_entry;
};

// A BSTArray of 24-byte elements.
struct EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{

	void BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_Remove(uint32_t a_index, uint32_t a_count);
	EntryIterator BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_RemoveAt(const EntryIterator& a_where);
};

// Removes the element the iterator points at and returns an iterator to the element that took its place.
EntryIterator EntryArray::BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_RemoveAt(const EntryIterator& aWhere)
{
	uint32_t index = (uint32_t)(aWhere.m_entry - (Entry18*)data);
	BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_Remove(index, 1);
	if (size == 0)
		return EntryIterator(0);
	return EntryIterator((Entry18*)data + index);
}
}   // namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140f1ba60  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_SyncQueueObj {

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140f1ba60
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace ns_BSTArray_RemoveAt_SyncQueueObj

// @f4 0x140f1bad0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
// An element of 24 bytes.
struct Entry18
{
	uint64_t m_value00;
	uint64_t m_value08;
	uint64_t m_value10;
};

// An iterator over the array: a pointer to the element.
struct EntryIterator
{
	EntryIterator(Entry18* a_entry) : m_entry(a_entry) {}

	Entry18* m_entry;
};

// A BSTArray of 24-byte elements.
struct EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{

	void BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t a_index, uint32_t a_count);
	EntryIterator BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(const EntryIterator& a_where);
};

// Removes the element the iterator points at and returns an iterator to the element that took its place.
EntryIterator EntryArray::BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(const EntryIterator& aWhere)
{
	uint32_t index = (uint32_t)(aWhere.m_entry - (Entry18*)data);
	BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_RemoveFast_uint(index, 1);
	if (size == 0)
		return EntryIterator(0);
	return EntryIterator((Entry18*)data + index);
}
}   // namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x140f1bb60  bscore/BSTArray.inl:1146
namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_RemoveFast_uint {
extern void BSTArray_DestructItems_PackageLocationsAwaitingPaths(void* self, uint32_t index, uint32_t count);

void BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_RemoveFast_uint(void* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - aiIndex - aiHowMany;
    uint32_t moveCount = (tail < aiHowMany) ? tail : aiHowMany;
    BSTArray_DestructItems_PackageLocationsAwaitingPaths(self, aiIndex, aiHowMany);
    base->MoveItems(*reinterpret_cast<void**>(raw), aiIndex, base->size - moveCount, moveCount, 0x18);
    base->size -= aiHowMany;
}
}   // namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x140f1bbe0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSTSmartPointer_SyncQueueObj_BSTSmartPointerIntrusiveRefCount_BSTArrayIterator {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item
{
    uint64_t ptr;
};

class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(Item* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    Item* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_RemoveFast_BSTSmartPointer_SyncQueueObj(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_RemoveFast_SyncQueueObj_BSTArrayIterator(Iterator aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_RemoveFast_SyncQueueObj_BSTArrayIterator(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast_BSTSmartPointer_SyncQueueObj(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_RemoveFast_BSTSmartPointer_SyncQueueObj_BSTSmartPointerIntrusiveRefCount_BSTArrayIterator

// @f4 0x140f1bc50  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTSmartPointer_SyncQueueObj_BSTSmartPointerIntrusiveRefCount_uint {
struct Ref {
    void* vtbl;
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct Ptr {
    Ref* p;
    ~Ptr() {
        Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct Arr {
    Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall Arr::RemoveRange(uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t tail = size - aiIndex - aiHowMany;
    uint32_t moveCnt = aiHowMany;
    if (tail < aiHowMany) {
        moveCnt = tail;
    }
    Ptr* p = &data[aiIndex];
    if (aiHowMany) {
        uint64_t i = aiHowMany;
        do {
            p->~Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, aiIndex, size - moveCnt, moveCnt, 8);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTSmartPointer_SyncQueueObj_BSTSmartPointerIntrusiveRefCount_uint

// @f4 0x140f1bd10  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_RemoveHead_Actor {
// Removes the first item of a simple list of actor handles whose head node is kept in place: the second node's link
// and item move into the head, and that node goes to the given deallocation function (with its argument) or, without
// one, is destroyed and its memory returned to the heap. An empty list just clears the head's item.
// Names from the PDB (src: PDB 1.10.155): BSSimpleList with m_item, m_pkNext, RemoveHead and RemoveAll,
// BSPointerHandle and BSUntypedPointerHandle with iBits, MemoryManager::UpdateInitState (in a comment).
// MemoryManager::Deallocate is bound by name from the shared symbol map. The list and handle are private stand-ins
// until include/ has them.

extern MemoryManager MemoryManager_Instance_cbuffer;   // the main heap
extern int32_t MemoryManager_Instance_uiinitFence;         // its initialization state
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);   // MemoryManager::UpdateInitState (src: PDB 1.10.155)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}


// src: PDB 1.10.155 (member and special members)
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    uint32_t iBits;
};

// src: PDB 1.10.155 (the typed handle declares its own assignment)
template <class T>
class BSPointerHandle : public BSUntypedPointerHandle
{
public:
    const BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        iBits = other.iBits;
        return *this;
    }
};

// src: PDB 1.10.155 (members and methods)
template <class T>
class BSSimpleList
{
public:
    typedef void (*DeallocateFunction)(BSSimpleList* node, void* argument);

    ~BSSimpleList() { BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll(0, 0); }

    void BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll(DeallocateFunction deallocate, void* argument);   // RemoveAll (src: PDB 1.10.155)
    void RemoveHead(DeallocateFunction deallocate, void* argument);

    T             m_item;
    BSSimpleList* m_pkNext;
};

template <>
void BSSimpleList<BSPointerHandle<Actor> >::RemoveHead(DeallocateFunction apDeallocateFn, void* apArg)
{
    BSSimpleList* second = m_pkNext;
    if (second)
    {
        m_pkNext = second->m_pkNext;
        m_item = second->m_item;
        second->m_pkNext = 0;
        if (apDeallocateFn)
        {
            apDeallocateFn(second, apArg);
        }
        else
        {
            second->~BSSimpleList();
            GetMemoryManager().Deallocate(second, false);
        }
    }
    else
    {
        m_item = BSPointerHandle<Actor>();
    }
}
}   // namespace ns_BSSimpleList_RemoveHead_Actor

// @f4 0x140f1bda0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaScrapAlloc {
struct Node
{
    uint8_t unknown000[0x80];
    Node* parent;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    Node* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaScrapAlloc(Object* object, bool abFreeMemory)
{
    Node** headLink = &object->head;
    Node* head = *headLink;
    Node* parent = head->parent;
    if (head == object->tail)
    {
        object->headLink = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = parent;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, head);
        *headLink = parent;
    }
    else
    {
        Node* stored = object->unknown020;
        head->parent = stored;
        Node* previousHead = *headLink;
        *headLink = parent;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaScrapAlloc

// @f4 0x140f1be20  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaScrapAlloc {
// One 32-entry block of a ChunkedQueue.
struct ChunkedQueueBlock {
    uint32_t items[32];
    ChunkedQueueBlock* next;
};

// The block allocator at the start of the queue.
struct ChunkedQueueAllocator {
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    char unknown00[0x10];
};

// A queue of 4-byte entries stored in linked fixed-size blocks, with a free list of recycled blocks.
struct ChunkedQueue {
    ChunkedQueueAllocator allocator;
    ChunkedQueueBlock** tailLink;
    ChunkedQueueBlock* writeBlock;
    ChunkedQueueBlock* freeBlocks;
    uint32_t* writePos;
    ChunkedQueueBlock* headBlock;
    uint32_t count;

    uint32_t* AddEntry();
};

// src: reasoned name (reserves the next entry, starting a new block when the current one is full)
uint32_t* ChunkedQueue::AddEntry()
{
    if (!writeBlock || writePos == writeBlock->items + 32) {
        ChunkedQueueBlock* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<ChunkedQueueBlock*>(allocator.BSTObjectArenaScrapAlloc_Allocate(sizeof(ChunkedQueueBlock)));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        writeBlock = block;
        writePos = block->items;
        if (!headBlock)
            headBlock = block;
    }
    ++count;
    return writePos++;
}
}   // namespace ns_BSTObjectArena_Reserve_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaScrapAlloc

// @f4 0x140f1bed0  game/ai/ProcessLists.cpp:728
namespace ns_LowListIndex_Reset {
extern "C" __declspec(dllimport) void __stdcall ResetEvent(void* event);

extern uint8_t LowListIndex_bTimeout;
extern uint32_t LowListIndex_Wrapper;
extern uint32_t LowListIndex_Wrapper_Start;
extern uint32_t LowListIndex_Wrapper_Count;
extern void* LowListIndex_StartEvent;
extern void* LowListIndex_EndEvent;
__forceinline void Help_1()
{
    LowListIndex_Wrapper = 0;
}

static inline void Help_2()
{
    ResetEvent(LowListIndex_StartEvent);
    ResetEvent(LowListIndex_EndEvent);
}

static inline void Help_3()
{
    LowListIndex_Wrapper = 0;
}

void LowListIndex_Reset()
{
    if (LowListIndex_bTimeout == 0) {
        {
            Help_3();
        }
    } else {
        if (LowListIndex_Wrapper_Count != 0) {
            LowListIndex_Wrapper_Start = (LowListIndex_Wrapper + LowListIndex_Wrapper_Start) % LowListIndex_Wrapper_Count;
        } else {
            LowListIndex_Wrapper_Start = 0;
        }
    }

    ResetEvent(LowListIndex_StartEvent);
    ResetEvent(LowListIndex_EndEvent);
    LowListIndex_bTimeout = 0;
}
}   // namespace ns_LowListIndex_Reset

// @f4 0x140f1c030  bscore/BSTArray.inl:380
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);


// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x140f1c030
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}

template bool BSTArray<NiPointer<BSTempEffect> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_SetSize

// @f4 0x140f1c180  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Swap {
extern "C" void BSTArrayInternal_SwapElements(void* dest, void* src, void* out, uint32_t itemSize);

struct BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator_Swap_Struct {
    uint64_t unk00;
    uint8_t* data;
};

extern "C" void BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Swap(BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator_Swap_Struct* self, uint32_t aiIndex1, uint32_t aiIndex2)
{
    uint8_t* base = self->data;
    void* dest = base + (static_cast<uint64_t>(aiIndex1) << 4);
    void* src = base + (static_cast<uint64_t>(aiIndex2) << 4);
    uint8_t out[16];
    BSTArrayInternal_SwapElements(dest, src, out, 0x10);
}
}   // namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Swap

// @f4 0x140f1c1c0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_BSTTuple_Actor_float_16_Swap {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_BSTTuple_Actor_float_16_Swap(Arg* apItem1, Arg* apItem2)
{
    Scratch tempBuffer;
    BSTArrayInternal_SwapElements(apItem1, apItem2, &tempBuffer, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSTTuple_Actor_float_16_Swap

// @f4 0x140f1c2b0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_BSPointerHandle_Actor {
struct ChunkedQueueOwner;

// Position in a chunked queue; a position without an owner is a raw chunk cursor.
struct ChunkedQueueCursor {
    explicit ChunkedQueueCursor(uint8_t* position) : position(position), owner(nullptr) {}
    ChunkedQueueCursor(uint8_t* position, ChunkedQueueOwner* owner) : position(owner ? position : nullptr), owner(owner) {}
    ChunkedQueueCursor(const ChunkedQueueCursor& other) : position(other.position), owner(other.owner) {}

    uint8_t* position;
    ChunkedQueueOwner* owner;
};

struct ChunkedQueue {
    ChunkedQueueCursor Begin();

    // The read position; at the end of the first chunk it moves on to the linked chunk.
    uint8_t* HeadPosition() const
    {
        uint8_t* position = head;
        if (firstChunk) {
            uint8_t** link = reinterpret_cast<uint8_t**>(firstChunk + 0x80);
            if (position >= reinterpret_cast<uint8_t*>(link) && *link) {
                position = *link;
            }
        }
        return position;
    }

    uint8_t unknown00[0x8];
    ChunkedQueueOwner* owner;
    uint8_t unknown10[0x8];
    uint8_t* firstChunk;
    uint8_t unknown20[0x8];
    uint8_t* head;
    uint8_t* tail;
};

// src: reasoned name (cursor at the queue's current position; when empty, steps past a full first chunk)
ChunkedQueueCursor ChunkedQueue::Begin()
{
    return tail == head ? ChunkedQueueCursor(HeadPosition()) : ChunkedQueueCursor(tail, owner);
}
}   // namespace ns_BSTObjectArena_begin_BSPointerHandle_Actor

// @f4 0x140f1c320  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_BSPointerHandle_TESObjectREFR {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_begin_BSPointerHandle_TESObjectREFR

// @f4 0x142aad120  game/ai/ProcessLists.cpp:803
namespace ns_init_LowListIndex_EndEvent {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

int atexit_atonexit(void* destructor);

extern unsigned char atexit_LowListIndex_EndEvent[];
extern void* LowListIndex_EndEvent;

void init_LowListIndex_EndEvent()
{
    HANDLE event = CreateEventA(NULL, FALSE, FALSE, NULL);
    LowListIndex_EndEvent = event;
    atexit_atonexit(atexit_LowListIndex_EndEvent);
}
}   // namespace ns_init_LowListIndex_EndEvent

// @f4 0x142aad1f0  game/ai/ProcessLists.cpp:802
namespace ns_init_LowListIndex_StartEvent {
extern void* LowListIndex_StartEvent;
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(int, int, int, int);
void atexit_atonexit(void (*)());
void atexit_LowListIndex_StartEvent();

void init_LowListIndex_StartEvent()
{
    LowListIndex_StartEvent = CreateEventA(0, 0 + 1, 0, 0);
    atexit_atonexit(atexit_LowListIndex_StartEvent);
}
}   // namespace ns_init_LowListIndex_StartEvent

// @f4 0x142aad220  game/ai/ProcessLists.cpp:1479
namespace ns_init_ProcessListJobs_ActorProcessDataA {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char ProcessListJobs_ActorProcessDataA[];
extern unsigned char ProcessListJobs_ActorProcessDataA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ProcessListJobs_ActorProcessDataA();

void init_ProcessListJobs_ActorProcessDataA()
{
    BSTArrayHeapAllocator_ctor(ProcessListJobs_ActorProcessDataA);
    BSTArrayBase_ctor(ProcessListJobs_ActorProcessDataA_iSize);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = ProcessListJobs_ActorProcessDataA;
        BSTArrayBase_InitialReserve(ProcessListJobs_ActorProcessDataA_iSize, &tmp, 0x10 + 0x30, 0x10);
    }
    atexit_atonexit(atexit_ProcessListJobs_ActorProcessDataA);
}
}   // namespace ns_init_ProcessListJobs_ActorProcessDataA

// @f4 0x142aad280  game/ai/ProcessLists.cpp:517
namespace ns_init_ActorRelativeToPlayer_ActorsA {
struct init_ActorRelativeToPlayer_ActorsA_Entry
{
    uint32_t value;
    uint32_t unk04;
};

extern init_ActorRelativeToPlayer_ActorsA_Entry ActorRelativeToPlayer_ActorsA[128];

// Static initialiser: clears the 128 entries.
void init_ActorRelativeToPlayer_ActorsA()
{
    init_ActorRelativeToPlayer_ActorsA_Entry* entry = ActorRelativeToPlayer_ActorsA;
    for (int32_t i = 0x7f; i >= 0; --i)
    {
        entry->value = 0;
        ++entry;
    }
}
}   // namespace ns_init_ActorRelativeToPlayer_ActorsA

// @f4 0x142aad2a0  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_ProcessLists {
void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_ProcessLists();

void init_BSAttachTechniques_AttachTechniqueM_ProcessLists()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_ProcessLists);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_ProcessLists

// @f4 0x142aad2b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ProcessLists {
extern float DEG_1_ProcessLists;
extern float real_41700000;
extern float DEG_15_ProcessLists;

void init_DEG_15_ProcessLists()
{
	DEG_15_ProcessLists = real_41700000 * DEG_1_ProcessLists;
}
}   // namespace ns_init_DEG_15_ProcessLists

// @f4 0x142aad2d0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ProcessLists {
extern float DEG_TO_RAD_ProcessLists;
extern float DEG_1_ProcessLists;

void init_DEG_1_ProcessLists()
{
    DEG_1_ProcessLists = DEG_TO_RAD_ProcessLists;
}
}   // namespace ns_init_DEG_1_ProcessLists

// @f4 0x142aad2f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ProcessLists[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ProcessLists()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ProcessLists, 0);
}

// @f4 0x142aad300  game/ai/ProcessLists.cpp:1480
namespace ns_init_ProcessListJobs_MFJobDataA {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char ProcessListJobs_MFJobDataA[];
extern unsigned char ProcessListJobs_MFJobDataA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ProcessListJobs_MFJobDataA();

void init_ProcessListJobs_MFJobDataA()
{
    BSTArrayHeapAllocator_ctor(ProcessListJobs_MFJobDataA);
    BSTArrayBase_ctor(ProcessListJobs_MFJobDataA_iSize);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = ProcessListJobs_MFJobDataA;
        BSTArrayBase_InitialReserve(ProcessListJobs_MFJobDataA_iSize, &tmp, 0x10 + 0x10, 0x10);
    }
    atexit_atonexit(atexit_ProcessListJobs_MFJobDataA);
}
}   // namespace ns_init_ProcessListJobs_MFJobDataA

// @f4 0x142aad360  game/ai/ProcessLists.cpp:819
namespace ns_init_MovementMessageQueue {
extern unsigned char MovementMessageQueue[];
void BSTLocklessQueue_ObjQueueBase_ctor_Actor(void*);

void init_MovementMessageQueue()
{
    BSTLocklessQueue_ObjQueueBase_ctor_Actor(MovementMessageQueue);
}
}   // namespace ns_init_MovementMessageQueue

// @f4 0x142aad370  game/ai/ProcessLists.cpp:469
namespace ns_init_PackageLocationsAwaitingPathsA {
extern unsigned char PackageLocationsAwaitingPathsA[];
extern unsigned char PackageLocationsAwaitingPathsA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_PackageLocationsAwaitingPathsA();

void init_PackageLocationsAwaitingPathsA()
{
    BSTArrayHeapAllocator_ctor(PackageLocationsAwaitingPathsA);
    BSTArrayBase_ctor(PackageLocationsAwaitingPathsA_iSize);
    atexit_atonexit(atexit_PackageLocationsAwaitingPathsA);
}
}   // namespace ns_init_PackageLocationsAwaitingPathsA

// @f4 0x142aad3a0  game/ai/ProcessLists.cpp:453
extern int ProcessArraysLock_uiLockCount;

void init_ProcessArraysLock()
{
    ProcessArraysLock_uiLockCount = 0;
}

// @f4 0x142aad3b0  game/ai/ProcessLists.cpp:1481
namespace ns_init_ProcessListJobs_RagdollVelUpdateDataA {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

extern BSTArrayHeapAllocator_ctor_ ProcessListJobs_RagdollVelUpdateDataA;
extern BSTArrayBase_ctor_ ProcessListJobs_RagdollVelUpdateDataA_iSize;

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
void atexit_ProcessListJobs_RagdollVelUpdateDataA();
void atexit_atonexit(void (*function)());

struct Array
{
    void Reserve(uint32_t count, uint32_t itemSize)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&ProcessListJobs_RagdollVelUpdateDataA);
        BSTArrayBase_InitialReserve(&ProcessListJobs_RagdollVelUpdateDataA_iSize, functor, count, itemSize);
    }
};

void init_ProcessListJobs_RagdollVelUpdateDataA()
{
    new (&ProcessListJobs_RagdollVelUpdateDataA) BSTArrayHeapAllocator_ctor_();
    new (&ProcessListJobs_RagdollVelUpdateDataA_iSize) BSTArrayBase_ctor_();
    ((Array*)&ProcessListJobs_RagdollVelUpdateDataA)->Reserve(0x40, 8);
    atexit_atonexit(atexit_ProcessListJobs_RagdollVelUpdateDataA);
}
}   // namespace ns_init_ProcessListJobs_RagdollVelUpdateDataA

// @f4 0x142aad410  game/ai/ProcessLists.cpp:450
extern int TempChangeListLock_uiLockCount;

void init_TempChangeListLock()
{
    TempChangeListLock_uiLockCount = 0;
}

// @f4 0x142aad720  game/ai/ProcessLists.cpp:173
namespace ns_init_bTaskletActorSceneGraphUpdates {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bTaskletActorSceneGraphUpdates;   // INISetting "bTaskletActorSceneGraphUpdates:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bTaskletActorSceneGraphUpdates();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bTaskletActorSceneGraphUpdates:General": registers it with the INISettingCollection.
// src: STRING "bTaskletActorSceneGraphUpdates:General" (the key of the setting at bTaskletActorSceneGraphUpdates)
void InitINISetting_bTaskletActorSceneGraphUpdates_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bTaskletActorSceneGraphUpdates);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bTaskletActorSceneGraphUpdates);
}
}   // namespace ns_init_bTaskletActorSceneGraphUpdates

// @f4 0x142aad780  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ProcessLists {
extern float fHk2BSScaleSC_ProcessLists;
extern float fBS2HkScaleSC_ProcessLists;

float init_bhkConvert_fBS2HkScaleSC_ProcessLists()
{
    fBS2HkScaleSC_ProcessLists = 1.0f / fHk2BSScaleSC_ProcessLists;
    return 1.0f / fHk2BSScaleSC_ProcessLists;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ProcessLists

// @f4 0x142aad880  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ProcessLists {
extern float DEG_15_ProcessLists;
extern float fMaxAngleToConsiderForwardC_ProcessLists;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ProcessLists()
{
    fMaxAngleToConsiderForwardC_ProcessLists = DEG_15_ProcessLists;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ProcessLists

// @f4 0x142aad8a0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ProcessLists {
extern float DEG_15_ProcessLists;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ProcessLists;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ProcessLists()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ProcessLists = DEG_15_ProcessLists;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ProcessLists

// @f4 0x142aada80  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ProcessLists {
extern float DEG_1_ProcessLists;
extern float fSmallAngleS_ProcessLists;

void init_Movement_Constants_fSmallAngleS_ProcessLists()
{
    fSmallAngleS_ProcessLists = DEG_1_ProcessLists;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ProcessLists

// @f4 0x142aadaa0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ProcessLists {
extern float DEG_1_ProcessLists;
extern float fSmallAngleSpeedS_ProcessLists;

void init_Movement_Constants_fSmallAngleSpeedS_ProcessLists()
{
    fSmallAngleSpeedS_ProcessLists = DEG_1_ProcessLists;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ProcessLists

// @f4 0x142aadb20  game/ai/ProcessLists.cpp:6134
namespace ns_init_processListMovementInterfaceSingleton {
extern unsigned char processListMovementInterfaceSingleton[];
extern void* BSTSingletonExplicit_IMovementFormIDManager_QinstancePtr_pInstanceS;
void atexit_atonexit(void (*)());
void atexit_processListMovementInterfaceSingleton();

void init_processListMovementInterfaceSingleton()
{
    BSTSingletonExplicit_IMovementFormIDManager_QinstancePtr_pInstanceS = processListMovementInterfaceSingleton;
    atexit_atonexit(atexit_processListMovementInterfaceSingleton);
}
}   // namespace ns_init_processListMovementInterfaceSingleton

// @f4 0x142aadb40  game/ai/ProcessLists.cpp:1811
namespace ns_init_uMaxAnimatedClothCount {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting uMaxAnimatedClothCount;   // INISetting "uMaxClothCount:Cloth"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uMaxAnimatedClothCount();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxClothCount:Cloth": registers it with the INISettingCollection.
// src: STRING "uMaxClothCount:Cloth" (the key of the setting at uMaxAnimatedClothCount)
void InitINISetting_uMaxClothCount_Cloth()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uMaxAnimatedClothCount);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_uMaxAnimatedClothCount);
}
}   // namespace ns_init_uMaxAnimatedClothCount

// @f4 0x142aadba0  game/ai/ProcessLists.cpp:1810
namespace ns_init_uMaxSimulatedClothCount {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting uMaxSimulatedClothCount;   // INISetting "uMaxClothCount:Cloth"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uMaxSimulatedClothCount();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxClothCount:Cloth": registers it with the INISettingCollection.
// src: STRING "uMaxClothCount:Cloth" (the key of the setting at uMaxSimulatedClothCount)
void init_uMaxSimulatedClothCount()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uMaxSimulatedClothCount);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_uMaxSimulatedClothCount);
}
}   // namespace ns_init_uMaxSimulatedClothCount

// @f4 0x142aadc00  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ProcessLists {
extern float fBS2HkScaleSC_ProcessLists;
extern float vBS2HkScaleSC_ProcessLists;
extern float vBS2HkScaleSC_m128_f32_1_ProcessLists;
extern float vBS2HkScaleSC_m128_f32_2_ProcessLists;

void init_bhkConvert_vBS2HkScaleSC_ProcessLists()
{
	vBS2HkScaleSC_ProcessLists = fBS2HkScaleSC_ProcessLists;
	vBS2HkScaleSC_m128_f32_1_ProcessLists = fBS2HkScaleSC_ProcessLists;
	vBS2HkScaleSC_m128_f32_2_ProcessLists = fBS2HkScaleSC_ProcessLists;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ProcessLists

// @f4 0x142aadc30  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ProcessLists {
extern float fHk2BSScaleSC_ProcessLists;
extern float vHk2BSScaleSC_ProcessLists;
extern float vHk2BSScaleSC_m128_f32_1_ProcessLists;
extern float vHk2BSScaleSC_m128_f32_2_ProcessLists;

void init_bhkConvert_vHk2BSScaleSC_ProcessLists()
{
	vHk2BSScaleSC_ProcessLists = fHk2BSScaleSC_ProcessLists;
	vHk2BSScaleSC_m128_f32_1_ProcessLists = fHk2BSScaleSC_ProcessLists;
	vHk2BSScaleSC_m128_f32_2_ProcessLists = fHk2BSScaleSC_ProcessLists;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ProcessLists

// @f4 0x142be44b0
namespace ns_atexit_LowListIndex_EndEvent {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* object);
extern void* LowListIndex_EndEvent;

// Exit-time destructor of a global event object: closes its handle.
void atexit_LowListIndex_EndEvent()
{
    CloseHandle(LowListIndex_EndEvent);
}
}   // namespace ns_atexit_LowListIndex_EndEvent

// @f4 0x142be44c0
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

// @f4 0x142be4580
namespace ns_atexit_LowListIndex_StartEvent {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern void* LowListIndex_StartEvent;

void atexit_LowListIndex_StartEvent()
{
    CloseHandle(LowListIndex_StartEvent);
}
}   // namespace ns_atexit_LowListIndex_StartEvent

// @f4 0x142be4590
namespace ns_atexit_ProcessListJobs_ActorProcessDataA {
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long refCount;
};

struct ProcessHandleOwner
{
    unsigned char precedingBases[0x20];
    NiRefObject handleRef;
};

struct ActorProcessEntry
{
    ProcessHandleOwner* actor;
    uint64_t processData;
};

extern BSTArrayHeapAllocator ProcessListJobs_ActorProcessDataA;
extern uint32_t ProcessListJobs_ActorProcessDataA_iSize;

void BSTArrayBase_dtor(uint32_t* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 0x142be4590
void DestroyActorProcessDataA()
{
    ActorProcessEntry* entry = static_cast<ActorProcessEntry*>(ProcessListJobs_ActorProcessDataA.data);
    if (entry != nullptr)
    {
        const uint32_t count = ProcessListJobs_ActorProcessDataA_iSize;
        if (count != 0)
        {
            size_t remaining = count;
            do
            {
                ProcessHandleOwner* actor = entry->actor;
                if (actor != nullptr)
                {
                    NiRefObject* handle = &actor->handleRef;
                    if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0)
                        handle->DeleteThis();
                }
                ++entry;
            } while (--remaining != 0);
        }
        ProcessListJobs_ActorProcessDataA.Deallocate();
        ProcessListJobs_ActorProcessDataA_iSize = 0;
    }
    BSTArrayBase_dtor(&ProcessListJobs_ActorProcessDataA_iSize);
    BSTArrayHeapAllocator_dtor(&ProcessListJobs_ActorProcessDataA);
}
}   // namespace ns_atexit_ProcessListJobs_ActorProcessDataA

// @f4 0x142be4620
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_ProcessLists {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_ProcessLists;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_ProcessLists() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_ProcessLists); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_ProcessLists

// @f4 0x142be4630
namespace ns_atexit_ProcessListJobs_MFJobDataA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray ProcessListJobs_MFJobDataA;
void BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_ProcessListJobs_MFJobDataA()
{
    if (ProcessListJobs_MFJobDataA.heap.data) {
        BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_DestructItems(&ProcessListJobs_MFJobDataA, 0, ProcessListJobs_MFJobDataA.base.size);
        ProcessListJobs_MFJobDataA.heap.Deallocate();
        ProcessListJobs_MFJobDataA.base.size = 0;
    }
    BSTArrayBase_dtor(&ProcessListJobs_MFJobDataA.base);
    BSTArrayHeapAllocator_dtor(&ProcessListJobs_MFJobDataA.heap);
}
}   // namespace ns_atexit_ProcessListJobs_MFJobDataA

// @f4 0x142be4690
namespace ns_atexit_PackageLocationsAwaitingPathsA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray PackageLocationsAwaitingPathsA;
void BSTArray_DestructItems_PackageLocationsAwaitingPaths(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_PackageLocationsAwaitingPathsA()
{
    if (PackageLocationsAwaitingPathsA.heap.data) {
        BSTArray_DestructItems_PackageLocationsAwaitingPaths(&PackageLocationsAwaitingPathsA, 0, PackageLocationsAwaitingPathsA.base.size);
        PackageLocationsAwaitingPathsA.heap.Deallocate();
        PackageLocationsAwaitingPathsA.base.size = 0;
    }
    BSTArrayBase_dtor(&PackageLocationsAwaitingPathsA.base);
    BSTArrayHeapAllocator_dtor(&PackageLocationsAwaitingPathsA.heap);
}
}   // namespace ns_atexit_PackageLocationsAwaitingPathsA

// @f4 0x142be46f0
namespace ns_atexit_ProcessListJobs_RagdollVelUpdateDataA {
struct Object;
struct NiRefObject;

struct Object
{
    NiRefObject* m0; // +0x0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int ProcessListJobs_RagdollVelUpdateDataA_iSize;
extern void* ProcessListJobs_RagdollVelUpdateDataA;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_ProcessListJobs_RagdollVelUpdateDataA()
{
    Object* value7 = (Object*)ProcessListJobs_RagdollVelUpdateDataA;
    if (ProcessListJobs_RagdollVelUpdateDataA != 0)
    {
        Object* value6 = (Object*)ProcessListJobs_RagdollVelUpdateDataA;
        if (ProcessListJobs_RagdollVelUpdateDataA_iSize != 0)
        {
            void* value = ProcessListJobs_RagdollVelUpdateDataA;
            int value2 = ProcessListJobs_RagdollVelUpdateDataA_iSize;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    NiRefObject* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value5->DeleteThis();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&ProcessListJobs_RagdollVelUpdateDataA);
        ProcessListJobs_RagdollVelUpdateDataA_iSize = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&ProcessListJobs_RagdollVelUpdateDataA_iSize);
    BSTArrayHeapAllocator_dtor(&ProcessListJobs_RagdollVelUpdateDataA);
}
}   // namespace ns_atexit_ProcessListJobs_RagdollVelUpdateDataA

// @f4 0x142be4970
namespace ns_atexit_bTaskletActorSceneGraphUpdates {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bTaskletActorSceneGraphUpdates:General".
extern SettingT<INISettingCollection> bTaskletActorSceneGraphUpdates;

// Exit-time destructor of the INI setting "bTaskletActorSceneGraphUpdates:General".  src: STRING "bTaskletActorSceneGraphUpdates:General" (the setting's key)
void DestroyINISetting_bTaskletActorSceneGraphUpdates_General()
{
    bTaskletActorSceneGraphUpdates.~SettingT();
}
}   // namespace ns_atexit_bTaskletActorSceneGraphUpdates

// @f4 0x142be49b0
namespace ns_atexit_fClothLODDistanceSqr {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fClothLODDistanceSqr:Cloth".
extern SettingT<INISettingCollection> fClothLODDistanceSqr;

// Exit-time destructor of the INI setting "fClothLODDistanceSqr:Cloth".  src: STRING "fClothLODDistanceSqr:Cloth" (the setting's key)
void DestroyINISetting_fClothLODDistanceSqr_Cloth()
{
    fClothLODDistanceSqr.~SettingT();
}
}   // namespace ns_atexit_fClothLODDistanceSqr

// @f4 0x142be49f0
namespace ns_atexit_fClothTimingBudget {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fClothTimingBudget:Cloth".
extern SettingT<INISettingCollection> fClothTimingBudget;

// Exit-time destructor of the INI setting "fClothTimingBudget:Cloth".  src: STRING "fClothTimingBudget:Cloth" (the setting's key)
void DestroyINISetting_fClothTimingBudget_Cloth()
{
    fClothTimingBudget.~SettingT();
}
}   // namespace ns_atexit_fClothTimingBudget

// @f4 0x142be4b70
namespace ns_atexit_processListMovementInterfaceSingleton {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IMovementFormIDManager_vftable[];
extern void* processListMovementInterfaceSingleton;
extern void* BSTSingletonExplicit_IMovementFormIDManager_QinstancePtr_pInstanceS;

void* atexit_processListMovementInterfaceSingleton()
{
    BSTSingletonExplicit_IMovementFormIDManager_QinstancePtr_pInstanceS = 0;
    processListMovementInterfaceSingleton = IMovementFormIDManager_vftable;
    return IMovementFormIDManager_vftable;
}
}   // namespace ns_atexit_processListMovementInterfaceSingleton

// @f4 0x142be4b90
namespace ns_atexit_uMaxAnimatedClothCount {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* uMaxAnimatedClothCount;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

void atexit_uMaxAnimatedClothCount()
{
	uMaxAnimatedClothCount = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&uMaxAnimatedClothCount));
	Setting_dtor(&uMaxAnimatedClothCount);
}
}   // namespace ns_atexit_uMaxAnimatedClothCount

// @f4 0x142be4bd0
namespace ns_atexit_uMaxSimulatedClothCount {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* uMaxSimulatedClothCount;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

void atexit_uMaxSimulatedClothCount()
{
	uMaxSimulatedClothCount = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&uMaxSimulatedClothCount));
	Setting_dtor(&uMaxSimulatedClothCount);
}
}   // namespace ns_atexit_uMaxSimulatedClothCount
