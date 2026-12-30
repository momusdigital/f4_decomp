// Functions of bspathfinding/BSPathManager in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <cstdint>
#include <windows.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <new>
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <stdlib.h>
#include <new.h>
#include <limits.h>
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <string.h>
#include "shared/BSTMessageQueue.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/IPathBuilder.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/BSPathingSolution.h"
#include "shared/BSPrecisionTimer.h"
#include "shared/BSPathingRequest.h"
#include "BSScrapArray.h"
#include "NiPointer.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "types/BSPerformanceTimer.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingGoal.h"
#include "types/BSActorPathingMessageQueue.h"
#include "types/BSPathingNode.h"
#include "types/NiCamera.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/PathingTaskData.h"
#include "enums/PATHING_MESSAGE_TYPE.h"
#include "enums/RAYCAST_REQUEST_TYPE.h"

// @f4 0x1424a4660  bspathfinding/BSPathManager.cpp:138
namespace ns_BSActorPathingMessageQueue_Pop {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

template <uint32_t LocalBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* heapData;
        uint8_t localData[LocalBytes];
    };

    void* Data() {
        return (capacity & 0x80000000) ? localData : heapData;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t a_idx) {
        return static_cast<T*>(this->Data())[a_idx];
    }
    void Remove(uint32_t a_idx, uint32_t a_count);
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* m_ptr;
    const BSTSmartPointer& operator=(const BSTSmartPointer& a_rhs);
};


struct BSPathingRequest {
    virtual ~BSPathingRequest();
    long uiRefCount;
};

template <class T>
class SmartPtr {
public:
    T* m_ptr;
    SmartPtr& operator=(const SmartPtr& a_rhs) {
        T* next = a_rhs.m_ptr;
        T* prev = m_ptr;
        if (next != prev) {
            if (next) {
                _InterlockedIncrement(&next->uiRefCount);
            }
            m_ptr = next;
            if (prev && _InterlockedDecrement(&prev->uiRefCount) == 0) {
                delete prev;
            }
        }
        return *this;
    }
};

class BSActorPathingMessage {
public:
    uint32_t m_unk00;
    uint32_t m_unk04;
    SmartPtr<BSPathingRequest> m_unk08;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> m_solution;

    BSActorPathingMessage& operator=(const BSActorPathingMessage& a_rhs) {
        m_unk00 = a_rhs.m_unk00;
        m_unk08 = a_rhs.m_unk08;
        m_solution = a_rhs.m_solution;
        return *this;
    }
};

class BSActorPathingMessageQueue {
public:
    uint64_t m_unk00;
    BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24> > m_messages;
    BSSpinLock m_lock;

    bool PopMessage(BSActorPathingMessage& a_out);
};

bool BSActorPathingMessageQueue::PopMessage(BSActorPathingMessage& arMessage) {
    LockGuard guard(&m_lock);
    bool has = (m_messages.size != 0);
    if (has) {
        arMessage = m_messages[0];
        m_messages.Remove(0, 1);
    }
    return has;
}
}   // namespace ns_BSActorPathingMessageQueue_Pop

// @f4 0x1424a48e0  bspathfinding/BSPathManager.cpp:1758
namespace ns_BSPathManager_Initialize {
// Sets the thread's memory context for the life of the object.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

// src: PC_PDB_2019 (BSThread::Initialize, SetThreadPriority)
class BSThread
{
public:
    enum StackSize
    {
        STACK_SIZE_64K = 0x10000,
    };

    bool Initialize(StackSize aeStackSize, const char* apName);
    void SetThreadPriority(int aiPriority);
};

// The pathing server thread (0x5b80 bytes). src: PC_PDB_2019 for the class name and its constructor; the PDB block
// gives no layout, so the members used here have reasoned names.
class PathManagerImpl : public BSThread
{
public:
    PathManagerImpl();

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    // Forgets the request being served and the request counters.
    void ClearRequests()
    {
        pCurrentRequest = 0;
        uiRequestCount = 0;
        bStopping = false;
        uiProcessedCount = 0;
    }

    // Makes the thread wait for its wake event (if it is not waiting already) and clears its request state.
    // Q14: the state is cleared on both paths, as in the game (its compiler keeps one zero register for these
    // stores, which a single shared tail does not give)
    void WaitForRequests()
    {
        if (bWaiting)
        {
            ClearRequests();
            return;
        }
        ResetEvent(hWakeEvent);
        bWaiting = true;
        ClearRequests();
    }

    char unknown_0000[0x68];
    HANDLE hWakeEvent;              // 0x68
    char unknown_0070[4];
    bool bWaiting;                  // 0x74
    char unknown_0075[0x23];
    void* pCurrentRequest;          // 0x98
    char unknown_00a0[8];
    unsigned int uiRequestCount;    // 0xa8
    bool bStopping;                 // 0xac
    char unknown_00ad[0xb];
    unsigned int uiProcessedCount;  // 0xb8
    char unknown_00bc[0x5b80 - 0xbc];
};


// src: PC_PDB_2019 (BSPathManager)
class BSPathManager
{
public:
    bool Initialize();

    PathManagerImpl* pImpl;                // 0x00
    BSPrecisionTimer UpdateTimer;          // 0x08
    BSPerformanceTimer PerformanceTimer;   // 0x18
    bool bForceImmediate;                  // 0x19
};

// Creates the pathing server thread ("Pathing Server", lowest priority) and leaves it waiting with no request.
// src: PC_PDB_2019 0x1424a48e0
bool BSPathManager::Initialize()
{
    ScopedMemoryContext kContext(0x4a);
    PathManagerImpl* pNewImpl = new PathManagerImpl;
    pImpl = pNewImpl;
    pNewImpl->Initialize(BSThread::STACK_SIZE_64K, "Pathing Server");
    pNewImpl->SetThreadPriority(-1);
    pNewImpl->WaitForRequests();
    return true;
}
}   // namespace ns_BSPathManager_Initialize

// @f4 0x1424a4ab0  bspathfinding/BSPathManager.cpp:1781
namespace ns_BSPathManager_BuildPath {
extern __declspec(thread) unsigned etMemContextS;
extern bool bDisableUnloadedPathsSC_uValue_str, bBackgroundPathing_uValue_str;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 74; }
  ~MemoryContext() { etMemContextS = previous; }
};

template <class T, template <class> class P = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  explicit BSTSmartPointer(T *p) : pPtr(p) {
    if (pPtr)
      pPtr->AddRef();
  }
  BSTSmartPointer(const BSTSmartPointer &s) : pPtr(s.pPtr) {
    if (pPtr)
      pPtr->AddRef();
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (pPtr != rhs.pPtr) {
      if (pPtr)
        pPtr->Release();
      T *p = rhs.pPtr;
      if (p)
        p->AddRef();
      pPtr = p;
    }
    return *this;
  }
  ~BSTSmartPointer() {
    if (pPtr)
      pPtr->Release();
  }
};

class BSPathingCell : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingCell();
  // The cell test calls slot 10. Slots 1 through 9 are unused here.
  virtual void CellOperation1() = 0;
  virtual void CellOperation2() = 0;
  virtual void CellOperation3() = 0;
  virtual void CellOperation4() = 0;
  virtual void CellOperation5() = 0;
  virtual void CellOperation6() = 0;
  virtual void CellOperation7() = 0;
  virtual void CellOperation8() = 0;
  virtual void CellOperation9() = 0;
  virtual bool IsExterior() = 0;
  void AddRef() { _InterlockedIncrement(&uiRefCount); }
  void Release() {
    if (!_InterlockedDecrement(&uiRefCount))
      delete this;
  }
};

// GetCell returns a reference. Each caller retains the cell it reads.
extern const BSTSmartPointer<BSPathingCell> &BSPathingLocation_GetCell(const BSPathingLocation *self);
struct CellRef {
  BSPathingCell *pPtr;
  explicit CellRef(const BSPathingLocation &location) : pPtr(BSPathingLocation_GetCell(&location).pPtr) {
    if (pPtr)
      pPtr->AddRef();
  }
  ~CellRef() {
    if (pPtr)
      pPtr->Release();
  }
};



struct BSPathingSearchParameters {
  float fPreferredCostFactor, fTangentSmoothingFactor;
  unsigned short uiRetryCount, uiFlags;
  bool Test(unsigned char bit) const { return ((uiFlags >> bit) & 1) != 0; }
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingRequest();
  char requestState[4];
  BSPathingStart Start;
  BSPathingGoal Goal;
  char Restrictions[0x18];
  BSPathingSearchParameters SearchParameters;
  void AddRef() { _InterlockedIncrement(&uiRefCount); }
  void Release() {
    if (!_InterlockedDecrement(&uiRefCount))
      delete this;
  }
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
  char nodesAndGoal[172];
  BSPathingSolution();
  static void *
  operator new(size_t size) throw() { // Q14: Allocation can return null before construction.
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  void AddRef() { _InterlockedIncrement(&uiRefCount); }
  void Release();
};

extern void BSPathingSolution_dtor(BSPathingSolution *);
inline void BSPathingSolution::Release() {
  if (!_InterlockedDecrement(&uiRefCount)) {
    BSPathingSolution_dtor(this);
    MemoryManager::Instance().Deallocate(this, false);
  }
}
class BSActorPathingMessage {
public:
  unsigned type;
  BSTSmartPointer<BSPathingRequest> request;
  BSTSmartPointer<BSPathingSolution> solution;
  BSActorPathingMessage() : type(1) {}
};

extern char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[];
class BSActorPathingMessageQueue {
public:
  bool Push(const BSActorPathingMessage &);
  char refState[8];
  struct Messages {
    unsigned capacity;
    union {
      char local[24];
      BSActorPathingMessage *heap;
    } storage;
    BSTArrayBase count;
    void Add(const BSActorPathingMessage &m) {
      struct {
        void *table;
        Messages *allocator;
      } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};

      unsigned i =
          count.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
                                 capacity & 0x7fffffff, sizeof(m));
      if (i != ~0u) {
        BSActorPathingMessage *data = (capacity & 0x80000000u)
                                          ? reinterpret_cast<BSActorPathingMessage *>(storage.local)
                                          : storage.heap;
        new (data + i) BSActorPathingMessage(m);
      }
    }
  } MessagesA;
  BSSpinLock MessagesALock;
};

class PathManagerImpl {
public:
  bool BuildPath(const BSTSmartPointer<BSPathingRequest> &,
                 const BSTSmartPointer<BSActorPathingMessageQueue> &);
};

class BSPathing {
public:
  bool BuildPath(const BSTSmartPointer<BSPathingRequest> &,
                 const BSTSmartPointer<BSPathingSolution> &);
};

extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
struct PathingDefaults {
  char state[48];
  BSTSmartPointer<BSPathingSolution> failedSolution;
};

extern PathingDefaults *BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS;
typedef BSTSmartPointer<BSPathingSolution> SolutionPtr;
// The queued failure path calls the out-of-line assignment operator.
extern const SolutionPtr &BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(SolutionPtr *self, const SolutionPtr &aRhs);



class BSPathManager {
public:
  PathManagerImpl *pImpl;
  BSPrecisionTimer UpdateTimer;
  BSPerformanceTimer PerformanceTimer;
  bool bForceImmediate;
  bool BuildPath(const BSTSmartPointer<BSPathingRequest> &,
                 const BSTSmartPointer<BSActorPathingMessageQueue> &, bool);
};

// src: PC_PDB_2019 0x1424a4ab0
bool BSPathManager::BuildPath(const BSTSmartPointer<BSPathingRequest> &aspRequest,
                              const BSTSmartPointer<BSActorPathingMessageQueue> &aspMessageQueue,
                              bool abQueueIfPossible) {
  MemoryContext context;
  bool success = true;
  if (bDisableUnloadedPathsSC_uValue_str) {
    CellRef start(aspRequest.pPtr->Start.Location);
    BSPathingCell *goal = BSPathingLocation_GetCell(&aspRequest.pPtr->Goal.Location).pPtr;
    if (goal)
      goal->AddRef();
    success = start.pPtr &&
              (start.pPtr->IsExterior() ||
               (!start.pPtr->IsExterior() && goal && goal->IsExterior()) || start.pPtr == goal);
    if (goal)
      goal->Release();
  }

  if (success) {
    if (bBackgroundPathing_uValue_str && abQueueIfPossible && !bForceImmediate &&
        !aspRequest.pPtr->SearchParameters.Test(9)) {
      success = pImpl->BuildPath(aspRequest, aspMessageQueue);
      if (!success) {
        BSActorPathingMessage message;
        message.request = aspRequest;
        BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(&message.solution, BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS->failedSolution);
        aspMessageQueue.pPtr->Push(message);
      }
    } else {
      BSTSmartPointer<BSPathingSolution> spsolution(new BSPathingSolution);
      BSActorPathingMessage message;
      message.request = aspRequest;
      message.solution = spsolution;
      message.type = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->BuildPath(aspRequest, spsolution) ? 0 : 1;
      {
        BSActorPathingMessageQueue *queue = aspMessageQueue.pPtr;
        BSAutoLock<BSSpinLock> guard(queue->MessagesALock);
        queue->MessagesA.Add(message);
      }
      success = true;
    }
  }
  return success;
}
}   // namespace ns_BSPathManager_BuildPath

