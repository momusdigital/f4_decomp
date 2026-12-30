// Functions of shared/tesforms/character/TESQuestTarget in the original source (src: PDB 1.10.155).
#define BSSPINLOCK_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTSmallArrayHeapAllocator_24.h"
#include "NiPointer.h"
#include <string.h>
#include <stdlib.h>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/BSTArrayIterator.h"
#include "types/ActorLockData.h"
#include "types/BSActorPathingMessage.h"

// @f4 0x1405fb4a0  shared/tesforms/character/TESQuestTarget.cpp:191
#pragma push_macro("BSSPINLOCK_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_DeferredBuildPathToTarget {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSPINLOCK_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

// The copy constructor takes the destination first and returns it in the result register.
extern BSPathingLocation *BSPathingLocation_ctor_2(BSPathingLocation *destination, const BSPathingLocation &source);
// The destructor receives the location whose cell reference must be released.
extern void BSPathingLocation_dtor(BSPathingLocation *location);

// Every conditional return owns a cell and is destroyed after the copy.
struct OwnedLocation : BSPathingLocation {
  OwnedLocation(const OwnedLocation &source) { BSPathingLocation_ctor_2(this, source); }
  ~OwnedLocation() { BSPathingLocation_dtor(this); }
};
static_assert(sizeof(OwnedLocation) == sizeof(BSPathingLocation), "location return buffer");
// The fallback copy takes the destination in the return buffer and returns its address.
extern OwnedLocation BSPathingLocation_ctor_2(const BSPathingLocation &);

class Pathing {
public:
  // Both overloads return a location in the second argument and transfer its cell reference.
  OwnedLocation MakePathingLocation(const Actor *);
  OwnedLocation MakePathingLocation(const TESObjectREFR *);
};
extern Actor *pPlayer_2;
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
extern TESObjectREFR *TESObjectREFR_GetWorldLocationMarkerRef(const TESObjectREFR *);
// The actor and the handle return buffer are the first two arguments.
extern ActorHandle *Actor_GetActorHandle(Actor *, ActorHandle *);

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup takes the handle and the output pointer by reference.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *, const BSPathingLocation &);

template <class T, template <class> class RefCount> class BSTSmartPointer {
public:
  T *pPtr;
  T *operator->() const { return pPtr; }
  BSTSmartPointer(T *ptr) : pPtr(ptr) {
    if (ptr)
      ptr->IncRef();
  }
  template <class U> BSTSmartPointer(const BSTSmartPointer<U, RefCount> &other) : pPtr(other.pPtr) {
    if (pPtr)
      pPtr->IncRef();
  }
  ~BSTSmartPointer() {
    if (pPtr)
      pPtr->DecRef();
  }
  BSTSmartPointer &operator=(T *ptr) {
    T *old = pPtr;
    if (ptr != old) {
      if (ptr)
        ptr->IncRef();
      pPtr = ptr;
      if (old)
        old->DecRef();
    }
    return *this;
  }
};

