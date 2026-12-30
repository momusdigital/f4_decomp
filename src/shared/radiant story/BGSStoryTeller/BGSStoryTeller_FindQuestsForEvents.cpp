#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include <new>
#include "types/BGSKeyword.h"
#include "types/TESQuestStageItemDoneEvent.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class BSSafeSleep {
  unsigned uiCounter;

public:
  BSSafeSleep() : uiCounter(0) {}
  void Sleep() {
    if (uiCounter < 10000) {
      ++uiCounter;
      ::Sleep(0);
    } else {
      ::Sleep(1);
    }
  }
};

// Both acquisitions inline the recursive owner test on the same global lock.
static inline bool TryLock(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  if (lock.owningThread == thread) {
    _InterlockedIncrement((long *)&lock.lockCount);
    return true;
  }
  bool acquired = !_InterlockedCompareExchange((long *)&lock.lockCount, 1, 0);
  if (acquired) {
    lock.owningThread = thread;
    _mm_mfence();
  }
  return acquired;
}
// The blocking path uses the same lock address without a diagnostic string.
static inline void Lock(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  if (lock.owningThread == thread) {
    _InterlockedIncrement((long *)&lock.lockCount);
    return;
  }
  BSSafeSleep waiter;
  while (_InterlockedCompareExchange((long *)&lock.lockCount, 1, 0)) {
    waiter.Sleep();
  }
  lock.owningThread = thread;
  _mm_mfence();
}

extern BSSpinLock FindQuestLock;
enum MEM_CONTEXT { MC_QUEST = 0x6c };
extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern float fStoryTellerQuestFindTime_uValue_str, BSPrecisionTimer_fFrequencyMS;
extern bool bUseTimedFind;
extern unsigned BGSStartQuestEvent_uiIndex;

class AutoMemContext {
public:
  MEM_CONTEXT iOldMemContext;
  AutoMemContext(MEM_CONTEXT memContext, bool overridable = true, const char *apFile = 0,
                 int aiLine = 0) {
    Enter(memContext, overridable, apFile, aiLine);
  }
  void Enter(MEM_CONTEXT memContext, bool, const char *, int) {
    iOldMemContext = etMemContextS;
    etMemContextS = memContext;
  }
  ~AutoMemContext() { Leave(); }
  void Leave() { etMemContextS = iOldMemContext; }
};
class BSPrecisionTimer {
public:
  static __int64 GetTimer();
  __int64 iStartTime, iTargetTime;
  BSPrecisionTimer() : iStartTime(0), iTargetTime(0) {}
  bool Expired() const { return GetTimer() - iStartTime > iTargetTime; }
};
class PeriodicUpdateTimer : public BSPrecisionTimer {
public:
  unsigned uiUpdateCount;
  bool bStopped;
  PeriodicUpdateTimer(float limit) : uiUpdateCount(0), bStopped(false) {
    iStartTime = GetTimer();
    iTargetTime = (__int64)(BSPrecisionTimer_fFrequencyMS * limit);
  }
};
class BGSStoryEvent {
public:
  unsigned uiID, uiIndex;
  unsigned __int64 MemberArray[6];
  BGSStoryEvent(const BGSStoryEvent &);
  BGSKeyword *QKeyword(unsigned) const;
};
class TESQuest : public TESForm {
public:
  static void ClearPartialQuestData();
  bool FillAliases(const BGSStoryEvent *, PeriodicUpdateTimer *, bool *);
};
class BGSRegisteredStoryEvent {
public:
  unsigned uiUniqueID;
  void *pMemberArray;
  char Name[16];
  bool bImmediate;
};
class BGSStoryEventManager {
public:
  const BGSRegisteredStoryEvent *GetEventData(unsigned) const;
};
extern BGSStoryEventManager &BSTSingletonImplicit_BGSStoryEventManager_QInstance();