// @f4 0x1424a5090  bspathfinding/BSPathManager.cpp:1894
namespace ns_BSPathManager_RequestPause {
// The path finder's implementation.  class key unknown (no RTTI)
class PathManagerImpl {
public:
    // PathManagerImpl::RequestPause  // src: modding community (Buffout 4 PDB)
    void RequestPause();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The path finder.  class key unknown (no RTTI)
class BSPathManager {
public:
    void RequestPause();

    PathManagerImpl* impl;
};

// Forwards to the implementation.  src: modding community (Buffout 4 PDB)
void BSPathManager::RequestPause()
{
    MemoryContextScope context(74);
    impl->RequestPause();
}
}   // namespace ns_BSPathManager_RequestPause

// @f4 0x1424a50e0  bspathfinding/BSPathManager.cpp:1902
namespace ns_BSPathManager_Pause {
// The path finder's implementation.  class key unknown (no RTTI)
class PathManagerImpl {
public:
    // PathManagerImpl::Pause  // src: modding community (Buffout 4 PDB)
    void Pause();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The path finder.  class key unknown (no RTTI)
class BSPathManager {
public:
    void Pause();

    PathManagerImpl* impl;
};

// Forwards to the implementation.  src: modding community (Buffout 4 PDB)
void BSPathManager::Pause()
{
    MemoryContextScope context(74);
    impl->Pause();
}
}   // namespace ns_BSPathManager_Pause

// @f4 0x1424a5150  bspathfinding/BSPathManager.cpp:1921
namespace ns_BSPathManager_Resume {
// The path finder's implementation.  class key unknown (no RTTI)
class PathManagerImpl {
public:
    // PathManagerImpl::Resume  // src: modding community (Buffout 4 PDB)
    void Resume();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The path finder.  class key unknown (no RTTI)
class BSPathManager {
public:
    void Resume();

    PathManagerImpl* impl;
};

// Forwards to the implementation.  src: modding community (Buffout 4 PDB)
void BSPathManager::Resume()
{
    MemoryContextScope context(74);
    impl->Resume();
}
}   // namespace ns_BSPathManager_Resume

// @f4 0x1424a51c0  bspathfinding/BSPathManager.cpp:1928
namespace ns_BSPathManager_CancelCurrentPathsAndPause {
// The path finder's implementation.  class key unknown (no RTTI)
class PathManagerImpl {
public:
    // PathManagerImpl::CancelCurrentPathsAndPause  // src: modding community (Buffout 4 PDB)
    void CancelCurrentPathsAndPause();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The path finder.  class key unknown (no RTTI)
class BSPathManager {
public:
    void CancelCurrentPathsAndPause();

    PathManagerImpl* impl;
};

// Forwards to the implementation.  src: modding community (Buffout 4 PDB)
void BSPathManager::CancelCurrentPathsAndPause()
{
    MemoryContextScope context(74);
    impl->CancelCurrentPathsAndPause();
}
}   // namespace ns_BSPathManager_CancelCurrentPathsAndPause

// @f4 0x1424a5210  bspathfinding/BSPathManager.cpp:1938
namespace ns_BSPathManager_CompleteAllBackgroundPaths {
// The path finder's implementation.  class key unknown (no RTTI)
class PathManagerImpl {
public:
    // PathManagerImpl::CompleteAllBackgroundPaths  // src: modding community (Buffout 4 PDB)
    void CompleteAllBackgroundPaths();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The path finder.  class key unknown (no RTTI)
class BSPathManager {
public:
    void CompleteAllBackgroundPaths();

    PathManagerImpl* impl;
};

// Forwards to the implementation.  src: modding community (Buffout 4 PDB)
void BSPathManager::CompleteAllBackgroundPaths()
{
    MemoryContextScope context(74);
    impl->CompleteAllBackgroundPaths();
}
}   // namespace ns_BSPathManager_CompleteAllBackgroundPaths

// @f4 0x1424a5820  bspathfinding/BSPathManager.cpp:645
namespace ns_PathingTaskData_Process {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(etMemContextS) { etMemContextS = 74; }
    ~MemoryContext() { etMemContextS = previous; }
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long uiRefCount;
};

class BSPathingSolution {
public:
    long uiRefCount;
    unsigned char pathData[0xb0 - sizeof(long)];
    BSPathingSolution();
    ~BSPathingSolution();
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};

struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T *pPtr;
    BSTSmartPointer(T *p) : pPtr(p) {
        if (p) _InterlockedIncrement(&p->uiRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer &rhs) : pPtr(rhs.pPtr) {
        if (rhs.pPtr) _InterlockedIncrement(&rhs.pPtr->uiRefCount);
    }
    __forceinline ~BSTSmartPointer() {
        if (pPtr && !_InterlockedDecrement(&pPtr->uiRefCount))
            delete pPtr;
    }
    const BSTSmartPointer &operator=(T *);
};
typedef BSTSmartPointer<BSPathingRequest> RequestPtr;
typedef BSTSmartPointer<BSPathingSolution> SolutionPtr;

class BSPathing {
public:
    bool BuildPath(const RequestPtr &, const SolutionPtr &);
};
extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

enum PathResult { PathFound, PathFailed };
class BSActorPathingMessage {
public:
    PathResult msgType;
    RequestPtr spRequest;
    SolutionPtr spSolution;
    BSActorPathingMessage(PathResult type, const RequestPtr &request, const SolutionPtr &solution)
        : msgType(type), spRequest(request), spSolution(solution) {}
};

class BSActorPathingMessageQueue {
    typedef BSTSmallArrayHeapAllocator<24> Storage;
    // The high bit selects storage inside the array for a single message.
    struct MessageBuffer {
        unsigned capacity;
        union {
            BSActorPathingMessage *heap;
            unsigned char local[24];
        };
    };
    long uiRefCount;
    BSTArray<BSActorPathingMessage, Storage> messages;
    BSSpinLock lock;
public:
    __forceinline void Push(const BSActorPathingMessage &message) {
        BSAutoLock<BSSpinLock> guard(lock);
        Append(messages, message);
    }
    static __forceinline void Append(
        BSTArray<BSActorPathingMessage, Storage> &queue,
        const BSActorPathingMessage &message) {
        MessageBuffer &buffer = *reinterpret_cast<MessageBuffer *>(queue.ExtendedBuffer);
        BSTArrayAllocatorFunctor<Storage> allocator(&queue);
        unsigned index = queue.AddUninitialized(
            allocator, buffer.capacity & 0x7fffffff, sizeof(BSActorPathingMessage));
        if (index != ~0u) {
            BSActorPathingMessage *data = buffer.capacity & 0x80000000 ?
                reinterpret_cast<BSActorPathingMessage *>(buffer.local) : buffer.heap;
            new (data + index) BSActorPathingMessage(message);
        }
    }
};

class PathingTaskData;
typedef BSTSmartPointer<PathingTaskData> TaskPtr;
struct PathManagerMessage {
    TaskPtr task;
    PathResult type;
    PathManagerMessage(const TaskPtr &p, PathResult result) : task(p), type(result) {}
};
class PathManagerImpl {
    unsigned char Server[120];
    BSSpinLock TaskletsCompleteQueueLock;
    BSTArray<PathManagerMessage, BSTArrayHeapAllocator> TaskletsCompleteQueue;
    unsigned eState, iPauseRetryCount;
    BSSpinLock TaskCountLock;
    unsigned iCurrentTaskCount;
public:
    bool bCancelPaths;
    bool TaskTryLock();
    void TaskUnlock();
    __forceinline void Push(const PathManagerMessage &message) {
        BSAutoLock<BSSpinLock> guard(TaskletsCompleteQueueLock);
        Append(TaskletsCompleteQueue, message);
    }
    static __forceinline void Append(
        BSTArray<PathManagerMessage, BSTArrayHeapAllocator> &queue,
        const PathManagerMessage &message) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&queue);
        unsigned index = queue.AddUninitialized(
            allocator, queue.capacity, sizeof(PathManagerMessage));
        if (index != ~0u)
            new (static_cast<PathManagerMessage *>(queue.data) + index) PathManagerMessage(message);
    }
};

class BSPathManager;
extern BSPathManager BSPathManager_QInstance_instance;
extern unsigned BSPathManager_QInstance_local_static_guard;
extern void atexit_BSPathManager_QInstance_instance();  // Registered at exit when the path manager initializes.
class BSPathManager {
public:
    PathManagerImpl *pImpl;
    unsigned __int64 updateStart, updateTarget;
    bool bPaused, bForceImmediate;
    static BSPathManager *QInstance();
    static __forceinline BSPathManager &Instance() {
        if (!(BSPathManager_QInstance_local_static_guard & 1)) {
            BSPathManager_QInstance_local_static_guard |= 1;
            BSPathManager_QInstance_instance.updateStart = 0;
            BSPathManager_QInstance_instance.updateTarget = 0;
            BSPathManager_QInstance_instance.bForceImmediate = false;
            BSPathManager_QInstance_instance.pImpl = 0;
            atexit(atexit_BSPathManager_QInstance_instance);
        }
        return BSPathManager_QInstance_instance;
    }
};

class PathingTaskData {
public:
    long uiRefCount;
    RequestPtr spRequest;
    SolutionPtr spSolution;
    struct IPathBuilder *pPathBuilder;
    PathingTaskData *pNext;
    BSSpinLock RayCastLock;
    BSTArray<struct BSRayCastPathRequest *, BSTArrayHeapAllocator> RayCastRequests;
    BSTArray<struct BSRayCastPath *, BSTArrayHeapAllocator> RayCastPaths;
    BSActorPathingMessageQueue *spMessageQueue;
    bool bWaitingForRayCasts, bWaitingForHavokPath, bRunning, bYielding, bAttachFailed, bFirstOfJobBatch;
    ~PathingTaskData();
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
    __forceinline void Complete(PathResult type) {
        TaskPtr task(this);
        PathManagerMessage message(task, type);
        BSPathManager::QInstance()->pImpl->Push(message);
    }
    __forceinline void Report(PathResult type) {
        {
            BSActorPathingMessage message(type, spRequest, spSolution);
            spMessageQueue->Push(message);
        }
        Complete(type);
    }
    void Process();
};

// src: PC_PDB_2019 0x1424a5820
void PathingTaskData::Process() {
    MemoryContext context;
    BSPathManager::Instance();
    if (!bRunning && !BSPathManager::Instance().pImpl->TaskTryLock()) {
        if (BSPathManager::Instance().pImpl->bCancelPaths) {
            {
                BSActorPathingMessage message(PathFailed, spRequest, spSolution);
                spMessageQueue->Push(message);
            }
            Complete(PathFailed);
        } else {
            bYielding = true;
        }
    } else {
        bRunning = true;
        spSolution = new BSPathingSolution;
        bool success = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->BuildPath(spRequest, spSolution);
        if (!bWaitingForRayCasts && !bWaitingForHavokPath) {
            if (success) {
                if (bYielding)
                    bYielding = false;
                Report(PathFound);
            } else {
                Report(PathFailed);
            }
            BSPathManager::Instance().pImpl->TaskUnlock();
            bRunning = false;
        }
    }
    BSPathManager::Instance();
}
}   // namespace ns_PathingTaskData_Process

// @f4 0x1424a60d0  bspathfinding/BSPathManager.cpp:726
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_PathingTaskData_ProcessPhysicsPathingTask {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class PathManagerImpl;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

enum RAYCASTPATH_RESULT
{
    RAYCASTPATH_RESULT_0 = 0
};

enum RAYCAST_REQUEST_TYPE
{
    RAYCAST_REQUEST_TYPE_0 = 0
};

struct BSRayCastPathRequest
{
    RAYCAST_REQUEST_TYPE eType;
    uint8_t unknown004[4];
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spInitialPathRequest;
    uint8_t unknown018[0x70];
};

struct BSRayCastPath
{
    RAYCAST_REQUEST_TYPE eType;
    RAYCASTPATH_RESULT eResult;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> Nodes;
};

class BSPathingSearchRayCast
{
public:
    BSPathingSearchRayCast(float fMaxTime);
    virtual ~BSPathingSearchRayCast();
    RAYCASTPATH_RESULT BuildPath(BSRayCastPathRequest& request, BSRayCastPath& path);

private:
    uint8_t unknown008[0xc0];
};

class BSPathing
{
public:
    bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& spRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& spSolution);
};

extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS; // pathing singleton instance pointer
extern float BSPrecisionTimer_fFrequencyMS; // BSPrecisionTimer::fFrequencyMS
extern float BSPrecisionTimer_fFrequencyMSRecip; // BSPrecisionTimer::fFrequencyMSRecip
extern float real_7f7fffff;

class BSPrecisionTimer
{
public:
    static __int64 GetTimer();

