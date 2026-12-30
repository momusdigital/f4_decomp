// Functions of Scaleform/kernel/SF_ThreadsWinAPI in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "shared/MemoryHeap.h"

// @f4 0x14203ebb0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:626
namespace ns_Scaleform_Thread_ctor_ThreadState {
// Scaleform::Thread vftables (Waitable part, AcquireInterface part)
extern const void* const Scaleform_Thread_vftable_Waitable[];
extern const void* const Scaleform_Thread_vftable_AcquireInterface[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}

        T operator=(T val)
        {
            this->Value = val;
            return val;
        }
    };

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class Waitable : public RefCountImplCore
    {
    public:
        struct HandlerArray;

        Waitable(bool enable);

        HandlerArray* pHandlers;
    };

    // stand-in without virtuals: Thread stores its own AcquireInterface-part vftable here
    class AcquireInterface
    {
    public:
        AcquireInterface(const void* const* vtable) : vfptr(vtable) {}

        const void* const* vfptr;
    };

    // The game's Thread vftables (Scaleform_Thread_vftable_Waitable / Scaleform_Thread_vftable_AcquireInterface) have no symbol-map names,
    // so the ctor stores them by hand.
    class __declspec(novtable) Thread : public Waitable, public AcquireInterface
    {
    public:
        typedef int (*ThreadFn)(Thread* pthread, void* h);

        enum ThreadState
        {
            NotRunning = 0,
            Running = 1,
            Suspended = 2
        };

        enum ThreadPriority
        {
            CriticalPriority,
            HighestPriority,
            AboveNormalPriority,
            NormalPriority,
            BelowNormalPriority,
            LowestPriority,
            IdlePriority
        };

        struct CreateParams
        {
            CreateParams(ThreadFn func = 0, void* hand = 0, UPInt ssize = 128 * 1024, int proc = -1, ThreadState state = NotRunning, ThreadPriority prior = NormalPriority)
                : threadFunction(func), userHandle(hand), stackSize(ssize), processor(proc), initialState(state), priority(prior)
            {
            }

            ThreadFn threadFunction;
            void* userHandle;
            UPInt stackSize;
            int processor;
            ThreadState initialState;
            ThreadPriority priority;
        };

        Thread(ThreadFn threadFunction, void* userHandle = 0, UPInt stackSize = 128 * 1024, int processor = -1, ThreadState initialState = NotRunning);

        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual bool Start(ThreadState initialState = Running);

    private:
        void Init(const CreateParams& params);

    public:
        ThreadFn ThreadFunction;
        void* UserHandle;
        AtomicInt<unsigned long> ThreadFlags;
        AtomicInt<long> SuspendCount;
        UPInt StackSize;
        int Processor;
        ThreadPriority Priority;
        void* ThreadHandle;
        void* IdValue;
        int ExitCode;
    };

    inline void Thread::Init(const CreateParams& params)
    {
        ThreadFlags = 0;
        ThreadHandle = 0;
        IdValue = 0;
        ExitCode = 0;
        SuspendCount = 0;
        StackSize = params.stackSize;
        Processor = params.processor;
        Priority = params.priority;

        ThreadFunction = params.threadFunction;
        UserHandle = params.userHandle;
        if (params.initialState != NotRunning)
            Start(params.initialState);
    }

    // src: PC_PDB_2019 0x14203ebb0
    Thread::Thread(ThreadFn threadFunction, void* userHandle, UPInt stackSize, int processor, ThreadState initialState)
        : Waitable(1), AcquireInterface((*reinterpret_cast<const void* const**>(static_cast<Waitable*>(this)) = Scaleform_Thread_vftable_Waitable, Scaleform_Thread_vftable_AcquireInterface))
    {
        CreateParams params(threadFunction, userHandle, stackSize, processor, initialState);
        Init(params);
    }
}
}   // namespace ns_Scaleform_Thread_ctor_ThreadState

// @f4 0x14203ef90  Scaleform/kernel/SF_ThreadsWinAPI.cpp:748
namespace ns_Scaleform_ThreadList_dtor {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
    static void Free(void* p) { if (p) get().Free(p); }
};

