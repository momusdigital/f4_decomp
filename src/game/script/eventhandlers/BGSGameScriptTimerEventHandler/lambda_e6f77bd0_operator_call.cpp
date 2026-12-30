#include "BSTArray.h"
#include <intrin.h>
#include <functional>
#include <new>
#include "MemoryManager.h"
#include "types/ScrapHeap.h"
#include "BSFixedString.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);


extern void* GameScript_Internal_ScriptTimer_scalar_deleting_dtor(void* self, unsigned int flags) throw();
extern void BSTArray_RemoveFast_ScriptTimer(void* self, unsigned int aiIndex, unsigned int aiHowMany) throw();
extern unsigned int BSTBinaryHeap_MoveDown_BSTSmartPointer(void* self, unsigned int aiIndex) throw();

template <class T>
class BSTThreadScrapSTLAllocator : public std::allocator<T>
{
public:
    template <class U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
    BSTThreadScrapSTLAllocator() {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    ~BSTThreadScrapSTLAllocator() {}
    T* allocate(size_t count)
    {
        return static_cast<T*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(count * sizeof(T), __alignof(T)));
    }
    void deallocate(T*, size_t) {}
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void>
{
public:
    template <class U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
};

namespace GameScript {
namespace Internal {
class ScriptTimer
{
public:
    volatile long refCount;
    uint32_t time;
    uint32_t value;
    uint64_t handle;
};
}
}
using GameScript::Internal::ScriptTimer;

inline void ReleaseTimer(ScriptTimer* timer)
{
    if (_InterlockedDecrement(&timer->refCount) == 0)
        GameScript_Internal_ScriptTimer_scalar_deleting_dtor(timer, 1);
}

struct ScriptTimerPtr
{
    ScriptTimer* ptr;
    ScriptTimerPtr() : ptr(0) {}
    ~ScriptTimerPtr() { if (ptr) ReleaseTimer(ptr); }
    void Reset(ScriptTimer* timer)
    {
        if (timer != ptr) {
            ScriptTimer* old = ptr;
            ptr = timer;
            if (timer)
                _InterlockedIncrement(&timer->refCount);
            if (old)
                ReleaseTimer(old);
        }
    }
    ScriptTimer* operator->() const { return ptr; }
};

struct TimerHeap : BSTArrayHeapAllocator, BSTArrayBase
{
    ScriptTimer** items() { return static_cast<ScriptTimer**>(data); }
};

template <class T> class BSScrapArray;
namespace BSScript { class Variable; }
class VirtualMachine;

namespace GameScript {
template <class T>
class SingleSimpleArgument
{
public:
    SingleSimpleArgument(T v, VirtualMachine* machine) : value(v), vm(machine) {}
    SingleSimpleArgument(const SingleSimpleArgument& other) : value(other.value), vm(other.vm) {}
    bool operator()(BSScrapArray<BSScript::Variable>& arguments) const;
    T value;
    VirtualMachine* vm;
};
}

typedef std::function<bool(BSScrapArray<BSScript::Variable>&)> ArgumentFunction;

namespace BSScript {
class IStackCallbackFunctor
{
public:
    virtual ~IStackCallbackFunctor() throw();
    volatile long refCount;
};
}

class CallbackPointer
{
public:
    CallbackPointer() : ptr(0) {}
    ~CallbackPointer() { ReleaseIfSet(ptr); }
    static void ReleaseIfSet(BSScript::IStackCallbackFunctor* p)
    {
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }
    BSScript::IStackCallbackFunctor* ptr;
};


class VirtualMachine
{
public:
    void** methods;
    void SendEvent(const uint64_t& handle, const BSFixedString& name, const ArgumentFunction& arguments, const CallbackPointer& callback) throw()
    {
        typedef void (*Send)(VirtualMachine*, const uint64_t&, const BSFixedString&, const ArgumentFunction&, const CallbackPointer&);
        reinterpret_cast<Send>(methods[45])(this, handle, name, arguments, callback);
    }
};

struct TimerLock
{
    uint32_t owningThread;
    uint32_t lockCount;
};

struct TimerEventHandler
{
    char state[0x18];
    VirtualMachine* vm;
    char pad[0x50];
    TimerLock lock;
};

static void lockTimers(TimerLock& lock)
{
    unsigned thread = GetCurrentThreadId();
    long* count = reinterpret_cast<long*>(&lock.lockCount);
    if (lock.owningThread == thread) {
        _InterlockedIncrement(count);
    } else {
        unsigned attempts = 0;
        while (_InterlockedCompareExchange(count, 1, 0)) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else
                Sleep(1);
        }
        lock.owningThread = thread;
        _mm_mfence();
    }
}

struct LockGuard
{
    TimerLock* mutex;
    explicit LockGuard(TimerLock& value) : mutex(&value) { lockTimers(*mutex); }
    ~LockGuard()
    {
        long* count = reinterpret_cast<long*>(&mutex->lockCount);
        long previous = *count;
        long remaining = previous - 1;
        if (remaining == 0) {
            mutex->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(count, remaining, previous);
        } else {
            _InterlockedDecrement(count);
        }
    }
};

// Q14: the flag is wrapped in a one-member struct so the compiler allocates its register before the timer pointer's.
struct TimerDue { bool value; };

struct Closure
{
    TimerEventHandler* self;
};

// src: PC_PDB_2019 0x14146f1c0
void BGSGameScriptTimerEventHandler_lambda_e6f77bd0_operator_call(Closure* closure, TimerHeap& arTimerQueue, uint32_t auiTargetTime, uint32_t& aruiTimerCount, const BSFixedString& arEvent)
{
    aruiTimerCount = 0;
    ScriptTimerPtr spTimer;
    TimerDue found = { true };
    while (found.value) {
        {
            LockGuard guard(closure->self->lock);
            if (aruiTimerCount == 0)
                aruiTimerCount = arTimerQueue.size;
            if (arTimerQueue.size != 0) {
                spTimer.Reset(arTimerQueue.items()[0]);
                if (spTimer->time > auiTargetTime) {
                    found.value = false;
                } else {
                    found.value = true;
                    uint32_t size = arTimerQueue.size;
                    if (size != 0) {
                        if (size == 1) {
                            BSTArray_RemoveFast_ScriptTimer(&arTimerQueue, 0, 1);
                        } else {
                            ScriptTimer** first = arTimerQueue.items();
                            ScriptTimer** last = first + (size - 1);
                            ScriptTimer* top = *first;
                            *first = *last;
                            *last = top;
                            ScriptTimer* removed = arTimerQueue.items()[arTimerQueue.size - 1];
                            if (removed)
                                ReleaseTimer(removed);
                            --arTimerQueue.size;
                            BSTBinaryHeap_MoveDown_BSTSmartPointer(&arTimerQueue, 0);
                        }
                    }
                }
            } else {
                found.value = false;
            }
        }
        if (found.value) {
            GameScript::SingleSimpleArgument<uint32_t> argument(spTimer->value, closure->self->vm);
            ArgumentFunction function(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), std::move(argument));
            VirtualMachine* vm = closure->self->vm;
            CallbackPointer callback;
            vm->SendEvent(spTimer->handle, arEvent, function, callback);
        }
    }
}
