// Functions of bshavok/BSHavok in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSIntrusiveRefCounted.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTEventSource.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "BSTEventSink.h"
#include "types/BSThread.h"
#include "types/hkMemorySystem.h"

// @f4 0x141dbada0  bshavok/bshavok.cpp:127
namespace ns_BSHavok_SetHavokStackSize {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern __declspec(thread) int etMemContextS;
extern BSFixedString HavokStackThreadNameSC;
extern uint32_t HavokThreadMemorySink_HavokThreadMemoryMap_uiSize;
extern void* HavokThreadMemorySink_HavokThreadMemoryMap_pTerminator;
extern void* HavokThreadMemorySink_HavokThreadMemoryMap_pTable;
extern unsigned char HavokThreadMemorySink_HavokThreadMemoryMap_at_8[];

void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);
void* BSTSmartPointer_operator_assign_BSHavok(void*, void*);
void bhkThreadMemoryRouter_dtor(void*);
void* bhkThreadMemoryRouter_ctor(void*, const BSFixedString&, uint32_t, bool, uint32_t);
void BSTScatterTableBase_Rehash_BSThread(void*);

class BSThread;

struct ThreadContextScope
{
    ThreadContextScope(int context) : saved(etMemContextS) { etMemContextS = context; }
    ~ThreadContextScope() { etMemContextS = saved; }
    int saved;
};

struct ThreadMapLock
{
    void Lock()
    {
        struct { uint32_t v; } count = { 0 };
        while (_InterlockedCompareExchange((long*)&uiLock, 1, 0) != 0) {
            if (count.v < 0x2710) {
                ++count.v;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange((long*)&uiLock, 0);
    }
    volatile long uiLock;
};

extern ThreadMapLock HavokThreadMemorySink_MapLock;

class ThreadMemoryRouterPtr
{
public:
    ThreadMemoryRouterPtr() : pPtr(0) {}
    ~ThreadMemoryRouterPtr()
    {
        if (pPtr) {
            long count = _InterlockedDecrement((long*)pPtr);
            if (count == 0) {
                void* router = pPtr;
                bhkThreadMemoryRouter_dtor(router);
                MemoryManager::Instance().Deallocate(router, false);
            }
        }
    }
    void* pPtr;
};

struct ThreadMemoryRouterValue
{
    ThreadMemoryRouterPtr First;
    uint32_t Second;
};

struct ScatterEntry
{
    const BSThread* key;
    ThreadMemoryRouterValue value;
    ScatterEntry* next;
};


bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok(void*, void*, uint32_t, const BSThread* const*, ThreadMemoryRouterValue*, NoOpPreviousValueFunctor*);

static inline bool FindThreadValue(const BSThread* apThread, uint32_t crc, ThreadMemoryRouterPtr& outValue)
{
    ScatterEntry* foundEntry = 0;
    if (HavokThreadMemorySink_HavokThreadMemoryMap_pTable != 0) {
        ScatterEntry* bucket = (ScatterEntry*)((uint8_t*)HavokThreadMemorySink_HavokThreadMemoryMap_pTable + (((uint64_t)(HavokThreadMemorySink_HavokThreadMemoryMap_uiSize - 1) & crc) << 5));
        if (bucket != 0 && bucket->next != 0) {
            ScatterEntry* sentinel = (ScatterEntry*)HavokThreadMemorySink_HavokThreadMemoryMap_pTerminator;
            do {
                if (bucket->key == apThread) {
                    foundEntry = bucket;
                    break;
                }
                bucket = bucket->next;
                if (bucket == 0)
                    break;
            } while (bucket != sentinel);
        }
    }
    bool found = foundEntry != 0;
    if (found) {
        if ((void*)&foundEntry->value.First != (void*)&outValue)
            BSTSmartPointer_operator_assign_BSHavok(&outValue, &foundEntry->value.First);
    }
    return found;
}

void BSHavok_SetHavokStackSize(const BSThread* apThread, uint32_t auiSize, uint32_t auiHavokWorkerThreadNumber)
{
    ThreadContextScope context(0x32);
    {
        ThreadMemoryRouterValue entry;
        HavokThreadMemorySink_MapLock.Lock();
        uint32_t crcs[2];
        const BSThread* thread = apThread;
        BSCRC32_GenerateCRC_uint64(&crcs[0], (uint64_t)thread, 0);
        if (!FindThreadValue(thread, crcs[0], entry.First)) {
            void* router = MemoryManager::Instance().Allocate(0x260, 0, false);
            if (router != 0) {
                router = bhkThreadMemoryRouter_ctor(router, HavokStackThreadNameSC, auiSize, true, hkMemorySystem::FLAG_ALL);
                if (router != 0) {
                    _InterlockedIncrement((long*)router);
                    thread = apThread;
                    entry.First.pPtr = router;
                }
            }
            entry.Second = auiHavokWorkerThreadNumber;
            BSCRC32_GenerateCRC_uint64(&crcs[1], (uint64_t)thread, 0);
            uint32_t hash = crcs[1];
            NoOpPreviousValueFunctor functor;
            while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok(HavokThreadMemorySink_HavokThreadMemoryMap_at_8, HavokThreadMemorySink_HavokThreadMemoryMap_pTable, hash, &apThread, &entry, &functor)) {
                BSTScatterTableBase_Rehash_BSThread(HavokThreadMemorySink_HavokThreadMemoryMap_at_8);
            }
        }
        HavokThreadMemorySink_MapLock.Unlock();
    }
}
}   // namespace ns_BSHavok_SetHavokStackSize