    void Reset(float aSeconds)
    {
        iStartTime = GetTimer();
        iTargetTime = (__int64)(BSPrecisionTimer_fFrequencyMS * aSeconds);
    }

    bool Check() const
    {
        return iTargetTime != 0 && GetTimer() - iStartTime > iTargetTime;
    }

    float RemainingTime() const
    {
        if (iTargetTime != 0)
            return (float)(iStartTime + iTargetTime - GetTimer()) * BSPrecisionTimer_fFrequencyMSRecip;
        return real_7f7fffff;
    }

    __int64 iStartTime;
    __int64 iTargetTime;
};


class BSPathManager
{
public:
    BSPathManager()
    {
        UpdateTimer.iStartTime = 0;
        UpdateTimer.iTargetTime = 0;
        bForceImmediate = false;
        pImpl = 0;
    }
    ~BSPathManager();

    static BSPathManager* QInstance();

    void SetUpdateTime(float aSeconds) { UpdateTimer.Reset(aSeconds); }
    bool CheckUpdateTime() const { return UpdateTimer.Check(); }
    float QUpdateTimeRemaining() const
    {
        if (UpdateTimer.iTargetTime != 0)
            return (float)(UpdateTimer.iStartTime + UpdateTimer.iTargetTime - BSPrecisionTimer::GetTimer()) * BSPrecisionTimer_fFrequencyMSRecip;
        return real_7f7fffff;
    }

    PathManagerImpl* pImpl;
    BSPrecisionTimer UpdateTimer;
    BSPerformanceTimer PerformanceTimer;
    bool bForceImmediate;
};

extern BSPathManager BSPathManager_QInstance_instance; // the path manager instance (src: PC_PDB_2019 0x14000e820)
extern unsigned int BSPathManager_QInstance_local_static_guard;
void atexit_BSPathManager_QInstance_instance(); // dynamic atexit destructor for 'instance' (src: PDB 1.10.155)

// Q14: the function-local static of this function, written out as the compiler generates it (guard bit,
// construction, registration), because its symbols are only known as placeholders.
BSPathManager* BSPathManager::QInstance()
{
    if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
    {
        BSPathManager_QInstance_local_static_guard |= 1;
        new (&BSPathManager_QInstance_instance) BSPathManager();
        atexit(atexit_BSPathManager_QInstance_instance);
    }
    return &BSPathManager_QInstance_instance;
}

enum MEM_CONTEXT
{
    MEM_CONTEXT_0 = 0
};

// Scoped guard that files allocations under one memory context for its lifetime.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bOverridable, const char* apFile, int aiLine)
        : iOldMemContext((MEM_CONTEXT)etMemContextS)
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

class IPathBuilder
{
public:
    virtual ~IPathBuilder();
    virtual bool BuildPath() = 0;
    virtual bool CheckSearchFinished() const = 0;
};

class PathingTaskData : public BSIntrusiveRefCounted
{
public:
    static void ProcessPhysicsPathingTask(void* apData);

    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;
    IPathBuilder* pPathBuilder;
    PathingTaskData* pNext;
    BSSpinLock RayCastLock;
    BSTArray<BSRayCastPathRequest*, BSTArrayHeapAllocator> RayCastRequests;
    BSTArray<BSRayCastPath*, BSTArrayHeapAllocator> RayCastPaths;
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spMessageQueue;
    bool bWaitingForRayCasts;
    bool bWaitingForHavokPath;
    bool bRunning;
    bool bYielding;
    bool bAttachFailed;
    bool bFirstOfJobBatch;
};

// src: PC_PDB_2019 0x1424a60d0
void PathingTaskData::ProcessPhysicsPathingTask(void* apData)
{
    AutoMemContext memContext((MEM_CONTEXT)74, false, 0, 0);
    PathingTaskData* pTaskData = static_cast<PathingTaskData*>(apData);

    if (pTaskData->bFirstOfJobBatch)
        BSPathManager::QInstance()->SetUpdateTime(5.0f);

    if (BSPathManager::QInstance()->CheckUpdateTime())
        return;

    if (pTaskData->bWaitingForRayCasts)
    {
        if (pTaskData->RayCastPaths.size > 0)
        {
            BSAutoLock<BSSpinLock> lock(pTaskData->RayCastLock);
            RAYCASTPATH_RESULT eResult = (RAYCASTPATH_RESULT)1;
            unsigned int uiRayCastIndex = 0;
            while (pTaskData->bWaitingForRayCasts && eResult != 0)
            {
                if (BSPathManager::QInstance()->CheckUpdateTime())
                    break;

                BSPathingSearchRayCast rayCastSearch(BSPathManager::QInstance()->QUpdateTimeRemaining());

                eResult = static_cast<BSRayCastPath**>(pTaskData->RayCastPaths.QBuffer())[uiRayCastIndex]->eResult;
                if (eResult == 0)
                    eResult = rayCastSearch.BuildPath(*static_cast<BSRayCastPathRequest**>(pTaskData->RayCastRequests.QBuffer())[uiRayCastIndex], *static_cast<BSRayCastPath**>(pTaskData->RayCastPaths.QBuffer())[uiRayCastIndex]);

                bool& rbWaiting = pTaskData->bWaitingForRayCasts;
                rbWaiting = eResult == 0 || ++uiRayCastIndex < pTaskData->RayCastRequests.size;
            }
        }
        else
        {
            pTaskData->bWaitingForRayCasts = false;
        }
    }
    else if (pTaskData->bWaitingForHavokPath)
    {
        BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->BuildPath(pTaskData->spRequest, pTaskData->spSolution);
        pTaskData->bWaitingForHavokPath = pTaskData->pPathBuilder && !pTaskData->pPathBuilder->CheckSearchFinished();
    }

    pTaskData->bAttachFailed = true;
}
}   // namespace ns_PathingTaskData_ProcessPhysicsPathingTask
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1424a6420  bspathfinding/BSPathManager.cpp:771
namespace ns_PathingTaskData_GetRayCastPath {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned id) : saved(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = saved; }
};
class BSPathingLocation {
public:
  char location[48];
  BSPathingLocation();
  bool IsCloseTo(const BSPathingLocation &, float) const;
  BSPathingLocation &operator=(const BSPathingLocation &);
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
template <class T, class A = BSTArrayHeapAllocator> class BSTArray {
public:
  A allocator;
  BSTArrayBase count;
  BSTArray() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
  }
  T &operator[](unsigned i) const {
    return static_cast<T *>(allocator.data)[i];
  }
  void add(T p) {
    BSTArrayAllocatorFunctor<A> fun(&allocator);
    unsigned i = count.AddUninitialized(fun, allocator.capacity, sizeof(T));
    if (i != UINT_MAX) {
      T *slot = static_cast<T *>(allocator.data) + i;
      if (slot)
        *slot = p;
    }
  }
};
template <class T> class BSScrapArray;
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refs;
};
struct BSRayCastPathRequest {
  int eType;
  BSPathingRequest *spInitialPathRequest;
  BSPathingLocation StartLocation, GoalLocation;
  BSTArray<class BSNavmeshEdgeLocation> Edges;
  BSRayCastPathRequest() : spInitialPathRequest(0) {}
};
enum RAYCASTPATH_RESULT { Pending, Success, Failure };
struct BSRayCastPath {
  int eType;
  RAYCASTPATH_RESULT eResult;
  BSTArray<BSPathingNode> Nodes;
};
extern bool BSTArray_CopyTo_BSPathManager(void *, void *);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
template <class T> inline T *allocatePathObject() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  void *p = MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                          sizeof(T), 0, false);
  return p ? new (p) T : 0;
}
class PathingTaskData {
public:
  unsigned refCount;
  BSPathingRequest *spRequest;
  void *spSolution, *pPathBuilder, *pNext;
  BSSpinLock RayCastLock;
  BSTArray<BSRayCastPathRequest *> RayCastRequests;
  BSTArray<BSRayCastPath *> RayCastPaths;
  BSActorPathingMessageQueue* spMessageQueue;
  bool bWaitingForRayCasts, bWaitingForHavokPath, bRunning, bYielding;
  RAYCASTPATH_RESULT GetRayCastPath(const BSPathingLocation &,
                                    const BSPathingLocation &,
                                    BSScrapArray<BSPathingNode> &);
};
// src: PC_PDB_2019 0x1424a6420
RAYCASTPATH_RESULT
PathingTaskData::GetRayCastPath(const BSPathingLocation &aStartLocation,
                                const BSPathingLocation &aGoalLocation,
                                BSScrapArray<BSPathingNode> &aRetPath) {
  MemoryContext mem(74);
  RayCastLock.Lock();
  for (unsigned i = 0; i < RayCastPaths.count.size; ++i) {
    if (RayCastPaths[i]->eType == 2 &&
        RayCastRequests[i]->StartLocation.IsCloseTo(aStartLocation, 0.1f) &&
        RayCastRequests[i]->GoalLocation.IsCloseTo(aGoalLocation, 0.1f)) {
      BSRayCastPath *p = RayCastPaths[i];
      RAYCASTPATH_RESULT result = p->eResult;
      switch (result) {
      case Pending:
        bYielding = true;
        break;
      case Success:
        BSTArray_CopyTo_BSPathManager(&p->Nodes, &aRetPath);
        break;
      case Failure:
        break;
      default:
        result = Failure;
        break;
      }
      RayCastLock.Unlock();
      return result;
    }
  }
  BSRayCastPathRequest *req = allocatePathObject<BSRayCastPathRequest>();
  BSPathingRequest *next = spRequest, *old = req->spInitialPathRequest;
  if (next != old) {
    if (next)
      _InterlockedIncrement(&next->refs);
    req->spInitialPathRequest = next;
    if (old && !_InterlockedDecrement(&old->refs))
      delete old;
  }
  req->StartLocation = aStartLocation;
  req->GoalLocation = aGoalLocation;
  req->eType = RCRT_NOMESH;
  BSRayCastPath *path = allocatePathObject<BSRayCastPath>();
  path->eType = req->eType;
  path->eResult = Pending;
  RayCastRequests.add(req);
  RayCastPaths.add(path);
  RayCastLock.Unlock();
  bWaitingForRayCasts = true;
  return Pending;
}
}   // namespace ns_PathingTaskData_GetRayCastPath

