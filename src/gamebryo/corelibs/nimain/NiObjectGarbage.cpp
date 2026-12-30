// Functions of gamebryo/corelibs/nimain/NiObjectGarbage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <string.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <stddef.h>
#include <float.h>
#include <new>
#include "BSTArray.h"
#include "Setting.h"
#include "NiObject.h"

// @f4 0x141ba5830  gamebryo/corelibs/nimain/NiObjectGarbage.cpp:56
namespace ns_NiObjectGarbage_Add {
extern "C" {
extern uint8_t NiObjectGarbage_bClearing;
extern uint32_t NiObjectGarbage_CritSec;
extern uint32_t NiObjectGarbage_CritSec_uiLockCount;
extern uint8_t NiObjectGarbage_ObjectGarbageA;
extern uint32_t (*imp_GetCurrentThreadId)();
extern void (*imp_Sleep)(uint32_t);
}

void* BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Reserve(void* allocator);


struct SourceHolder {
    NiRefObject* object;
};

struct Slot {
    NiRefObject* object;
};

bool NiObjectGarbage_Add(SourceHolder* apObject)
{
    bool added = false;
    uint32_t threadId = imp_GetCurrentThreadId();

    if (NiObjectGarbage_CritSec == threadId) {
        _InterlockedIncrement((long*)&NiObjectGarbage_CritSec_uiLockCount);
    } else {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange((long*)&NiObjectGarbage_CritSec_uiLockCount, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                imp_Sleep(0);
            } else {
                imp_Sleep(1);
            }
        }
        NiObjectGarbage_CritSec = threadId;
        _mm_mfence();
    }

    if (NiObjectGarbage_bClearing == 0) {
        NiRefObject* checked = apObject->object;
        if (checked != 0 && checked->m_uiRefCount <= 2) {
            added = true;
            Slot* slot = (Slot*)BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Reserve(&NiObjectGarbage_ObjectGarbageA);
            if (slot != 0) {
                slot->object = apObject->object;
                NiRefObject* tracked = apObject->object;
                if (tracked != 0)
                    _InterlockedIncrement((long*)&tracked->m_uiRefCount);
                slot->object = tracked;
            }
        }
    }

    uint32_t previous = NiObjectGarbage_CritSec_uiLockCount;
    uint32_t remaining = previous - 1;
    if (remaining == 0) {
        NiObjectGarbage_CritSec = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&NiObjectGarbage_CritSec_uiLockCount, 0, (long)previous);
    } else {
        _InterlockedDecrement((long*)&NiObjectGarbage_CritSec_uiLockCount);
    }

    return added;
}
}   // namespace ns_NiObjectGarbage_Add

// @f4 0x141ba5950  gamebryo/corelibs/nimain/NiObjectGarbage.cpp:77
namespace ns_NiObjectGarbage_Update {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// NiRefObject  // src: F4SE
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount; // 08
};

// BSTObjectArena<NiPointer<NiRefObject>, BSTObjectArenaHeapAlloc, 256>::Page  // src: PDB 1.10.155
struct BSTObjectArenaPage
{
    NiRefObject* pEntries[256];  // 000
    BSTObjectArenaPage* pNext;   // 800
};

