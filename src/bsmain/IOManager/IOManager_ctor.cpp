#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "shared/BSTaskManagerTaskCycleComleteEvent.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/_RTL_CRITICAL_SECTION.h"
extern "C" __declspec(dllimport) void __stdcall
InitializeCriticalSection(_RTL_CRITICAL_SECTION *);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
inline void *allocate(size_t size, unsigned align, bool aligned) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, align, aligned);
}
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct IOArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  IOArray() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
  }
};
template <class Event> struct BSTEventSource {
  struct EventLock : BSSpinLock {
    EventLock() {
      owningThread = 0;
      lockCount = 0;
    }
  } lock;
  IOArray sinks, pendingAdd, pendingRemove;
  bool notifying;
  BSTEventSource() : lock(), notifying(false) {}
};
enum BSTaskManagerWaitAction { Wait };
template <class T> class BSTAtomicValue {
public:
  T Value;
  BSTAtomicValue(T initial) : Value(initial) {}
};
struct IOManagerThread;
extern bool BSThread_Initialize(IOManagerThread *, int, const char *);
extern void BSResource_IEntryDB_SetPrimaryLoadingThreadID(unsigned);
typedef void (*RequestQueuedCB)();
extern RequestQueuedCB BSResource_IEntryDB_SetRequestQueuedCB(RequestQueuedCB);
struct BSCriticalSection {
  _RTL_CRITICAL_SECTION CriticalSection;
  BSCriticalSection() { InitializeCriticalSection(&CriticalSection); }
};
class IOManager : BSTEventSource<BSTaskManagerWaitAction>,
                  BSTEventSource<BSTaskManagerTaskCycleComleteEvent> {
public:
  virtual ~IOManager();
  IOManager();
  static void OnRequestQueuedCB();
  struct ProcessQueue {
    char state[0x1280];
    ProcessQueue();
  };
  char queueAlignment[0x48];
  ProcessQueue PostProcessQueue;
  IOArray ResourceDBA;
  BSCriticalSection SystemTaskProt;
  IOManagerThread *pThread;
  volatile int *pBucketCounts;
  void *pSchedRoot, *pSchedLowest, *pSystemTasks, *pGetExternalCountCallback,
      *pUpdateQueueCallback, *pUpdateSecondaryQueueCallback,
      *pLoadQueuedPriorityCallback, *pLoadQueuedPriorityStartedCallback,
      *pPauseCallback, *pResumeCallback;
  unsigned iIOManagerThreadID, eLoadingQueuedPriority;
  const unsigned uiNumTaskBuckets;
  volatile unsigned uiBucketCountTotal, uiQueuedCount;
  BSTAtomicValue<unsigned> Ctrl;
  bool bTasksPaused;
};
struct IOManagerThread {
  char threadState[0x40];
  unsigned threadID;
  char processState[0x100 - 0x44];
  IOManagerThread(IOManager *);
  static void *operator new(size_t size) throw() {
    return allocate(size, 0x40, true);
  }
};
inline void *operator new[](size_t size) throw() {
  return allocate(size, 0, false);
}
// src: PC_PDB_2019 0x141ca2cf0
IOManager::IOManager()
    : pThread(0), pBucketCounts(0), pSchedRoot(0), pSchedLowest(0),
      pSystemTasks(0), pGetExternalCountCallback(0), pUpdateQueueCallback(0),
      pUpdateSecondaryQueueCallback(0), pLoadQueuedPriorityCallback(0),
      pPauseCallback(0), pResumeCallback(0), eLoadingQueuedPriority(6),
      uiNumTaskBuckets(30), uiBucketCountTotal(0), uiQueuedCount(0), Ctrl(0),
      bTasksPaused(false) {
  pBucketCounts = new int[uiNumTaskBuckets];
  memset(const_cast<int *>(pBucketCounts), 0, uiNumTaskBuckets * sizeof(int));
  pThread = new IOManagerThread(this);
  BSThread_Initialize(pThread, 0x40000, "IOManager");
  iIOManagerThreadID = pThread->threadID;
  BSResource_IEntryDB_SetPrimaryLoadingThreadID(iIOManagerThreadID);
  BSResource_IEntryDB_SetRequestQueuedCB(OnRequestQueuedCB);
}