// @f4 0x1424a6770  bspathfinding/BSPathManager.cpp:833
namespace ns_PathingTaskData_GetRayCastPathToNavmesh {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned id) : saved(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = saved; }
};
class BSPathingLocation {
public:
  char location[48];
  BSPathingLocation();
  bool IsCloseTo(const BSPathingLocation &, float) const;
  BSPathingLocation &operator=(const BSPathingLocation &);
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
template <class T, class A = BSTArrayHeapAllocator> class BSTArray {
public:
  A allocator;
  BSTArrayBase count;
  BSTArray() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
  }
  T &operator[](unsigned i) const {
    return static_cast<T *>(allocator.data)[i];
  }
  void add(T p) {
    BSTArrayAllocatorFunctor<A> fun(&allocator);
    unsigned i = count.AddUninitialized(fun, allocator.capacity, sizeof(T));
    if (i != UINT_MAX) {
      T *slot = static_cast<T *>(allocator.data) + i;
      if (slot)
        *slot = p;
    }
  }
};
template <class T> class BSScrapArray;
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refs;
};
struct BSRayCastPathRequest {
  int eType;
  BSPathingRequest *spInitialPathRequest;
  BSPathingLocation StartLocation, GoalLocation;
  BSTArray<struct BSNavmeshEdgeLocation> Edges;
  BSRayCastPathRequest() : spInitialPathRequest(0) {}
};
enum RAYCASTPATH_RESULT : int { Pending, Success, Failure };
struct BSRayCastPath {
  int eType;
  RAYCASTPATH_RESULT eResult;
  BSTArray<BSPathingNode> Nodes;
};
extern bool BSTArray_CopyTo_BSNavmeshEdgeLocation(const void *, void *);
extern bool BSTArray_CopyTo_BSPathManager(void *, void *);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
template <class T> inline T *allocatePathObject() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  void *p = MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                          sizeof(T), 0, false);
  return p ? new (p) T : 0;
}
class PathingTaskData {
public:
  unsigned refCount;
  BSPathingRequest *spRequest;
  void *spSolution, *pPathBuilder, *pNext;
  BSSpinLock RayCastLock;
  BSTArray<BSRayCastPathRequest *> RayCastRequests;
  BSTArray<BSRayCastPath *> RayCastPaths;
  BSActorPathingMessageQueue* spMessageQueue;
  bool bWaitingForRayCasts, bWaitingForHavokPath, bRunning, bYielding;
  RAYCASTPATH_RESULT
  GetRayCastPathToNavmesh(const BSScrapArray<BSNavmeshEdgeLocation> &,
                          const BSPathingLocation &,
                          BSScrapArray<BSPathingNode> &, bool);
};
// src: PC_PDB_2019 0x1424a6770
RAYCASTPATH_RESULT
PathingTaskData::GetRayCastPathToNavmesh(
    const BSScrapArray<BSNavmeshEdgeLocation> &aEdges,
    const BSPathingLocation &aGoalLocation,
    BSScrapArray<BSPathingNode> &aRetPath, bool abStart) {
  MemoryContext mem(74);
  RayCastLock.Lock();
  for (unsigned i = 0; i < RayCastPaths.count.size; ++i) {
    if (RayCastPaths[i]->eType == (abStart ? 0 : 1) &&
        RayCastRequests[i]->GoalLocation.IsCloseTo(aGoalLocation, 0.1f)) {
      BSRayCastPath *p = RayCastPaths[i];
      RAYCASTPATH_RESULT result = p->eResult;
      switch (result) {
      case Pending:
        bYielding = true;
        break;
      case Success:
        BSTArray_CopyTo_BSPathManager(&p->Nodes, &aRetPath);
        break;
      case Failure:
        break;
      default:
        result = Failure;
        break;
      }
      RayCastLock.Unlock();
      return result;
    }
  }
  BSRayCastPathRequest *req = allocatePathObject<BSRayCastPathRequest>();
  BSPathingRequest *next = spRequest, *old = req->spInitialPathRequest;
  if (next != old) {
    if (next)
      _InterlockedIncrement(&next->refs);
    req->spInitialPathRequest = next;
    if (old && !_InterlockedDecrement(&old->refs))
      delete old;
  }
  req->GoalLocation = aGoalLocation;
  BSTArray_CopyTo_BSNavmeshEdgeLocation(&aEdges, &req->Edges);
  req->eType = abStart ? 0 : 1;
  BSRayCastPath *path = allocatePathObject<BSRayCastPath>();
  path->eType = req->eType;
  path->eResult = Pending;
  RayCastRequests.add(req);
  RayCastPaths.add(path);
  RayCastLock.Unlock();
  bWaitingForRayCasts = true;
  return Pending;
}
}   // namespace ns_PathingTaskData_GetRayCastPathToNavmesh

// @f4 0x1424a6ef0  bspathfinding/BSPathManager.cpp:989
namespace ns_PathManagerImpl_BuildPath {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
template <class T> struct UpdatePolicy : BSAutoLockDefaultPolicy<T> {
  static void Unlock(T &lock) {
    // Snapshot the recursion count once for both the test and the atomic release.
    struct LockState {
      unsigned count;
    } state = {lock.lockCount};
    const unsigned remaining = state.count - 1;
    if (!remaining) {
      lock.owningThread = remaining;
      _mm_mfence();
      _InterlockedCompareExchange((long *)&lock.lockCount, remaining, state.count);
    } else {
      _InterlockedDecrement((long *)&lock.lockCount);
    }
  }
};
template <class T> struct ReadPolicy {
  static void Lock(T &l) { l.LockForRead(); }
  static void Unlock(T &l) { l.UnlockRead(); }
};
template <class T> struct WritePolicy {
  static void Lock(T &l) { l.LockForWrite(); }
  static void Unlock(T &l) { l.UnlockWrite(); }
};
struct BSPathingSearchParameters {
  float fPreferredCostFactor, fTangentSmoothingFactor;
  unsigned short uiRetryCount, uiFlags;
  bool IsFlagSet(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
class BSPathingRequest {
public:
  char requestData[0xb0];
  BSPathingSearchParameters SearchParameters;
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(T *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  BSTSmartPointer(const BSTSmartPointer &rhs) : ptr(rhs.ptr) {
    if (rhs.ptr)
      _InterlockedIncrement(&rhs.ptr->refCount);
  }
  __forceinline BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    T *old = ptr;
    T *current = rhs.ptr;
    if (current != old) {
      if (current)
        _InterlockedIncrement(&current->refCount);
      ptr = current;
      if (old && !old->Release())
        delete old;
    }
    return *this;
  }
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old && !old->Release())
      delete old;
  }
};
class BSActorPathingMessageQueue;
typedef BSTSmartPointer<BSPathingRequest> RequestPtr;
typedef BSTSmartPointer<BSActorPathingMessageQueue> QueuePtr;
template <class T> struct PathArray : BSTArrayHeapAllocator, BSTArrayBase {};
class PathingTaskData {
public:
  long refCount;
  long Release() { return _InterlockedDecrement(&refCount); }
  BSPathingRequest *spRequest;
  class BSPathingSolution *spSolution;
  struct IPathBuilder *pPathBuilder;
  PathingTaskData *pNext;
  BSSpinLock RayCastLock;
  PathArray<struct BSRayCastPathRequest *> RayCastRequests;
  PathArray<struct BSRayCastPath *> RayCastPaths;
  BSActorPathingMessageQueue *spMessageQueue;
  bool bWaitingForRayCasts, bWaitingForHavokPath, bRunning, bYielding, bAttachFailed,
      bFirstOfJobBatch;
  PathingTaskData(const RequestPtr &, const QueuePtr &);
  ~PathingTaskData();
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
typedef BSTSmartPointer<PathingTaskData> TaskPtr;
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}
struct RequestTable;
struct TaskEntry {
  BSPathingRequest *key;
  TaskPtr value;
  TaskEntry *next;
  TaskEntry(BSPathingRequest *const &k, const TaskPtr &v, TaskEntry *n)
      : key(k), value(v), next(n) {}
};
// Both table operations receive the kernel as their first argument.
extern TaskEntry *BSTScatterTableKernel_GetNewEntry_PathingTaskData(RequestTable *, TaskEntry *);
extern void BSTScatterTableBase_Rehash_PathingTaskData(RequestTable *);
struct RequestTable {
  unsigned policy, capacity, freeCount, lastFree;
  TaskEntry *sentinel;
  void *allocator;
  TaskEntry *entries;

  static unsigned Hash(BSPathingRequest *key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(key), 0);
    return hash;
  }
  __forceinline TaskEntry *Find(BSPathingRequest *key) const {
    unsigned hash = Hash(key);
    TaskEntry *found = 0;
    if (entries) {
      TaskEntry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  void SetAt(BSPathingRequest *const &key, const TaskPtr &value);
};
// SetAt passes the kernel first and the storage pointer second.
// @f4-second-body 0x1424a9180
bool BSTScatterTableKernel_SetAt_BSPathManager(RequestTable *self, TaskEntry *apTable, unsigned auiHashValue,
                   BSPathingRequest *const &aKey, const TaskPtr &aValue,
                   NoOpPreviousValueFunctor &arPreviousValueHandler) {
  bool result = false;
  if (apTable) {
    TaskEntry *slot = &apTable[(self->capacity - 1) & size_t(auiHashValue)];
    if (!slot->next) {
      new (slot) TaskEntry(aKey, aValue, self->sentinel);
      --self->freeCount;
      result = true;
    } else {
      TaskEntry *current = slot;
      do {
        if (current->key == aKey) {
          current->value = aValue;
          result = true;
          break;
        }
        current = current->next;
      } while (current != self->sentinel);
      if (!result) {
        TaskEntry *available = BSTScatterTableKernel_GetNewEntry_PathingTaskData(self, apTable);
        if (available) {
          unsigned hash;
          BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(slot->key), 0);
          TaskEntry *head = &apTable[(self->capacity - 1) & size_t(hash)];
          if (slot == head) {
            new (available) TaskEntry(aKey, aValue, slot->next);
            slot->next = available;
          } else {
            while (head->next != slot)
              head = head->next;
            memcpy_s(available, sizeof(TaskEntry), slot, sizeof(TaskEntry));
            head->next = available;
            new (slot) TaskEntry(aKey, aValue, self->sentinel);
          }
          result = true;
        }
      }
    }
  }
  return result;
}
__forceinline void RequestTable::SetAt(BSPathingRequest *const &key, const TaskPtr &value) {
  unsigned hash = Hash(key);
  NoOpPreviousValueFunctor previous;
  while (!BSTScatterTableKernel_SetAt_BSPathManager(this, entries, hash, key, value, previous))
    BSTScatterTableBase_Rehash_PathingTaskData(this);
}
struct PathManagerServer {
  char workerState[0x58];
  PathingTaskData **tail;
  void *wakeEvent;
  void *pausedEvent;
  volatile long queueLock;
  bool active;
  void Attach(PathingTaskData *task) {
    bool locked = false;
    if (active)
      locked = _InterlockedCompareExchange(&queueLock, 1, 0) == 0;
    if (locked) {
      _mm_mfence();
      _InterlockedIncrement(&task->refCount);
      task->pNext = 0;
      task->bYielding = false;
      *tail = task;
      tail = &task->pNext;
      task->bAttachFailed = false;
      _mm_mfence();
      _InterlockedExchange(&queueLock, 0);
      SetEvent(wakeEvent);
    } else
      task->bAttachFailed = true;
  }
};
extern Setting iMaxQueuedPathingRequests;
class PathManagerImpl {
  PathManagerServer Server;
  BSSpinLock TaskletsCompleteQueueLock;
  PathArray<struct PathManagerMessage> TaskletsCompleteQueue;
  unsigned eState, iPauseRetryCount;
  BSSpinLock TaskCountLock;
  unsigned iCurrentTaskCount;
  bool bCancelPaths;
  BSSpinLock UpdateSpinLock;
  unsigned uiRequestPauseCount;
  char queueAlignment[0x100 - 0xbc];
  char PathsToDraw[0x2d00];
  char PathsToRemove[0x2d00];
  BSReadWriteLock RequestDataMapLock;
  struct RequestMap {
    struct HashPolicy {
    } policy;
    RequestTable kernel;
  } RequestToTaskletDataMap;
  void ProcessTaskletMessages();

public:
  bool BuildPath(const RequestPtr &, const QueuePtr &);
};

// src: PC_PDB_2019 0x1424a6ef0
bool PathManagerImpl::BuildPath(const RequestPtr &aspRequest,
                                const QueuePtr &aspMessageQueue) {
  RequestTable &map = RequestToTaskletDataMap.kernel;
  if (map.capacity - map.freeCount >= iMaxQueuedPathingRequests.uValue.u &&
      !aspRequest.ptr->SearchParameters.IsFlagSet(6))
    return false;
  struct BuildResult {
    bool accepted;
  } result = {true};
  TaskPtr sptaskData(new PathingTaskData(aspRequest, aspMessageQueue));
  BSPathingRequest *prequest = aspRequest.ptr;
  bool exists;
  {
    BSAutoLock<BSReadWriteLock, ReadPolicy> read(RequestDataMapLock);
    exists = map.Find(prequest) != nullptr;
  }
  if (exists) {
    {
      BSAutoLock<BSSpinLock, UpdatePolicy> update(UpdateSpinLock);
      ProcessTaskletMessages();
    }
    BSAutoLock<BSReadWriteLock, ReadPolicy> read(RequestDataMapLock);
    result.accepted = map.Find(prequest) == 0;
  }
  if (result.accepted) {
    {
      BSAutoLock<BSReadWriteLock, WritePolicy> write(RequestDataMapLock);
      map.SetAt(prequest, sptaskData);
    }
    Server.Attach(sptaskData.ptr);
  }
  return result.accepted;
}
}   // namespace ns_PathManagerImpl_BuildPath

