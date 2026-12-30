#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <windows.h>
#include <memory>
#include <new>
#include "BSFixedString.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (the event flag: the handle, the destructor, Signal and Wait with their parameter names)
class BSEventFlag
{
public:
    BSEventFlag(bool abManual, bool abInitialState, const char* apName);
    ~BSEventFlag()
    {
        CloseHandle(hEvent);
    }

    void Signal() const
    {
        SetEvent(hEvent);
    }

    unsigned int Wait(unsigned int auiWaitTime, bool abAlertable) const
    {
        return WaitForSingleObjectEx(hEvent, auiWaitTime, abAlertable);
    }

    void* hEvent;  // 00
};

// src: PDB 1.10.155 (the critical section: the wrapped section)
class BSCriticalSection
{
public:
    BSCriticalSection(bool abSpinLock);
    ~BSCriticalSection();

    _RTL_CRITICAL_SECTION CriticalSection;  // 00
};

// src: PDB 1.10.155 (the thread base: virtual slots 0 and 1, the static member and the members)
class BSThread
{
public:
    BSThread(const BSThread& arOther);
    BSThread();
    BSThread& operator=(const BSThread& arOther);

    virtual ~BSThread();
    virtual unsigned int ThreadProc();

    static bool bAllowAffinityS;

    BSCriticalSection CriticalSection;  // 08
    void* m_ThreadHandle;               // 30
    void* m_ParentHandle;               // 38
    unsigned int m_ThreadID;            // 40
    unsigned int m_ParentID;            // 44
    volatile bool bThreadIsActive;      // 48
};

// src: PDB 1.10.155 (the singleton's empty bases)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (the singleton's traits: the empty struct over the type and its static buffer)
template <class T, class StaticBuffer>
struct BSTSDMTraits
{
};

template <class Traits>
struct BSTSingletonSDMBase;

namespace JobListManager
{
    class ServingThread;
}

// The serving thread's instance pointer: the zero-initialised function-local static pinstanceS of the singleton
// base's QInstancePtr (src: PDB 1.10.155), read inside that helper through its placeholder.
extern JobListManager::ServingThread* BSTSingletonSDMBase_pinstanceS_JobListManager;

// src: PDB 1.10.155 (the singleton base over the traits: the bases, QInstancePtr and QInstance)
template <class T, class StaticBuffer>
struct BSTSingletonSDMBase<BSTSDMTraits<T, StaticBuffer> > : public BSTSDMTraits<T, StaticBuffer>, private StaticBuffer
{
    static T*& QInstancePtr()
    {
        return BSTSingletonSDMBase_pinstanceS_JobListManager;
    }

    static T& QInstance()
    {
        return *QInstancePtr();
    }
};

// src: PDB 1.10.155 (the singleton: the base and QInstance)
template <class T, template <class> class StaticBuffer>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, StaticBuffer<T> > >
{
    static T& QInstance()
    {
        return BSTSingletonSDMBase<BSTSDMTraits<T, StaticBuffer<T> > >::QInstance();
    }
};


namespace BSJobs
{
    class JobListLocal;

    // src: PDB 1.10.155 (the job list: the constructor and the destructor with their parameter names, the member; the size, 0x8)
    class JobList
    {
    public:
        JobList(const BSFixedString& arName, unsigned char aPriority, unsigned int aNumThreads, unsigned int auiMaxJobs, unsigned int auiMaxSyncs, bool abStatic, BSEventFlag* apEventFlag, bool abFavorSecondaryIfAvailable);
        ~JobList();

        JobListLocal* pJob;  // 00
    };
}

namespace JobListManager
{
    // src: PDB 1.10.155 (the job function: the members; the size, 0x10)
    struct JOBFUNC
    {
        static const char JobListEnd[0];

        void (*pFunc)(void*);   // 00
        const char* pName;      // 08
    };

    // src: PDB 1.10.155 (enumeration JobListManager::RUNNING_STATE: the enumerators)
    enum RUNNING_STATE
    {
        RS_NONE = 0,
        RS_JOBS = 1,
        RS_LOADSCREEN = 2
    };