template <class T, class A> class StoryArray : public BSTArray<T, A> {
public:
  T *items() const { return static_cast<T *>(this->data); }
  void popFront() {
    if (size == 1) {
      if (items())
        size = 0;
    } else {
      MoveItems(items(), 0, 1, size - 1, sizeof(T));
      --size;
    }
  }
  void append(const T &item) {
    unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<A>(this), this->capacity, sizeof(T));
    if (index != ~0u)
      new (items() + index) T(item);
  }
};
typedef StoryArray<BGSStoryEvent, BSTArrayHeapAllocator> EventArray;
template <class T> class BSScrapArray : public StoryArray<T, BSScrapArrayAllocator> {
public:
  BSScrapArray(unsigned count) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    this->InitialReserve(allocator, count, sizeof(T));
  }
  ~BSScrapArray() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
  }
};
// The queue transfer takes the destination array and one event by reference.
extern unsigned BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_Add(void *, const BGSStoryEvent &);
class BGSStoryManager {
public:
  void Revert();
  void GetQuestsForEvent(const BGSStoryEvent *, PeriodicUpdateTimer *, bool &, bool &, bool &,
                         BSScrapArray<TESQuest *> &);
};
extern BGSStoryManager *BSTSingletonSDMBase_pinstanceS_BGSStoryManager;
namespace TESObjectREFR_Events {
void SendQuestStartStop(unsigned, bool, bool);
void SendEventProcessed(unsigned, bool);
} // namespace TESObjectREFR_Events
class BGSStoryTeller : public BSTSingletonSDM<BGSStoryTeller, BSTSingletonSDMOpStaticBuffer>,
                       public BSTEventSink<TESQuestStageItemDoneEvent> {
public:
  EventArray ImmediateEventsA, StoryEventQueueA;
  bool GetIsQuestStarted(TESQuest *) const;
  void BeginStartUpQuest(TESQuest *);
  void FindQuestsForEvents();
};

// src: PC_PDB_2019 0x1407f8e10
void BGSStoryTeller::FindQuestsForEvents() {
  AutoMemContext context(MC_QUEST);
  if (!TryLock(FindQuestLock))
    Lock(FindQuestLock);
  PeriodicUpdateTimer timer(fStoryTellerQuestFindTime_uValue_str);
  if (!ImmediateEventsA.size && StoryEventQueueA.size) {
    BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_Add(&ImmediateEventsA, StoryEventQueueA.items()[0]);
    StoryEventQueueA.popFront();
  } else if (ImmediateEventsA.size > 1) {
    unsigned index = ImmediateEventsA.items()->uiIndex;
    const BGSRegisteredStoryEvent *info = BSTSingletonImplicit_BGSStoryEventManager_QInstance().GetEventData(index);
    if (!info || !info->bImmediate) {
      BSTSingletonSDMBase_pinstanceS_BGSStoryManager->Revert();
      TESQuest::ClearPartialQuestData();
      BGSStoryEvent currevent(ImmediateEventsA.items()[0]);
      ImmediateEventsA.popFront();
      ImmediateEventsA.append(currevent);
    }
  }
  bool btimedout = false;
  BSScrapArray<TESQuest *> startquestsA(ImmediateEventsA.size);
  while (!btimedout && ImmediateEventsA.size) {
    bool bsharedEvent = false, bstillLooking = false;
    BGSStoryEvent *event = ImmediateEventsA.items();
    if (event->uiIndex == BGSStartQuestEvent_uiIndex) {
      // This event stores the quest in the first keyword slot.
      TESQuest *quest = reinterpret_cast<TESQuest *>(event->QKeyword(0));
      if (quest) {
        if (quest->FillAliases(0, bUseTimedFind ? &timer : 0, &btimedout))
          startquestsA.append(quest);
        else if (!btimedout)
          TESObjectREFR_Events::SendQuestStartStop(quest->iFormID, true, true);
      }
    } else {
      BSTSingletonSDMBase_pinstanceS_BGSStoryManager->GetQuestsForEvent(event, bUseTimedFind ? &timer : 0, btimedout, bsharedEvent,
                                       bstillLooking, startquestsA);
    }
    bool started = false;
    for (unsigned i = 0; i < startquestsA.size; ++i) {
      TESQuest *quest = startquestsA.items()[i];
      if (quest && !GetIsQuestStarted(quest)) {
        BeginStartUpQuest(quest);
        started = true;
      }
    }
    if ((started && !bsharedEvent) || (!bstillLooking && !btimedout)) {
      TESObjectREFR_Events::SendEventProcessed(ImmediateEventsA.items()->uiID, started);
      ImmediateEventsA.popFront();
      if (!ImmediateEventsA.size && !btimedout && StoryEventQueueA.size) {
        BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_Add(&ImmediateEventsA, StoryEventQueueA.items()[0]);
        StoryEventQueueA.popFront();
      }
    }
    if (!btimedout && bUseTimedFind)
      btimedout = timer.Expired();
    if (startquestsA.data)
      startquestsA.size = 0;
  }
  FindQuestLock.Unlock();
}
