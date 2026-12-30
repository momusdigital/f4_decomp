#define BSSPINLOCK_INLINE_LOCK
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSScript_IVirtualMachine.h"
#include <intrin.h>
#include <new>
#include <utility>

// Private stand-ins (Q5 debt): the kit has IVirtualMachine but not the other BSScript types, the BSTSmartPointer template,
// BSTCommonStaticMessageQueue or BSPrecisionTimer. Layouts are the PDB class layouts (offsets and sizes); only the fields
// this function touches are named.

// The thread's current memory context id (thread-local, +0x9c0 in the TLS block; no symbol in the map).
extern __declspec(thread) unsigned etMemContextS;
struct BSMemoryContextScope {
  explicit BSMemoryContextScope(unsigned auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
  ~BSMemoryContextScope() { etMemContextS = uiPrevious; }
  unsigned uiPrevious;
};

// Ticks per second as a float (global, read twice: the listing reloads it after the second GetTimer call).
extern float BSPrecisionTimer_fFrequencyMS;

class BSPrecisionTimer {
public:
  static __int64 GetTimer();  // 0x141b158f0
};

template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Release(T *apObject) {
    if (apObject && !_InterlockedDecrement(&apObject->uiRefCount))
      delete apObject;
  }
};

template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  BSTSmartPointer(T *p) : pPtr(p) {
    if (pPtr)
      _InterlockedIncrement(&pPtr->uiRefCount);
  }
  BSTSmartPointer(const BSTSmartPointer &p) : pPtr(0) {
    if (p.pPtr) {
      pPtr = p.pPtr;
      _InterlockedIncrement(&pPtr->uiRefCount);
    }
  }
  ~BSTSmartPointer() { Policy<T>::Release(pPtr); }
  BSTSmartPointer &operator=(const BSTSmartPointer &p) {
    T *pNew = p.pPtr;
    if (pNew != pPtr) {
      T *pOld = pPtr;
      if (pNew)
        _InterlockedIncrement(&pNew->uiRefCount);
      pPtr = pNew;
      Policy<T>::Release(pOld);
    }
    return *this;
  }
  BSTSmartPointer &operator=(T *p) {
    if (p != pPtr) {
      T *pOld = pPtr;
      pPtr = p;
      if (pPtr)
        _InterlockedIncrement(&pPtr->uiRefCount);
      Policy<T>::Release(pOld);
    }
    return *this;
  }
  T *operator->() const { return pPtr; }
  operator bool() const { return pPtr != 0; }
};

namespace BSScript {

class Stack;
struct IVMObjectBindInterface {
  virtual ~IVMObjectBindInterface();
};

class Variable {
public:
  unsigned __int64 VarType;     // 0x0: BSScript::TypeInfo, 8 bytes
  unsigned __int64 uiValue;     // 0x8
  ~Variable() { Cleanup(); }
private:
  void Cleanup();               // 0x1426f0960
};

class Stack {
public:
  enum State {
    kRunning, kFinished, kWaitingOnMemory, kWaitingOnLatentFunction, kWaitingInOtherStackForCall,
    kWaitingInOtherStackForReturn, kWaitingInOtherStackForReturnNoPop, kRetryReturnNoPop, kRetryCall
  };
  long uiRefCount;              // 0x0 (BSIntrusiveRefCounted; the PDB says unsigned int, long here because _Interlocked* takes long*)
  unsigned char pad_0004[0x64];
  State eState;                 // 0x68
  unsigned char pad_006c[0x14];
  unsigned int uiStackID;       // 0x80
  unsigned char pad_0084[0x1c];
  BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> kNextStack;   // 0xa0

