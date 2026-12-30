// Functions of game/interface/BSIdleInputWatcher in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BSTArrayIterator.h"
#include "shared/EventSourceSpinLock.h"
#include "shared/Member20_Object.h"
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "types/BSInputEnableManager.h"
#include "types/BSInputEventReceiver.h"
#include "types/MenuOpenCloseEvent.h"
#include "enums/INPUT_DEVICE.h"

// @f4 0x1409e6010  game/interface/BSIdleInputWatcher.cpp:97
void* InterfaceStrings_QLoadingMenu();
void* InterfaceStrings_QConsole();
void* InterfaceStrings_QMainMenu();

struct Key
{
    void* value;
    uint8_t flag;
};

struct State
{
    uint8_t unk00[0x68];
    uint64_t tick;
    uint8_t counter;
};

int BSIdleInputWatcher_ProcessEvent(State* state, Key* key)
{
    void* a = *(void**)InterfaceStrings_QLoadingMenu();
    if (key->value == a)
        goto matched;

    void* b = *(void**)InterfaceStrings_QConsole();
    if (key->value == b)
        goto matched;

    void* c = *(void**)InterfaceStrings_QMainMenu();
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

// @f4 0x1409e6090  game/interface/BSIdleInputWatcher.cpp:78
// src: reasoned name. An object with a tick stamp at +0x78 and a frozen flag at +0x81.
struct TickStampOwner {
    char unk00[0x78];
    ULONGLONG stamp;  // 78
    char unk80;
    bool frozen;      // 81
};

// src: reasoned name. Stamps the object with the current tick count unless it is frozen.
void BSIdleInputWatcher_ResetInputTime(TickStampOwner* owner)
{
    if (!owner->frozen) {
        owner->stamp = GetTickCount64();
    }
}

// @f4 0x1409e60c0  game/interface/BSIdleInputWatcher.cpp:34
namespace ns_BSIdleInputWatcher_PerformInputProcessing {
// src: PC_PDB_2019 0x1409e60c0

extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();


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

extern InputStateHolder* pMoviePlayer;
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern bool bresetWhenAble;
extern float fSecsBeforeIdle_uValue_str;

extern "C" bool BSInputDeviceManager_IsGamepadConnected(void* apDeviceManager);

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
        (pMoviePlayer->pInner != 0 && pMoviePlayer->pInner->uiState != 0) ||
        !BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->UserEventEnabled(3)) {
        if (!bresetWhenAble) {
            bresetWhenAble = true;
        }
        return;
    }

    if (bresetWhenAble) {
        if (!bIsInputIdle) {
            uiLastInputTime = GetTickCount64();
        }
        bresetWhenAble = false;
    }

    for (const InputEvent* pEvent = apQueueHead; pEvent != 0; pEvent = pEvent->pNext) {
        if (pEvent->QUserEvent().QLength() != 0) {
            if (!BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) || pEvent->eDevice > ID_MOUSE) {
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
        if (static_cast<float>(GetTickCount64() - uiLastInputTime) > fSecsBeforeIdle_uValue_str * 1000.0f) {
            bIsInputIdle = true;
            IdleInputEvent kEvent;
            kEvent.bIdle = true;
            kEventSource.Notify(kEvent);
        }
    }
}
}   // namespace ns_BSIdleInputWatcher_PerformInputProcessing

// @f4 0x1409e6240  game/interface/BSIdleInputWatcher.cpp:86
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
struct BSIdleInputWatcher
{
    char pad000[0x80];
    unsigned char byDisableCount;   // 0x80
    bool ShouldCheckForIdleness();
};

// The global state.  src: reasoned name
extern "C" Global* pMoviePlayer;

// The query target.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// Runs the query.  src: reasoned name
extern "C" bool BSInputEnableManager_UserEventEnabled(void* a1, int a2);

// Tests the state.
// src: reasoned name
bool BSIdleInputWatcher::ShouldCheckForIdleness()
{
    if (byDisableCount != 0)
        goto fail;

    {
        Sub* p = (Sub*)pMoviePlayer->m_p18;
        bool v = false;
        if (p != NULL)
            v = p->m_i30 != 0;
        if (v)
            goto fail;
    }

    if (!BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 3))
        goto fail;

    return true;
fail:
    return false;
}

// @f4 0x1409e62c0  bscore/bstarrayalg.h:197
namespace ns_Find_IdleInputEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_IdleInputEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_IdleInputEvent_ArrayEqualFunctor

// @f4 0x1409e6310  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_IdleInputEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_IdleInputEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_IdleInputEvent

// @f4 0x1409e6360  bscore/bstarrayalg.h:305
namespace ns_IsInArray_IdleInputEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_IdleInputEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_IdleInputEvent_ArrayEqualFunctor