// @f4 0x1424a7260  bspathfinding/BSPathManager.cpp:1071
namespace ns_PathManagerImpl_Update {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

static __forceinline bool TryLock(BSSpinLock& arLock)
{
    uint32_t uiThread = GetCurrentThreadId();
    if (arLock.owningThread == uiThread) {
        _InterlockedIncrement((long*)&arLock.lockCount);
        return true;
    }
    bool bLocked = _InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0) == 0;
    if (bLocked) {
        arLock.owningThread = uiThread;
        _mm_mfence();
    }
    return bLocked;
}


class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};


extern float BSPrecisionTimer_fFrequencyMS;

class PathManagerImpl;

class BSPathManager {
public:
    BSPathManager() : iStartTime(0), iTimeLimit(0), bUnk19(false) { pImpl = 0; }
    static BSPathManager* QInstance();

    void StartTimeSlice(float afTime)
    {
        iStartTime = BSPrecisionTimer::GetTimer();
        iTimeLimit = static_cast<__int64>(BSPrecisionTimer_fFrequencyMS * afTime);
    }

    PathManagerImpl* pImpl;
    __int64 iStartTime;
    __int64 iTimeLimit;
    bool bUnk18;
    bool bUnk19;
};

extern uint32_t BSPathManager_QInstance_local_static_guard;
extern BSPathManager BSPathManager_QInstance_instance;
void atexit_BSPathManager_QInstance_instance();



class NiUpdateData {
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    uint32_t Flags;
    uint32_t RenderObjects;
    uint32_t FadeNodeDepth;
};

class NiAVObject : public NiRefObject {
public:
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();

    void Update(NiUpdateData& arData);
};

class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);
    virtual void InsertChildAt(uint32_t auiIndex, NiAVObject* apChild);
    virtual void DetachChild(NiAVObject* apChild);
    virtual void DetachChild(NiAVObject* apChild, NiPointer<NiAVObject>& arResult);
};

class BSNavmeshRender {
public:
    void* unk00;
    NiNode* spRoot;
};

extern BSNavmeshRender* BSTSingletonSDMBase_pinstanceS_BSNavmeshRender;

struct PathManagerServer {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct Unk200 {
    PathManagerServer unk000;
    PathManagerServer unk040;
    PathManagerServer unk080;
    PathManagerServer unk0C0;
    PathManagerServer unk100;
    PathManagerServer unk140;
    PathManagerServer unk180;
    PathManagerServer unk1C0;
};

struct Unk1000 {
    Unk200 unk000;
    Unk200 unk200;
    Unk200 unk400;
    Unk200 unk600;
    Unk200 unk800;
    Unk200 unkA00;
    Unk200 unkC00;
    Unk200 unkE00;
};

// Q14: stand-in for BSTCommonStaticMessageQueue<NiPointer<NiAVObject>,256> (0x2d00 bytes); only its size and the
// virtual functions of its base are used here
class NodeMessageQueue : public BSTMessageQueue<NiPointer<NiAVObject> > {
public:
    void* unk0008;
    void* unk0010;
    void* unk0018;
    void* unk0020;
    void* unk0028;
    void* unk0030;
    void* unk0038;
    PathManagerServer unk0040;
    PathManagerServer unk0080;
    PathManagerServer unk00C0;
    PathManagerServer unk0100;
    PathManagerServer unk0140;
    PathManagerServer unk0180;
    PathManagerServer unk01C0;
    Unk200 unk0200;
    Unk200 unk0400;
    Unk200 unk0600;
    Unk200 unk0800;
    Unk200 unk0A00;
    Unk200 unk0C00;
    Unk200 unk0E00;
    Unk1000 unk1000;
    Unk200 unk2000;
    Unk200 unk2200;
    Unk200 unk2400;
    Unk200 unk2600;
    Unk200 unk2800;
    Unk200 unk2A00;
    PathManagerServer unk2C00;
    PathManagerServer unk2C40;
    PathManagerServer unk2C80;
    PathManagerServer unk2CC0;
};

namespace BSJobs {
class JobListLocal;

class JobList {
public:
    JobListLocal* pJob;
};
}

// Q14: stand-ins for the three lambdas this function passes to BSTHashMap::ForEach, and for the scatter table whose
// ForEachImpl instances they are passed to (named by address)
struct SubmitJobsFunctor {
    uint32_t* pJobsSubmitted;
    BSJobs::JobList** ppJobList;
};

struct UpdateTasksFunctor {
};

struct FinishTasksFunctor {
    PathManagerImpl* pManager;
};

class RequestScatterTable {
public:
    void BSTScatterTableBase_ForEachImpl_lambda_86052b62(SubmitJobsFunctor& arFunctor);
    void BSTScatterTableBase_ForEachImpl_lambda_51e1baeb(UpdateTasksFunctor& arFunctor);
    void BSTScatterTableBase_ForEachImpl_lambda_0e022c9f(FinishTasksFunctor& arFunctor);
};

class RequestHashMap {
public:
    void* unk00;
    RequestScatterTable kTable;
};

class PathManagerImpl {
public:
    enum PATH_MANAGER_STATE {
        kRunning,
        kPauseRequested,
        kPaused,
        kResumeRequested
    };

    void Update(BSJobs::JobList* apPhysicsPathingJobList);

private:
    void ProcessTaskletMessages();

public:
    PathManagerServer Server;
    void* unk40;
    void* unk48;
    PathingTaskData* Server_pHead;
    void* Server_ppTail;
    void* Server_HaveWork_hEvent;
    void* Server_WorkComplete_hEvent;
    void* unk70;
    BSSpinLock TaskletsCompleteQueueLock;
    void* TaskletsCompleteQueue;
    void* unk88;
    void* unk90;
    PATH_MANAGER_STATE eState;
    uint32_t iPauseRetryCount;
    BSSpinLock TaskCountLock;
    uint32_t iCurrentTaskCount;
    bool bCancelPaths;
    BSSpinLock UpdateSpinLock;
    uint32_t uiRequestPauseCount;
    PathManagerServer unkC0;
    NodeMessageQueue PathsToDraw;
    NodeMessageQueue PathsToRemove;
    BSReadWriteLock RequestDataMapLock;
    RequestHashMap RequestToTaskletDataMap;
};

// src: PC_PDB_2019 0x1424a7260
void PathManagerImpl::Update(BSJobs::JobList* apPhysicsPathingJobList)
{
    BSAutoLock<BSSpinLock> lock(UpdateSpinLock);
    switch (eState) {
    case kPauseRequested:
        if (TryLock(TaskCountLock)) {
            if (iCurrentTaskCount == 0)
                eState = kPaused;
            else
                ++iPauseRetryCount;
            TaskCountLock.Unlock();
        } else {
            ++iPauseRetryCount;
        }
    case kRunning:
        if (eState != kPaused) {
            BSAutoReadLock readLock(RequestDataMapLock);
            if (apPhysicsPathingJobList) {
                uint32_t jobsSubmitted = 0;
                SubmitJobsFunctor submit = {&jobsSubmitted, &apPhysicsPathingJobList};
                RequestToTaskletDataMap.kTable.BSTScatterTableBase_ForEachImpl_lambda_86052b62(submit);
            } else {
                BSPathManager::QInstance()->StartTimeSlice(5.0f);
                UpdateTasksFunctor update;
                RequestToTaskletDataMap.kTable.BSTScatterTableBase_ForEachImpl_lambda_51e1baeb(update);
                BSPathManager::QInstance()->iTimeLimit = 0;
            }
            FinishTasksFunctor finish = {this};
            RequestToTaskletDataMap.kTable.BSTScatterTableBase_ForEachImpl_lambda_0e022c9f(finish);
            // Q14: BSPathManager::QInstance inlined here, with its function-local static "instance" written out by
            // hand, because the shared symbol map has no names for it or its guard yet
            if (!(BSPathManager_QInstance_local_static_guard & 1)) {
                BSPathManager_QInstance_local_static_guard |= 1;
                new (&BSPathManager_QInstance_instance) BSPathManager;
                atexit(atexit_BSPathManager_QInstance_instance);
            }
            BSPathManager_QInstance_instance.iTimeLimit = 0;
        }
        break;
    case kResumeRequested:
        eState = kRunning;
        iPauseRetryCount = 0;
        break;
    }
    ProcessTaskletMessages();
    bool bChanged = false;
    NiPointer<NiAVObject> spnode;
    BSTMessageQueue<NiPointer<NiAVObject> >& rRemove = PathsToRemove;
    while (rRemove.TryPop(spnode)) {
        bChanged = true;
        BSTSingletonSDMBase_pinstanceS_BSNavmeshRender->spRoot->DetachChild(spnode);
    }
    BSTMessageQueue<NiPointer<NiAVObject> >& rDraw = PathsToDraw;
    while (rDraw.TryPop(spnode)) {
        bChanged = true;
        BSTSingletonSDMBase_pinstanceS_BSNavmeshRender->spRoot->AttachChild(spnode, true);
    }
    if (bChanged) {
        NiUpdateData updateData;
        BSTSingletonSDMBase_pinstanceS_BSNavmeshRender->spRoot->Update(updateData);
    }
}
}   // namespace ns_PathManagerImpl_Update

// @f4 0x1424a75f0  bspathfinding/BSPathManager.cpp:1281
namespace ns_PathManagerImpl_GetRayCastPath {


extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSPathingNode;
template <class T> class BSScrapArray;

enum RAYCASTPATH_RESULT { kRayCastPathFailed = 2 };

class PathingTaskData {
public:
    ~PathingTaskData();
    RAYCASTPATH_RESULT GetRayCastPath(const BSPathingLocation& start, const BSPathingLocation& goal,
        BSScrapArray<BSPathingNode>& path);

    static void operator delete(void* allocation)
    {
        MemoryManager::GetSingleton().Deallocate(allocation, false);
    }

    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* ptr) { _InterlockedIncrement(&ptr->refCount); }
    template <class T> static void Release(T* ptr)
    {
        if (_InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* replacement = other.ptr;
        if (replacement != ptr) {
            T* previous = ptr;
            ptr = replacement;
            if (ptr)
                Policy::Acquire(ptr);
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }

    ~BSTSmartPointer()
    {
        if (ptr)
            Policy::Release(ptr);
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

struct BSTDefaultScatterTable;
template <class Key, class Value, class Table> class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        const Entry* entry = FindInBucket(entries, hash, key);
        const bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }

private:
    const Entry* FindInBucket(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = nullptr;
        if (table) {
            const Entry* entry = table + ((capacity - 1) & static_cast<uint64_t>(hash));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

    unsigned char tableState[0xc];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* terminator;
    unsigned char allocator[8];
    const Entry* entries;
};

class PathManagerImpl {
public:
    RAYCASTPATH_RESULT GetRayCastPath(const BSTSmartPointer<BSPathingRequest>& request,
        const BSPathingLocation& start, const BSPathingLocation& goal, BSScrapArray<BSPathingNode>& path);

private:
    unsigned char taskManagerState[0x5b00];
    BSReadWriteLock taskLock;
    BSTHashMap<BSPathingRequest*, BSTSmartPointer<PathingTaskData>, BSTDefaultScatterTable> activeTasks;
};

// src: PC_PDB_2019 0x1424a75f0
RAYCASTPATH_RESULT PathManagerImpl::GetRayCastPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
    const BSPathingLocation& aStartLocation, const BSPathingLocation& aGoalLocation, BSScrapArray<BSPathingNode>& aRetPath)
{
    BSTSmartPointer<PathingTaskData> task;
    RAYCASTPATH_RESULT result = kRayCastPathFailed;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(taskLock);
        if (activeTasks.GetAt(aspRequest.get(), task))
            result = task->GetRayCastPath(aStartLocation, aGoalLocation, aRetPath);
    }
    return result;
}
}   // namespace ns_PathManagerImpl_GetRayCastPath

// @f4 0x1424a7730  bspathfinding/BSPathManager.cpp:1267
namespace ns_PathManagerImpl_GetRayCastPathToNavmesh {


extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

struct BSNavmeshEdgeLocation;
class BSPathingNode;
template <class T> class BSScrapArray;

enum RAYCASTPATH_RESULT { kRayCastPathFailed = 2 };

class PathingTaskData {
public:
    ~PathingTaskData();
    RAYCASTPATH_RESULT GetRayCastPathToNavmesh(const BSScrapArray<BSNavmeshEdgeLocation>& edges,
        const BSPathingLocation& goal, BSScrapArray<BSPathingNode>& path, bool allowPartialPath);

