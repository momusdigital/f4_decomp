// Functions of bsmenu/UIMessageQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <memory>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x14204cb10  bsmenu/UIMessageQueue.cpp:17
namespace ns_UIMessageQueue_ctor {
// The function installs the object as the current one, seeds its state word and
// constructs the trailing array, then clears the lock state that follows it.

extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
void BSTArrayBase_ctor(void* object);

union LockState {
    BSSpinLock lock;
    volatile uint64_t combined;
};

struct UIMessageQueue {
    int32_t unused00;                                // +0x00
    int32_t unused04;                                // +0x04
    int32_t state;                                   // +0x08
    int32_t unused0C;                                // +0x0c
    __declspec(align(0x200)) int32_t unused200;      // +0x200
    int32_t unused204;                               // +0x204
    int32_t unused208;                               // +0x208
    int32_t unused20C;                               // +0x20c
    BSTArrayBase items;                              // +0x210
    __declspec(align(8)) LockState lockState;        // +0x218
};

UIMessageQueue* UIMessageQueue_ctor(UIMessageQueue* self)
{
    BSTSingletonSDMBase_pinstanceS_UIMessageQueue = self;
    self->state = 0x80000000;
    BSTArrayBase_ctor(&self->items);
    self->lockState.lock.owningThread = 0;
    self->lockState.lock.lockCount = 0;
    (void)self->lockState.combined;
    return self;
}
}   // namespace ns_UIMessageQueue_ctor

// @f4 0x14204cb60  bsmenu/UIMessageQueue.cpp:22
extern "C" void BSTArray_dtor_UIMessage(void* arg1);

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
}

extern "C" void UIMessageQueue_dtor(void* self)
{

    BSTArray_dtor_UIMessage((uint8_t*)self + 8);
    BSTSingletonSDMBase_pinstanceS_UIMessageQueue = 0;
}

// @f4 0x14204cc90  bsmenu/UIMessageQueue.cpp:59
namespace ns_UIMessageQueue_HasMessage {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Request
{
    void* source;
    uint32_t value;
    bool result;
};

struct Queue
{
    void BSTArray_ForEach_UIMessage(Request* request) throw();
};

struct UIMessageQueue
{
    char pad00[8];
    Queue queue;      // 0x08
    char pad09[0x218 - 9];
    BSSpinLock lock;            // 0x218

    bool UIMessageQueue_HasMessage(void* source, uint32_t value);
};

bool UIMessageQueue::UIMessageQueue_HasMessage(void* arMenuName, uint32_t aeType)
{
    Request findFunc;
    {
        BSAutoLock guard(&lock);
        findFunc.source = arMenuName;
        findFunc.value = aeType;
        findFunc.result = false;
        queue.BSTArray_ForEach_UIMessage(&findFunc);
    }
    return findFunc.result;
}
}   // namespace ns_UIMessageQueue_HasMessage

// @f4 0x14204cfb0  bsmenu/UIMessageQueue.cpp:77
namespace ns_UIMessageQueue_lambda_87a3a50d_operator_call {
extern "C" void BSTArray_ForEach_UIMessage(void* self, void* key);

struct Key {
    void* ptr;
    uint32_t value;
    uint8_t flag;
};

extern "C" bool UIMessageQueue_lambda_87a3a50d_operator_call(uint8_t** self, void* arMenuName)
{
    uint32_t* src = *reinterpret_cast<uint32_t**>(reinterpret_cast<uint8_t*>(self) + 0x10);
    Key findFunc;
    findFunc.ptr = arMenuName;
    findFunc.value = *src;
    findFunc.flag = 0;
    BSTArray_ForEach_UIMessage(self[3] + 8, &findFunc);
    *self[0] = findFunc.flag;
    return *self[0] == 0;
}
}   // namespace ns_UIMessageQueue_lambda_87a3a50d_operator_call

// @f4 0x14204d000  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_UIMessageQueue {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct EntryArray : public BSTSmallArrayHeapAllocator<0x200>
{
    BSTArrayBase base;          // 0x208
};

uint32_t BSTArray_Add_UIMessageQueue(EntryArray* array, void* aP0)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x200> > functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->GetCapacity(), sizeof(void*));
    if (index != 0xFFFFFFFF)
    {
        void** entry = &((void**)array->GetData())[index];
        if (entry)
            *entry = aP0;
    }
    return index;
}
}   // namespace ns_BSTArray_Add_UIMessageQueue