namespace Scaleform {

class Thread;

class Mutex
{
public:
    virtual ~Mutex();
    char pad[0x20];
};

class WaitConditionImpl
{
public:
    ~WaitConditionImpl() throw();
    static void operator delete(void* p) { GlobalHeap::get().Free(p); }
    static void operator delete(void* p, size_t) { GlobalHeap::get().Free(p); }
    char pad[0x40];
};

class WaitCondition
{
public:
    ~WaitCondition() throw() { delete pImpl; }
    WaitConditionImpl* pImpl;
};

template <class T, int SID> struct AllocatorGH {};
template <class T, class H> class HashsetCachedEntry {};

struct ThreadSetEntry
{
    bool IsEmpty() const { return nextInChain == -2; }
    void Clear() { nextInChain = -2; }
    int64_t nextInChain;            // 0x00
    int64_t hashValue;              // 0x08
    Thread* value;                  // 0x10
};

struct ThreadSetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase() throw()
    {
        if (pTable)
        {
            for (uint64_t i = 0, n = pTable->sizeMask; i <= n; i++)
            {
                ThreadSetEntry* e = &E(i);
                if (!e->IsEmpty())
                    e->Clear();
            }
            GlobalHeap::Free(pTable);
            pTable = 0;
        }
    }
    ThreadSetEntry& E(uint64_t index) const { return *(ThreadSetEntry*)((char*)pTable + sizeof(ThreadSetTable) + index * sizeof(ThreadSetEntry)); }

    ThreadSetTable* pTable;
};

class ThreadList
{
public:
    struct ThreadHashOp {};
    ~ThreadList();

    HashSetBase<Thread*, ThreadHashOp, ThreadHashOp, AllocatorGH<Thread*, 2>, HashsetCachedEntry<Thread*, ThreadHashOp> > ThreadSet;   // 0x00
    Mutex ThreadMutex;              // 0x08
    WaitCondition ThreadsEmpty;     // 0x30
    void* RootThreadId;             // 0x38
};

// src: PC_PDB_2019 0x14203ef90
ThreadList::~ThreadList()
{
}

}
}   // namespace ns_Scaleform_ThreadList_dtor

// @f4 0x14203f370  Scaleform/kernel/SF_ThreadsWinAPI.cpp:752
namespace ns_Scaleform_ThreadList_AddRunningThread {
namespace Scaleform
{

typedef uintptr_t   UPInt;
// The thread identifier as the system hands it out.
typedef void*       ThreadId;

// The Windows SDK headers are not available here, so the kernel32 entry point
// used by the thread list is declared by hand.
extern "C"
{
    __declspec(dllimport) unsigned GetCurrentThreadId();
}

// Stat id of the default Scaleform allocation overrides.
enum { Stat_Default_Mem = 2 };

// The heap interface as the game build lays it out: the allocation entry of the
// vtable sits at offset 0x50.
class MemoryHeap
{
public:
    virtual         ~MemoryHeap();

    virtual void    CreateArena(unsigned arena, void* sysAlloc);
    virtual void    DestroyArena(unsigned arena);
    virtual bool    ArenaIsEmpty(unsigned arena);

    virtual MemoryHeap* CreateHeap(const char* name);

    virtual void    SetLimitHandler(void* handler);
    virtual void    SetLimit(UPInt newLimit);

    virtual void    AddRef();
    virtual void    Release();

    virtual void*   Alloc(UPInt size, const void* info);
    virtual void*   Alloc(UPInt size, UPInt align, const void* info);
    virtual void*   Realloc(void* oldPtr, UPInt newSize);
    virtual void    Free(void* ptr);
};

// The global heap the allocation overrides go through; unnamed in the symbol map.
extern "C" extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Allocation overrides shared by the Scaleform objects.
template <int StatId>
class NewOverrideBase
{
public:
    static void* operator new(size_t size)      { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
    static void  operator delete(void* ptr)     { Scaleform_Memory_pGlobalHeap->Free(ptr); }
};

class RefCountBase
{
public:
    virtual ~RefCountBase();

protected:
    int RefCount;
};

// Two-stage acquisition interface shared by the waitable objects.
class AcquireInterface
{
public:
    virtual ~AcquireInterface() { }

