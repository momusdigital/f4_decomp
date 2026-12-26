// src/f4staging/f4blk_140a70000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140a7a020
namespace f4m_140a7a020 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class ShowingPerkVaultBoyState;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_14002fe80(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState >* g_145a651a8;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a651a8) {
        g_145a651a8->~EventSource();
        g_145a651a8 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a7a020

// @f4 0x140a7a240
namespace f4m_140a7a240 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140a7a240(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a7a240

// @f4 0x140a7a3f0
namespace f4m_140a7a3f0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140a7a3f0(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a7a3f0

// @f4 0x140a7a5a0
namespace f4m_140a7a5a0 {
void FUN_140a7a5a0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a7a5a0

// @f4 0x140a7a600
namespace f4m_140a7a600 {
void FUN_140a7a600(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a7a600

// @f4 0x140a7a660
namespace f4m_140a7a660 {
void FUN_140a7a660(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a7a660

// @f4 0x140a7a6c0
namespace f4m_140a7a6c0 {
void FUN_140a7a6c0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a7a6c0

// @f4 0x140a7a720
namespace f4m_140a7a720 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledFixedString {
    void* handle;  // 00
};

void FUN_141b41d70(PooledFixedString* string, const PooledFixedString* other);  // BSFixedString's copy constructor
void FUN_141b41ed0(PooledFixedString* string, const PooledFixedString* other);  // BSFixedString's assignment

// src: reasoned name. The value kept by the optional, as its members are copied.
struct SetValue_s0_88_110_111_112 {
    PooledFixedString field00;  // 00
    uint64_t field08;  // 08
    uint8_t field10;  // 10
    uint8_t field11;  // 11
    uint8_t field12;  // 12
    char unk13[0x5];
};

// Constructs the value in place from the other one, member by member.
inline void ConstructCopy(SetValue_s0_88_110_111_112* self, const SetValue_s0_88_110_111_112* other)
{
    FUN_141b41d70(&self->field00, &other->field00);
    self->field08 = other->field08;
    self->field10 = other->field10;
    self->field11 = other->field11;
    self->field12 = other->field12;
}

// src: reasoned name. An optional value with its flag at +0x18.
struct Optional_SetValue_s0_88_110_111_112 {
    SetValue_s0_88_110_111_112 value;  // 00
    bool present;  // 18
};

// src: reasoned name (one instance of an optional template, written out). Assigns the value member by member when
// one is held; otherwise constructs it member by member and marks it held.
void FUN_140a7a720(Optional_SetValue_s0_88_110_111_112* optional, const SetValue_s0_88_110_111_112* value)
{
    if (optional->present) {
        FUN_141b41ed0(&optional->value.field00, &value->field00);
        optional->value.field08 = value->field08;
        optional->value.field10 = value->field10;
        optional->value.field11 = value->field11;
        optional->value.field12 = value->field12;
    } else {
        ConstructCopy(&optional->value, value);
        optional->present = true;
    }
}
}   // namespace f4m_140a7a720

// @f4 0x140a7a7a0
namespace f4m_140a7a7a0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSource<Event> for a one-byte event, seen as its fields: the held value, its
// flag and the lock guarding them.
struct ValueSourceFields1 {
    void* vtable;      // 00
    uint8_t value;     // 08
    bool present;      // 09
    char pad0A[2];     // 0A
    BSSpinLock lock;   // 0C
};

void FUN_140a790f0(ValueSourceFields1* source) throw();  // sends the new value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, stores the value (marking it held) and sends it to the sinks.
void FUN_140a7a7a0(ValueSourceFields1* source, const uint8_t* value)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->value = *value;
    } else {
        source->value = *value;
        source->present = true;
    }
    FUN_140a790f0(source);
}
}   // namespace f4m_140a7a7a0

// @f4 0x140a7a840
namespace f4m_140a7a840 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a7a600(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140a7a840(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a7a840(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140a7a600(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a7a840

// @f4 0x140a7a9e0
namespace f4m_140a7a9e0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a7a660(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140a7a9e0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a7a9e0(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140a7a660(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a7a9e0

// @f4 0x140a7ac80
namespace f4m_140a7ac80 {
extern unsigned char DAT_142d17e38[];
extern void* DAT_1458cec18;
extern void* DAT_145a65370;
extern unsigned char DAT_145a653a0[];

extern "C" void FUN_140a7cb40(void*);
extern "C" void FUN_140a7c9e0(void*);
extern "C" void FUN_140a7ca90(void*);
extern "C" void FUN_140a7c930(void*);
extern "C" void* FUN_140a7cbe0(void*, void*);
extern "C" void FUN_140a800f0(void*, void*);

struct Arena
{
    void* data;
    void* self;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    uint32_t m30;
};

struct Timer
{
    void* m0;
    void* m8;
    uint8_t m10;
};

struct Lock
{
    union
    {
        volatile uint64_t both;
        struct
        {
            volatile uint32_t m0;
            volatile uint32_t m4;
        };
    };
};

struct HUDPerkVaultBoyModel
{
    void* vftable;
    Arena DisplayDataA;
    uint8_t pad40[0x30];
    uint8_t CurrentPerkVB[0x18];
    uint8_t HUDShowingVaultBoy[0x18];
    uint8_t VATSShowingAnim[0x18];
    Timer CooldownTimer;
    Lock DataLock;
};

HUDPerkVaultBoyModel* FUN_140a7ac80(HUDPerkVaultBoyModel* self)
{
    uint8_t* zero = 0;
    void* vftable = DAT_142d17e38;
    Arena* arena;
    void* eventSource;

    self->vftable = vftable;
    arena = &self->DisplayDataA;
    arena->data = zero;
    arena->self = arena;
    arena->m10 = zero;
    arena->m18 = zero;
    arena->m20 = zero;
    arena->m28 = zero;
    arena->m30 = (uint32_t)zero;
    FUN_140a7cb40((uint8_t*)self + 0x40);
    FUN_140a7c9e0((uint8_t*)self + 0x70);
    FUN_140a7ca90((uint8_t*)self + 0x88);
    FUN_140a7c930((uint8_t*)self + 0xa0);
    self->CooldownTimer.m0 = zero;
    self->CooldownTimer.m8 = zero;
    self->CooldownTimer.m10 = (uint8_t)zero;
    (&self->DataLock.m0)[0] = (uint32_t)zero;
    (&self->DataLock.m4)[0] = (uint32_t)zero;
    eventSource = (void*)self->DataLock.both;
    eventSource = DAT_145a65370;
    if (!eventSource)
    {
        eventSource = FUN_140a7cbe0(&DAT_145a653a0[0], (uint8_t*)DAT_1458cec18 + 0x10);
        (&DAT_145a65370)[0] = eventSource;
    }
    FUN_140a800f0((uint8_t*)eventSource + 0x10, self);
    return self;
}
}   // namespace f4m_140a7ac80

// @f4 0x140a7aee0
namespace f4m_140a7aee0 {
extern void FUN_1400244d0(BSSpinLock *, unsigned);
struct QueueLock {
  BSSpinLock *mutex;
  explicit QueueLock(BSSpinLock &lock) : mutex(&lock) {
    FUN_1400244d0(mutex, 0);
  }
  void release() const {
    if (mutex) {
      long *count = (long*)&mutex->lockCount;
      long previous = *count;
      if (previous - 1 == 0) {
        mutex->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(count, 0, previous);
      } else
        _InterlockedDecrement(count);
    }
  }
};
extern void FUN_141b41e60(BSFixedString *);
struct Message {
  BSFixedString text;
  unsigned long long payload;
  bool first, second, third;
};
struct MessageSlot {
  void *binding;
  Message value;
  bool active;
  unsigned revision;
  BSSpinLock lock;
  bool hasValue() {
    QueueLock guard(lock);
    bool result = active;
    guard.release();
    return result;
  }
};
struct BoolSlot {
  void *binding;
  bool value, active;
  BSSpinLock lock;
  bool isSet() {
    QueueLock guard(lock);
    bool result = false;
    if (active)
      result = value == true;
    guard.release();
    return result;
  }
};
struct MessageQueue {
  struct Page {
    Message messages[32];
    Page *next;
  };
  Page *head, **tailLink, *tail, *spare;
  Message *write, *read;
  unsigned count;
};
struct MessageTimer {
  unsigned long long start, end;
  bool active;
};
struct QueuedMessageModel {
  void *model;
  MessageQueue queue;
  MessageSlot current;
  BoolSlot general, first, third;
  MessageTimer timer;
  BSSpinLock lock;
};
extern void FUN_140a7e8f0(MessageSlot *);
extern void FUN_140a80c50(MessageSlot *, Message *);
extern unsigned long long DAT_145b5b6d8;
extern unsigned DAT_143730058;
void FUN_140a7aee0(QueuedMessageModel *model) {
  bool first = model->current.hasValue() &&
               (model->current.value.first || model->current.value.second);
  bool third = model->current.hasValue() && model->current.value.third;
  bool general = model->current.hasValue() && !first && !third;
  bool showFirst = model->first.isSet();
  bool showThird = model->third.isSet();
  bool showGeneral = model->general.isSet();
  if ((first && !showFirst) || (third && !showThird) ||
      (general && !showGeneral)) {
    FUN_140a7e8f0(&model->current);
    unsigned duration = DAT_143730058;
    model->timer.start = DAT_145b5b6d8;
    model->timer.end = DAT_145b5b6d8 + duration;
    model->timer.active = true;
  }
  if (model->timer.active) {
    if (DAT_145b5b6d8 >= model->timer.end)
      model->timer.active = false;
    if (model->timer.active)
      return;
  }
  if (!model->current.hasValue()) {
    QueueLock guard(model->lock);
    if (model->queue.count) {
      FUN_140a80c50(&model->current, model->queue.read);
      MessageQueue &queue = model->queue;
      FUN_141b41e60(&queue.read->text);
      if (++queue.read >= queue.head->messages + 32) {
        MessageQueue::Page *next = queue.head->next;
        if (queue.head == queue.tail) {
          queue.write = 0;
          queue.read = 0;
          queue.tailLink = &queue.head;
          queue.tail = 0;
        } else
          queue.read = next->messages;
        queue.head->next = queue.spare;
        queue.spare = queue.head;
        queue.head = next;
      }
      --queue.count;
    }
    guard.release();
  }
}
}   // namespace f4m_140a7aee0
