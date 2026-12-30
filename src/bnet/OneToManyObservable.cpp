// Functions of bnet/OneToManyObservable in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <algorithm>
#include <cstring>
#include <atomic>
#include <vector>
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <assert.h>
#include <xutility>
#include <type_traits>
#include <windows.h>
#include <utility>
#include <stdexcept>

// @f4 0x1425e8d60
namespace ns_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor {
// The bnet library's allocation hook.
extern void* (*bnet_impl_Memory_s_allocator)(size_t aSize);

namespace bnet_impl_Mutex_ctor
{
// The platform lock a SharedMutex wraps; its constructor is out of line.
struct MutexState
{
    MutexState();

    uint8_t storage[0x28];
};
}

namespace bnet
{

class ConfigurationEntry;

namespace _impl
{

class RefCount
{
public:
    RefCount() { m_count = 1; }
    virtual ~RefCount();

    static void* operator new(size_t, void* apMemory) { return apMemory; }
    static void operator delete(void*, void*) {}

private:
    std::atomic<int32_t> m_count;
};

class SharedMutex : public RefCount
{
public:
    SharedMutex() {}
    virtual ~SharedMutex();

private:
    bnet_impl_Mutex_ctor::MutexState m_state;
};

// The observers registered with an observable; short lists live in the local buffer.
template <class Observer>
struct ObserverList
{
    ObserverList() : m_begin(0), m_end(0), m_heapEnd(0), m_count(0) {}
    ~ObserverList();

    Observer** m_begin;
    Observer** m_end;
    Observer** m_heapEnd;
    size_t m_count;
    Observer* m_local[10];
};

template <class Subject>
class OneToManyObservable
{
public:
    OneToManyObservable();
    virtual ~OneToManyObservable();

private:
    ObserverList<void> m_observers;
    SharedMutex* m_mutex;
};

// src: RTTI (class name from the vtable this constructor installs)
// Starts with no observers and a fresh lock for the observer list.
template <>
OneToManyObservable<ConfigurationEntry>::OneToManyObservable()
    : m_mutex(new (bnet_impl_Memory_s_allocator(sizeof(SharedMutex))) SharedMutex())
{
}

}
}
}   // namespace ns_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor

// @f4 0x1425e9430
namespace ns_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor {
void bnet_impl_Mutex_lock(void* criticalSection);
void bnet_impl_Mutex_unlock(void* criticalSection);
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

namespace bnet {

class ConfigurationEntry;

namespace _impl {

template <typename T>
void DeleteObject(T* ptr) {
    if (ptr) {
        ptr->~T();
        bnet_impl_detail_ToValue_ctor_helper_address(ptr);
    }
}

struct RefCountedMutex {
    virtual ~RefCountedMutex() {}

    volatile long refCount;
    uint32_t pad0C;
    uint8_t criticalSection[40];

    void Lock() {
        bnet_impl_Mutex_lock(criticalSection);
    }

    void Unlock() {
        bnet_impl_Mutex_unlock(criticalSection);
    }

    void Release() {
        if (_InterlockedDecrement(&refCount) <= 0) {
            DeleteObject(this);
        }
    }
};

struct MutexPtr {
    RefCountedMutex* ptr;

    void Release() {
        ptr->Release();
    }
};

struct ScopedMutexLock {
    RefCountedMutex* mutex;

    explicit ScopedMutexLock(RefCountedMutex* m) : mutex(m) {
        if (mutex) {
            mutex->Lock();
        }
    }

    ~ScopedMutexLock() {
        if (mutex) {
            mutex->Unlock();
        }
    }
};

struct ObserverEntry {
    void* vtable;
    void* observable;
    RefCountedMutex* mutex;
};

template <typename T, size_t InlineCapacity>
struct SmallVector {
    T* heapBegin;
    T* heapEnd;
    T* heapCapacity;
    size_t count;
    T inlineStorage[InlineCapacity];

    T* Begin() {
        return (heapBegin != heapEnd) ? heapBegin : inlineStorage;
    }