    static void operator delete(void* allocation)
    {
        MemoryManager::GetSingleton().Deallocate(allocation, false);
    }

    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* ptr) { _InterlockedIncrement(&ptr->refCount); }
    template <class T> static void Release(T* ptr)
    {
        if (_InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* replacement = other.ptr;
        if (replacement != ptr) {
            T* previous = ptr;
            ptr = replacement;
            if (ptr)
                Policy::Acquire(ptr);
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }

    ~BSTSmartPointer()
    {
        if (ptr)
            Policy::Release(ptr);
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

struct BSTDefaultScatterTable;
template <class Key, class Value, class Table> class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        const Entry* entry = FindInBucket(entries, hash, key);
        const bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }

private:
    const Entry* FindInBucket(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = nullptr;
        if (table) {
            const Entry* entry = table + ((capacity - 1) & static_cast<uint64_t>(hash));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

    unsigned char tableState[0xc];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* terminator;
    unsigned char allocator[8];
    const Entry* entries;
};

class PathManagerImpl {
public:
    RAYCASTPATH_RESULT GetRayCastPathToNavmesh(const BSTSmartPointer<BSPathingRequest>& request,
        const BSScrapArray<BSNavmeshEdgeLocation>& edges, const BSPathingLocation& goal,
        BSScrapArray<BSPathingNode>& path, bool allowPartialPath);

private:
    unsigned char taskManagerState[0x5b00];
    BSReadWriteLock taskLock;
    BSTHashMap<BSPathingRequest*, BSTSmartPointer<PathingTaskData>, BSTDefaultScatterTable> activeTasks;
};

// src: PC_PDB_2019 0x1424a7730
RAYCASTPATH_RESULT PathManagerImpl::GetRayCastPathToNavmesh(const BSTSmartPointer<BSPathingRequest>& aspRequest,
    const BSScrapArray<BSNavmeshEdgeLocation>& aEdges, const BSPathingLocation& aGoalLocation,
    BSScrapArray<BSPathingNode>& aRetPath, bool abStart)
{
    BSTSmartPointer<PathingTaskData> task;
    RAYCASTPATH_RESULT result = kRayCastPathFailed;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(taskLock);
        if (activeTasks.GetAt(aspRequest.get(), task))
            result = task->GetRayCastPathToNavmesh(aEdges, aGoalLocation, aRetPath, abStart);
    }
    return result;
}
}   // namespace ns_PathManagerImpl_GetRayCastPathToNavmesh

// @f4 0x1424a7880  bspathfinding/BSPathManager.cpp:1297
namespace ns_PathManagerImpl_QueueHavokPathRequest {


extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};


class PathingTaskData {
public:
    ~PathingTaskData();

    static void operator delete(void* allocation)
    {
        MemoryManager::GetSingleton().Deallocate(allocation, false);
    }

    long refCount;

    unsigned char taskState[0x65];
    bool havokPathQueued;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* ptr) { _InterlockedIncrement(&ptr->refCount); }
    template <class T> static void Release(T* ptr)
    {
        if (_InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* replacement = other.ptr;
        if (replacement != ptr) {
            T* previous = ptr;
            ptr = replacement;
            if (ptr)
                Policy::Acquire(ptr);
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }

    ~BSTSmartPointer()
    {
        if (ptr)
            Policy::Release(ptr);
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

struct BSTDefaultScatterTable;
template <class Key, class Value, class Table> class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        const Entry* entry = FindInBucket(entries, hash, key);
        const bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }

private:
    const Entry* FindInBucket(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = nullptr;
        if (table) {
            const Entry* entry = table + ((capacity - 1) & static_cast<uint64_t>(hash));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

    unsigned char tableState[0xc];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* terminator;
    unsigned char allocator[8];
    const Entry* entries;
};

class PathManagerImpl {
public:
    bool QueueHavokPathRequest(const BSTSmartPointer<BSPathingRequest>& request);

private:
    unsigned char taskManagerState[0x5b00];
    BSReadWriteLock taskLock;
    BSTHashMap<BSPathingRequest*, BSTSmartPointer<PathingTaskData>, BSTDefaultScatterTable> activeTasks;
};

// src: PC_PDB_2019 0x1424a7880
bool PathManagerImpl::QueueHavokPathRequest(const BSTSmartPointer<BSPathingRequest>& arspRequest)
{
    BSTSmartPointer<PathingTaskData> task;
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(taskLock);
    if (activeTasks.GetAt(arspRequest.get(), task))
        task->havokPathQueued = true;
    return task.get() != nullptr;
}
}   // namespace ns_PathManagerImpl_QueueHavokPathRequest

// @f4 0x1424a7ec0  bspathfinding/BSPathManager.cpp:1459
namespace ns_PathManagerImpl_CompleteAllBackgroundPaths {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* hEvent);

struct PathManagerImpl {
    uint64_t m_o0;
    uint64_t Server_CriticalSection_CriticalSection_DebugInfo;
    uint64_t m_o10;
    uint64_t Server_CriticalSection_CriticalSection_OwningThread;
    uint64_t Server_CriticalSection_CriticalSection_LockSemaphore;
    uint64_t Server_CriticalSection_CriticalSection_SpinCount;
    uint64_t Server_m_ThreadHandle;
    uint64_t Server_m_ParentHandle;
    uint64_t m_o40;
    uint64_t m_o48;
    uint64_t Server_pHead;
    uint64_t Server_ppTail;
    void* Server_HaveWork;
    void* Server_WorkComplete;
    uint32_t Server_QueueProtect;
    uint8_t Server_bOpen;
    uint8_t Server_bShutdown;
    uint16_t m_o76;
    uint64_t TaskletsCompleteQueueLock;
    uint64_t TaskletsCompleteQueue_pBuffer;
    uint64_t m_o88;
    uint64_t m_o90;
    uint32_t eState;
    uint32_t iPauseRetryCount;
    uint64_t TaskCountLock;
    uint64_t m_oa8;
    BSSpinLock m_ob0;
    void CompleteAllBackgroundPaths();
};

void PathManagerServer_WaitForCompletion(PathManagerImpl*, uint8_t);
void PathManagerImpl_ProcessTaskletMessages(PathManagerImpl*);

struct LockGuard {
    BSSpinLock* target;
    LockGuard(BSSpinLock* lock) : target(lock) {
        target->Lock(0);
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
};

void PathManagerImpl::CompleteAllBackgroundPaths() {
    LockGuard guard(&m_ob0);
    if (eState == 0) {
        Server_bOpen = 0;
        SetEvent(Server_HaveWork);
        PathManagerServer_WaitForCompletion(this, 1);
        PathManagerImpl_ProcessTaskletMessages(this);
        if (Server_bOpen == 0) {
            ResetEvent(Server_WorkComplete);
            Server_bOpen = 1;
        }
    }
}
}   // namespace ns_PathManagerImpl_CompleteAllBackgroundPaths

// @f4 0x1424a8050  bspathfinding/BSPathManager.cpp:1703
namespace ns_PathManagerImpl_SetRequestPathBuilder {
// PathManagerImpl::SetRequestPathBuilder (0x1424a8050): hands a path builder to the task data of a pathing request.

extern __declspec(thread) unsigned int etMemContextS;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <>
struct BSTScatterTableDefaultHashPolicy<unsigned int>
{
    unsigned int operator()(const unsigned int& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    entry_type* FindIn(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindIn(pEntries, uiHash, kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Removes whatever entry the key has.
    struct AlwaysMatchFunctor
    {
    };

    __forceinline void Remove(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchFunctor kFunctor;
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
public:
    bool BSTHashMapBase_Remove_WaitingOnQuestStageScripts(const Key& akKey);     // BSTHashMapBase<...>::Remove
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && !pPtr->DecRef())
            delete pPtr;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (pPtr == arRhs.pPtr)
            return *this;
        T* pNew = arRhs.pPtr;
        if (pNew)
            pNew->IncRef();
        T* pOld = pPtr;
        pPtr = pNew;
        if (pOld && !pOld->DecRef())
            delete pOld;
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >
{
    unsigned int operator()(const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pPtr, 0);
        return uiHash;
    }
};


class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};


class PathingTaskData
{
public:
    ~PathingTaskData();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }
    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void SetPathBuilder(IPathBuilder* apPathBuilder)
    {
        delete pPathBuilder;
        pPathBuilder = apPathBuilder;
    }

    volatile long iRefCount;        // 00
    char cPad04[0x14];
    IPathBuilder* pPathBuilder;     // 18
};

class PathManagerImpl
{
public:
    void SetRequestPathBuilder(const BSTSmartPointer<BSPathingRequest>& aspRequest, IPathBuilder* apPathBuilder);

    char cPad0000[0x5b00];
    BSReadWriteLock RequestDataMapLock;                                                         // 5b00
    BSTHashMap<BSPathingRequest*, BSTSmartPointer<PathingTaskData> > RequestToTaskletDataMap;  // 5b08
};

// src: PC_PDB_2019 0x1424a8050
void PathManagerImpl::SetRequestPathBuilder(const BSTSmartPointer<BSPathingRequest>& aspRequest, IPathBuilder* apPathBuilder)
{
    BSAutoReadLock kLock(&RequestDataMapLock);
    BSTSmartPointer<PathingTaskData> spData;
    BSPathingRequest* pRequest = aspRequest.pPtr;
    if (RequestToTaskletDataMap.GetValue(pRequest, spData))
        spData->SetPathBuilder(apPathBuilder);
}
}   // namespace ns_PathManagerImpl_SetRequestPathBuilder

// @f4 0x1424a8170  bspathfinding/BSPathManager.cpp:1717
namespace ns_PathManagerImpl_GetRequestPathBuilder {


extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};


class PathingTaskData {
public:
    ~PathingTaskData();

    static void operator delete(void* allocation)
    {
        MemoryManager::GetSingleton().Deallocate(allocation, false);
    }

    long refCount;
    unsigned char taskState[0x14];
    IPathBuilder* pathBuilder;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* ptr) { _InterlockedIncrement(&ptr->refCount); }
    template <class T> static void Release(T* ptr)
    {
        if (_InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* replacement = other.ptr;
        if (replacement != ptr) {
            T* previous = ptr;
            ptr = replacement;
            if (ptr)
                Policy::Acquire(ptr);
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }

    ~BSTSmartPointer()
    {
        if (ptr)
            Policy::Release(ptr);
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

struct BSTDefaultScatterTable;
template <class Key, class Value, class Table> class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        const Entry* entry = FindInBucket(entries, hash, key);
        const bool found = entry != 0;
        if (found)
            value = entry->value;
        return found;
    }

private:
    const Entry* FindInBucket(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + ((capacity - 1) & static_cast<uint64_t>(hash));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

    unsigned char tableState[0xc];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* terminator;
    unsigned char allocator[8];
    const Entry* entries;
};

class PathManagerImpl {
public:
    IPathBuilder* GetRequestPathBuilder(const BSTSmartPointer<BSPathingRequest>& request);

private:
    unsigned char taskManagerState[0x5b00];
    BSReadWriteLock taskLock;
    BSTHashMap<BSPathingRequest*, BSTSmartPointer<PathingTaskData>, BSTDefaultScatterTable> activeTasks;
};

// src: PC_PDB_2019 0x1424a8170
IPathBuilder* PathManagerImpl::GetRequestPathBuilder(const BSTSmartPointer<BSPathingRequest>& aspRequest)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(taskLock);
    IPathBuilder* builder = 0;
    BSTSmartPointer<PathingTaskData> task;
    if (activeTasks.GetAt(aspRequest.get(), task))
        builder = task->pathBuilder;
    return builder;
}
}   // namespace ns_PathManagerImpl_GetRequestPathBuilder

// @f4 0x1424a8280  bspathfinding/BSPathManager.cpp:1191
namespace ns_PathManagerImpl_ProcessTaskletMessages {

// The reference-count policy of an intrusive smart pointer: the count lives in the object's first word.
// src: reasoned
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void AddRef(T* pObject) { _InterlockedIncrement(reinterpret_cast<long*>(pObject)); }
    static void Release(T* pObject) throw();   // 0x1424abb20
};

// src: reasoned
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { if (aRhs.pPtr) RefCountPolicy<T>::AddRef(aRhs.pPtr); }
    ~BSTSmartPointer() { if (pPtr) RefCountPolicy<T>::Release(pPtr); }

    T* pPtr;
};


// One background pathing job.  src: reasoned
class PathingTaskData : public BSIntrusiveRefCounted
{
public:
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // 0x08
};

// A completion message left by the pathing threads.  src: reasoned
class PathManagerMessage
{
public:
    BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount> spTaskData;   // 0x00
    unsigned int msgType;                                                           // 0x08
};



// A container of N-slot pages, each page kept until the container dies.
// src: reasoned (member names Reserve, Add, begin and Iterator from the game's symbols)
template <class T, class Allocator, unsigned int N>
class BSTObjectArena : private Allocator
{
public:
    struct Page
    {
        // The slots stay raw until Add constructs them.
        Page() : pNext(nullptr) {}

        unsigned char Buffer[sizeof(T) * N];   // 0x000
        Page* pNext;     // 0x100
    };

    // Walks the slots of the live pages.  src: reasoned
    class Iterator
    {
    public:
        Iterator(Page* apProxy, T* apFirst) : pFirst(apProxy ? apFirst : nullptr), pProxy(apProxy) {}

        bool operator!=(const Iterator& aRhs) const { return pFirst != aRhs.pFirst; }
        T& operator*() const { return *pFirst; }

        void operator++()
        {
            ++pFirst;
            if (pFirst >= reinterpret_cast<T*>(pProxy->Buffer) + N)
            {
                pProxy = pProxy->pNext;
                if (pProxy)
                    pFirst = reinterpret_cast<T*>(pProxy->Buffer);
            }
        }

        explicit Iterator(T* apFirst) : pFirst(apFirst), pProxy(nullptr) {}

        T* pFirst;
        Page* pProxy;
    };

    BSTObjectArena()
        : pHead(nullptr), ppNext(&pHead), pTail(nullptr), pFree(nullptr), pEnd(nullptr), pBegin(nullptr), uiSize(0) {}

    ~BSTObjectArena() throw();   // 0x1424a9ac0

    Iterator begin()
    {
        return pBegin == pEnd ? end() : Iterator(pHead, pBegin);
    }

    // One slot past the last element; when the tail page is already full, the first slot of the next page.
    Iterator end()
    {
        T* pSlot = pEnd;
        if (pTail && pSlot >= reinterpret_cast<T*>(pTail->Buffer) + N)
        {
            Page* pNextPage = pTail->pNext;
            if (pNextPage)
                pSlot = reinterpret_cast<T*>(pNextPage->Buffer);
        }

        return Iterator(pSlot);
    }

    // Returns the next raw slot, opening a page when the tail page is full.
    void* Reserve()
    {
        if (!pTail || pEnd == reinterpret_cast<T*>(pTail->Buffer) + N)
        {
            void* pMemory = pFree;
            if (pFree)
                pFree = pFree->pNext;
            else
                pMemory = Allocate(sizeof(Page));

            Page* pPage = new (pMemory) Page;
            if (pPage)
            {
                *ppNext = pPage;
                ppNext = &pPage->pNext;
                pTail = pPage;
            }
            else
            {
                pTail = nullptr;
            }

            if (!pBegin)
                pBegin = reinterpret_cast<T*>(pTail->Buffer);
            pEnd = reinterpret_cast<T*>(pTail->Buffer);
        }

        ++uiSize;
        return pEnd++;
    }

    template <class A>
    unsigned int Add(const A& aArg)
    {
        new (Reserve()) T(aArg);
        return uiSize;
    }

    Page* pHead;      // 0x08
    Page** ppNext;    // 0x10
    Page* pTail;      // 0x18
    Page* pFree;      // 0x20
    T* pEnd;          // 0x28
    T* pBegin;        // 0x30
    unsigned int uiSize;   // 0x38

};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* apLock);   // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* apLock);   // BSReadWriteLock::UnlockWrite


// src: PC_PDB_2019 callee name
namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiResult, unsigned __int64 aulData, unsigned int auiSeed);   // 0x141b10830
}

// One scatter-table node: the key, its task data and the next node of the bucket chain.  src: reasoned
class PathTaskDataEntry
{
public:
    BSPathingRequest* pKey;                                                     // 0x00
    BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount> spTaskData;   // 0x08
    PathTaskDataEntry* pNext;                                                   // 0x10
};

// Request -> task data, keyed by the request's address.  src: reasoned
class PathTaskDataMap
{
public:
    unsigned char pad_0000[0x0C];   // 0x00  not modelled here
    unsigned int uiSize;            // 0x0C  bucket count
    unsigned int uiFree;            // 0x10  slots in use
    unsigned int uiLastFree;        // 0x14
    PathTaskDataEntry* pTerminator; // 0x18  chain end marker
    unsigned char pad_0020[8];      // 0x20
    PathTaskDataEntry* pTable;      // 0x28
};

// src: reasoned
class PathManagerServer
{
public:
    unsigned char pad_0000[0x78];
};

// src: PC_PDB_2019 layout
class __declspec(align(128)) PathManagerImpl
{
public:
    void ProcessTaskletMessages();

