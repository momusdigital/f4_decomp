// Functions of bsmenu/UIMessageQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <memory>
#include <new>
#include "BSFixedString.h"
#include "BSTSingletonSDM.h"
#include "types/UIMessage.h"

// @f4 0x14204cb90  bsmenu/UIMessageQueue.cpp:106
namespace ns_UIMessageQueue_AddMessage {
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class UIMessage;

class MemoryManager {
    friend class UIMessage;

protected:
    static void UpdateInitState(char* a_manager, uint32_t* a_state);

public:
    void* Allocate(unsigned __int64 a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

enum UI_MESSAGE_TYPE {};

class UIMessage {
public:
    UIMessage(const BSFixedString& a_menu, UI_MESSAGE_TYPE a_type);
    void* operator new(size_t a_size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
    }
    void operator delete(void* a_memory);

    uint8_t unk[0x18];
};

namespace std {
template <class T> struct default_delete {};
template <class T, class D> class unique_ptr {};
}
template <unsigned N> class BSTSmallArrayHeapAllocator {};

template <class T, class Allocator>
class BSTArray {
public:
    template <class U>
    uint32_t Add(U a_value);

    uint8_t unk[0x210];
};

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);

    uint64_t unk00;
    BSTArray<std::unique_ptr<UIMessage, std::default_delete<UIMessage> >, BSTSmallArrayHeapAllocator<0x200> > messages;   // +0x08
    BSSpinLock lock;   // +0x218
};

// src: PC_PDB_2019 0x14204cb90
// Queues a new message for the menu, under the queue lock, with the memory context set to 0x42.
void UIMessageQueue::AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType)
{
    MemoryContextScope context(0x42);
    BSAutoLock<BSSpinLock> guard(lock);
    messages.Add(new UIMessage(arMenu, aeType));
}
}   // namespace ns_UIMessageQueue_AddMessage

// @f4 0x14204cd20  bsmenu/UIMessageQueue.cpp:72
namespace ns_UIMessageQueue_HasMessage_BSTArray {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        BSSpinLock_Lock(lock, 0);
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};


struct VisitKey;
struct UIMessageQueue;

struct VisitContext {
    bool* result;
    VisitKey* key;
    uint32_t* value;
    UIMessageQueue* owner;
};

void BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_87a3a50d(VisitKey* key, VisitContext* context);

struct UIMessageQueue {
    bool UIMessageQueue_HasMessage_BSTArray(VisitKey* key, uint32_t value);

    uint8_t unk000[0x218];
    BSSpinLock lock;
};

// Visits the key under the lock; returns what the visitor reported.
bool UIMessageQueue::UIMessageQueue_HasMessage_BSTArray(VisitKey* arMenusNamesA, uint32_t aeType) {
    BSAutoLock guard(&lock);
    bool bHasMessage = false;
    VisitContext searchFunc;
    searchFunc.result = &bHasMessage;
    searchFunc.key = arMenusNamesA;
    searchFunc.value = &aeType;
    searchFunc.owner = this;
    BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_87a3a50d(arMenusNamesA, &searchFunc);
    return bHasMessage;
}
}   // namespace ns_UIMessageQueue_HasMessage_BSTArray

// @f4 0x14204cdd0  bsmenu/UIMessageQueue.cpp:89
namespace ns_UIMessageQueue_CopyOutCurrentMessages {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The small-buffer allocator of a BSTSmallArray: the capacity, its top bit set while the items sit in the local buffer,
// then the heap block or the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData()
    {
        void* items;
        if (local) {
            items = buffer;
        } else {
            items = heap;
        }
        return items;
    }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char buffer[BufferSize];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocator<512>* allocator;
};

// A position in the array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray whose first N items sit in a local buffer.  src: PC_PDB_2019 0x14204cdd0 (parameter type)
template <class T, uint32_t N>
class BSTSmallArray {
public:
    T* GetData() { return static_cast<T*>(allocator.GetData()); }

    Unknown_Iterator<T> begin()
    {
        T* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = GetData();
        }
        return Unknown_Iterator<T>(first);
    }
    Unknown_Iterator<T> end()
    {
        T* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = GetData() + base.size;
        }
        return Unknown_Iterator<T>(last);
    }

    void push_back(T&& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (GetData() + index) T(std::move(item));
    }

    void clear()
    {
        if (GetData()) {
            uint32_t count = base.size;
            T* item = GetData();
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            base.size = 0;
        }
    }

    BSTSmallArrayHeapAllocator<sizeof(T) * N> allocator;
    BSTArrayBase base;
};



// The queue of messages waiting for the menus.  src: PC_PDB_2019 UIMessageQueue
class UIMessageQueue : public BSTSingletonSDM<UIMessageQueue, BSTSingletonSDMOpStaticBuffer> {
public:
    void CopyOutCurrentMessages(BSTSmallArray<std::unique_ptr<UIMessage>, 64>& arOutArray);

    BSTSmallArray<std::unique_ptr<UIMessage>, 64> MessagesA;
    BSSpinLock UIMessagesLock;
};

// Moves every queued message into the array and empties the queue.  src: PC_PDB_2019 0x14204cdd0
void UIMessageQueue::CopyOutCurrentMessages(BSTSmallArray<std::unique_ptr<UIMessage>, 64>& arOutArray)
{
    BSAutoLock<BSSpinLock> lock(UIMessagesLock);
    for (auto& message : MessagesA) {
        arOutArray.push_back(std::move(message));
    }
    MessagesA.clear();
}
}   // namespace ns_UIMessageQueue_CopyOutCurrentMessages