// NiObjectGarbage state  // src: PDB 1.10.155
extern bool NiObjectGarbage_bClearing;                 // bClearing
extern __int64 udTimer;              // udTimer.iStartTime
extern __int64 udTimer_iTargetTime;              // udTimer.iTargetTime
extern unsigned int S1_NiObjectGarbage;         // udTimer initialization guard
extern unsigned int NiObjectGarbage_CritSec;         // CritSec owning thread id
extern volatile long NiObjectGarbage_CritSec_uiLockCount;        // CritSec lock count
extern BSTObjectArenaPage* NiObjectGarbage_ObjectGarbageA;  // ObjectGarbageA.pHead
extern BSTObjectArenaPage** NiObjectGarbage_ObjectGarbageA_ppTail; // ObjectGarbageA.ppTail
extern BSTObjectArenaPage* NiObjectGarbage_ObjectGarbageA_pCurr;  // ObjectGarbageA.pCurr
extern NiRefObject** NiObjectGarbage_ObjectGarbageA_pCurrAddPos;        // ObjectGarbageA.pCurrAddPos
extern NiRefObject** NiObjectGarbage_ObjectGarbageA_pCurrHeadPos;        // ObjectGarbageA.pCurrHeadPos
extern unsigned int NiObjectGarbage_ObjectGarbageA_Size;         // ObjectGarbageA.Size
extern float NiObjectGarbage_fMaxTime;                // fMaxTime
extern float BSPrecisionTimer_fFrequencyMS;                // BSPrecisionTimer::fFrequencyMS
extern const float real_3dcccccd;          // 0.1f
extern const float real_3ca3d70a;          // 0.02f

__int64 BSPrecisionTimer_GetTimer(void);                   // BSPrecisionTimer::GetTimer
void BSTObjectArenaHeapAlloc_Deallocate(void* pAlloc, void* pPage); // BSTObjectArenaHeapAlloc::Deallocate

// Drops one reference to an object queued for deletion.  src: reasoned
inline void ReleaseGarbageObject(NiRefObject* pObject)
{
    long uiRefCount = _InterlockedDecrement(&pObject->m_uiRefCount);
    if (uiRefCount == 0)
        pObject->DeleteThis();
}

// NiObjectGarbage  // src: PDB 1.10.155
class NiObjectGarbage
{
public:
    static void Update();
};