class BSPathingLockData : public BSIntrusiveRefCounted {
public:
  // The first virtual slot deletes the object when the last reference drops.
  virtual void *Destroy(unsigned deallocate);
  void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRef() {
    if (!_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)))
      Destroy(1);
  }
};
class PathingLockData : public BSPathingLockData {
public:
  ActorHandle hActor;
  ActorLockData LockData;
  bool bRespectMinUse;
  PathingLockData(const unsigned *, bool);
  static void *operator new(size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
};

class BSActorPathingMessageQueue;
extern void *BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue *, unsigned);
// The first word selects inline storage before the array count is constructed.
struct MessageAllocator : BSTSmallArrayHeapAllocator<24> {
  MessageAllocator() {
    const unsigned inlineFlag = 0x80000000u;
    memcpy(ExtendedBuffer, &inlineFlag, sizeof(inlineFlag));
  }
};
struct MessageQueueRefCount : BSIntrusiveRefCounted {
  MessageQueueRefCount() { uiRefCount = 0; }
};
class BSActorPathingMessageQueue : public MessageQueueRefCount {
public:
  BSTArray<BSActorPathingMessage, MessageAllocator> MessagesA;
  BSSpinLock MessagesALock;
  BSActorPathingMessageQueue() {}
  static void *operator new(size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
  void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRef() {
    if (!_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)))
      BSActorPathingMessageQueue_scalar_deleting_dtor(this, 1);
  }
};
struct BSPathingStart {
  void SetLocation(const BSPathingLocation &loc) {
    unsigned char client = Location.uiClientData;
    BSPathingLocation_operator_assign(&Location, loc);
    Location.uiClientData = client;
  }
  BSPathingLocation Location;
  float Tangent;
};
struct BSPathingGoal {
  void SetLocation(const BSPathingLocation &loc) {
    unsigned char client = Location.uiClientData;
    BSPathingLocation_operator_assign(&Location, loc);
    Location.uiClientData = client;
  }
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  // The first virtual slot deletes the object when the last reference drops.
  virtual void *Destroy(unsigned deallocate);
  BSPathingStart Start;
  BSPathingGoal Goal;
  unsigned char RestrictionsAndSearchParameters[0x28];
  unsigned char ActorAttributeValues[0x18];
  unsigned uiData;
  unsigned char remainingRequestState[0x140 - 0xdc];
  void SetActorLockData(const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> &);
  void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRef() {
    if (!_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)))
      Destroy(1);
  }
};
class QuestPathingRequest : public BSPathingRequest {
public:
  unsigned char TelPath[0x50];
  QuestPathingRequest();
  static void *operator new(size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
  void SetStraightLinePath(bool);
  void SetFallbackStartAndEnd(BSPathingLocation &, BSPathingLocation &);
};

// Resolving a quest target takes a handle by value and passes a separate copy to the lookup.
struct TargetHandle : RefHandle {
  TargetHandle(const RefHandle &other) { iBits = other.iBits; }
  TargetHandle(const TargetHandle &other) { iBits = other.iBits; }
};
class TESQuestTarget {
public:
  struct REF_DATA {
    unsigned char _TeleportPath[0x50];
    RefHandle hReference;
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spPathMessageQueue;
    RefHandle GetReference(bool) const;
  };
};
class BSPathManager;
extern BSPathManager BSPathManager_QInstance_instance;
extern unsigned BSPathManager_QInstance_local_static_guard;
extern BSPathManager *BSPathManager_ctor(BSPathManager *);
// The path manager registers a cleanup callback after initialization.
extern void atexit_BSPathManager_QInstance_instance();

class PathManagerImpl;
class BSPathManager {
public:
  PathManagerImpl* pImpl;
  unsigned char timers[17];
  bool bForceImmediate;
  static BSPathManager &Instance() {
    if (!(BSPathManager_QInstance_local_static_guard & 1)) {
      BSPathManager_QInstance_local_static_guard |= 1;
      BSPathManager_ctor(&BSPathManager_QInstance_instance);
      atexit(atexit_BSPathManager_QInstance_instance);
    }
    return BSPathManager_QInstance_instance;
  }
  bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &,
                 const BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> &,
                 bool);
};
static_assert(sizeof(PathingLockData) == 0x48, "pathing lock data");
static_assert(sizeof(BSActorPathingMessageQueue) == 0x38, "message queue");
static_assert(sizeof(QuestPathingRequest) == 0x190, "quest pathing request");

static inline void ResolveTarget(TargetHandle handle, NiPointer<TESObjectREFR> &target) {
  const RefHandle copy = handle;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(copy, target);
}

