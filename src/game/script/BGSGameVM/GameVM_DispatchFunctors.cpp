#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "BSScript_IVirtualMachine.h"
#include "BSSpinLock.h"
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

extern __declspec(thread) unsigned int etMemContextS;
struct MemoryContext {
  unsigned int previous;
  explicit MemoryContext(unsigned int current) : previous(etMemContextS) {
    etMemContextS = current;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
extern float BSPrecisionTimer_fFrequencyMS;
class BSPrecisionTimer {
public:
  static int64_t GetTimer();
};
template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *ptr;
  T *operator->() const { return ptr; }
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *object = ptr;
    if (object) {
      unsigned count = object->DecRef();
      if (!count)
        delete object;
    }
  }
};
namespace BSScript {
class Variable {
  union VariableType {
    TypeInfo info;
    void *complexType;
    unsigned int rawType;
    VariableType() : complexType(0) { rawType = 0; }
  } VarType;
  uint64_t uiValue;
  void Cleanup();

public:
  Variable() : uiValue(0) {}
  ~Variable() { Cleanup(); }
  void Swap(Variable &other) {
    VariableType type = other.VarType;
    other.VarType = VarType;
    VarType = type;
    uint64_t value = other.uiValue;
    other.uiValue = uiValue;
    uiValue = value;
  }
};
} // namespace BSScript
namespace GameScript {
class DelayFunctor : public BSIntrusiveRefCounted {
public:
  virtual ~DelayFunctor();
  virtual BSScript::Variable Run() = 0;
  virtual bool IsLatent() const = 0;
  virtual bool ShouldReschedule() const = 0;
  unsigned uiStackID;
};
} // namespace GameScript
template <class T> class BSTCommonLLMessageQueue {
public:
  virtual ~BSTCommonLLMessageQueue();
  virtual bool Push(const T &) = 0;
  virtual bool TryPush(const T &) = 0;
  virtual bool Pop(T &) = 0;
  virtual bool TryPop(T &) = 0;
};
typedef BSTSmartPointer<GameScript::DelayFunctor,
                        BSTSmartPointerIntrusiveRefCount>
    DelayPtr;
typedef BSTCommonLLMessageQueue<DelayPtr> DelayQueue;
struct SpinWait {
  unsigned int attempts;
  SpinWait() : attempts(0) {}
  void Pause() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};
class GameVM {
  char vmState[0xb0];
  BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>
      pImpl;
  void DispatchFunctors(DelayQueue *&, DelayQueue *&, BSSpinLock &, float);
};

// src: PC_PDB_2019 0x141377cd0
void GameVM::DispatchFunctors(DelayQueue *&arkReadQueue,
                              DelayQueue *&arkWriteQueue, BSSpinLock &arkLock,
                              float afTimeBudget) {
  MemoryContext context(18);
  {
    DelayPtr pdelayedFunction;
    BSScript::Variable kretVal;
    int64_t start = BSPrecisionTimer::GetTimer();
    int64_t budget = static_cast<int64_t>(BSPrecisionTimer_fFrequencyMS * afTimeBudget);
    bool keepGoing = true;
    while (keepGoing) {
      unsigned int threadID = GetCurrentThreadId();
      if (arkLock.owningThread == threadID) {
        _InterlockedIncrement((long *)&arkLock.lockCount);
      } else {
        SpinWait wait;
        while (_InterlockedCompareExchange((long *)&arkLock.lockCount, 1, 0)) {
          wait.Pause();
        }
        arkLock.owningThread = threadID;
        _mm_mfence();
      }
      bool popped = arkReadQueue->TryPop(pdelayedFunction);
      arkLock.Unlock();
      if (!popped)
        break;
      if (pdelayedFunction.ptr) {
        kretVal.Swap(pdelayedFunction.ptr->Run());
        if (pdelayedFunction.ptr->ShouldReschedule()) {
          BSAutoLock<BSSpinLock> lock(arkLock);
          arkWriteQueue->TryPush(pdelayedFunction);
        } else if (pdelayedFunction.ptr->IsLatent()) {
          pImpl->ReturnFromLatent(pdelayedFunction.ptr->uiStackID, kretVal);
        }
      }
      keepGoing = BSPrecisionTimer::GetTimer() - start <= budget;
    }
  }
}