// @f4 0x14204d0d0  bscore/BSTArray.h:688
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_87a3a50d {
// src: PC_PDB_2019 0x14204d0d0
// BSTArray<BSFixedString, BSTArrayHeapAllocator>::ForEach<<lambda> >(lambda&) const

namespace BSContainer
{
enum ForEachResult
{
    kForEachResultStop = 0,
    kForEachResultContinue = 1
};
}

// One queued message: its vtable, its name and the message type.
struct QueuedMessage
{
    void* pVtbl;              // +0x00
    BSFixedString name;       // +0x08
    unsigned int type;        // +0x10
};

// The queue's list of message pointers. The high bit of the capacity word says the items are
// held in the object itself at +0x10 instead of in a heap block; the count follows that block.
struct UIMessageQueue
{
    unsigned int pad00;               // +0x000
    unsigned int pad04;               // +0x004
    unsigned int capacity;            // +0x008
    unsigned int pad0c;               // +0x00c
    union
    {
        QueuedMessage** heapData;     // +0x010
        char inlineBlock[0x200];      // +0x010
    } u;
    unsigned int MessagesA_iSize;               // +0x210

    bool empty() const
    {
        return MessagesA_iSize == 0;
    }
    QueuedMessage** data() const
    {
        return (capacity & 0x80000000u) ? (QueuedMessage**)u.inlineBlock : u.heapData;
    }
    QueuedMessage** begin() const
    {
        return empty() ? 0 : data();
    }
    QueuedMessage** end() const
    {
        return empty() ? 0 : data() + MessagesA_iSize;
    }
};

// The lambda ForEach is instantiated on: it records whether the named message is queued.
struct MatchMessage
{
    bool* pResult;                    // +0x00
    void* pArray;                     // +0x08
    unsigned int* pType;              // +0x10
    UIMessageQueue* pQueue;             // +0x18
};

struct ArrayLayout : BSTArrayHeapAllocator, BSTArrayBase
{
    bool empty() const
    {
        return size == 0;
    }
    BSFixedString const* begin() const
    {
        return empty() ? 0 : (BSFixedString const*)data;
    }
    BSFixedString const* end() const
    {
        return empty() ? 0 : (BSFixedString const*)data + size;
    }
};

extern "C" int BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_87a3a50d(ArrayLayout const* self, MatchMessage const& functor)
{
    BSFixedString const* it = self->begin();
    BSFixedString const* stop = self->end();
    BSContainer::ForEachResult result = BSContainer::kForEachResultContinue;
    for (; it != stop; ++it)
    {
        unsigned int type = *functor.pType;
        bool found = false;

        UIMessageQueue const* store = functor.pQueue;
        QueuedMessage** cur = store->begin();
        QueuedMessage** curEnd = store->end();
        for (; cur != curEnd; ++cur)
        {
            if (it->QLength() != 0)
            {
                if ((*cur)->name.pData != it->pData)
                    continue;
            }
            if ((*cur)->type == type)
            {
                found = true;
                break;
            }
        }

        *functor.pResult = found;
        result = *functor.pResult
            ? BSContainer::kForEachResultStop : BSContainer::kForEachResultContinue;
        if (result != BSContainer::kForEachResultContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_87a3a50d

// @f4 0x14204d1f0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_UIMessage {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BSFixedString {
public:
    uint32_t QLength() const;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
    bool operator!=(const BSFixedString& rhs) const { return data != rhs.data; }

    const char* data;
};

class UIMessage {
public:
    uint64_t unk00;
    BSFixedString menuName;
    uint32_t type;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    struct Data {
        union {
            void* heap;
            char local[N];
        };
    };

    void* GetData() const {
        return local ? (void*)data.local : data.heap;
    }

    uint32_t capacity : 31;
    uint32_t local : 1;
    Data data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* ptr) : ptr(ptr) {}
        bool operator!=(const const_iterator& rhs) const { return ptr != rhs.ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        const T& operator*() const { return *ptr; }

        const T* ptr;
    };

    const_iterator begin() const {
        return const_iterator(size == 0 ? static_cast<const T*>(0) : static_cast<const T*>(this->GetData()));
    }

    const_iterator end() const {
        return const_iterator(size == 0 ? static_cast<const T*>(0) : static_cast<const T*>(this->GetData()) + size);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor) const;
};

namespace {
struct FindUIMessageFunc {
    const BSFixedString& menuName;
    uint32_t type;
    bool found;

    BSContainer::ForEachResult operator()(const std::unique_ptr<UIMessage>& msg) {
        if ((menuName.QLength() == 0 || msg->menuName == menuName) && msg->type == type) {
            found = true;
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};
}

// src: PC_PDB_2019 0x14204d1f0
template <>
template <>
BSContainer::ForEachResult
BSTArray<std::unique_ptr<UIMessage>, BSTSmallArrayHeapAllocator<512> >::ForEach<FindUIMessageFunc>(
    FindUIMessageFunc& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const_iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result == BSContainer::kStop) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_UIMessage

// @f4 0x14204d350  bsmenu/UIMessageQueue.cpp:34
uint64_t BSFixedString_QLength(uint64_t);

uint64_t FindUIMessageFunc_operator_call(uint64_t *argument1,int64_t *argument2)

{
  int length;

  length = (int)(BSFixedString_QLength((uint64_t)(*argument1)));
  if (((length == 0) || (*(int64_t *)(*argument2 + 8) == *(int64_t *)*argument1)) &&
     (*(int *)(*argument2 + 0x10) == *(int *)(argument1 + 1))) {
    *(uint8_t *)((int64_t)argument1 + 0xc) = 1;
    return 0;
  }
  return 1;
}