  ~Stack();                     // 0x142703a20
  void SetState(State aeState, IVMObjectBindInterface &akVMBindInterface);   // 0x142703f00
  static void operator delete(void *apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

namespace Internal {

class IFuncCallQuery {
public:
  virtual ~IFuncCallQuery();
  long uiRefCount;              // 0x8 (PDB: unsigned int in BSIntrusiveRefCounted; long for _Interlocked*)
  unsigned char pad_000c[0x4];
};

struct SuspendedStack {
  BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> pStack;                   // 0x0
  BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> pFuncCallQuery;  // 0x8
};

// BSTLocklessQueue::ObjMultiProdCons<SuspendedStack,128,0>: the listing reads two ring indices (low bytes) at +0x1000 and +0x1100.
struct SuspendedStackLocklessQueue {
  unsigned char pad_0000[0x1000];
  volatile unsigned int uiReadIndex;     // 0x1000 (volatile: the listing loads both whole words and truncates afterwards)
  unsigned char pad_1004[0xfc];
  volatile unsigned int uiWriteIndex;    // 0x1100
};

// BSTCommonStaticMessageQueue<SuspendedStack,128>, 0x1d00 bytes; the lockless queue pointer is at +0x1c80.
class SuspendedStackQueue {
public:
  unsigned char pad_0000[0x1c80];
  SuspendedStackLocklessQueue *pLLQueue;   // 0x1c80
  unsigned char pad_1c88[0x78];
  unsigned int QSize() const {
    SuspendedStackLocklessQueue *pRing = pLLQueue;
    const unsigned int uiWrite = pRing->uiWriteIndex;
    const unsigned int uiRead = pRing->uiReadIndex;
    const int ucRead = static_cast<unsigned char>(uiRead);
    const int ucWrite = static_cast<unsigned char>(uiWrite);
    const unsigned int uiSize = ucWrite >= ucRead ? ucWrite - ucRead : ucWrite - ucRead + 256;
    return uiSize;
  }
};

// BSTArray<SuspendedStack,BSTArrayHeapAllocator>: only the count is read.
struct SuspendedStackArray : public BSTArrayHeapAllocator, public BSTArrayBase {};

class VirtualMachine;
struct PendingLatentReturn {
  unsigned int StackID;         // 0x0
  Variable ReturnValue;         // 0x8
  static void operator delete(void *apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

// std::unique_ptr<PendingLatentReturn>-element BSTArray, 0x18 bytes.
struct PendingLatentReturnArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  PendingLatentReturn *&At(unsigned int auiIndex) { return static_cast<PendingLatentReturn **>(data)[auiIndex]; }
  void PopBack() {
    PendingLatentReturn *&rpLast = At(size - 1);
    delete rpLast;
    --size;
  }
};

// IVMSaveLoadInterface (8 bytes): the listing calls slot 18 (+0x90) with a stack id and a smart pointer out parameter.
struct IVMSaveLoadInterface {
  virtual void unresolved_vfunc_0(); virtual void unresolved_vfunc_1(); virtual void unresolved_vfunc_2(); virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4(); virtual void unresolved_vfunc_5(); virtual void unresolved_vfunc_6(); virtual void unresolved_vfunc_7();
  virtual void unresolved_vfunc_8(); virtual void unresolved_vfunc_9(); virtual void unresolved_vfunc_10(); virtual void unresolved_vfunc_11();
  virtual void unresolved_vfunc_12(); virtual void unresolved_vfunc_13(); virtual void unresolved_vfunc_14(); virtual void unresolved_vfunc_15();
  virtual void unresolved_vfunc_16(); virtual void unresolved_vfunc_17();
  virtual bool GetRunningStack(unsigned int auiStackID, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> &arStack);   // slot 18
};

struct IVMDebugInterface {
  virtual ~IVMDebugInterface();
};

struct BSTEventSourceStatsEvent {
  unsigned char pad_0000[0x58];   // BSTEventSource<BSScript::StatsEvent>, 0x28..0x80
};

class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface, public IVMDebugInterface,
                       public BSTEventSourceStatsEvent {
public:
  enum FunctionCallStatus {};
  FunctionCallStatus AttemptFunctionCall(Stack *apStack, const BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> &apQuery,
                                         bool abInScriptTasklet);   // 0x14273e810
  bool AttemptFunctionReturn(Stack *apStack, bool abPopFrame, bool abInScriptTasklet);   // 0x14273f680
private:
  unsigned char pad_0080[0x823c];
public:
  bool bOverstressed;           // 0x82bc
private:
  unsigned char pad_82bd[0xbd30 - 0x82bd];
public:
  BSSpinLock kSuspendQueueLock;                 // 0xbd30
  SuspendedStackQueue *pStacksToResume;         // 0xbd38
  SuspendedStackArray *pStacksToResumeOverflow; // 0xbd40
  SuspendedStackQueue *pStacksToSuspend;        // 0xbd48
  SuspendedStackArray *pStacksToSuspendOverflow;  // 0xbd50
private:
  unsigned char pad_bd58[0xbdd0 - 0xbd58];
public:
  PendingLatentReturnArray PendingLatentReturns;   // 0xbdd0
  BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> kFrozenStacksListHead;   // 0xbde8
  unsigned int uiFrozenStackCount;              // 0xbdf0
private:
  bool AttemptStackThaw(Stack *apStack);        // 0x142741bc0
  bool PopNextStackToResume(SuspendedStack &arkSuspendedStack);   // 0x142741f50
  void ProcessResumeQueue(float afTimeBudget, unsigned int &aruiSuspendedStacksCount);   // 0x142740330
};

}  // namespace Internal
}  // namespace BSScript

namespace BSScript {
namespace Internal {

// src: PC_PDB_2019 0x142740330
void VirtualMachine::ProcessResumeQueue(float afTimeBudget, unsigned int &aruiSuspendedStacksCount) {
  BSMemoryContextScope kMemoryContext(0x12);
  __int64 uiStartTime = BSPrecisionTimer::GetTimer();
  __int64 uiTimeBudget = static_cast<__int64>(BSPrecisionTimer_fFrequencyMS * afTimeBudget);

  BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spCurrent;
  BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spPrevious;
  spCurrent = kFrozenStacksListHead.pPtr;
  while (BSPrecisionTimer::GetTimer() - uiStartTime <= uiTimeBudget && spCurrent) {
    if (AttemptStackThaw(spCurrent.pPtr)) {
      if (spPrevious) {
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNext(spCurrent->kNextStack);
        spPrevious->kNextStack = spNext;
        spCurrent->kNextStack = 0;
        spCurrent = spNext;
      } else {
        kFrozenStacksListHead = spCurrent->kNextStack;
        spCurrent->kNextStack = 0;
        spCurrent = kFrozenStacksListHead.pPtr;
      }
      --uiFrozenStackCount;
    } else {
      spPrevious = spCurrent;
      spCurrent = spCurrent->kNextStack.pPtr;
    }
  }

  bool bTimeLeft;
  if (bOverstressed)
    bTimeLeft = true;
  else
    bTimeLeft = BSPrecisionTimer::GetTimer() - uiStartTime <= uiTimeBudget;
  while (bTimeLeft && PendingLatentReturns.size) {
    PendingLatentReturn *pReturn = PendingLatentReturns.At(PendingLatentReturns.size - 1);
    if (pReturn)
      ReturnFromLatent(pReturn->StackID, pReturn->ReturnValue);
    PendingLatentReturns.PopBack();
    if (bOverstressed)
      bTimeLeft = true;
    else
      bTimeLeft = BSPrecisionTimer::GetTimer() - uiStartTime <= uiTimeBudget;
  }

  SuspendedStack kSuspendedStack;
  {
    BSAutoLock<BSSpinLock> kLock(kSuspendQueueLock);
    const unsigned int uiResume = pStacksToResume->QSize();
    const unsigned int uiResumeOverflow = pStacksToResumeOverflow->size;
    const unsigned int uiSuspend = pStacksToSuspend->QSize();
    const unsigned int uiSuspendOverflow = pStacksToSuspendOverflow->size;
    aruiSuspendedStacksCount = uiSuspendOverflow + uiSuspend + uiResume + uiResumeOverflow;
    std::swap(pStacksToSuspend, pStacksToResume);
    std::swap(pStacksToSuspendOverflow, pStacksToResumeOverflow);
    if (bTimeLeft)
      bTimeLeft = PopNextStackToResume(kSuspendedStack);
  }

  if (bTimeLeft) do {
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> psuspendedStack(kSuspendedStack.pStack.pPtr);
    bool bFound;
    {
      BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spRunning;
      bFound = this->GetRunningStack(psuspendedStack->uiStackID, spRunning);
    }
    if (bFound) {
      switch (psuspendedStack->eState) {
      case Stack::kWaitingOnMemory:
      case Stack::kWaitingInOtherStackForCall:
      case Stack::kRetryCall:
        psuspendedStack->SetState(Stack::kRunning, *this);
        AttemptFunctionCall(psuspendedStack.pPtr, kSuspendedStack.pFuncCallQuery, false);
        break;
      case Stack::kWaitingInOtherStackForReturn:
        psuspendedStack->SetState(Stack::kRunning, *this);
        AttemptFunctionReturn(psuspendedStack.pPtr, true, false);
        break;
      case Stack::kWaitingInOtherStackForReturnNoPop:
      case Stack::kRetryReturnNoPop:
        psuspendedStack->SetState(Stack::kRunning, *this);
        AttemptFunctionReturn(psuspendedStack.pPtr, false, false);
        break;
      default:
        break;
      }
    }
    kSuspendQueueLock.Lock();
    bool bContinue;
    if (bOverstressed && pStacksToResume->QSize() != 0) {
      uiStartTime = BSPrecisionTimer::GetTimer();
      uiTimeBudget = static_cast<__int64>(BSPrecisionTimer_fFrequencyMS * afTimeBudget);
      bContinue = bTimeLeft;
    } else {
      bContinue = BSPrecisionTimer::GetTimer() - uiStartTime <= uiTimeBudget;
    }
    bTimeLeft = bContinue && PopNextStackToResume(kSuspendedStack);
    kSuspendQueueLock.Unlock();
  } while (bTimeLeft);
}

}  // namespace Internal
}  // namespace BSScript
