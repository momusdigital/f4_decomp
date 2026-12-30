// Functions of bscore/BSReadWriteLock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <cctype>
#include <ctype.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include <string.h>

// @f4 0x141b10910  bscore/BSReadWriteLock.cpp:16
namespace ns_BSReadWriteLock_ctor {
// The game's reader/writer lock: the writing thread's id and the lock count, both read and written across threads.
class BSReadWriteLock
{
public:
	BSReadWriteLock* BSReadWriteLock_ctor();

	volatile long writerThread;  // 00
	volatile long lockCount;     // 04
};

// Sets the lock up free (no writer, count 0) and returns it; it sits with the lock's other functions
// (TryLockWrite at 0x141b10ba0, UnlockWrite at 0x141b10c00) and does what its constructor does.
BSReadWriteLock* BSReadWriteLock::BSReadWriteLock_ctor()
{
	writerThread = 0;
	lockCount = 0;
	return this;
}
}   // namespace ns_BSReadWriteLock_ctor

// @f4 0x141b10930  bscore/BSReadWriteLock.cpp:27
namespace ns_BSReadWriteLock_LockForRead {
// src: PC_PDB_2019 0x141b10930

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct SpinCount { unsigned int count; };

class BSReadWriteLock
{
public:
    void LockForRead();

    unsigned int uiWriterThread;
    volatile long uiLock;
};

void BSReadWriteLock::LockForRead()
{
    if (uiWriterThread == GetCurrentThreadId())
    {
        _InterlockedIncrement(&uiLock);
        return;
    }
    long expected = static_cast<long>(uiLock & 0xfffffff);
    SpinCount spins = { 0 };
    for (;;)
    {
        long old = _InterlockedCompareExchange(&uiLock, expected + 1, expected);
        if (old == expected)
            break;
        if (old < 0)
        {
            if (spins.count < 10000)
            {
                ++spins.count;
                Sleep(0);
            }
            else
                Sleep(1);
            old = uiLock;
        }
        expected = old & 0xfffffff;
    }
}
}   // namespace ns_BSReadWriteLock_LockForRead

// @f4 0x141b109b0  bscore/BSReadWriteLock.cpp:75
namespace ns_BSReadWriteLock_LockForWrite {
// src: PC_PDB_2019 0x141b109b0

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Experiment v4: the spin counter lives in a one-field local struct.
// Q5: BSReadWriteLock not in shared headers.
// Pack PDB names uiLock as volatile unsigned int; field typed volatile long so
// Interlocked* takes it without a cast (Q1 refused the cast in v1). Same 4-byte slot.
class BSReadWriteLock {
public:
	unsigned int uiWriterThread;
	volatile long uiLock;

	void LockForWrite();
};

void BSReadWriteLock::LockForWrite()
{
	unsigned int threadId = GetCurrentThreadId();
	if (uiWriterThread == threadId) {
		_InterlockedIncrement(&uiLock);
		return;
	}

	struct SpinCount { unsigned int value; } spins;
	spins.value = 0;
	while (_InterlockedCompareExchange(&uiLock, static_cast<long>(0x80000001), 0) != 0) {
		if (spins.value < 10000) {
			++spins.value;
			Sleep(0);
		} else {
			Sleep(1);
		}
	}

	uiWriterThread = threadId;
	_mm_mfence();
}
}   // namespace ns_BSReadWriteLock_LockForWrite

// @f4 0x141b10a40  bscore/BSReadWriteLock.cpp:103
namespace ns_BSReadWriteLock_LockForReadAndWrite {
extern "C" unsigned long (*imp_GetCurrentThreadId)();
extern "C" void (*imp_Sleep)(unsigned long);

struct BSReadWriteLock {
    void LockForReadAndWrite();
    unsigned int owningThread;
    long lockCount;
};

// src: PC_PDB_2019 0x141b10a40
void BSReadWriteLock::LockForReadAndWrite()
{
    if (owningThread == imp_GetCurrentThreadId()) {
        _InterlockedIncrement(&lockCount);
    } else {
        unsigned int uiSpins = 0;
        long uiwitness = _InterlockedCompareExchange(&lockCount, 1, 0);
        while (uiwitness != 0) {
            if (uiSpins < 10000) {
                ++uiSpins;
                imp_Sleep(0);
            } else {
                imp_Sleep(1);
            }
            uiwitness = _InterlockedCompareExchange(&lockCount, 1, 0);
        }
    }
}
}   // namespace ns_BSReadWriteLock_LockForReadAndWrite

// @f4 0x141b10ab0  bscore/BSReadWriteLock.cpp:131
namespace ns_BSReadWriteLock_StartWriteLock {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155
struct BSReadWriteLock {
    enum {
        kFastSpinThreshold = 10000,
        kLockWrite = 0x80000000
    };

    unsigned int uiWriterThread;     // 00
    volatile unsigned int uiLock;    // 04
    void StartWriteLock();
};

// src: PDB 1.10.155
// BSReadWriteLock::StartWriteLock
void BSReadWriteLock::StartWriteLock()
{
    unsigned long currentThreadId = GetCurrentThreadId();

    if (uiWriterThread != currentThreadId) {
        unsigned int spinCount = 0;
        while (_InterlockedCompareExchange((long*)&uiLock, BSReadWriteLock::kLockWrite | 1, 1) != 1) {
            unsigned long sleepMs;
            if (spinCount < BSReadWriteLock::kFastSpinThreshold) {
                ++spinCount;
                sleepMs = 0;
            } else {
                sleepMs = 1;
            }
            Sleep(sleepMs);
        }
        uiWriterThread = (unsigned int)currentThreadId;
        _mm_mfence();
    }
}
}   // namespace ns_BSReadWriteLock_StartWriteLock