// src: PC_PDB_2019 0x1405fb4a0
void DeferredBuildPathToTarget(TESQuestTarget::REF_DATA *apRefData, bool abIgnoreLocks,
                               bool abUseStraightLinePath) {
  if (!apRefData || apRefData->spPathMessageQueue.pPtr)
    return;

  OwnedLocation playerLoc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pPlayer_2);
  const TESObjectREFR *marker = TESObjectREFR_GetWorldLocationMarkerRef(pPlayer_2);
  OwnedLocation playerMarkerRefLoc =
      marker ? BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(marker) : BSPathingLocation_ctor_2(playerLoc);

  TargetHandle handle(apRefData->GetReference(true));
  NiPointer<TESObjectREFR> sptargetRef;
  ResolveTarget(handle, sptargetRef);
  Actor *targetActor = sptargetRef->cFormType == 0x41 ? static_cast<Actor *>(&*sptargetRef) : 0;
  OwnedLocation targetLoc = targetActor ? BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(targetActor)
                                        : BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(sptargetRef);
  marker = TESObjectREFR_GetWorldLocationMarkerRef(sptargetRef);
  OwnedLocation targetMarkerRefLoc =
      marker ? BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(marker) : BSPathingLocation_ctor_2(targetLoc);

  ActorHandle playerHandle;
  BSTSmartPointer<PathingLockData, BSTSmartPointerIntrusiveRefCount> lockData =
      new PathingLockData(&Actor_GetActorHandle(pPlayer_2, &playerHandle)->iBits, true);
  apRefData->spPathMessageQueue = new BSActorPathingMessageQueue;
  BSTSmartPointer<QuestPathingRequest, BSTSmartPointerIntrusiveRefCount> request =
      new QuestPathingRequest();
  request->SetActorLockData(lockData);
  unsigned &flags = request->uiData;
  flags &= ~12u;
  flags |= abIgnoreLocks ? 4 : 12;
  request->SetStraightLinePath(abUseStraightLinePath);
  request->Start.SetLocation(playerLoc);
  request->Goal.SetLocation(targetLoc);
  request->SetFallbackStartAndEnd(playerMarkerRefLoc, targetMarkerRefLoc);
  BSPathManager::Instance().BuildPath(request, apRefData->spPathMessageQueue, true);
}
}   // namespace ns_DeferredBuildPathToTarget
#pragma pop_macro("BSSPINLOCK_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1405fb980  shared/tesforms/character/TESQuestTarget.cpp:241
namespace ns_CheckForDeferredBuildResults {
template<class T> struct BSTSmartPointerIntrusiveRefCount {};

class BSIntrusiveRefCounted {
public:
    long uiRefCount;   // PDB: unsigned int; long for the _Interlocked intrinsics
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
};

class BSPathingSolution : public BSIntrusiveRefCounted {
};
extern void BSPathingSolution_dtor(BSPathingSolution *);   // BSPathingSolution destructor body (not in the PDB mapping)

class TeleportPath {
public:
    char pathData[0x50];
    TeleportPath &operator=(const TeleportPath &aPath);
};

// The request the quest target queued: the listing copies its TeleportPath from +0x140, past the 0x140-byte
// BSPathingRequest base.
class QuestPathingRequest : public BSPathingRequest {
public:
    char requestData[0x130];
    TeleportPath Path;   // 0x140
};

template<class T, template<class> class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template<> class BSTSmartPointer<BSPathingRequest> {
public:
    BSPathingRequest *pPtr;
    BSTSmartPointer(const BSTSmartPointer &rhs) : pPtr(rhs.pPtr) {
        if (pPtr) _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer() {
        BSPathingRequest *request = pPtr;
        if (request && _InterlockedDecrement(&request->uiRefCount) == 0)
            delete request;
    }
    BSTSmartPointer &operator=(BSPathingRequest *apPtr) {
        if (pPtr != apPtr) {
            BSPathingRequest *old = pPtr;
            pPtr = apPtr;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
                delete old;
        }
        return *this;
    }
    BSPathingRequest *get() const { return pPtr; }
};

template<> class BSTSmartPointer<BSPathingSolution> {
public:
    BSPathingSolution *pPtr;
    ~BSTSmartPointer() {
        BSPathingSolution *solution = pPtr;
        if (solution && _InterlockedDecrement(&solution->uiRefCount) == 0) {
            BSPathingSolution_dtor(solution);
            MemoryManager::Instance().Deallocate(solution, false);
        }
    }
    BSTSmartPointer &operator=(BSPathingSolution *apPtr) {
        if (pPtr != apPtr) {
            BSPathingSolution *old = pPtr;
            pPtr = apPtr;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0) {
                BSPathingSolution_dtor(old);
                MemoryManager::Instance().Deallocate(old, false);
            }
        }
        return *this;
    }
};

class BSActorPathingMessage {
public:
    unsigned int eType;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
    BSActorPathingMessage();
};

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted {
public:
    bool TryPop(BSActorPathingMessage &arMessage);
};
extern void *BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue *self, unsigned int arg0);  // BSActorPathingMessageQueue::`scalar deleting destructor'

template<> class BSTSmartPointer<BSActorPathingMessageQueue> {
public:
    BSActorPathingMessageQueue *pPtr;
    BSTSmartPointer &operator=(BSActorPathingMessageQueue *apPtr) {
        if (pPtr != apPtr) {
            BSActorPathingMessageQueue *old = pPtr;
            pPtr = apPtr;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
                BSActorPathingMessageQueue_scalar_deleting_dtor(old, 1);
        }
        return *this;
    }
    BSActorPathingMessageQueue *operator->() const { return pPtr; }
    operator BSActorPathingMessageQueue *() const { return pPtr; }
};

