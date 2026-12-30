// Functions of shared/ai/BGSProcedureEscort in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/IAIWorldLocation.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSPathingSolution.h"
#include "shared/ActorHandle.h"
#include "shared/HandleManager.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "types/BSActorPathingMessageQueue.h"

// @f4 0x1406d0110  shared/ai/BGSProcedureEscort.cpp:1482
namespace ns_BGSProcedureEscortExecState_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    T* pObject;
};

class PathingRequest;

class AITimeStamp
{
public:
    AITimeStamp() : fTime(FLT_MAX) {}

    float fTime;
};

class BSPathingRequest;
class BGSDeferredPathHelper
{
public:
    BGSDeferredPathHelper() : pOwner(0), bPending(false) {}

    BSTSmartPointer<BSPathingSolution> spSolution;
    BSPathingRequest* pOwner;
    bool bPending;
};

class BGSProcedureEscortExecState : public BGSTypedItem<BGSProcedureEscortExecState, IProcedureTreeExecState>
{
public:
    BGSProcedureEscortExecState();
    virtual ~BGSProcedureEscortExecState();

    const IAIWorldLocation* pDestination;
    BSTArray<ActorHandle> EscortedActorsA;
    BSTSmartPointer<PathingRequest> spPathRequest;
    BGSDeferredPathHelper DeferredPathHelper;
    BSTSmartPointer<BSPathingRequest> spMeToGoalRequest;
    BSTSmartPointer<BSPathingRequest> spEscortedToGoalRequest;
    BSTSmartPointer<BSActorPathingMessageQueue> spMeToGoalMessageQueue;
    BSTSmartPointer<BSActorPathingMessageQueue> spEscortedToGoalMessageQueue;
    float fStartStopDelay;
    AITimeStamp WaitEventTime;
    float fDistEscorterToGoal;
    float fDistEscortedToGoal;
    bool bInitialized;
    bool bPreferPreferredPath;
    bool bWaitingForEscortedActors;
    bool bEscorterArrived;
    bool bSucceeded;
};

// src: PC_PDB_2019 0x1406d0110
BGSProcedureEscortExecState::BGSProcedureEscortExecState()
    : pDestination(0),
      fStartStopDelay(0.0f),
      fDistEscorterToGoal(0.0f),
      fDistEscortedToGoal(0.0f),
      bInitialized(false),
      bPreferPreferredPath(false),
      bWaitingForEscortedActors(false),
      bEscorterArrived(false),
      bSucceeded(false)
{
}
}   // namespace ns_BGSProcedureEscortExecState_ctor

// @f4 0x1406d0960  shared/ai/BGSProcedureEscort.cpp:1494
namespace ns_BGSProcedureEscortExecState_CleanUp {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) &
         0x3ff) == 0)
      DeleteThis();
  }
  uint32_t uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T &operator*() const { return *m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class M> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  bool IsDisabled() const { return ((formFlags >> 11) & 1) != 0; }
  TESFileArray* sourceFiles;
  uint32_t formFlags;
  uint32_t formID;
  char pad18[8];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class Actor;
class TESPackage {
public:
  bool GetIsCreated() const throw();
};

class AIProcess;
extern TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *self) throw();

class AIProcess {
public:
  void SetUpdateEditorDeadActorModel(bool abVal) throw();
  TESPackage *GetPackageThatIsRunning() throw() { return AIProcess_GetPackageThatIsRunning_2(this); }
  void ClearCurrentPackage(Actor &arActor) throw();
};

class Actor : public TESObjectREFR {
public:
  bool IsFollowing(Actor *apLeader) throw();
  char pad30[0x300 - 0x30];
  AIProcess *currentProcess;
};

namespace TESObjectREFR_Events {
void SendEscortWaitStop(const NiPointer<TESObjectREFR> &ahActor) throw();
}


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> iterator;
  iterator begin() {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(data);
    return iterator(first);
  }
  iterator end() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(data) + size;
    return iterator(last);
  }
  void Clear() {
    if (data) {
      Allocator::Deallocate();
      size = 0;
    }
  }
};

struct BGSProcedureCleanUpContext {
  Actor *pActor;
};



class PathingRequest;

class BGSProcedureEscortExecState
    : public BGSTypedItem<BGSProcedureEscortExecState, IProcedureTreeExecState> {
protected:
  const IAIWorldLocation *pDestination;
  BSTArray<BSPointerHandle<Actor> > EscortedActorsA;
  char pad28[0x7a - 0x28];
  bool bWaitingForEscortedActors;

  virtual void CleanUp(BGSProcedureCleanUpContext &arContext);
};

// src: PC_PDB_2019 0x1406d0960
void BGSProcedureEscortExecState::CleanUp(BGSProcedureCleanUpContext &arContext) {
  NiPointer<TESObjectREFR> spactor(arContext.pActor);
  if (bWaitingForEscortedActors)
    TESObjectREFR_Events::SendEscortWaitStop(spactor);
  if (arContext.pActor->currentProcess)
    arContext.pActor->currentProcess->SetUpdateEditorDeadActorModel(false);
  for (const BSPointerHandle<Actor> &hActor : EscortedActorsA) {
    NiPointer<Actor> spescortedActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spescortedActor);
    if (spescortedActor && !spescortedActor->IsDisabled()) {
      AIProcess *pProcess = spescortedActor->currentProcess;
      if (pProcess) {
        TESPackage *pPackage = pProcess->GetPackageThatIsRunning();
        if (pPackage && pPackage->GetIsCreated() && spescortedActor->IsFollowing(arContext.pActor))
          pProcess->ClearCurrentPackage(*spescortedActor);
      }
    }
  }
  EscortedActorsA.Clear();
}
}   // namespace ns_BGSProcedureEscortExecState_CleanUp

// @f4 0x1406d1740  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureEscort_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ParameterArray
{
    ParameterArray() { bPointerMode = false; }

    UnkArray ParametersA;
    bool bPointerMode;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray unk08;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedureEscort : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureEscort();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureEscort_IProcedure_Create()
{
    return new BGSProcedureEscort();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureEscort_IProcedure_Create