    PathManagerServer Server;                                                            // 0x0000
    BSSpinLock TaskletsCompleteQueueLock;                                                // 0x0078
    BSTArray<PathManagerMessage, BSTArrayHeapAllocator> TaskletsCompleteQueue;            // 0x0080
    unsigned int eState;                                                                 // 0x0098
    unsigned int iPauseRetryCount;                                                       // 0x009C
    BSSpinLock TaskCountLock;                                                            // 0x00A0
    unsigned int iCurrentTaskCount;                                                      // 0x00A8
    bool bCancelPaths;                                                                   // 0x00AC
    unsigned char pad_00ad[3];                                                           // 0x00AD
    BSSpinLock UpdateSpinLock;                                                           // 0x00B0
    unsigned int uiRequestPauseCount;                                                    // 0x00B8
    unsigned char pad_00bc[0x44];                                                        // 0x00BC
    unsigned char PathsToDraw[0x2D00];                                                   // 0x0100
    unsigned char PathsToRemove[0x2D00];                                                 // 0x2E00
    BSReadWriteLock RequestDataMapLock;                                                   // 0x5B00
    PathTaskDataMap RequestToTaskletDataMap;                                              // 0x5B08
};

// Drains the queue the pathing threads fill and drops the map entries of the finished jobs.
// src: PC_PDB_2019 0x1424a8280
void PathManagerImpl::ProcessTaskletMessages()
{
    BSTObjectArena<BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> removesA;

    {
        BSAutoLock<BSSpinLock> queueLock(this->TaskletsCompleteQueueLock);

        for (unsigned int i = 0; i < this->TaskletsCompleteQueue.size; ++i)
        {
            PathManagerMessage* pMessage = &((PathManagerMessage*)this->TaskletsCompleteQueue.data)[i];
            if (pMessage->msgType <= PMT_ERROR && pMessage->spTaskData.pPtr)
                removesA.Add(pMessage->spTaskData);
        }

        if (this->TaskletsCompleteQueue.data)
        {
            PathManagerMessage* pMessages = (PathManagerMessage*)this->TaskletsCompleteQueue.data;
            unsigned int uiCount = this->TaskletsCompleteQueue.size;
            for (unsigned int i = 0; i < uiCount; ++i)
                BSTSmartPointerIntrusiveRefCount<PathingTaskData>::Release(pMessages[i].spTaskData.pPtr);

            this->TaskletsCompleteQueue.size = 0;
        }
    }

    if (removesA.uiSize)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> mapLock(this->RequestDataMapLock);

        typedef BSTObjectArena<BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> RemoveArena;
        RemoveArena::Iterator itEnd = removesA.end();
        for (RemoveArena::Iterator it = removesA.begin(); it != itEnd; ++it)
        {
            PathingTaskData* pTaskData = (*it).pPtr;
            BSPathingRequest* pRequest = pTaskData->spRequest.pPtr;
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, (unsigned __int64)pRequest, 0);

            // Drop the finished request's task data: walk its bucket chain and unlink the node, or pull the
            // next node of the chain into the hole.
            PathTaskDataEntry* pTable = this->RequestToTaskletDataMap.pTable;
            if (pTable)
            {
                PathTaskDataEntry* pEntry = &pTable[uiHash & (this->RequestToTaskletDataMap.uiSize - 1)];
                if (pEntry->pNext)
                {
                    PathTaskDataEntry* pPrev = nullptr;
                    do
                    {
                        if (pEntry->pKey == pRequest)
                        {
                            PathTaskDataEntry* pNext = pEntry->pNext;
                            if (pNext == this->RequestToTaskletDataMap.pTerminator)
                            {
                                if (pPrev)
                                    pPrev->pNext = this->RequestToTaskletDataMap.pTerminator;
                                PathingTaskData* pOldData = pEntry->spTaskData.pPtr;
                                pEntry->pNext = nullptr;
                                BSTSmartPointerIntrusiveRefCount<PathingTaskData>::Release(pOldData);
                            }
                            else
                            {
                                PathingTaskData* pOldData = pEntry->spTaskData.pPtr;
                                pEntry->pNext = nullptr;
                                BSTSmartPointerIntrusiveRefCount<PathingTaskData>::Release(pOldData);
                                memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pEntry));
                                pNext->pNext = nullptr;
                            }

                            ++this->RequestToTaskletDataMap.uiFree;
                            break;
                        }

                        pPrev = pEntry;
                        pEntry = pEntry->pNext;
                    } while (pEntry != this->RequestToTaskletDataMap.pTerminator);
                }
            }
        }
    }
}
}   // namespace ns_PathManagerImpl_ProcessTaskletMessages

// @f4 0x1424a9ac0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_PathingTaskData {
// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)
// Its base: holds the scrap heap.  src: PC_PDB_2019 (class name)
class ScrapHeap;
struct BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase  // src: PC_PDB_2019 0x141b13890
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* heap;  // src: reasoned (8 bytes before the arena's fields)
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAlloc::Deallocate  // src: PC_PDB_2019 0x141b138c0
    void Deallocate(void* block) const;
};

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// A reference count kept inside the object.  src: PC_PDB_2019 (class name)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// The release policy of BSTSmartPointer for objects with their own reference count.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->~T();
            T::operator delete(object);
        }
    }
};

// A pointer that holds a reference to its object.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (object) {
            RefManager::Release(object);
        }
    }
    T* object;
};

// The data of one pathing task.  src: PC_PDB_2019 (class name)
class PathingTaskData : public BSIntrusiveRefCounted {
public:
    // PathingTaskData::~PathingTaskData  // src: PC_PDB_2019 0x1424a53b0
    ~PathingTaskData();
    void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    ~BSTObjectArena();

    // Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
    void ClearFront(bool freePages)
    {
        front->~T();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<T*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }

    // Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
    void Clear(bool freePages)
    {
        while (size) {
            ClearFront(freePages);
        }
        while (head) {
            Page* next = head->next;
            if (head == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(head);
            } else {
                head->next = this->freePages;
                this->freePages = head;
            }
            head = next;
        }
        last = 0;
        back = 0;
        front = 0;
        tail = &head;
        if (freePages) {
            while (this->freePages) {
                Page* next = this->freePages->next;
                this->Deallocate(this->freePages);
                this->freePages = next;
            }
        }
    }

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Frees every item and page.  src: PC_PDB_2019 0x1424a9ac0
template <>
BSTObjectArena<BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace ns_BSTObjectArena_dtor_PathingTaskData

// @f4 0x1424aa0b0  bspathfinding/BSPathManager.cpp:1406
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ClearDataMapFunctor_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS

extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};


struct BSTSmartPointerIntrusiveRefCount
{
    template<class T>
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
};

template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (other.pPtr)
            _InterlockedIncrement(&other.pPtr->uiRefCount);
    }

    ~BSTSmartPointer()
    {
        RefManager::Release(pPtr);
    }

    T* operator->() const { return pPtr; }
    T* pPtr;
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();

    static void operator delete(void* memory) { MemoryManager::GetSingleton().Deallocate(memory, false); }
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};

