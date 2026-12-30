// Functions of Havok/common/internal/geometryprocessing/jobqueue/hkgpJobQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <windows.h>
#include <new>
#include <cstdint>
#include "shared/ValueBuffer.h"
#include "havok_base.h"
#include "shared/HashSlot.h"
#include "shared/HashTable.h"
#include "types/hkThread.h"
#include "types/hkSemaphore.h"

// @f4 0x1419edfb0  Havok/common/internal/geometryprocessing/jobqueue/hkgpJobQueue.cpp:18
namespace ns_hkgpJobQueue_ctor {

void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);
extern void* hkContainerHeapAllocator_s_alloc;
extern char str_empty;

struct HardwareInfo
{
    char pad00[0x10];
    int numThreads;
};

extern HardwareInfo* hkSingleton_hkHardwareInfo_s_instance;

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void* blockAlloc(int numBytes);
};

extern DWORD hkMemoryRouter_s_memoryRouter;

struct MemoryRouter
{
    char m_pad00[0x58];
    hkMemoryAllocator* m_heap;
};

inline void* heapAlloc(int numBytes)
{
    return static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->m_heap->blockAlloc(numBytes);
}

struct Result
{
    int m_value;
};

// src: PC_PDB_2019 hkThread
class hkThread;

void hkThread_startThread(hkThread* thread, Result* result, void* (*func)(void*), void* parameter, const char* name,
                   int stackSize);

// src: PC_PDB_2019 0x14174e170
class hkCriticalSection
{
public:
    void* operator new(size_t numBytes) throw() { return heapAlloc(static_cast<int>(numBytes)); }  // src: PC_PDB_2019 0x14175b4f0

    hkCriticalSection(int spinCount) throw();  // src: PC_PDB_2019 0x14174e170

    char m_section[0x28];
};

// src: PC_PDB_2019 0x1418e7290
class hkSemaphore
{
public:
    hkSemaphore(int initialCount, int maxCount, int priority) throw();  // src: PC_PDB_2019 0x1418e7290

    void* m_semaphore;
};

// src: PC_PDB_2019 0x14174e1a0
class hkThread
{
public:
    void* operator new(size_t numBytes) throw() { return heapAlloc(static_cast<int>(numBytes)); }  // src: PC_PDB_2019 0x1419eec90

    hkThread() throw();  // src: PC_PDB_2019 0x14174e1a0

    void* m_thread;
    unsigned __int64 m_threadId;
};

template <class T>
struct Object
{
    Object() : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000)) {}
    Object(T* data, int capacityAndFlags) : m_data(data), m_size(0), m_capacityAndFlags(capacityAndFlags) {}

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void setSize(int size, const T& fill)
    {
        const int capacity = getCapacity();
        if (capacity < size)
        {
            const int doubled = capacity * 2;
            Result result;
            hkArrayUtil_reserve(reinterpret_cast<HashSlot*>(&result), &hkContainerHeapAllocator_s_alloc,
                          reinterpret_cast<HashTable*>(this), size < doubled ? doubled : size, sizeof(T));
        }
        const int count = size - m_size;
        T* destination = m_data + m_size;
        for (int i = 0; i < count; ++i)
        {
            destination[i] = fill;
        }
        m_size = size;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, int N>
struct InplaceArray : Object<T>
{
    InplaceArray() : Object<T>(m_storage, static_cast<int>(0x80000000) | N) {}

    T m_storage[N];
};

// src: PC_PDB_2019 hkgpJobQueue
struct hkgpJobQueue
{
    hkgpJobQueue(int numThreads);

private:
    static void* threadStart(void* parameter);  // src: PC_PDB_2019 0x1419ee980

    InplaceArray<hkThread*, 8> m_threads;
    hkCriticalSection* m_jobsLock;
    hkSemaphore* m_newJobEvent;
    hkSemaphore* m_endJobEvent;
    hkSemaphore* m_endThreadEvent;
    Object<void*> m_jobs;
    Object<void*> m_jobsToDelete;
    Object<int> m_pendingJobIds;
    int m_numPendings;
};

// src: PC_PDB_2019 0x1419edfb0
hkgpJobQueue::hkgpJobQueue(int numThreads)
{
    if (numThreads <= 0)
    {
        numThreads = hkSingleton_hkHardwareInfo_s_instance->numThreads;
    }
    m_numPendings = 0;
    m_jobsLock = new hkCriticalSection(0);
    m_newJobEvent = new (heapAlloc(sizeof(hkSemaphore))) hkSemaphore(0, 1000, 0);
    m_endJobEvent = new (heapAlloc(sizeof(hkSemaphore))) hkSemaphore(0, 1000, 0);
    m_endThreadEvent = new (heapAlloc(sizeof(hkSemaphore))) hkSemaphore(0, 1000, 0);
    m_threads.setSize(numThreads, 0);
    if (numThreads > 1)
    {
        for (int i = 0; i < numThreads; ++i)
        {
            m_threads.m_data[i] = new hkThread();
            Result result;
            hkThread_startThread(m_threads.m_data[i], &result, threadStart, this, &str_empty, 0);
        }
    }
}
}   // namespace ns_hkgpJobQueue_ctor