    // Test if an object can be acquired
    virtual bool CanAcquire();
    // Capture the resource; TryAcquireCommit confirms the ownership
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

// A waitable object can notify registered handlers when its wait is finished.
class Waitable : public RefCountBase
{
public:
    // Wait handler type
    typedef void (*WaitHandler)(void* pdata);

protected:
    // Handler array and lock are allocated in a separate ref-counted object
    // so that their lifetime can be extended past the waitable object.
    struct HandlerArray;

    // A pointer to handler array, only allocated if the 'enabled' flag was
    // passed in a constructor.
    HandlerArray*   pHandlers;

public:
    Waitable(bool enable);
    virtual ~Waitable();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
};

class Mutex;
class MutexImpl;
class Thread;

// Mutual-exclusion lock that also serves as a waitable object.
class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;

    // Internal mutex structures
    MutexImpl*  pImpl;

public:
    Mutex(bool recursive = 1, bool multiWait = 0);
    ~Mutex();

    // Locking functions
    void    DoLock();
    bool    TryLock();
    void    Unlock();
    bool    IsLockedByAnotherThread();

    // Locker class, used for automatic locking
    class Locker
    {
    public:
        Mutex*  pMutex;

        Locker(Mutex* pmutex)   { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker()               { pMutex->Unlock(); }
    };

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();

    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

class WaitConditionImpl;

// Condition variable bound to a mutex; waiting releases the mutex.
class WaitCondition : public NewOverrideBase<Stat_Default_Mem>
{
    WaitConditionImpl*  pImpl;

public:
    WaitCondition();
    ~WaitCondition();

    void    Wait(Mutex* pm = 0);
    bool    WaitWithTimeout(unsigned milliseconds, Mutex* pm = 0);
    void    Notify();
};

// Set of hashable pointers; the buckets live in a block the set allocates, so
// an empty set is just a null bucket pointer.
template <class T, class HashOp>
class HashSet
{
    void*   pSlots;

public:
    HashSet()   { pSlots = 0; }
};

// Used to track all created threads.
class ThreadList : public NewOverrideBase<Stat_Default_Mem>
{
    // Hash the pointer itself; threads are aligned, so the low bits carry
    // no information.
    struct ThreadHashOp
    {
        UPInt operator() (const Thread* ptr)
            { return (reinterpret_cast<UPInt>(ptr) >> 6) ^ reinterpret_cast<UPInt>(ptr); }
    };

    HashSet<Thread*, ThreadHashOp>  ThreadSet;
    Mutex                           ThreadMutex;
    WaitCondition                   ThreadsEmpty;
    // Track the root thread that created us.
    ThreadId                        RootThreadId;

    void    addThread(Thread* pthread);
    void    removeThread(Thread* pthread);
    void    finishAllThreads();

public:
    ThreadList()
        { RootThreadId = reinterpret_cast<ThreadId>(GetCurrentThreadId()); }
    ~ThreadList() { }