    T* End() {
        return (heapBegin != heapEnd) ? (heapBegin + count) : (inlineStorage + count);
    }

    ~SmallVector() {
        if (heapBegin != heapEnd) {
            heapEnd = heapBegin;
        }
        count = 0;
        if (heapBegin) {
            bnet_impl_detail_ToValue_ctor_helper_address(heapBegin);
            heapBegin = 0;
            heapEnd = 0;
            heapCapacity = 0;
        }
    }
};

// src: RTTI (??_7?$OneToManyObservable@VConfigurationEntry@bnet@@@_impl@bnet@@6B@)
template <typename T>
class OneToManyObservable {
public:
    virtual ~OneToManyObservable();

    SmallVector<ObserverEntry*, 10> observers;
    MutexPtr mutex;
};

template <>
OneToManyObservable<ConfigurationEntry>::~OneToManyObservable() {
    {
        ScopedMutexLock lock(mutex.ptr);
        ObserverEntry** it = observers.Begin();
        ObserverEntry** end = observers.End();
        for (; it != end; ++it) {
            ObserverEntry* observer = *it;
            ScopedMutexLock observerLock(observer->mutex);
            observer->observable = 0;
        }
    }
    mutex.Release();
}

}  // namespace _impl
}  // namespace bnet
}   // namespace ns_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor

// @f4 0x1425ea9b0
namespace ns_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers {
void bnet_impl_Mutex_lock(void* lock);
void bnet_impl_Mutex_unlock(void* lock);

struct LockHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t lock;
};

struct LockGuard {
    LockHolder* holder;

    explicit LockGuard(LockHolder* h) : holder(h) {
        if (holder) {
            bnet_impl_Mutex_lock(&holder->lock);
        }
    }

    ~LockGuard() {
        if (holder) {
            bnet_impl_Mutex_unlock(&holder->lock);
        }
    }
};

struct EventSender;

struct EventListener {
    virtual void v0();
    virtual void OnEvent(EventSender* sender);
};

struct EventSender {
    uint64_t unk00;
    EventListener** data;
    EventListener** inlineSentinel;
    uint64_t unk18;
    size_t count;
    EventListener* inlineBuf[10];
    LockHolder* lockHolder;

    EventListener** begin() {
        return (data != inlineSentinel) ? data : inlineBuf;
    }

    EventListener** end() {
        return (data != inlineSentinel) ? &data[count] : &inlineBuf[count];
    }

    void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers();
};

// src: reasoned
void EventSender::bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers() {
    LockGuard guard(lockHolder);

    EventListener** it = begin();
    EventListener** endIt = end();
    for (; it != endIt; ++it) {
        (*it)->OnEvent(this);
    }
}
}   // namespace ns_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers

// @f4 0x1425f3400
namespace ns_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_AddObserver {
struct LockState
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void bnet_impl_Mutex_lock(void* apLock);
void bnet_impl_Mutex_unlock(void* apLock);

struct ScopedLock
{
    LockState* pLock;

    ScopedLock(LockState* apLock) : pLock(apLock)
    {
        if (pLock)
            bnet_impl_Mutex_lock(&pLock->unk10);
    }

    ~ScopedLock()
    {
        if (pLock)
            bnet_impl_Mutex_unlock(&pLock->unk10);
    }
};

struct Holder;

void std_vector_Reserve_OneToManyObserver(Holder* holder, uint64_t growBy);
void bnet_impl_FixedVector_CopyStaticToDynamic_OneToManyObserver(Holder* holder, uint64_t newCount);
void std_vector_push_back_bnet_OneToManyObserver_ConfigurationEntry_2(Holder* holder, void* const* value);

struct Holder
{
    void** first;
    void** last;
    void** capacityEnd;
    uint64_t count;
    void* inlineSlots[10];

    bool IsHeap() const { return first != last; }

    void** Begin() { return IsHeap() ? first : inlineSlots; }
    void** End() { return IsHeap() ? (first + count) : (inlineSlots + count); }