    // src: PDB 1.10.155 (the manager's job list: the base, the constructor with its parameter names and the members; the size, 0x18)
    class ManagerJL : public BSJobs::JobList
    {
    public:
        ManagerJL(const BSFixedString& arName, unsigned char aPrioritiy, unsigned int aNumThreads, unsigned int auiMaxJobs, unsigned int auiMaxSyncs, bool abStatic);

        BSEventFlag JobsDone;          // 08
        const JOBFUNC* pEndFunc;       // 10
    };

    // src: PDB 1.10.155 (the serving thread: the bases, the destructor, virtual slot 1, WaitWorkDone and its parameter, and the members at their offsets; the size, 0x70)
    class ServingThread : public BSThread, public BSTSingletonSDM<ServingThread, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        ServingThread();

        virtual ~ServingThread();
        virtual unsigned int ThreadProc();

        unsigned int WaitWorkDone(unsigned int auiWaitTime) { return WorkDone.Wait(auiWaitTime, false); }

        BSEventFlag NewWork;        // 58
        BSEventFlag WorkDone;       // 60
        RUNNING_STATE eState;       // 68
        volatile bool bShutDown;    // 6c
        volatile bool bProcessing;  // 6d
        volatile bool bRunning;     // 6e
    };
}

// src: PDB 1.10.155 (class template: the member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& arOther) : pCurrent(arOther.pCurrent) {}

    const BSTArrayConstIterator& operator=(const BSTArrayConstIterator& arOther)
    {
        pCurrent = arOther.pCurrent;
        return *this;
    }

    const T* pCurrent;  // 00
};

// src: PDB 1.10.155 (class template: the base, the constructors, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : BSTArrayConstIterator<T>(arOther) {}
    ~BSTArrayIterator() {}

    BSTArrayIterator& operator=(const BSTArrayIterator& arOther)
    {
        pCurrent = arOther.pCurrent;
        return *this;
    }

    T& operator*() const { return const_cast<T&>(BSTArrayConstIterator<T>::operator*()); }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: the constructor, the destructor, begin and end)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray();
    ~BSTArray();

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer()); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer() + size); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

namespace JobListManager
{
    // src: PC_PDB_2019 0x140cbcfe0
    void Reset();

    // src: PC_PDB_2019 0x140cbcc90
    void Kill();

    // pJobListA (src: PDB 1.10.155): the array of the manager's job lists, read through its placeholder.
    extern BSTArray<ManagerJL*, BSTArrayHeapAllocator> JobListManager_pJobListA;

    // pPostPhysicsUpdateJobList (src: PDB 1.10.155): the post-physics job list, read through its placeholder.
    extern std::unique_ptr<ManagerJL> JobListManager_pPostPhysicsUpdateJobList;

    // pPlayerClothJobList (src: PDB 1.10.155): the player cloth job list, read through its placeholder.
    extern std::unique_ptr<ManagerJL> JobListManager_pPlayerClothJobList;
}

// src: PC_PDB_2019 0x140cbcc90 (function name and the locals)
void JobListManager::Kill()
{
    Reset();

    for (BSTArrayIterator<ManagerJL*> it = JobListManager_pJobListA.begin(), itEnd = JobListManager_pJobListA.end(); it != itEnd; ++it)
    {
        if (*it)
        {
            delete *it;
            *it = 0;
        }
    }

    ServingThread& rServingThread = ServingThread::QInstance();  // Q14: the serving thread, kept for the bytes (the PDB lists no such local; calling QInstance() at each use makes the target DIFFER)
    rServingThread.WaitWorkDone(INFINITE);
    rServingThread.bShutDown = true;
    rServingThread.NewWork.Signal();
    while (rServingThread.bRunning)
        Sleep(0);

    if (BSTSingletonSDMBase_pinstanceS_JobListManager)
    {
        BSTSingletonSDMBase_pinstanceS_JobListManager->~ServingThread();
        BSTSingletonSDMBase_pinstanceS_JobListManager = 0;
    }

    JobListManager_pPostPhysicsUpdateJobList.reset();
    JobListManager_pPlayerClothJobList.reset();
}