    static void AddRunningThread(Thread* pthread);
};

// The list of running threads; only the root thread creates or waits on it.
// Unnamed in the symbol map.
extern "C" extern ThreadList* volatile Scaleform_ThreadList_pRunningThreads;

// src: PC_PDB_2019 0x14203f370
void ThreadList::AddRunningThread(Thread* pthread)
{
    // Non-atomic creation ok since only the root thread gets here.
    if (!Scaleform_ThreadList_pRunningThreads)
        Scaleform_ThreadList_pRunningThreads = new ThreadList;

    Scaleform_ThreadList_pRunningThreads->addThread(pthread);
}

}
}   // namespace ns_Scaleform_ThreadList_AddRunningThread

// @f4 0x14203f720  Scaleform/kernel/SF_ThreadsWinAPI.cpp:681
namespace ns_Scaleform_Thread_FinishAndRelease {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_ThreadsWinAPI.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14203f720

namespace Scaleform {
typedef unsigned char       UInt8;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct FullSync {  };
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    typedef T ET;
    typedef InterlockTPtr InterlockETPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
    inline static bool  CompareAndSet_NoSync(T* p, T c, T val)  { return _InterlockedCompareExchange((InterlockETPtr)p, (ET)val, (ET)c) == (ET)c; }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::FullSync    O_FullSync;
    inline static O_T   ExchangeAdd_Sync(O_T* p, O_T val)             { O_FullSync    sync; (sync); return AtomicOpsRaw_DefImpl<O>::ExchangeAdd_NoSync(p, val); }
    inline static bool  CompareAndSet_Sync(O_T* p, O_T c, O_T val)    { O_FullSync    sync; (sync); return AtomicOpsRaw_DefImpl<O>::CompareAndSet_NoSync(p,c,val); }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_Sync(C* p, C val)          { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_Sync((PT)p, u.t); return u.c; }
    inline static bool  CompareAndSet_Sync(C* p, C c, C val)   { C2T_union u,cu; u.c = val; cu.c = c; return Ops::CompareAndSet_Sync((PT)p, cu.t, u.t); }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    T  Value;
    inline bool  CompareAndSet_Sync(T c, T val)     { return Ops::CompareAndSet_Sync(&Value, c, val); }
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
public:
    inline T     ExchangeAdd_Sync(T val)            { return Ops::ExchangeAdd_Sync(&this->Value, val); }
    inline T operator ++ (int)   { return ExchangeAdd_Sync((T)1); }
    T operator &= (T arg)
    {
        T comp, newVal;
        do {
            comp   = this->Value;
            newVal = comp & arg;
        } while(!this->CompareAndSet_Sync(comp, newVal));
        return newVal;
    }
    T operator |= (T arg)
    {
        T comp, newVal;
        do {
            comp   = this->Value;
            newVal = comp | arg;
        } while(!this->CompareAndSet_Sync(comp, newVal));
        return newVal;
    }
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
class MemoryHeap;
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    Release();
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
class   AcquireInterface
{
public:
     virtual bool    CanAcquire();
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
protected:
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
        AtomicInt<SInt32>       RefCount;
        void    AddRef()    { RefCount++; }
         void  Release();
         void  CallWaitHandlers();
    };
    HandlerArray*      pHandlers;
public:
    class  CallableHandlers
    {
        friend class Waitable;
        Ptr<HandlerArray>  pArray;
    public:
        inline void         CallWaitHandlers() { if (pArray) pArray->CallWaitHandlers(); }
    };
    inline  void            GetCallableHandlers(CallableHandlers *ph) { if (pHandlers) ph->pArray = pHandlers; }
};
class Thread : public Waitable, public AcquireInterface
{
public:
    typedef int (*ThreadFn)(Thread *pthread, void* h);
    ThreadFn    ThreadFunction;
    void*       UserHandle;
protected:
    AtomicInt<UInt32>   ThreadFlags;
    void                FinishAndRelease();
};
}
namespace Scaleform {
void    Thread::FinishAndRelease()
{
    CallableHandlers handlers;
    GetCallableHandlers(&handlers);
    ThreadFlags &= (UInt32)~(0x01);
    ThreadFlags |= 0x02;
    Release();
    handlers.CallWaitHandlers();
}
}
}   // namespace ns_Scaleform_Thread_FinishAndRelease

// @f4 0x142040310  Scaleform/kernel/SF_ThreadsWinAPI.cpp:149
namespace ns_Scaleform_MutexImpl_Unlock {
namespace Scaleform
{

// 32-bit signed integer used by the atomic helpers.
typedef long SInt32;

// Stat id of the default Scaleform allocation overrides.
enum { Stat_Default_Mem = 2 };

// Allocation overrides shared by the Scaleform objects.
template <int StatId>
class NewOverrideBase
{
};

// System release calls of the synchronization objects.
extern "C"
{
    __declspec(dllimport) int ReleaseMutex(void* hMutex);
    __declspec(dllimport) int ReleaseSemaphore(void* hSemaphore, int releaseCount,
                                               int* pPreviousCount);
}

// Ref-counted pointer: AddRefs the assigned object, Releases the replaced one.
template <class C>
class Ptr
{
protected:
    C*  pObject;

public:
    Ptr() : pObject(0)
        { }
    ~Ptr()
        { if (pObject) pObject->Release(); }

    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }

