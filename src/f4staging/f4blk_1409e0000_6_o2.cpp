// src/f4staging/f4blk_1409e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1409e6010
namespace f4m_1409e6010 {
void* FUN_14204b6d0();
void* FUN_14204aad0();
void* FUN_14204b970();

struct Key_1409e6010
{
    void* value;
    uint8_t flag;
};

struct State_1409e6010
{
    uint8_t unk00[0x68];
    uint64_t tick;
    uint8_t counter;
};

int FUN_1409e6010(State_1409e6010* state, Key_1409e6010* key)
{
    void* a = *(void**)FUN_14204b6d0();
    if (key->value == a)
        goto matched;

    void* b = *(void**)FUN_14204aad0();
    if (key->value == b)
        goto matched;

    void* c = *(void**)FUN_14204b970();
    if (key->value != c)
        return 0;

matched:
    if (key->flag != 0)
    {
        ++state->counter;
        return 0;
    }

    if (state->counter != 0)
        --state->counter;

    state->tick = GetTickCount64();
    return 0;
}
}   // namespace f4m_1409e6010

// @f4 0x1409e6090
namespace f4m_1409e6090 {
// src: reasoned name. An object with a tick stamp at +0x78 and a frozen flag at +0x81.
struct TickStampOwner {
    char unk00[0x78];
    ULONGLONG stamp;  // 78
    char unk80;
    bool frozen;      // 81
};

// src: reasoned name. Stamps the object with the current tick count unless it is frozen.
void FUN_1409e6090(TickStampOwner* owner)
{
    if (!owner->frozen) {
        owner->stamp = GetTickCount64();
    }
}
}   // namespace f4m_1409e6090

// @f4 0x1409e60c0
namespace f4m_1409e60c0 {
// src: PC_PDB_2019 0x1409e60c0

extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

class BSInputEnableManager {
public:
    bool UserEventEnabled(uint32_t auiFlags) const;
};

struct IdleInputEvent {
    bool bIdle;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& arEvent);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

class BSInputEventReceiver {
public:
    virtual ~BSInputEventReceiver();
    virtual void PerformInputProcessing(const class InputEvent* apQueueHead);

    bool bEnabled;
};

struct MenuOpenCloseEvent;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    uint32_t eDevice;
    int32_t iDeviceID;
    uint32_t eEventType;
    InputEvent* pNext;
    uint32_t uiTimeCode;
    int32_t eHandled;
};

struct InputStateInner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t uiState;
};

struct InputStateHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    InputStateInner* pInner;
};

extern InputStateHolder* DAT_146593be8;
extern BSInputEnableManager* DAT_1458d0780;
extern void* DAT_145a5f668;
extern bool DAT_145a5f898;
extern float DAT_143759740;

extern "C" bool FUN_141b2bf70(void* apDeviceManager);

class BSIdleInputWatcher : public BSInputEventReceiver,
                           public BSTEventSink<MenuOpenCloseEvent> {
public:
    uint64_t unk18;
    BSTEventSource<IdleInputEvent> kEventSource;
    uint64_t uiLastInputTime;
    uint8_t byDisableCount;
    bool bIsInputIdle;

private:
    virtual void PerformInputProcessing(const InputEvent* apQueueHead);
};

void BSIdleInputWatcher::PerformInputProcessing(const InputEvent* apQueueHead) {
    if (byDisableCount != 0 ||
        (DAT_146593be8->pInner != 0 && DAT_146593be8->pInner->uiState != 0) ||
        !DAT_1458d0780->UserEventEnabled(3)) {
        if (!DAT_145a5f898) {
            DAT_145a5f898 = true;
        }
        return;
    }

    if (DAT_145a5f898) {
        if (!bIsInputIdle) {
            uiLastInputTime = GetTickCount64();
        }
        DAT_145a5f898 = false;
    }

    for (const InputEvent* pEvent = apQueueHead; pEvent != 0; pEvent = pEvent->pNext) {
        if (pEvent->QUserEvent().QLength() != 0) {
            if (!FUN_141b2bf70(DAT_145a5f668) || pEvent->eDevice > 1) {
                uiLastInputTime = GetTickCount64();
                if (bIsInputIdle) {
                    bIsInputIdle = false;
                    IdleInputEvent kEvent;
                    kEvent.bIdle = false;
                    kEventSource.Notify(kEvent);
                }
            }
        }
    }

    if (!bIsInputIdle && uiLastInputTime != static_cast<uint64_t>(-1)) {
        if (static_cast<float>(GetTickCount64() - uiLastInputTime) > DAT_143759740 * 1000.0f) {
            bIsInputIdle = true;
            IdleInputEvent kEvent;
            kEvent.bIdle = true;
            kEventSource.Notify(kEvent);
        }
    }
}
}   // namespace f4m_1409e60c0

// @f4 0x1409e6240
namespace f4m_1409e6240 {
// The process-wide state.  src: reasoned name
struct Global
{
    char pad000[0x18];
    void* m_p18;   // 0x18
};

// The sub-object.  src: reasoned name
struct Sub
{
    char pad000[0x30];
    int m_i30;   // 0x30
};

// The caller.  src: reasoned name
struct Self
{
    char pad000[0x80];
    unsigned char m_b80;   // 0x80
};

// The global state.  src: reasoned name
extern "C" Global* DAT_146593be8;

// The query target.  src: reasoned name
extern "C" void* DAT_1458d0780;

// Runs the query.  src: reasoned name
extern "C" bool FUN_141b20ce0(void* a1, int a2);

// Tests the state.
// src: reasoned name
bool FUN_1409e6240(Self* self)
{
    if (self->m_b80 != 0)
        goto fail;

    {
        Sub* p = (Sub*)DAT_146593be8->m_p18;
        bool v = false;
        if (p != NULL)
            v = p->m_i30 != 0;
        if (v)
            goto fail;
    }

    if (!FUN_141b20ce0(DAT_1458d0780, 3))
        goto fail;

    return true;
fail:
    return false;
}
}   // namespace f4m_1409e6240