class TESQuestTarget {
public:
    struct REF_DATA {
        TeleportPath _TeleportPath;   // 0x0
        unsigned int hReference;   // 0x50
        BSTSmartPointer<BSActorPathingMessageQueue> spPathMessageQueue;   // 0x58
        bool bForceRebuildQueued;   // 0x60
    };
};

namespace {

// src: PC_PDB_2019 0x1405fb980
bool CheckForDeferredBuildResults(TESQuestTarget::REF_DATA *apRefData)
{
    bool bResult = false;
    if (apRefData && apRefData->spPathMessageQueue) {
        BSActorPathingMessage resultMsg;
        if (apRefData->spPathMessageQueue->TryPop(resultMsg)) {
            // The listing holds its own reference to the request (lock inc into rbx) while it copies the path.
            BSTSmartPointer<BSPathingRequest> spRequest(resultMsg.spRequest);
            if (resultMsg.eType == 0)
                apRefData->_TeleportPath = static_cast<QuestPathingRequest *>(spRequest.get())->Path;
            resultMsg.spRequest = 0;
            resultMsg.spSolution = 0;
            spRequest = 0;
            apRefData->spPathMessageQueue = 0;
            bResult = true;
        }
    }
    return bResult;
}

}  // namespace
}   // namespace ns_CheckForDeferredBuildResults

// @f4 0x1405fc320  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_TESQuestTarget {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 (TESQuestTarget::REF_DATA)
class TESQuestTarget
{
public:
    struct REF_DATA;
};

// The lambda in TESQuestTarget.cpp that handles each target reference; its body is not inlined.
class lambda_8420aa5de5113fd768680bc6d98bfd44
{
public:
    BSContainer::ForEachResult operator()(TESQuestTarget::REF_DATA* apData, bool& rbRemove) const { return TESQuestTarget_lambda_8420aa5d_operator_call(apData, rbRemove); }

    // The lambda's body (its call operator).
    BSContainer::ForEachResult TESQuestTarget_lambda_8420aa5d_operator_call(TESQuestTarget::REF_DATA* apData, bool& rbRemove) const;

    char cCaptures[0x8];
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x1405fc320
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        T kItem = *it;
        bool bshouldDelete = false;
        eResult = aFunctor(kItem, bshouldDelete);
        if (bshouldDelete)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<TESQuestTarget::REF_DATA*>::ConditionalRemove<lambda_8420aa5de5113fd768680bc6d98bfd44>(
    const lambda_8420aa5de5113fd768680bc6d98bfd44& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_TESQuestTarget

// @f4 0x1405fc520  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_TESQuestTarget_REF_DATA {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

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

namespace BSContainer {
    // Deletes each element it visits.  src: PC_PDB_2019 (class name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& arpElement)
        {
            delete arpElement;
            return Continue;
        }
    };
}

class BSActorPathingMessageQueue;

// BSActorPathingMessageQueue's scalar deleting destructor (bound in the shared symbol map)
void* BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue* apQueue, unsigned int auiFlags);

// src: PC_PDB_2019 (class name).  Reasoned layout: the reference count comes first.
class BSActorPathingMessageQueue {
public:
    volatile long iRefCount;
};

// src: PC_PDB_2019 (class name and destructor)
class TeleportPath {
public:
    ~TeleportPath();

    uint8_t unk00[0x58];
};

class TESQuestTarget {
public:
    // One reference a quest target points at, with its pathing.  src: PC_PDB_2019 (class name).  Reasoned field.
    struct REF_DATA : public TeleportPath {
        ~REF_DATA()
        {
            BSActorPathingMessageQueue* pQueue = pMessageQueue;
            if (pQueue) {
                if (_InterlockedDecrement(&pQueue->iRefCount) == 0) {
                    BSActorPathingMessageQueue_scalar_deleting_dtor(pQueue, 1);
                }
            }
        }

        static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

        BSActorPathingMessageQueue* pMessageQueue;
    };
};

// src: PC_PDB_2019 0x1405fc520
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto&& current = begin();
    auto&& last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<TESQuestTarget::REF_DATA*, BSTArrayHeapAllocator>::ForEach(BSContainer::ArrayElementDeleter<TESQuestTarget::REF_DATA>&);
}   // namespace ns_BSTArray_ForEach_TESQuestTarget_REF_DATA