    C& operator * () const      { return *pObject; }
    C* operator -> () const     { return pObject; }

    operator C* () const        { return pObject; }
};

// Atomic integer; its operations use lock-prefixed instructions.
template <class T>
class AtomicInt
{
public:
    volatile T  Value;

    T ExchangeAdd_Sync(T val)       { return _InterlockedExchangeAdd(&Value, val); }

    T operator ++ (int)             { return ExchangeAdd_Sync((T)1); }
};

class RefCountBase
{
public:
    virtual ~RefCountBase();

protected:
    int RefCount;
};

// Two-stage acquisition interface shared by the waitable objects.
class AcquireInterface
{
public:
    virtual ~AcquireInterface() { }

    // Test if an object can be acquired
    virtual bool CanAcquire();
    // Capture the resource; TryAcquireCommit confirms the ownership
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

class Mutex;

// A waitable object can notify registered handlers when its wait is finished.
class Waitable : public RefCountBase
{
public:
    // Wait handler type
    typedef void (*WaitHandler)(void* pdata);

protected:
    class HandlerStruct
    {
    public:
        WaitHandler Handler;
        void*       pUserData;

        HandlerStruct()
            { Handler = 0; pUserData = 0; }
        HandlerStruct(WaitHandler h, void* pd)
            { Handler = h; pUserData = pd; }
    };

    // Handler array and lock are allocated in a separate ref-counted object
    // so that their lifetime can be extended past the waitable object in case
    // other threads are still executing wait handlers.
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
        AtomicInt<SInt32>   RefCount;

        HandlerArray() { RefCount.Value = 1; }

        void    AddRef()    { RefCount++; }
        // Decrement ref count. This needs to be thread-safe, since
        // a different thread could have also decremented the ref count.
        void    Release();

        // Calls all of the installed handlers during a lock.
        void    CallWaitHandlers();
    };

    // A pointer to handler array, only allocated if the 'enabled' flag was
    // passed in a constructor.
    HandlerArray*   pHandlers;

public:
    Waitable(bool enable);
    virtual ~Waitable();

    // A handle used to access wait handlers after the waitable has been
    // signaled and thus can not be accessed directly.
    class CallableHandlers
    {
        friend class Waitable;
        Ptr<HandlerArray>   pArray;

    public:
        CallableHandlers() { }
        // Calls handlers in a handle.
        void    CallWaitHandlers() { if (pArray) pArray->CallWaitHandlers(); }
    };

    inline void GetCallableHandlers(CallableHandlers* ph)
        { if (pHandlers) ph->pArray = pHandlers; }

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
};

class WaitConditionImpl;

// Interface used internally in a mutex, for a thread that already owns it.
class Mutex_AreadyLockedAcquireInterface : public AcquireInterface
{
public:
    // Mutex we belong to
    Mutex*  pMutex;

    Mutex_AreadyLockedAcquireInterface()
        { pMutex = 0; }

    // Acquire interface implementation
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();

    // Interface - no implementation
    virtual void AddRef()                       { }
    virtual void Release(unsigned flags)        { (void)flags; }
};

// Internal mutex implementation structure.
class MutexImpl : public NewOverrideBase<Stat_Default_Mem>
{
    // System mutex or semaphore
    void*               hMutexOrSemaphore;
    bool                Recursive;
    volatile unsigned   LockCount;

    Mutex_AreadyLockedAcquireInterface  AreadyLockedAcquire;

    friend class WaitConditionImpl;

public:
    // Locking functions
    void    Unlock(Mutex* pmutex);
};

class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;

