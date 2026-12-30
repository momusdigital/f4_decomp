#include "f4_common.h"
#include <intrin.h>

namespace Scaleform
{

typedef uintptr_t           UPInt;
typedef uintptr_t           ThreadId;

// Thread state flags (SF_Threads.h)
#define SF_THREAD_STARTED               0x01
#define SF_THREAD_START_SUSPENDED       0x08

// The OS priority classes the thread priorities map onto; spelled out here so
// that the platform headers stay out of the unit.
enum
{
    THREAD_PRIORITY_IDLE            = -15,
    THREAD_PRIORITY_LOWEST          = -2,
    THREAD_PRIORITY_BELOW_NORMAL    = -1,
    THREAD_PRIORITY_NORMAL          = 0,
    THREAD_PRIORITY_ABOVE_NORMAL    = 1,
    THREAD_PRIORITY_HIGHEST         = 2,
    THREAD_PRIORITY_TIME_CRITICAL   = 15
};

// kernel32 entry points used while starting a thread
extern "C" {
    __declspec(dllimport) void*               GetCurrentThread();
    __declspec(dllimport) unsigned long long  SetThreadAffinityMask(void* hThread,
                                                                    unsigned long long affinityMask);
    __declspec(dllimport) int                 SetThreadPriority(void* hThread, int priority);
    __declspec(dllimport) unsigned long       GetCurrentThreadId();
    __declspec(dllimport) unsigned long       SuspendThread(void* hThread);
}

// Atomic scalar (SF_Atomic.h): the value is volatile and every read-modify-write
// goes through an interlocked intrinsic.
class AtomicInt
{
public:
    volatile long   Value;

    inline          operator long() const
                        { return Value; }

    inline long     ExchangeAdd_Sync(long val)
                        { return _InterlockedExchangeAdd(&Value, val); }

    inline long     CompareAndSet_Sync(long comp, long newVal)
                        { return _InterlockedCompareExchange(&Value, newVal, comp) == comp; }

    // More complex atomic operations. Leave it to compiler whether to optimize
    // them or not.
    inline long     operator ++ ()  { return ExchangeAdd_Sync(1) + 1; }
    inline long     operator ++ (int)   { return ExchangeAdd_Sync(1); }

    inline long     operator &= (long arg)
                    {
                        long comp, newVal;
                        do
                        {
                            comp   = Value;
                            newVal = comp & arg;
                        } while (!CompareAndSet_Sync(comp, newVal));
                        return newVal;
                    }
};

class HandlerArray;

// Reference-counted base of the Scaleform waitable objects.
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

    // Call this function to test if an object can be acquired
    virtual bool    CanAcquire();
    // These functions implement the two-stage acquiring protocol
    virtual bool    TryAcquire();
    virtual bool    TryAcquireCommit();
    virtual bool    TryAcquireCancel();
};

// Waitable object: signaled once its data is available.
class Waitable : public RefCountBase
{
public:
    typedef void (*WaitHandler)(void* pdata);

protected:
    // Handler array is only allocated if multiWait was requested
    HandlerArray*   pHandlers;

public:
    Waitable(bool enable);
    virtual ~Waitable();

    // Returns 1 if the object is currently signaled
    virtual bool    IsSignaled() const;

    // Obtain the acquisition interface
    virtual AcquireInterface* GetAcquireInterface();
};

class ThreadList;

unsigned    Thread_Win32StartFn(void* phandle);

// A thread. The system-specific bookkeeping lives in the object itself.
class Thread : public Waitable, public AcquireInterface
{
public:
    // Thread priority
    enum ThreadPriority
    {
        CriticalPriority,
        HighestPriority,
        AboveNormalPriority,
        NormalPriority,
        BelowNormalPriority,
        LowestPriority,
        IdlePriority,
    };

    // Thread function executed by the default Run implementation if not null,
    // with the user handle passed to it.
    typedef int (*ThreadFn)(Thread *pthread, void* h);