// @f4 0x1419ee4f0  Havok/common/internal/geometryprocessing/jobqueue/hkgpJobQueue.cpp:89
namespace ns_hkgpJobQueue_waitForCompletion {
// Windows critical section (the kit has no windows.h)
class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
    inline void enter()
    {
        EnterCriticalSection(&m_section);
    }
    inline void leave()
    {
        LeaveCriticalSection(&m_section);
    }

protected:
    _RTL_CRITICAL_SECTION m_section;
};

extern "C" void hkSemaphore_acquire_hkWin32Semaphore(hkSemaphore* semaphore);

// Havok 2014.1 hkgpJobQueue.h
struct hkgpJobQueue
{
private:
    struct IJob
    {
        virtual ~IJob() {}
        virtual void run() const = 0;

        int m_id;
        int m_multiplicity;
        hkInplaceArray<int,8> m_dependencies;
    };

public:
    void waitForCompletion();

    hkInplaceArray<class hkThread*,8> m_threads;
    class hkCriticalSection* m_jobsLock;
    class hkSemaphore* m_newJobEvent;
    class hkSemaphore* m_endJobEvent;
    class hkSemaphore* m_endThreadEvent;
    hkArray<IJob*> m_jobs;
    hkArray<IJob*> m_jobsToDelete;
    hkArray<int> m_pendingJobIds;
    int m_numPendings;
};

// src: PC_PDB_2019 0x1419ee4f0
void hkgpJobQueue::waitForCompletion()
{
    if (m_threads.getSize() > 1)
    {
        for (;;)
        {
            m_jobsLock->enter();
            const bool busy = m_numPendings != 0 || m_jobs.getSize() != 0;
            m_jobsLock->leave();
            if (!busy)
            {
                break;
            }
            hkSemaphore_acquire_hkWin32Semaphore(m_endJobEvent);
        }
    }
    while (m_jobsToDelete.getSize())
    {
        delete m_jobsToDelete.back();
        m_jobsToDelete.popBack();
    }
}
}   // namespace ns_hkgpJobQueue_waitForCompletion

// @f4 0x1419ee700  Havok/common/internal/geometryprocessing/jobqueue/hkgpJobQueue.cpp:114
namespace ns_hkgpJobQueue_threadMain {
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void *);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
}
extern void hkSemaphore_acquire_hkWin32Semaphore(hkSemaphore *);
class hkgpJobQueue {
  struct IJob {
    virtual ~IJob();
    virtual void run() = 0;
    int m_id, m_multiplicity;
    hkInplaceArray<int, 8> m_dependencies;
    bool ready(const hkArray<int> &pending) const {
      for (int i = 0; i < m_dependencies.getSize(); ++i)
        if (pending.indexOf(m_dependencies[i]) != -1)
          return false;
      return true;
    }
  };
  hkInplaceArray<hkThread *, 8> m_threads;
  hkCriticalSection *m_jobsLock;
  hkSemaphore *m_newJobEvent, *m_endJobEvent, *m_endThreadEvent;
  hkArray<IJob *> m_jobs, m_jobsToDelete;
  hkArray<int> m_pendingJobIds;
  int m_numPendings;
  void threadMain();
};
// src: PC_PDB_2019 0x1419ee700
void hkgpJobQueue::threadMain() {
  bool quit;
  do {
    hkSemaphore_acquire_hkWin32Semaphore(m_newJobEvent);
    IJob *job = 0;
    int remaining = 0;
    EnterCriticalSection(m_jobsLock);
    if (m_jobs.getSize()) {
      for (int i = m_jobs.getSize() - 1; i >= 0; --i) {
        IJob *candidate = m_jobs[i];
        if (candidate != reinterpret_cast<IJob *>(1) &&
            !candidate->ready(m_pendingJobIds))
          continue;
        job = candidate;
        if (job == reinterpret_cast<IJob *>(1) ||
            !(remaining = --job->m_multiplicity))
          m_jobs.removeAt(i);
        if (job)
          ++m_numPendings;
        break;
      }
      if (m_jobs.getSize())
        m_newJobEvent->release(1);
    }
    LeaveCriticalSection(m_jobsLock);
    if (!job)
      continue;
    quit = job == reinterpret_cast<IJob *>(1);
    if (!quit)
      job->run();
    EnterCriticalSection(m_jobsLock);
    --m_numPendings;
    if (!quit) {
      if (!remaining)
        m_jobsToDelete.pushBack(job);
      if (job->m_id != -1)
        m_pendingJobIds.removeAt(m_pendingJobIds.indexOf(job->m_id));
    }
    if (m_jobs.getSize())
      m_newJobEvent->release(1);
    LeaveCriticalSection(m_jobsLock);
    m_endJobEvent->release(1);
    if (quit)
      break;
  } while (true);
  m_endJobEvent->release(1);
  m_endThreadEvent->release(1);
}
}   // namespace ns_hkgpJobQueue_threadMain