    // Internal mutex structures
    MutexImpl*  pImpl;

public:
    void    DoLock();
    bool    TryLock();
    void    Unlock();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();

    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

// src: PC_PDB_2019 0x142040310
void MutexImpl::Unlock(Mutex* pmutex)
{
    unsigned lockCount;
    LockCount--;
    lockCount = LockCount;

    // At this point handlers, if any, MUST already be created and lazy
    // initialization for pHandlers can not be used. To address this, we allow
    // an optional handler enable flag to be passed in the constructor.
    Mutex::CallableHandlers handlers;
    pmutex->GetCallableHandlers(&handlers);

    // Release and notify waitable objects
    if ((Recursive ? ReleaseMutex(hMutexOrSemaphore) :
                     ReleaseSemaphore(hMutexOrSemaphore, 1, NULL)) != 0)
    {
        // Call wait handlers indirectly here in case the owner destroys the
        // mutex after finishing the wait on it.
        if (lockCount == 0)
            handlers.CallWaitHandlers();
    }
}

}
}   // namespace ns_Scaleform_MutexImpl_Unlock

// @f4 0x142040730  Scaleform/kernel/SF_ThreadsWinAPI.cpp:728
namespace ns_Scaleform_ThreadList_removeThread {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T, int SID>
    struct AllocatorGH
    {
    };

    template <class C, class HashF>
    class HashsetCachedEntry
    {
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        UPInt GetSize() const { return pTable ? pTable->EntryCount : 0; }

        template <class K>
        __declspec(noalias) void RemoveAlt(const K& key);

        TableType* pTable;
    };

    class Mutex;
    class Thread;

    class MutexImpl
    {
    public:
        void DoLock()
        {
            if (::WaitForSingleObject(hMutexOrSemaphore, INFINITE) != WAIT_OBJECT_0)
                return;
            LockCount++;
        }
        void Unlock(Mutex* pmutex);

        HANDLE hMutexOrSemaphore;
        bool Recursive;
        unsigned LockCount;
    };

    // stand-in: only the implementation pointer is reached here
    class Mutex
    {
    public:
        class Locker
        {
        public:
            Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
            ~Locker() { pMutex->Unlock(); }

            Mutex* pMutex;
        };

        void DoLock() { pImpl->DoLock(); }
        void Unlock() { pImpl->Unlock(this); }

        void* unk00[4];
        MutexImpl* pImpl;
    };

    class WaitConditionImpl
    {
    public:
        struct EventPoolEntry
        {
            HANDLE hEvent;
            EventPoolEntry* pNext;
            EventPoolEntry* pPrev;
        };

        void Notify()
        {
            ::EnterCriticalSection(&WaitQueueLoc);
            EventPoolEntry* pentry = pQueueHead;
            if (pentry)
            {
                if (pQueueHead->pNext)
                {
                    pQueueHead = pentry->pNext;
                    pQueueHead->pPrev = 0;
                }
                else
                {
                    pQueueHead = 0;
                    pQueueTail = 0;
                }
                ::SetEvent(pentry->hEvent);
            }
            ::LeaveCriticalSection(&WaitQueueLoc);
        }

        CRITICAL_SECTION WaitQueueLoc;
        char unk28[8];
        EventPoolEntry* pQueueHead;
        EventPoolEntry* pQueueTail;
    };

    class WaitCondition
    {
    public:
        void Notify() { pImpl->Notify(); }

        WaitConditionImpl* pImpl;
    };

    class ThreadList
    {
    public:
        struct ThreadHashOp
        {
            UPInt operator()(const Thread* ptr) const { return (UPInt)ptr; }
        };

    private:
        void removeThread(Thread* pthread);

        HashSetBase<Thread*, ThreadHashOp, ThreadHashOp, AllocatorGH<Thread*, 2>, HashsetCachedEntry<Thread*, ThreadHashOp> > ThreadSet;
        Mutex ThreadMutex;
        WaitCondition ThreadsEmpty;
    };

    // src: PC_PDB_2019 0x142040730
    void ThreadList::removeThread(Thread* pthread)
    {
        Mutex::Locker lock(&ThreadMutex);
        ThreadSet.RemoveAlt(pthread);
        if (ThreadSet.GetSize() == 0)
            ThreadsEmpty.Notify();
    }
}
}   // namespace ns_Scaleform_ThreadList_removeThread