// src: PC_PDB_2019 0x141ba5950
void NiObjectGarbage::Update()
{
    unsigned long currentThread = GetCurrentThreadId();
    if (NiObjectGarbage_CritSec == currentThread)
    {
        _InterlockedIncrement(&NiObjectGarbage_CritSec_uiLockCount);
    }
    else
    {
        unsigned int spinCount = 0;
        while (_InterlockedCompareExchange(&NiObjectGarbage_CritSec_uiLockCount, 1, 0) != 0)
        {
            if (spinCount < 10000)
            {
                ++spinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        NiObjectGarbage_CritSec = currentThread;
        _mm_mfence();
    }

    // udTimer is a function-local static; its one-time initialization zeroes it.
    int timerGuard = S1_NiObjectGarbage;
    if ((timerGuard & 1) == 0)
    {
        S1_NiObjectGarbage = timerGuard | 1;
        udTimer = 0;
        udTimer_iTargetTime = 0;
    }

    float maxTime = NiObjectGarbage_fMaxTime;
    if (NiObjectGarbage_ObjectGarbageA_Size > 0x4E20)
    {
        maxTime += real_3dcccccd;
    }
    else if (NiObjectGarbage_ObjectGarbageA_Size > 0xC8)
    {
        maxTime += real_3ca3d70a;
    }

    udTimer = BSPrecisionTimer_GetTimer();
    NiObjectGarbage_bClearing = true;
    for (udTimer_iTargetTime = (__int64)(BSPrecisionTimer_fFrequencyMS * maxTime); NiObjectGarbage_ObjectGarbageA_Size != 0; --NiObjectGarbage_ObjectGarbageA_Size)
    {
        if (BSPrecisionTimer_GetTimer() - udTimer > udTimer_iTargetTime)
            break;

        NiRefObject** pCurrHeadPos = NiObjectGarbage_ObjectGarbageA_pCurrHeadPos;
        NiRefObject* pObject = *pCurrHeadPos;
        if (pObject != nullptr)
        {
            ReleaseGarbageObject(pObject);
            pCurrHeadPos = NiObjectGarbage_ObjectGarbageA_pCurrHeadPos;
        }
        NiObjectGarbage_ObjectGarbageA_pCurrHeadPos = ++pCurrHeadPos;

        BSTObjectArenaPage* pPage = NiObjectGarbage_ObjectGarbageA;
        if (pCurrHeadPos >= (NiRefObject**)&pPage->pNext)
        {
            BSTObjectArenaPage* pNextPage = pPage->pNext;
            if (pPage == NiObjectGarbage_ObjectGarbageA_pCurr)
            {
                NiObjectGarbage_ObjectGarbageA_pCurrAddPos = nullptr;
                NiObjectGarbage_ObjectGarbageA_pCurrHeadPos = nullptr;
                NiObjectGarbage_ObjectGarbageA_ppTail = &NiObjectGarbage_ObjectGarbageA;
                NiObjectGarbage_ObjectGarbageA_pCurr = nullptr;
            }
            else
            {
                NiObjectGarbage_ObjectGarbageA_pCurrHeadPos = (NiRefObject**)pNextPage;
            }
            BSTObjectArenaHeapAlloc_Deallocate(&NiObjectGarbage_ObjectGarbageA, pPage);
            NiObjectGarbage_ObjectGarbageA = pNextPage;
        }
    }
    NiObjectGarbage_bClearing = false;

    long lockCount = NiObjectGarbage_CritSec_uiLockCount;
    if (lockCount - 1 == 0)
    {
        NiObjectGarbage_CritSec = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&NiObjectGarbage_CritSec_uiLockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement(&NiObjectGarbage_CritSec_uiLockCount);
    }
}
}   // namespace ns_NiObjectGarbage_Update

// @f4 0x141ba5b50  gamebryo/corelibs/nimain/NiObjectGarbage.cpp:112
namespace ns_NiObjectGarbage_ClearAll {
extern void BSTObjectArenaHeapAlloc_Deallocate(void *queue, void *block);
template <class Element, unsigned Capacity> struct PageQueue {
  struct Page {
    Element items[Capacity];
    Page *next;
  };
  Page *first;
  Page **appendLink;
  Page *last;
  Page *spare;
  Element *write;
  Element *read;
  unsigned count;

  void reset() {
    appendLink = &first;
    last = 0;
    write = 0;
    read = 0;
  }
  void releaseFirst(Page *page) {
    Page *next = page->next;
    if (page == last) {
      write = 0;
      read = 0;
      appendLink = &first;
      last = 0;
    } else
      read = next->items;
    BSTObjectArenaHeapAlloc_Deallocate(this, page);
    first = next;
  }
};

inline void unlock(BSSpinLock &lock) {
  long *count = (long*)&lock.lockCount;
  long previous = lock.lockCount;
  if (previous - 1 == 0) {
    lock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(count, 0, previous);
  } else {
    _InterlockedDecrement(count);
  }
}

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct DeferredReference {
  NiObject *object;
  ~DeferredReference() {
    NiObject *held = object;
    if (held)
      held->DecRefCount();
  }
};
extern PageQueue<DeferredReference, 256> NiObjectGarbage_ObjectGarbageA;
extern bool NiObjectGarbage_bClearing;
extern BSSpinLock NiObjectGarbage_CritSec;

inline bool tryLock(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  long *count = (long*)&lock.lockCount;
  bool acquired;
  if (lock.owningThread == thread) {
    _InterlockedIncrement(count);
    acquired = true;
  } else {
    acquired = _InterlockedCompareExchange(count, 1, 0) == 0;
    if (acquired) {
      lock.owningThread = thread;
      _mm_mfence();
    }
  }
  return acquired;
}

void NiObjectGarbage_ClearAll(bool abTryLock) {
  if (abTryLock) {
    if (!tryLock(NiObjectGarbage_CritSec))
      return;
  } else {
    BSSpinLock &lock = NiObjectGarbage_CritSec;
    unsigned thread = GetCurrentThreadId();
    long *count = (long*)&lock.lockCount;
    if (lock.owningThread == thread) {
      _InterlockedIncrement(count);
    } else {
      unsigned spins = 0;
      while (_InterlockedCompareExchange(count, 1, 0)) {
        if (spins < 10000) {
          ++spins;
          Sleep(0);
        } else
          Sleep(1);
      }
      lock.owningThread = thread;
      _mm_mfence();
    }
  }
  NiObjectGarbage_bClearing = true;
  PageQueue<DeferredReference, 256> &queue = NiObjectGarbage_ObjectGarbageA;

  while (queue.count) {
    queue.read->~DeferredReference();
    ++queue.read;
    if (queue.read >= queue.first->items + 256)
      queue.releaseFirst(queue.first);
    --queue.count;
  }
  while (queue.first)
    queue.releaseFirst(queue.first);
  queue.reset();
  while (queue.spare) {
    PageQueue<DeferredReference, 256>::Page *next = queue.spare->next;
    BSTObjectArenaHeapAlloc_Deallocate(&queue, queue.spare);
    queue.spare = next;
  }

  NiObjectGarbage_bClearing = false;
  unlock(NiObjectGarbage_CritSec);
}
}   // namespace ns_NiObjectGarbage_ClearAll

// @f4 0x141ba5dd0  gamebryo/corelibs/nimain/NiObjectGarbage.cpp:133
namespace ns_NiObjectGarbage_IsEmpty {
extern uint32_t NiObjectGarbage_ObjectGarbageA_Size;

bool NiObjectGarbage_IsEmpty()
{
    return NiObjectGarbage_ObjectGarbageA_Size == 0;
}
}   // namespace ns_NiObjectGarbage_IsEmpty

// @f4 0x141ba5df0  gamebryo/corelibs/nimain/NiObjectGarbage.cpp:141
// mov eax, dword ptr [rip -> NiObjectGarbage_ObjectGarbageA_Size]. // src: reasoned name

extern "C" { extern int NiObjectGarbage_ObjectGarbageA_Size; }

int NiObjectGarbage_GetCount(void)
{
    return NiObjectGarbage_ObjectGarbageA_Size;
}

// @f4 0x141ba5e00  bscore/BSTObjectArena.h:145
struct Object;

struct Object
{
	unsigned __int64 u0;
	Object* p8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
};

Object* BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_ctor(Object* apThis)
{
	apThis->p8 = apThis;
	apThis->u0 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}

// @f4 0x141ba5e20  gamebryo/corelibs/nimain/nismartpointer.h:113
class Obj
{
public:
    virtual void v0();
    volatile long refCount;     // 0x08
};

struct Ptr
{
    Ptr* NiPointer_NiRefObject_ctor(Ptr* other);
    Obj* ptr;
};

Ptr* Ptr::NiPointer_NiRefObject_ctor(Ptr* other)
{
    ptr = other->ptr;
    Obj* p = other->ptr;
    if (p)
        _InterlockedIncrement(&p->refCount);
    ptr = p;
    return this;
}

// @f4 0x141ba5e40  bscore/BSTObjectArena.h:55
struct UnknownObject {
    uint8_t unk00[0x800];
    uint64_t unk800;
};

void* BSTObjectArena_Page_ctor_NiPointer(UnknownObject* self, void* ptr_to_ptr, void* unused) {
    UnknownObject* sub_obj = (UnknownObject*)((uint8_t*)self + 0x800);
    *(uint64_t*)sub_obj = 0;
    void* val = *(void**)ptr_to_ptr;
    *(void**)val = self;
    *(void**)ptr_to_ptr = sub_obj;
    return self;
}

// @f4 0x141ba5e60  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_dtor {
struct NiRefObject {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    NiRefObject* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_dtor

// @f4 0x141ba5f90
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

void* NiPointer_NiRefObject_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x141ba6000  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Add {
uint64_t BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Reserve();
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint32_t BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Add(uint64_t self, uint64_t arElem)
{
    const uint64_t callResult161 = BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Reserve();
    if (!(callResult161 == 0)) {
        const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arElem);
        *reinterpret_cast<uint64_t*>(callResult161) = value261;
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arElem);
        if (!(value321 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value321)->value);
        }
        *reinterpret_cast<uint64_t*>(callResult161) = value321;
    }
    const uint32_t value471 = *reinterpret_cast<const uint32_t*>(self + 0x30);
    return (value471 - 1);
}
}   // namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Add