// @f4 0x1419ee980  Havok/common/internal/geometryprocessing/jobqueue/hkgpJobQueue.cpp:178
namespace ns_hkgpJobQueue_threadStart {
struct hkMemorySystem;

struct hkMemorySystem
{
    virtual void vf0();
    virtual void mainInit();
    virtual void mainQuit();
    virtual void* threadInit(void*, const char*, int);
    virtual void* threadQuit(void*, int);
};

void* hkMemoryRouter_ctor(void*);
void* hkMemoryAllocator_dtor(void*);
void* hkBaseSystem_initThread(void*, void*);
void* hkBaseSystem_quitThread(void*);
void* hkgpJobQueue_threadMain(void*);
hkMemorySystem* hkMemorySystem_getInstance();

int hkgpJobQueue_threadStart(void* arg)
{
    unsigned char memoryRouter[128];
    int tmp2;
    hkMemoryRouter_ctor(memoryRouter);
    hkMemorySystem* result2 = hkMemorySystem_getInstance();
    result2->threadInit(memoryRouter, "hkgpJobsQueue", 3);
    hkBaseSystem_initThread(&tmp2, memoryRouter);
    hkgpJobQueue_threadMain(arg);
    hkBaseSystem_quitThread(&tmp2);
    hkMemorySystem* result7 = hkMemorySystem_getInstance();
    result7->threadQuit(memoryRouter, 3);
    hkMemoryAllocator_dtor(memoryRouter);
    return 0;
}
}   // namespace ns_hkgpJobQueue_threadStart

// @f4 0x1419eeb40  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkgpJobQueue_IJob_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419eeb40)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkgpJobQueue_IJob_hkContainerHeapAllocator_dtor

// @f4 0x1419eeba0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkThread_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419eeba0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkThread_hkContainerHeapAllocator_dtor

// @f4 0x1419eec20  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hkThread_8_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419eec20)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_hkThread_8_hkContainerHeapAllocator_dtor

// @f4 0x1419eec90  Havok/common/base/thread/thread/hkThread.h:16
namespace ns_hkThread_operator_new {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




void* hkThread_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkThread_operator_new

// @f4 0x1419eecc0  Havok/common/base/thread/thread/hkThread.h:16
namespace ns_hkThread_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkThread_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkThread_operator_delete

// @f4 0x1419eed20
namespace ns_hkThread_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkThread_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkThread_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkThread_scalar_deleting_dtor

// @f4 0x1419eed70  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpJobQueue_IJob_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkgpJobQueue_IJob_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkgpJobQueue_IJob_clearAndDeallocate

// @f4 0x1419eedd0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkThread_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkThread_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkThread_clearAndDeallocate

// @f4 0x1419eee30  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkgpJobQueue_IJob_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkgpJobQueue { struct IJob; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1419eee30
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkgpJobQueue::IJob*>::_pushBack(hkMemoryAllocator& alloc, hkgpJobQueue::IJob* const& t);
}   // namespace ns_hkArrayBase_hkgpJobQueue_IJob_pushBack

// @f4 0x1419eee80  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkThread_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkThread_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkThread_reserve

// @f4 0x1419eeed0  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_hkThread_setSize {


template <class T> struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n, T const& fill);
};

// src: PC_PDB_2019 0x1419eeed0
template <>
void hkArrayBase<hkThread*>::_setSize(hkMemoryAllocator& alloc, int n, hkThread* const& fill)
{
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int grown = cap * 2;
        hkResult r = hkArrayUtil::_reserve(alloc, this, n < grown ? grown : n, 8);
    }
    int count = n - m_size;
    hkThread** p = m_data + m_size;
    for (int i = 0; i < count; i++)
        p[i] = fill;
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkThread_setSize

// @f4 0x1419eef90  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkgpJobQueue_IJob_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1419eef90)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkgpJobQueue_IJob_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1419eeff0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkThread_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1419eeff0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkThread_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1419ef0a0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkgpJobQueue_IJob_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkgpJobQueue_IJob_hkContainerHeapAllocator_pushBack

// @f4 0x1419ef150  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_hkThread_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator;

struct hkArrayUtil
{
	static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void reserve(int n)
	{
		const int capacity = getCapacity();
		if (capacity < n) {
			const int cap2 = 2 * capacity;
			const int newSize = (n < cap2) ? cap2 : n;
			hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
		}
	}
	void setSize(int size, const T& fill);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419ef150
template <>
void hkArray<hkThread*, hkContainerHeapAllocator>::setSize(int size, hkThread* const& fill)
{
	reserve(size);
	const int numToAdd = size - m_size;
	hkThread** dst = m_data + m_size;
	for (int i = 0; i < numToAdd; ++i)
		dst[i] = fill;
	m_size = size;
}
}   // namespace ns_hkArray_hkThread_hkContainerHeapAllocator_setSize