// @f4 0x1409e63c0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_IdleInputEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_IdleInputEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_IdleInputEvent

// @f4 0x1409e6420  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_IdleInputEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_IdleInputEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_IdleInputEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1409e6460  bscore/bstevent.h:126
namespace ns_BSTEventSource_IdleInputEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
LocalBSTEventSource::LocalBSTEventSource() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_IdleInputEvent_ctor

// @f4 0x1409e6570  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_IdleInputEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkIdleInputEvent;  // BSTEventSink<IdleInputEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<IdleInputEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkIdleInputEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_IdleInputEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkIdleInputEventPtrArray::BSTArray_BSTEventSink_IdleInputEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_IdleInputEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1409e65d0
namespace ns_BSTEventSource_IdleInputEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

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
    void BSTEventSource_IdleInputEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_IdleInputEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_IdleInputEvent_dtor

// @f4 0x1409e66a0  game/interface/BSIdleInputWatcher.h:42
namespace ns_BSIdleInputWatcher_dtor {
struct BSIdleInputWatcher;

struct BSIdleInputWatcher
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x8];
	Member20_Object k20;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
extern void* BSIdleInputWatcher_vftable_BSInputEventReceiver[];
extern void* BSIdleInputWatcher_vftable_BSTEventSink[];
extern void* BSTEventSink_MenuOpenCloseEvent_vftable[];
void BSTEventSource_IdleInputEvent_dtor(void*);

void BSIdleInputWatcher_dtor(BSIdleInputWatcher* apThis)
{
	apThis->pVtable = BSIdleInputWatcher_vftable_BSInputEventReceiver;
	apThis->pVtable10 = BSIdleInputWatcher_vftable_BSTEventSink;
	BSTEventSource_IdleInputEvent_dtor(&apThis->k20);
	apThis->pVtable10 = BSTEventSink_MenuOpenCloseEvent_vftable;
	BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher = 0;
}
}   // namespace ns_BSIdleInputWatcher_dtor

// @f4 0x1409e6750
namespace ns_BSIdleInputWatcher_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSIdleInputWatcher (src: RTTI)
struct BSIdleInputWatcher {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtable10;
    char unknown18[0x08];
    char member20[8];
};

// src: RTTI vtable ??_7?$BSTEventSink@VMenuOpenCloseEvent@@@@6B@
extern const void* const BSTEventSink_MenuOpenCloseEvent_vftable[];
// src: RTTI vtable ??_7BSIdleInputWatcher@@6B@
extern const void* const BSIdleInputWatcher_vftable_BSInputEventReceiver[];
// src: RTTI vtable ??_7BSIdleInputWatcher@@6B?$BSTEventSink@VMenuOpenCloseEvent@@@@@
extern const void* const BSIdleInputWatcher_vftable_BSTEventSink[];
extern void* BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
void BSTEventSource_IdleInputEvent_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSIdleInputWatcher vtable)
BSIdleInputWatcher* BSIdleInputWatcher_ScalarDeletingDestructor(BSIdleInputWatcher* object, uint32_t flags)
{
    object->vtable = BSIdleInputWatcher_vftable_BSInputEventReceiver;
    object->vtable10 = BSIdleInputWatcher_vftable_BSTEventSink;
    BSTEventSource_IdleInputEvent_dtor(object->member20);
    object->vtable10 = BSTEventSink_MenuOpenCloseEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSIdleInputWatcher_scalar_deleting_dtor

// @f4 0x1409e67e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_IdleInputEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_IdleInputEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_IdleInputEvent_BSTArrayHeapAllocator_Add

// @f4 0x1409e6840  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_IdleInputEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_IdleInputEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_IdleInputEvent

// @f4 0x1409e6880  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_IdleInputEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkIdleInputEvent;  // BSTEventSink<IdleInputEvent>

// BSTArray<BSTEventSink<IdleInputEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkIdleInputEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkIdleInputEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_IdleInputEvent_BSTArrayHeapAllocator_Clear

// @f4 0x1409e68e0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_IdleInputEvent_BSTArrayHeapAllocator_MoveItems {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_BSTEventSink_IdleInputEvent_BSTArrayHeapAllocator_MoveItems(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_BSTEventSink_IdleInputEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x1409e6910  bscore/bstevent.h:207
namespace ns_BSTEventSource_IdleInputEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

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
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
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

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_IdleInputEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_IdleInputEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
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
            if (sink->ProcessEvent(arEvent, this)) {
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
}   // namespace ns_BSTEventSource_IdleInputEvent_Notify

// @f4 0x1409e6c50  bscore/BSTArray.inl:1146
void BSTArray_BSTEventSink_IdleInputEvent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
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