class BSActorPathingMessage
{
public:
    BSActorPathingMessage(unsigned int messageType, const BSTSmartPointer<BSPathingRequest>& pathRequest,
                          const BSTSmartPointer<BSPathingSolution>& pathSolution)
        : type(messageType), request(pathRequest), solution(pathSolution) {}

    // Field names are inferred from their use.
    unsigned int type;
    BSTSmartPointer<BSPathingRequest> request;
    BSTSmartPointer<BSPathingSolution> solution;
};

template<unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union {
        void* heapBuffer;
        char localBuffer[N];  // Inline element storage.
    };
    void* GetData() { return (capacity & 0x80000000u) ? localBuffer : heapBuffer; }
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& item)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        uint32_t index = AddUninitialized(allocator, this->capacity & 0x7fffffffu, sizeof(T));
        if (index != uint32_t(-1))
            new (static_cast<T*>(this->GetData()) + index) T(item);
        return index;
    }
};

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    bool Push(const BSActorPathingMessage& message)
    {
        BSAutoLock<BSSpinLock> lock(queueLock);
        messages.Add(message);
        return true;
    }

    BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<sizeof(BSActorPathingMessage)> > messages;
    BSSpinLock queueLock;
};

class PathingTaskData : public BSIntrusiveRefCounted
{
public:
    // Member names are guessed from their use and the destructor.
    BSTSmartPointer<BSPathingRequest> request;
    BSTSmartPointer<BSPathingSolution> solution;
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    BSTArray<void*> rayCastRequests;  // guessed name
    BSTArray<void*> rayCastResults;   // guessed name
    BSTSmartPointer<BSActorPathingMessageQueue> queue;
};

namespace BSContainer
{
    enum ForEachResult { kContinue = 1 };
}

namespace
{
    class ClearDataMapFunctor
    {
    public:
        BSContainer::ForEachResult operator()(BSPathingRequest*, const BSTSmartPointer<PathingTaskData>& aspTaskData);
    };

    // src: PC_PDB_2019 0x1424aa0b0
    BSContainer::ForEachResult ClearDataMapFunctor::operator()(BSPathingRequest*, const BSTSmartPointer<PathingTaskData>& aspTaskData)
    {
        BSActorPathingMessage message(1, aspTaskData->request, aspTaskData->solution);
        aspTaskData->queue->Push(message);
        return BSContainer::kContinue;
    }
}
}   // namespace ns_ClearDataMapFunctor_operator_call
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424ac150  bspathfinding/BSPathManager.cpp:403
namespace ns_PathManagerServer_ThreadProc {
typedef void *HANDLE;
extern "C" __declspec(dllimport) unsigned long __stdcall
WaitForSingleObjectEx(HANDLE, unsigned long, int);
extern "C" __declspec(dllimport) unsigned long __stdcall
WaitForSingleObject(HANDLE, unsigned long);
extern "C" __declspec(dllimport) int __stdcall SetEvent(HANDLE);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
class PathingTaskData;
extern void PathingTaskData_dtor(PathingTaskData *);
extern void PathingTaskData_Process(PathingTaskData *);
class PathingTaskData {
public:
  long references;
  char pathState[0x1c];
  PathingTaskData *pNext;
  char requestState[0x43];
  bool bYielding;
  void release() {
    if (!_InterlockedDecrement(&references)) {
      PathingTaskData_dtor(this);
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
      MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
  }
};
class TaskPointer {
public:
  PathingTaskData *ptr;
  TaskPointer() : ptr(0) {}
  ~TaskPointer() {
    if (ptr)
      ptr->release();
  }
  void assign(PathingTaskData *next) {
    if (next != ptr) {
      PathingTaskData *old = ptr;
      if (next)
        _InterlockedIncrement(&next->references);
      ptr = next;
      if (old)
        old->release();
    }
  }
};
struct SafeSleep {
  unsigned count;
  SafeSleep() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else
      Sleep(1);
  }
};
struct QueueLock {
  volatile long value;
  void acquire() {
    SafeSleep backoff;
    while (_InterlockedCompareExchange(&value, 1, 0)) {
      backoff.wait();
    }
    _mm_mfence();
  }
  void release() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};
template <class Mutex> struct AutoLock {
  Mutex *held;
  AutoLock(Mutex &m) : held(&m) { held->acquire(); }
  ~AutoLock() {
    if (held)
      held->release();
  }
};
namespace {
class PathManagerServer {
  char threadState[0x48];
  PathingTaskData *head;
  PathingTaskData **tail;
  HANDLE workReady, idle;
  QueueLock queueLock;
  bool paused;
  bool stopping;
  bool pop(TaskPointer &current) {
    PathingTaskData *item = head;
    bool found = item != 0;
    current.assign(item);
    if (found) {
      _InterlockedDecrement(&item->references);
      if (item->pNext)
        head = item->pNext;
      else {
        head = 0;
        tail = &head;
      }
    }
    return found;
  }

public:
  virtual unsigned ThreadProc();
};

// src: PC_PDB_2019 0x1424ac150
unsigned PathManagerServer::ThreadProc() {
  while (!stopping) {
    WaitForSingleObjectEx(workReady, ~0ul, 0);
    TaskPointer current;
    bool found;
    {
      AutoLock<QueueLock> guard(queueLock);
      found = pop(current);
    }
    while (!stopping && found) {
      PathingTaskData_Process(current.ptr);
      if (current.ptr->bYielding) {
        AutoLock<QueueLock> guard(queueLock);
        _InterlockedIncrement(&current.ptr->references);
        current.ptr->pNext = 0;
        current.ptr->bYielding = false;
        *tail = current.ptr;
        tail = &current.ptr->pNext;
      }
      {
        AutoLock<QueueLock> guard(queueLock);
        found = pop(current);
      }
      if (found == true)
        Sleep(1);
    }
    if (!paused) {
      if (WaitForSingleObject(workReady, 0) == 0)
        SetEvent(workReady);
      else
        SetEvent(idle);
    }
  }
  SetEvent(idle);
  return 0;
}
} // namespace
}   // namespace ns_PathManagerServer_ThreadProc

// @f4 0x1424ac560  bspathfinding/BSPathManager.cpp:386
namespace ns_PathManagerServer_WaitForCompletion {
// The spin-then-sleep wait of the engine's spin locks (as in the verified 0x1427af460, which locks this lock type).
// Q14: the counter in this object, not a plain local in Lock(): with a plain local the spin counter, the lock pointer
// and the task pointer rotate through rbx/rsi/rdi.
struct SpinWait {
    uint32_t uiSleepCount;

    SpinWait() : uiSleepCount(0) {}

    void Wait() {
        if (uiSleepCount < 10000) {
            ++uiSleepCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

// src: PC_PDB_2019 (BSNonReentrantSpinLock, 4 bytes; Lock/Unlock as in the verified 0x1427af460)
struct BSNonReentrantSpinLock {
    void Lock() {
        SpinWait spinWait;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            spinWait.Wait();
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    long uiLock;   // 0x00
};


// src: PC_PDB_2019 (BSTSmartPointer over an intrusive count)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
            delete pPtr;
    }
    BSTSmartPointer& operator=(T* apObject)
    {
        // Q14: the new pointer is compared first (cmp new, old), as in the verified 0x140f41740's operator=
        if (apObject != pPtr) {
            T* pOld = pPtr;
            if (apObject)
                _InterlockedIncrement(&apObject->uiRefCount);
            pPtr = apObject;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (PathingTaskData : BSIntrusiveRefCounted; the queue link at +0x20)
class PathingTaskData : public BSIntrusiveRefCounted {
public:
    ~PathingTaskData();
    void Process();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned char unk04[0x1c];
    PathingTaskData* pNext;   // 0x20
};

// src: PC_PDB_2019 (BSEventFlag: an event handle)
class BSEventFlag {
public:
    void Wait() { WaitForSingleObjectEx(hEvent, INFINITE, FALSE); }

    HANDLE hEvent;
};

namespace {
// src: PC_PDB_2019 (`anonymous namespace'::PathManagerServer : BSThread)
class PathManagerServer {
public:
    void WaitForCompletion(bool abPoll);

    unsigned char unk00[0x50];              // BSThread
    PathingTaskData* pHead;                 // 0x50
    PathingTaskData** ppTail;               // 0x58
    BSEventFlag HaveWork;                   // 0x60
    BSEventFlag WorkComplete;               // 0x68
    BSNonReentrantSpinLock QueueProtect;    // 0x70
};

// src: PC_PDB_2019 0x1424ac560
void PathManagerServer::WaitForCompletion(bool abPoll)
{
    if (abPoll) {
        BSTSmartPointer<PathingTaskData> spTask;
        for (;;) {
            bool bFound;
            {
                BSAutoLock<BSNonReentrantSpinLock> kLock(QueueProtect);
                PathingTaskData* pTask = pHead;
                bFound = pTask != 0;
                spTask = pTask;
                if (bFound) {
                    _InterlockedDecrement(&pTask->uiRefCount);   // the queue's reference
                    if (pTask->pNext) {
                        pHead = pTask->pNext;
                    } else {
                        pHead = 0;
                        ppTail = &pHead;
                    }
                }
            }
            if (!bFound)
                break;
            spTask->Process();
        }
    } else {
        WorkComplete.Wait();
    }
}
}
}   // namespace ns_PathManagerServer_WaitForCompletion

// @f4 0x142b38d80  bspathfinding/BSPathManager.cpp:40
namespace ns_init_bBackgroundPathing {
// src: PC_PDB_2019 0x142b38d80: bBackgroundPathing. One definition, two functions: its dynamic initializer 0x142b38d80 and its atexit
// destructor 0x142c020a0.
SettingT<INISettingCollection> bBackgroundPathing("bBackgroundPathing:Pathfinding", true);
}   // namespace ns_init_bBackgroundPathing

// @f4 0x142b38de0  bspathfinding/BSPathManager.cpp:41
// src: PC_PDB_2019 0x142b38de0: bDisableUnloadedPathsSC. One definition, two functions: its dynamic initializer 0x142b38de0 and its atexit
// destructor 0x142c020e0.
SettingT<INISettingCollection> bDisableUnloadedPathsSC("bDisableUnloadedPaths:Pathfinding", false);

// @f4 0x142b38f10  bspathfinding/BSPathManager.cpp:42
namespace ns_init_iMaxQueuedPathingRequests {
// src: PC_PDB_2019 0x142b38f10: iMaxQueuedPathingRequests. One definition, two functions: its dynamic initializer 0x142b38f10 and its atexit
// destructor 0x142c02160.
SettingT<INISettingCollection> iMaxQueuedPathingRequests("iMaxQueuedPathingRequests:Pathfinding", 50);
}   // namespace ns_init_iMaxQueuedPathingRequests

// @f4 0x142c020a0
// src: PC_PDB_2019 0x142b38d80: bBackgroundPathing. One definition, two functions: its dynamic initializer 0x142b38d80 and its atexit
// destructor 0x142c020a0.
SettingT<INISettingCollection> bBackgroundPathing("bBackgroundPathing:Pathfinding", true);

// @f4 0x142c020e0
namespace ns_atexit_bDisableUnloadedPathsSC {
// src: PC_PDB_2019 0x142b38de0: bDisableUnloadedPathsSC. One definition, two functions: its dynamic initializer 0x142b38de0 and its atexit
// destructor 0x142c020e0.
SettingT<INISettingCollection> bDisableUnloadedPathsSC("bDisableUnloadedPaths:Pathfinding", false);
}   // namespace ns_atexit_bDisableUnloadedPathsSC

// @f4 0x142c02120
// src: PC_PDB_2019 0x142b38e60: fPathManagerDebugInfoWindowSC. One definition, two functions: its dynamic initializer 0x142b38e60 and its atexit
// destructor 0x142c02120.
SettingT<INISettingCollection> fPathManagerDebugInfoWindowSC("fPathManagerDebugInfoWindow:Pathfinding", 1.0f);

// @f4 0x142c02160
namespace ns_atexit_iMaxQueuedPathingRequests {
// src: PC_PDB_2019 0x142b38f10: iMaxQueuedPathingRequests. One definition, two functions: its dynamic initializer 0x142b38f10 and its atexit
// destructor 0x142c02160.
SettingT<INISettingCollection> iMaxQueuedPathingRequests("iMaxQueuedPathingRequests:Pathfinding", 50);
}   // namespace ns_atexit_iMaxQueuedPathingRequests
