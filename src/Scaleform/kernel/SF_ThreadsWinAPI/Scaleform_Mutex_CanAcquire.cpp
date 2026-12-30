#include "f4_common.h"

// The Windows SDK headers are not available here, so the kernel32 entry points
// used by the Scaleform thread primitives are declared by hand.
extern "C"
{
__declspec(dllimport) unsigned long WaitForSingleObject(void* handle, unsigned long milliseconds);
}

// The kernel object this thread was granted.
const unsigned long WAIT_OBJECT_0 = 0;

namespace Scaleform
{

// Reference-counted base of the Scaleform waitable objects.
class RefCountBase
{
public:
    virtual ~RefCountBase();

protected:
    int RefCount;
};

class HandlerArray;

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

class Waitable : public RefCountBase
{
public:
    typedef void (*WaitHandler)(void* pdata);

protected:
    // Handler array, only allocated if multiWait was requested
    HandlerArray* pHandlers;

public:
    Waitable(bool enable);
    virtual ~Waitable();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
};

class Mutex;

// Win32 mutex implementation: a kernel object and the count of our own locks.
class MutexImpl
{
    // System mutex or semaphore
    void*               hMutexOrSemaphore;
    bool                Recursive;
    volatile unsigned   LockCount;

public:
    MutexImpl(Mutex* pmutex, bool recursive = 1);
    ~MutexImpl();

    // Locking functions
    void DoLock();

    bool TryLock()
    {
        unsigned long ret;
        if ((ret = WaitForSingleObject(hMutexOrSemaphore, 0)) != WAIT_OBJECT_0)
            return 0;
        LockCount++;
        return 1;
    }

    void Unlock(Mutex* pmutex);

    bool IsLockedByAnotherThread(Mutex* pmutex)
    {
        // There could be multiple interpretations of IsLocked with respect to current thread
        if (LockCount == 0)
            return 0;
        if (!TryLock())
            return 1;
        Unlock(pmutex);
        return 0;
    }

    bool IsSignaled() const;
};

class Mutex : public Waitable, public AcquireInterface
{
    MutexImpl* pImpl;

public:
    Mutex(bool recursive = 1, bool multiWait = 0);
    ~Mutex();

    void DoLock();
    bool TryLock();
    void Unlock();

    bool IsLockedByAnotherThread() { return pImpl->IsLockedByAnotherThread(this); }

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();

    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();

    // Locker class: used for automatic locking of a mutex
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* pmutex)
            { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker()
            { pMutex->Unlock(); }
    };
};

// src: PC_PDB_2019 0x14203f400
bool Mutex::CanAcquire()
{
    return !IsLockedByAnotherThread();
}

}
