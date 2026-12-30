// Functions of Havok/common/internal/geometryprocessing/jobqueue/hkgpJobQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkSemaphore.h"

// @f4 0x1419ee200  Havok/common/internal/geometryprocessing/jobqueue/hkgpJobQueue.cpp:41
namespace ns_hkgpJobQueue_dtor {
extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
    __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
    __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    extern char hkContainerHeapAllocator_s_alloc[];
    void hkSemaphore_acquire_hkWin32Semaphore(void* semaphore);
}


class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;

    static __forceinline hkMemoryRouter& getInstance() {
        return *reinterpret_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
};

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};


template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline void pushBack(const T& e) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, static_cast<int>(sizeof(T)));
        }
        m_data[m_size++] = e;
    }

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T, int N>
struct hkInplacePodArray : public hkPodArray<T> {
    T m_storage[N];
};

class hkCriticalSection {
public:
    uint8_t m_section[0x28];

    __forceinline ~hkCriticalSection() {
        DeleteCriticalSection(m_section);
    }

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkCriticalSection)));
    }
};

class hkSemaphore {
public:
    void* m_handle;

    ~hkSemaphore();
    void release(int count);

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkSemaphore)));
    }
};

class hkThread {
public:
    uint8_t m_data[0x10];

    ~hkThread();

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkThread)));
    }
};

// src: PC_PDB_2019 0x1419ee200
struct hkgpJobQueue {
    struct IJob;

    ~hkgpJobQueue();
    void waitForCompletion();

    hkInplacePodArray<hkThread*, 8> m_threads;
    hkCriticalSection* m_jobsLock;
    hkSemaphore* m_newJobEvent;
    hkSemaphore* m_endJobEvent;
    hkSemaphore* m_endThreadEvent;
    hkPodArray<IJob*> m_jobs;
    hkPodArray<IJob*> m_jobsToDelete;
    hkPodArray<int32_t> m_pendingJobIds;
    int32_t m_numPendings;
};

// src: PC_PDB_2019 0x1419ee200
hkgpJobQueue::~hkgpJobQueue() {
    if (m_threads.m_size > 1) {
        EnterCriticalSection(m_jobsLock->m_section);
        for (int i = 0; i < m_threads.m_size; ++i) {
            m_jobs.pushBack(reinterpret_cast<IJob*>(1));
        }
        LeaveCriticalSection(m_jobsLock->m_section);
        m_newJobEvent->release(m_threads.m_size);
        waitForCompletion();
        for (int i = 0; i < m_threads.m_size; ++i) {
            hkSemaphore_acquire_hkWin32Semaphore(m_endThreadEvent);
        }
    }
    for (int i = 0; i < m_threads.m_size; ++i) {
        delete m_threads.m_data[i];
    }
    delete m_newJobEvent;
    delete m_endJobEvent;
    delete m_endThreadEvent;
    delete m_jobsLock;
}
}   // namespace ns_hkgpJobQueue_dtor

// @f4 0x1419ee590  Havok/common/internal/geometryprocessing/jobqueue/hkgpJobQueue.cpp:69
extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
}


struct hkgpJob_9ee590 {
    virtual ~hkgpJob_9ee590() {}
    virtual void run() = 0;
    int m_id;
    int m_mult;
};

struct hkgpJobQueue_9ee590 {
    hkUint64 pad_00;
    int m_numThreads;
    char pad_0c[0x44];
    void* m_cs;
    hkSemaphore* m_sem;
    char pad_60[0x10];
    hkArray<hkgpJob_9ee590*> m_jobs;
    char pad_80[0x10];
    hkArray<int> m_ids;

    void addJob(hkgpJob_9ee590* job);
};

void hkgpJobQueue_9ee590::addJob(hkgpJob_9ee590* job) {
    if (job->m_mult <= 0) {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Invalid multiplicity";
        if (hkError::messageError((int)0x999573c2, assertBuf, "GeometryProcessing\\JobQueue\\hkgpJobQueue.cpp", 0x46)) {
            __debugbreak();
        }
    }
    if (m_numThreads > 1) {
        EnterCriticalSection(m_cs);
        m_jobs.pushBack(job);
        if (job->m_id != -1) {
            m_ids.pushBack(job->m_id);
        }
        m_sem->release(job->m_mult);
        LeaveCriticalSection(m_cs);
    } else {
        for (int i = 0; i < job->m_mult; ++i) {
            job->run();
        }
        delete job;
    }
}