    uint64_t Capacity() const
    {
        return IsHeap() ? static_cast<uint64_t>(capacityEnd - first) : 10;
    }

    static void Construct(void** dst, void* const& src)
    {
        if (dst)
            *dst = src;
    }
};

struct Container
{
    uint64_t unk00;
    Holder holder;
    LockState* lock;
};

void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_AddObserver(Container* container, void* value)
{
    void* item = value;
    ScopedLock guard(container->lock);

    Holder& holder = container->holder;
    struct EndRef { void** p; void* dummy; };
    void** it = holder.Begin();
    EndRef end = { holder.End(), 0 };
    for (; it != end.p; ++it)
    {
        if (*it == item)
            return;
    }

    if (holder.IsHeap())
    {
        if (&value < holder.last && holder.first <= &value)
        {
            uint64_t index = &value - holder.first;
            if (holder.last == holder.capacityEnd)
                std_vector_Reserve_OneToManyObserver(&holder, 1);
            Holder::Construct(holder.last, holder.first[index]);
            ++holder.last;
        }
        else
        {
            if (holder.last == holder.capacityEnd)
                std_vector_Reserve_OneToManyObserver(&holder, 1);
            Holder::Construct(holder.last, item);
            ++holder.last;
        }
        holder.count = holder.last - holder.first;
    }
    else
    {
        Holder* h2 = &container->holder;
        uint64_t newCount = h2->count + 1;
        uint64_t capacity = (h2->first != h2->last) ? (uint64_t)(h2->capacityEnd - h2->first) : 10;
        if (newCount > capacity)
        {
            bnet_impl_FixedVector_CopyStaticToDynamic_OneToManyObserver(&holder, newCount);
            std_vector_push_back_bnet_OneToManyObserver_ConfigurationEntry_2(&holder, &value);
            holder.count = holder.last - holder.first;
        }
        else
        {
            Holder::Construct(&holder.inlineSlots[newCount - 1], item);
            ++holder.count;
        }
    }
}
}   // namespace ns_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_AddObserver

// @f4 0x1425f5aa0
namespace ns_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_RemoveObserver {
struct PointerListLock;

// PointerList and PointerListLock are reasoned names: a pointer array that keeps
// ten entries inline and moves to a heap vector when it grows past them.
struct PointerList
{
    uint64_t uiUnknown00; // meaning unknown
    std::vector<void*> overflow;
    size_t count;
    void* inlineEntries[10];
    PointerListLock* lock;

    void** begin()
    {
        if (!overflow.empty())
            return overflow.data();
        return inlineEntries;
    }

    void** end()
    {
        if (!overflow.empty())
            return overflow.data() + count;
        return inlineEntries + count;
    }

    void*& back()
    {
        if (!overflow.empty())
            return overflow.data()[count - 1];
        return inlineEntries[count - 1];
    }

    void pop_back()
    {
        const size_t oldCount = count;
        if (oldCount) {
            if (!overflow.empty())
                overflow.pop_back();
            count = oldCount - 1;
        }
    }
};

struct PointerListLock
{
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    CRITICAL_SECTION section;
};

void bnet_impl_Mutex_lock(CRITICAL_SECTION* section);
void bnet_impl_Mutex_unlock(CRITICAL_SECTION* section);

struct ScopedLock
{
    PointerListLock* lock;

    explicit ScopedLock(PointerListLock* value) : lock(value)
    {
        if (lock)
            bnet_impl_Mutex_lock(&lock->section);
    }

    ~ScopedLock()
    {
        if (lock)
            bnet_impl_Mutex_unlock(&lock->section);
    }
};

// src: reasoned name (remove a pointer by replacing it with the last entry)
void RemovePointerUnordered(PointerList* list, void* value)
{
    ScopedLock guard(list->lock);
    void** it = list->begin();
    void** stop = list->end();
    for (; it != stop; ++it) {
        if (*it == value) {
            *it = list->back();
            list->pop_back();
            return;
        }
    }
}
}   // namespace ns_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_RemoveObserver