// @f4 0x141dbb7c0  bshavok/bshavok.cpp:85
namespace ns_HavokThreadMemorySink_ctor {
// src: PDB 1.10.155 (function name; class, base, member, method and enumerator names, layouts)

// Private stand-ins until include/ has the types.

enum MEM_CONTEXT
{
    MC_HAVOK_SYSTEM = 0x32
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

namespace BSThreadEvent
{
struct ThreadEvent
{
};
}

class BSEventNotifyControl;


// BSThreadEvent::RegisterSink (src: PDB 1.10.155), which the shared map does not name, called through its placeholder
void BSThreadEvent_RegisterSink(BSTEventSink<BSThreadEvent::ThreadEvent>* apSink);

namespace
{
class HavokThreadMemorySink;
}

// the singleton's static instance pointer, BSTSingletonSDM's static the shared map does not name, read through its
// placeholder (the only instance of the template here)
extern HavokThreadMemorySink* BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink;

// src: PDB 1.10.155 (the singleton base: its constructor sets the static instance pointer through InitSDM)
template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { InitSDM(); }

    void InitSDM() { BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink = static_cast<T*>(this); }
};

namespace
{
// src: PDB 1.10.155 (bases, the constructor, ProcessEvent)
class HavokThreadMemorySink : public BSTEventSink<BSThreadEvent::ThreadEvent>, public BSTSingletonSDM<HavokThreadMemorySink>
{
public:
    HavokThreadMemorySink();

    virtual int ProcessEvent(const BSThreadEvent::ThreadEvent& arEvent, void* apSource);
};

HavokThreadMemorySink::HavokThreadMemorySink()
{
    AutoMemContext memContext(MC_HAVOK_SYSTEM, false, __FILE__, __LINE__);
    BSThreadEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink);
}
}
}   // namespace ns_HavokThreadMemorySink_ctor