// @f4 0x1409e62c0
namespace f4m_1409e62c0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_1409e62c0(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1409e62c0

// @f4 0x1409e6310
namespace f4m_1409e6310 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_1409e6310(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1409e6310

// @f4 0x1409e6360
namespace f4m_1409e6360 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_1409e6360(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1409e6360

// @f4 0x1409e63c0
namespace f4m_1409e63c0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_1409e63c0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1409e63c0

// @f4 0x1409e6420
namespace f4m_1409e6420 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1409e6420(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1409e6420

// @f4 0x1409e6460
namespace f4m_1409e6460 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_1409e6460 {
public:
    BSTEventSource_1409e6460();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_1409e6460::BSTEventSource_1409e6460() : notifying(false)
{
}
}   // namespace f4m_1409e6460

// @f4 0x1409e6570
namespace f4m_1409e6570 {
struct BSTEventSinkIdleInputEvent;  // BSTEventSink<IdleInputEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<IdleInputEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkIdleInputEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1409e6570();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkIdleInputEventPtrArray::FUN_1409e6570()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1409e6570

// @f4 0x1409e65d0
namespace f4m_1409e65d0 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_1409e65d0();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_1409e65d0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_1409e65d0

// @f4 0x1409e66a0
namespace f4m_1409e66a0 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x8];
	Member20_Object k20;
};

extern unsigned __int64 DAT_145a59238;
extern void* DAT_142d11a98[];
extern void* DAT_142d11aa8[];
extern void* DAT_142cb9d28[];
void FUN_1409e65d0(void*);

void FUN_1409e66a0(Object* apThis)
{
	apThis->pVtable = DAT_142d11a98;
	apThis->pVtable10 = DAT_142d11aa8;
	FUN_1409e65d0(&apThis->k20);
	apThis->pVtable10 = DAT_142cb9d28;
	DAT_145a59238 = 0;
}
}   // namespace f4m_1409e66a0

// @f4 0x1409e6750
namespace f4m_1409e6750 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// BSIdleInputWatcher (src: RTTI)
struct BSIdleInputWatcher {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtable10;
    char unknown18[0x08];
    char member20[8];
};

// src: RTTI vtable ??_7?$BSTEventSink@VMenuOpenCloseEvent@@@@6B@
extern const void* const DAT_142cb9d28[];
// src: RTTI vtable ??_7BSIdleInputWatcher@@6B@
extern const void* const DAT_142d11a98[];
// src: RTTI vtable ??_7BSIdleInputWatcher@@6B?$BSTEventSink@VMenuOpenCloseEvent@@@@@
extern const void* const DAT_142d11aa8[];
extern void* DAT_145a59238;
void FUN_1409e65d0(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSIdleInputWatcher vtable)
BSIdleInputWatcher* BSIdleInputWatcher_ScalarDeletingDestructor(BSIdleInputWatcher* object, uint32_t flags)
{
    object->vtable = DAT_142d11a98;
    object->vtable10 = DAT_142d11aa8;
    FUN_1409e65d0(object->member20);
    object->vtable10 = DAT_142cb9d28;
    DAT_145a59238 = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1409e6750

// @f4 0x1409e67e0
namespace f4m_1409e67e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1409e67e0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1409e67e0

// @f4 0x1409e6840
namespace f4m_1409e6840 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_1409e6840(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1409e6840

// @f4 0x1409e6880
namespace f4m_1409e6880 {
struct BSTEventSinkIdleInputEvent;  // BSTEventSink<IdleInputEvent>

// BSTArray<BSTEventSink<IdleInputEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkIdleInputEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkIdleInputEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1409e6880

// @f4 0x1409e68e0
namespace f4m_1409e68e0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_1409e68e0(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_1409e68e0

// @f4 0x1409e6910
namespace f4m_1409e6910 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1409e6910Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown1409e6910Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent1409e6910;
class Unknown1409e6910;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1409e6910 {
public:
    virtual ~UnknownSink1409e6910();
    virtual int ProcessEvent(const UnknownEvent1409e6910* event, Unknown1409e6910* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1409e6910 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1409e6910*> sinks;
    BSTArray<UnknownSink1409e6910*> pendingRegisters;
    BSTArray<UnknownSink1409e6910*> pendingUnregisters;
    int8_t notifying;

    void FUN_1409e6910(const UnknownEvent1409e6910* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1409e6910::FUN_1409e6910(const UnknownEvent1409e6910* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_1409e6910

// @f4 0x1409e6c50
namespace f4m_1409e6c50 {
void FUN_1409e6c50(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_1409e6c50

// @f4 0x1409e6d70
namespace f4m_1409e6d70 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409e6d70(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409e6d70

// @f4 0x1409e6dc0
namespace f4m_1409e6dc0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409e6dc0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409e6dc0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409e6dc0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1409e6dc0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1409e6dc0(void* context, Entry1409e6dc0** item)
{
    EntryManager1409e6dc0* manager = DAT_1458cd0a0;
    Entry1409e6dc0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409e6dc0

// @f4 0x1409e6e10
namespace f4m_1409e6e10 {
extern uint8_t DAT_145a5f8da;

uint32_t FUN_1409e6e10()
{
    return DAT_145a5f8da;
}
}   // namespace f4m_1409e6e10