    ThreadFn    ThreadFunction;
    void*       UserHandle;

    virtual     ~Thread();

    // - returning from this method will end the execution of the thread
    virtual int Run();
    // Called after return/exit function
    virtual void OnExit();

    // Obtain the acquisition interface
    virtual AcquireInterface* GetAcquireInterface();

    // Returns the thread exit code
    int             GetExitCode() const       { return ExitCode; }
    // Returns an OS handle
    void*           GetOSHandle() const       { return ThreadHandle; }
    ThreadId        GetThreadId() const       { return IdValue; }

    static int      GetOSPriority(ThreadPriority priority)
                    {
                        switch (priority)
                        {
                        case CriticalPriority:      return THREAD_PRIORITY_TIME_CRITICAL;
                        case HighestPriority:       return THREAD_PRIORITY_HIGHEST;
                        case AboveNormalPriority:   return THREAD_PRIORITY_ABOVE_NORMAL;
                        case NormalPriority:        return THREAD_PRIORITY_NORMAL;
                        case BelowNormalPriority:   return THREAD_PRIORITY_BELOW_NORMAL;
                        case LowestPriority:        return THREAD_PRIORITY_LOWEST;
                        case IdlePriority:          return THREAD_PRIORITY_IDLE;
                        }
                        return THREAD_PRIORITY_NORMAL;
                    }

protected:
    // Thread state flags
    AtomicInt       ThreadFlags;
    AtomicInt       SuspendCount;
    UPInt           StackSize;

    // Hardware processor which this thread is running on, -1 lets the OS decide
    int             Processor;
    ThreadPriority  Priority;

    void*           ThreadHandle;
    volatile ThreadId IdValue;

    // Exit code of the thread, as returned by Run.
    int             ExitCode;

    // Finishes the thread and releases internal reference to it.
    void            FinishAndRelease();

    friend unsigned Thread_Win32StartFn(void* phandle);
};

// The registry of running threads.
class ThreadList
{
public:
    static void     AddRunningThread(Thread* pthread);

private:
    void            addThread(Thread* pthread);
    void            removeThread(Thread* pthread);

    friend unsigned Thread_Win32StartFn(void* phandle);
};

// The global thread list; the image carries no public name for it.
extern "C" extern ThreadList* Scaleform_ThreadList_pRunningThreads;

// The actual first function called on thread start
// src: PC_PDB_2019 0x1420400d0
unsigned    Thread_Win32StartFn(void * phandle)
{
    Thread *    pthread = (Thread*)phandle;
    if (pthread->Processor != -1)
        SetThreadAffinityMask(GetCurrentThread(), (unsigned long)pthread->Processor);

    SetThreadPriority(GetCurrentThread(), Thread::GetOSPriority(pthread->Priority));

    // Ensure that IdValue is assigned once thread is running, in case
    // beginthread hasn't filled it in yet.
    pthread->IdValue = static_cast<ThreadId>(static_cast<uintptr_t>(GetCurrentThreadId()));

    // Suspend the thread if it was requested to start suspended
    if (pthread->ThreadFlags & SF_THREAD_START_SUSPENDED)
    {
        if (pthread->ThreadFlags & SF_THREAD_STARTED)
        {
            if (SuspendThread(pthread->ThreadHandle) != 0xFFFFFFFF)
                pthread->SuspendCount++;
        }
        pthread->ThreadFlags &= ~SF_THREAD_START_SUSPENDED;
    }

    int         result = pthread->Run();
    pthread->ExitCode = result;
    // Signal the thread as done and release it atomically.
    pthread->FinishAndRelease();
    // At this point Thread object might be dead; however we can still pass
    // it to removeThread since it is only used as a key there.
    Scaleform_ThreadList_pRunningThreads->removeThread(pthread);

    return (unsigned)result;
}

} // Scaleform