// @f4 0x141dbc260  bshavok/bshavok.cpp:38
namespace ns_HavokThreadMemorySink_ProcessEvent {

class hkMemorySystem {
public:
  enum FlagBits { kAll = 3 };
};
class bhkThreadMemoryRouter : public BSIntrusiveRefCounted {
public:
  char alignThreadMemory[4];
  char ThreadMemory[440];
  hkMemoryRouter Router;
  hkMemorySystem::FlagBits eMemFlags;
  BSFixedString Name;
  unsigned uiStackSize;
  int iThreadID;
  bool bInit;
  bhkThreadMemoryRouter(const BSFixedString &, unsigned, bool, hkMemorySystem::FlagBits);
  ~bhkThreadMemoryRouter();
  void Init();
  __forceinline void destroy() {
    this->~bhkThreadMemoryRouter();
    bhkThreadMemoryRouter::operator delete(this);
  }
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
extern const BSFixedString HavokStackThreadNameSC;
extern __declspec(thread) unsigned etMemContextS;
extern unsigned hkThreadNumber;

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long, void *);

// BSTSmartPointer<bhkThreadMemoryRouter, BSTSmartPointerIntrusiveRefCount>: the game's assignment
// is out of line (BSTSmartPointer_operator_assign_BSHavok), the release is inline.
struct RouterPtr {
  bhkThreadMemoryRouter *p;
  RouterPtr() : p(0) {}
  void adopt(bhkThreadMemoryRouter *r) {
    if (r) {
      _InterlockedIncrement(reinterpret_cast<long *>(&r->uiRefCount));
      p = r;
    }
  }
};
// The assignment receives the addresses of the two pointer fields.
extern const RouterPtr &BSTSmartPointer_operator_assign_BSHavok(RouterPtr *, const RouterPtr *);
// BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter>, unsigned>
struct RouterEntry {
  RouterPtr router;
  unsigned worker;
  RouterEntry() : worker(0) {}
  RouterEntry &operator=(const RouterEntry &rhs) {
    if (&rhs != this) {
      BSTSmartPointer_operator_assign_BSHavok(&router, &rhs.router);
      worker = rhs.worker;
    }
    return *this;
  }
};
struct Bucket {
  const BSThread *key;
  RouterEntry value;
  Bucket *next;
};
struct RouterTableStorage {
  unsigned state;
  unsigned maskCapacity;
  unsigned freeCount;
  unsigned lastFree;
  Bucket *sentinel;
  Bucket inlineBuckets[128];
  Bucket *table;
};
extern RouterTableStorage HavokThreadMemorySink_HavokThreadMemoryMap_at_8;
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
struct PreviousValue {};
// The table calls receive the storage and its current bucket array separately.
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok(RouterTableStorage *, Bucket *, unsigned, const BSThread *const &,
                          const RouterEntry &, PreviousValue &);
extern void BSTScatterTableBase_Rehash_BSThread(void *);
// BSTScatterTableKernel<...>::AlwaysMatchExtractValueFunctor: hands the removed value to the
// caller's pointer.
struct RemovedValue {
  bhkThreadMemoryRouter *router;
  unsigned worker;
  RemovedValue() : router(0) {}
};
struct AlwaysMatchExtractValueFunctor {
  RemovedValue *out;
};
extern bool BSTScatterTableKernel_ConditionalRemoveAt_BSThread(RouterTableStorage *, Bucket *, unsigned, const BSThread *const &,
                          AlwaysMatchExtractValueFunctor &);
// `anonymous namespace'::UpdateDebugColor and bhkVisualDebugger::AddThread
extern void bhkVisualDebugger_RemoveThread();
namespace bhkVisualDebugger {
void AddThread();
}
struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

static inline void acquire(BSNonReentrantSpinLock &lock) {
  SpinWait spin;
  while (_InterlockedCompareExchange(reinterpret_cast<long *>(&lock.uiLock), 1, 0) != 0) {
    spin.wait();
  }
  _mm_mfence();
}
static inline void release(BSNonReentrantSpinLock &lock) {
  _mm_mfence();
  _InterlockedExchange(reinterpret_cast<long *>(&lock.uiLock), 0);
}

extern BSNonReentrantSpinLock HavokThreadMemorySink_MapLock;
struct BSThreadHash {
  static unsigned compute(const BSThread *const &key) {
    unsigned result;
    BSCRC32::GenerateCRC(result, reinterpret_cast<size_t>(key), 0);
    return result;
  }
};
struct RouterMap {
  static void remove(const BSThread *const &key, RemovedValue &removed) {
    const unsigned keyHash = BSThreadHash::compute(key);
    AlwaysMatchExtractValueFunctor extract;
    extract.out = &removed;
    BSTScatterTableKernel_ConditionalRemoveAt_BSThread(&HavokThreadMemorySink_HavokThreadMemoryMap_at_8, HavokThreadMemorySink_HavokThreadMemoryMap_at_8.table, keyHash, key, extract);
  }
};
struct ScopedContext {
  unsigned previous;
  ScopedContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
  ~ScopedContext() { etMemContextS = previous; }
};

namespace BSThreadEvent {
struct ThreadEvent {
  const BSThread *pThread;
  unsigned eType; // 0: a thread started, 1: a thread ended
};
} // namespace BSThreadEvent
enum BSEventNotifyControl { BSEventNotifyControl_Continue = 0 };
class HavokThreadMemorySink : public BSTEventSink<BSThreadEvent::ThreadEvent> {
public:
  virtual BSEventNotifyControl ProcessEvent(const BSThreadEvent::ThreadEvent &aEvent,
                                            BSTEventSource<BSThreadEvent::ThreadEvent> *);
};

// src: PC_PDB_2019 0x141dbc260
BSEventNotifyControl
HavokThreadMemorySink::ProcessEvent(const BSThreadEvent::ThreadEvent &aEvent,
                                    BSTEventSource<BSThreadEvent::ThreadEvent> *) {
  ScopedContext scope(50);
  switch (aEvent.eType) {
  case 1: {
    bhkVisualDebugger_RemoveThread();
    RemovedValue removed;
    acquire(HavokThreadMemorySink_MapLock);
    RouterMap::remove(aEvent.pThread, removed);
    release(HavokThreadMemorySink_MapLock);
    bhkThreadMemoryRouter *released = removed.router;
    if (released && _InterlockedDecrement(reinterpret_cast<long *>(&released->uiRefCount)) == 0)
      released->destroy();
    break;
  }
  case 0: {
    _mm_setcsr(_mm_getcsr() | 0x8000);
    RouterEntry entry;
    acquire(HavokThreadMemorySink_MapLock);
    unsigned hash = BSThreadHash::compute(aEvent.pThread);
    Bucket *found = 0;
    if (HavokThreadMemorySink_HavokThreadMemoryMap_at_8.table) {
      Bucket *b = HavokThreadMemorySink_HavokThreadMemoryMap_at_8.table + (hash & (HavokThreadMemorySink_HavokThreadMemoryMap_at_8.maskCapacity - 1));
      if (b && b->next)
        do {
          if (b->key == aEvent.pThread) {
            found = b;
            break;
          }
          b = b->next;
        } while (b && b != HavokThreadMemorySink_HavokThreadMemoryMap_at_8.sentinel);
    }
    const bool hasValue = found != 0;
    if (hasValue)
      entry = found->value;
    if (!hasValue) {
      bhkThreadMemoryRouter *router =
          new bhkThreadMemoryRouter(HavokStackThreadNameSC, 0x5000, true, hkMemorySystem::kAll);
      entry.router.adopt(router);
      const unsigned keyHash = BSThreadHash::compute(aEvent.pThread);
      PreviousValue previousValue;
      while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok(&HavokThreadMemorySink_HavokThreadMemoryMap_at_8, HavokThreadMemorySink_HavokThreadMemoryMap_at_8.table, keyHash, aEvent.pThread, entry,
                            previousValue))
        BSTScatterTableBase_Rehash_BSThread(&HavokThreadMemorySink_HavokThreadMemoryMap_at_8);
    }
    release(HavokThreadMemorySink_MapLock);
    bhkThreadMemoryRouter *router = entry.router.p;
    router->Init();
    if (entry.worker)
      TlsSetValue(hkThreadNumber,
                  reinterpret_cast<void *>(static_cast<__int64>(static_cast<int>(entry.worker))));
    bhkVisualDebugger::AddThread();
    // The decrement uses the pointer saved before Init. Destruction reads the entry again.
    if (router && _InterlockedDecrement(reinterpret_cast<long *>(&router->uiRefCount)) == 0)
      entry.router.p->destroy();
    break;
  }
  }
  return BSEventNotifyControl_Continue;
}
}   // namespace ns_HavokThreadMemorySink_ProcessEvent