// @f4 0x141ba6040  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Clear {
struct NiRefObject {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_141ba6040 {
    NiRefObject* ptr;
    ~QueueElem_141ba6040() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_141ba6040 {
    QueueElem_141ba6040 items[256];
    QueuePage_141ba6040* next;
};

struct PagedQueue_141ba6040 {
    QueuePage_141ba6040* headPage;
    QueuePage_141ba6040** tailNextPtr;
    QueuePage_141ba6040* tailPage;
    QueuePage_141ba6040* freePages;
    QueueElem_141ba6040* writePtr;
    QueueElem_141ba6040* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_141ba6040* queue, QueuePage_141ba6040* page);

inline void PagedQueue_141ba6040::ReleaseHeadPage(bool freeMem) {
    QueuePage_141ba6040* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_141ba6040(PagedQueue_141ba6040* q, bool abFreeMemory) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_141ba6040();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(abFreeMemory);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(abFreeMemory);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (abFreeMemory) {
        while (q->freePages != 0) {
            QueuePage_141ba6040* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Clear

// @f4 0x141ba6190  bscore/BSTObjectArena.h:346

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

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEA10
{
	NiPointer<NiRefObject> m_items[256];  // 000
	PointerQueuePageEA10*  m_next;        // 800
};

struct PointerQueueEA10_141ba6190;

void BSTObjectArena_RemoveHeadPage_NiRefObject(PointerQueueEA10_141ba6190* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; BSTObjectArena_ClearFront_NiRefObject drops the front entry.
struct PointerQueueEA10_141ba6190
{
	PointerQueuePageEA10*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<NiRefObject>* m_front;      // 28
	int                     m_count;      // 30

	void BSTObjectArena_ClearFront_NiRefObject(bool a_arg);
};

void PointerQueueEA10_141ba6190::BSTObjectArena_ClearFront_NiRefObject(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		BSTObjectArena_RemoveHeadPage_NiRefObject(this, a_arg);
	}
	--m_count;
}

// @f4 0x141ba6220  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_NiRefObject {
struct QueuePage2048141ba6220 {
    void* entries[256];
    QueuePage2048141ba6220* next;
};

struct PagedPointerQueue2048141ba6220 {
    QueuePage2048141ba6220* first;
    QueuePage2048141ba6220** tailLink;
    QueuePage2048141ba6220* last;
    QueuePage2048141ba6220* recycled;
    void** writeCursor;
    QueuePage2048141ba6220* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048141ba6220* queue, QueuePage2048141ba6220* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_141ba6220(PagedPointerQueue2048141ba6220* queue, bool abFreeMemory)
{
    QueuePage2048141ba6220* page = queue->first;
    QueuePage2048141ba6220* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048141ba6220* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_NiRefObject

// @f4 0x141ba62a0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Reserve {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Reserve

// @f4 0x142aeed20  gamebryo/corelibs/nimain/NiObjectGarbage.cpp:34
namespace ns_init_NiObjectGarbage_CritSec {
extern uint32_t NiObjectGarbage_CritSec_uiLockCount;

void init_NiObjectGarbage_CritSec()
{
    NiObjectGarbage_CritSec_uiLockCount = 0;
}
}   // namespace ns_init_NiObjectGarbage_CritSec

// @f4 0x142aeed30  gamebryo/corelibs/nimain/NiObjectGarbage.cpp:32
void atexit_NiObjectGarbage_ObjectGarbageA();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_NiObjectGarbage_ObjectGarbageA()
{
    atexit_atonexit(atexit_NiObjectGarbage_ObjectGarbageA);
}

// @f4 0x142bfe040
namespace ns_atexit_NiObjectGarbage_ObjectGarbageA {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NiObjectGarbage_ObjectGarbageA;
void BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_dtor(void *object);

void atexit_NiObjectGarbage_ObjectGarbageA() { BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_dtor(&NiObjectGarbage_ObjectGarbageA); }
}   // namespace ns_atexit_NiObjectGarbage_ObjectGarbageA