// @f4 0x141b10b30  bscore/BSReadWriteLock.cpp:157
bool BSReadWriteLock_TryLockForRead(BSSpinLock* lock)
{
    if (lock->owningThread == GetCurrentThreadId())
    {
        _InterlockedIncrement((long*)&lock->lockCount);
        return true;
    }

    uint32_t expected = lock->lockCount & 0xfffffff;
    uint32_t observed = (uint32_t)_InterlockedCompareExchange((long*)&lock->lockCount, expected + 1, expected);

    while ((int32_t)observed >= 0 && observed != expected)
    {
        expected = observed & 0xfffffff;
        observed = (uint32_t)_InterlockedCompareExchange((long*)&lock->lockCount, expected + 1, expected);
    }

    return (uint8_t)((observed >> 31) == 0);
}

// @f4 0x141b10ba0  bscore/BSReadWriteLock.cpp:194
namespace ns_BSReadWriteLock_TryLockForWrite {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// A reader/writer lock: the writing thread at 0, the lock count at 4 (bit 31: held for writing).  src: modding community (F4SE BSReadWriteLock)
class BSReadWriteLock {
public:
    bool TryLockWrite();

    uint32_t threadID;
    volatile long lockValue;
};

// Takes the lock for writing if it is free (or already this thread's), without waiting.  src: modding community (CommonLibF4 + Address Library, try_lock_write)
bool BSReadWriteLock::TryLockWrite()
{
    uint32_t thread = GetCurrentThreadId();
    if (threadID == thread) {
        _InterlockedIncrement(&lockValue);
        return true;
    }
    bool locked = _InterlockedCompareExchange(&lockValue, static_cast<long>(0x80000001), 0) == 0;
    if (locked) {
        threadID = thread;
        _mm_mfence();
    }
    return locked;
}
}   // namespace ns_BSReadWriteLock_TryLockForWrite

// @f4 0x141b10bf0  bscore/BSReadWriteLock.cpp:224
// Object with a reference count at offset 4.
struct BSReadWriteLock_UnlockRead_Object {
    uint32_t unk00;
    long refCount;
};

// Atomically decrement the object's reference count.
void BSReadWriteLock_UnlockRead(BSReadWriteLock_UnlockRead_Object* obj)
{
    _InterlockedDecrement(&obj->refCount);
}

// @f4 0x141b10c00  bscore/BSReadWriteLock.cpp:240
// A reader/writer lock: the writing thread at 0, the lock count at 4 (bit 31: held for writing).  src: modding community (F4SE BSReadWriteLock)
class BSReadWriteLock {
public:
    void UnlockWrite();

    volatile uint32_t threadID;
    volatile long lockValue;
};

// Releases one write hold: the last one clears the owner and the count, others just count down.  src: modding community (F4SE 0.6.23)
void BSReadWriteLock::UnlockWrite()
{
    if (lockValue - 1 == 0x80000000) {
        threadID = 0;
        _mm_mfence();
        _InterlockedExchange(&lockValue, 0);
    } else {
        _InterlockedDecrement(&lockValue);
    }
}

// @f4 0x141b10c30  bscore/BSReadWriteLock.cpp:267
namespace ns_BSReadWriteLock_IsWritingThread {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: reasoned; a lock whose first 32 bits are the owning thread id
struct BSReadWriteLock {
    unsigned long uiWriterThread;  // 00
    bool IsWritingThread() const;
};

// src: Windows import (GetCurrentThreadId); true when the calling thread owns the lock. Name unknown.
bool BSReadWriteLock::IsWritingThread() const
{
    return GetCurrentThreadId() == uiWriterThread;
}
}   // namespace ns_BSReadWriteLock_IsWritingThread

// @f4 0x141b10c50  bscore/BSReadWriteLock.cpp:279
namespace ns_BSAutoReadAndWriteLock_ctor {
struct BSReadWriteLock;
struct BSAutoReadAndWriteLock;

struct BSReadWriteLock
{
	unsigned int uiWriterThread;
};

struct BSAutoReadAndWriteLock
{
	BSReadWriteLock* rLock;
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
void BSReadWriteLock_LockForWrite(BSReadWriteLock*);
void BSReadWriteLock_LockForReadAndWrite(BSReadWriteLock*);

BSAutoReadAndWriteLock* BSAutoReadAndWriteLock_ctor(BSAutoReadAndWriteLock* apThis, BSReadWriteLock* arLock)
{
	apThis->rLock = arLock;
	unsigned int r0 = (unsigned int)GetCurrentThreadId();
	BSReadWriteLock* v0 = apThis->rLock;
	if ((unsigned int)r0 == arLock->uiWriterThread)
	{
	BSReadWriteLock_LockForWrite(v0);
	return apThis;
	}
	BSReadWriteLock_LockForReadAndWrite(v0);
	return apThis;
}
}   // namespace ns_BSAutoReadAndWriteLock_ctor

// @f4 0x141b10ca0  bscore/BSReadWriteLock.cpp:289
// Holds a spin lock for its lifetime.  src: modding community (BSAutoLock)
struct SpinLockGuard {
    BSSpinLock* lock;
};

// Releases the guard's lock: the owning thread clears ownership on its last release, other releases just count down.
void BSAutoReadAndWriteLock_dtor(SpinLockGuard* guard) {
    BSSpinLock* lock = guard->lock;
    if (GetCurrentThreadId() == lock->owningThread) {
        lock = guard->lock;
        if (lock->lockCount - 1 == 0x80000000) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedExchange((long*)&lock->lockCount, 0);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    } else {
        _InterlockedDecrement((long*)&guard->lock->lockCount);
    }
}
