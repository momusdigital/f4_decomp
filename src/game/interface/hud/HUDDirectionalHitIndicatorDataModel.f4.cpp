// Functions of game/interface/hud/HUDDirectionalHitIndicatorDataModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <type_traits>
#include "Setting.h"
#include "Actor.h"
#include "shared/ActorHandle.h"
#include "BSTEventSink.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/BSTValueEvent.h"
#include "BSTEventSource.h"
#include "shared/ArrayEqualFunctor.h"
#include "types/BSFixedStringCS.h"
#include "types/HUDDirectionalHitIndicatorData.h"
#include "types/DirectionalHitIndicatorResultEvent.h"

// @f4 0x140a26e60  game/interface/hud/HUDDirectionalHitIndicatorDataModel.cpp:39
namespace ns_HUDDirectionalHitIndicatorDataModel_dtor {
// src: PC_PDB_2019 0x140a26e60
// HUDDirectionalHitIndicatorDataModel::~HUDDirectionalHitIndicatorDataModel()
// (Game/Interface/HUD/HUDDirectionalHitIndicatorDataModel.cpp): stops listening for HUD mode changes and hit events,
// then frees the valid HUD modes, the queued hit sources and the indicator event source.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* pData;   // 00
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data) {
            unsigned int count = size;
            T* items = (T*)data;
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// src: PC_PDB_2019 (BSTEventSink<T>, reduced)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// src: PC_PDB_2019 (BSTEventSource<T>, reduced)
template <class T>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<T>* apSink);
};

// src: PC_PDB_2019 (BSTGlobalEvent, reduced)
class BSTGlobalEvent
{
public:
    template <class T>
    class EventSource
    {
    public:
        char unk00[0x10];
        BSTEventSource<T> Source;   // 10
    };
};

struct HUDModeEvent;
class TESHitEvent;

extern BSTGlobalEvent::EventSource<HUDModeEvent>* BSTSingletonSDMBase_pinstanceS_HUDModeEvent;   // BSTGlobalEvent::EventSource<HUDModeEvent>::pinstanceS

// src: PC_PDB_2019 (TESObjectREFR_Events::UnregisterForHit)
void TESObjectREFR_Events_UnregisterForHit(BSTEventSink<TESHitEvent>* apSink);

// src: PC_PDB_2019 (BSTValueEventSource<T>, reduced: 0x30 bytes, out-of-line virtual destructor)
template <class T>
class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();

    char unk08[0x30 - 0x08];
};

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};



// src: PC_PDB_2019 (HUDModes)
class HUDModes : public BSTArray<BSFixedString>
{
};

// src: PC_PDB_2019 (HUDDirectionalHitIndicatorDataModel)
class HUDDirectionalHitIndicatorDataModel : public BSTEventSink<HUDModeEvent>, public BSTEventSink<TESHitEvent>
{
public:
    virtual ~HUDDirectionalHitIndicatorDataModel();

    BSTValueEventSource<DirectionalHitIndicatorResultEvent> CurrentDirectionalHitIndicators;   // 10
    BSTArray<BSTTuple<unsigned __int64, ActorHandle> > QueuedHitSourcesA;                     // 40
    HUDModes ValidHUDModes;                                                                    // 58
};

HUDDirectionalHitIndicatorDataModel::~HUDDirectionalHitIndicatorDataModel()
{
    if (BSTSingletonSDMBase_pinstanceS_HUDModeEvent)
        BSTSingletonSDMBase_pinstanceS_HUDModeEvent->Source.UnregisterSink(this);
    TESObjectREFR_Events_UnregisterForHit(this);
}
}   // namespace ns_HUDDirectionalHitIndicatorDataModel_dtor

// @f4 0x140a28d70  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_HUDModeEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct HUDModeEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDModeEvent>* BSTSingletonSDMBase_pinstanceS_HUDModeEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<HUDModeEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDModeEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_HUDModeEvent = static_cast<BSTGlobalEvent::EventSource<HUDModeEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDModeEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDModeEvent_ctor

// @f4 0x140a28e20  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_DirectionalHitIndicatorResultEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class DirectionalHitIndicatorResultEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_DirectionalHitIndicatorResultEvent

// @f4 0x140a28ed0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_DirectionalHitIndicatorResultEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class DirectionalHitIndicatorResultEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<DirectionalHitIndicatorResultEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<DirectionalHitIndicatorResultEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent = static_cast<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_DirectionalHitIndicatorResultEvent_ctor

// @f4 0x140a29500  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_DirectionalHitIndicatorResultEvent_dtor {
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Result event payload: an array of hit indicator results.  src: RTTI (class key)
class DirectionalHitIndicatorResultEvent
{
public:
    ~DirectionalHitIndicatorResultEvent()
    {
        if (results.data)
        {
            results.Deallocate();
            resultCount.size = 0;
        }
        BSTArrayBase_dtor(&resultCount);
        BSTArrayHeapAllocator_dtor(&results);
    }

    BSTArrayHeapAllocator results;
    BSTArrayBase resultCount;
};


// src: RTTI (class key)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, void* source) = 0;
};

// Storage for the most recent value, constructed only while hasValue is set.  src: reasoned name
template <class T>
struct BSTValueEventSlot
{
    ~BSTValueEventSlot()
    {
        if (hasValue)
        {
            reinterpret_cast<T*>(storage)->~T();
            hasValue = false;
        }
    }

    uint64_t storage[(sizeof(T) + 7) / 8];
    bool hasValue;
};

// The request event source the value source registers with.
struct ValueRequestSource
{
    uint8_t unk00;
};

// Owner of the hit indicator request source.
struct HitIndicatorRequestOwner
{
    void* unk00;
    void* unk08;
    ValueRequestSource requests;
};

extern HitIndicatorRequestOwner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent;

void BSTEventSource_UnregisterSink_DirectionalHitIndicatorResultEvent(ValueRequestSource* source, void* sink);
void BSTValueEventSource_DirectionalHitIndicatorResultEvent_ClearValue(void* valueSource);

// src: RTTI (vtable ??_7?$BSTValueEventSource@VDirectionalHitIndicatorResultEvent@@@@6B@)
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
    ~BSTValueEventSource();
    int ProcessEvent(const BSTValueRequestEvent<T>& event, void* source);

    BSTValueEventSlot<T> value;
};

// Unregisters from the request source and resets the source; the stored value is destroyed afterwards.
// src: RTTI (vtable ??_7?$BSTValueEventSource@VDirectionalHitIndicatorResultEvent@@@@6B@)
template <>
BSTValueEventSource<DirectionalHitIndicatorResultEvent>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent)
        BSTEventSource_UnregisterSink_DirectionalHitIndicatorResultEvent(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent->requests, this);
    BSTValueEventSource_DirectionalHitIndicatorResultEvent_ClearValue(this);
}
}   // namespace ns_BSTValueEventSource_DirectionalHitIndicatorResultEvent_dtor

// @f4 0x140a2a1a0  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_DirectionalHitIndicatorResultEvent_ClearValue {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class DirectionalHitIndicatorResultEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The indicators to show: an array of plain items.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned (a BSTArray whose items need no destructor)
struct HUDDirectionalHitIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HUDDirectionalHitIndicatorDataArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

template <>
struct BSTValueEventValue<DirectionalHitIndicatorResultEvent> {
    typedef HUDDirectionalHitIndicatorDataArray Type;
};


// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};




// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void ClearValue();
    // BSTValueEventSource<DirectionalHitIndicatorResultEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces that there is none.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<DirectionalHitIndicatorResultEvent>::ClearValue()
{
    BSAutoLock locker(dataLock);
    optionalValue.Reset();
    BroadcastEvent();
}
}   // namespace ns_BSTValueEventSource_DirectionalHitIndicatorResultEvent_ClearValue

// @f4 0x140a2a8b0  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_DirectionalHitIndicatorResultEvent_ProcessEvent {
void BSTArrayBase_dtor(BSTArrayBase* apThis);              // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);     // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

enum BSEventNotifyControl { BSEventNotifyControl_Continue = 0, BSEventNotifyControl_Stop = 1 };


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(const BSTArray& arOther);
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};
typedef BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator> HUDDirectionalHitIndicatorDataArray;

template <class T>
class BSTOptional {
public:
    BSTOptional() : bHasValue(false) {}
    BSTOptional(const T& arValue) : bHasValue(false) {
        new (kStorage) T(arValue);
        bHasValue = true;
    }
    ~BSTOptional() {
        if (bHasValue)
            reinterpret_cast<T*>(kStorage)->~T();
    }
    bool HasValue() const { return bHasValue; }
    const T& Value() const { return *reinterpret_cast<const T*>(kStorage); }
    __declspec(align(8)) char kStorage[sizeof(T)];   // 00
    bool bHasValue;                                  // 18
};

struct DirectionalHitIndicatorResultEvent {
    typedef HUDDirectionalHitIndicatorDataArray ValueType;
};

template <class Event>
class BSTValueEvent {
public:
    BSTValueEvent() {}
    BSTValueEvent(const typename Event::ValueType& arValue) : OptionalValue(arValue) {}
    BSTOptional<typename Event::ValueType> OptionalValue;
};


template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

template <class Event>
class BSTValueEventSink : public BSTEventSink<BSTValueEvent<Event> > {
};

template <class Event>
class BSTValueRequestEvent {
public:
    BSTValueEventSink<Event>& rValueEventSink;
};

template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    virtual BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& arEvent, BSTEventSource<BSTValueRequestEvent<Event> >*);
    BSTOptional<typename Event::ValueType> OptionalValue;   // 08
    BSSpinLock DataLock;                                    // 28
};

// src: PC_PDB_2019 0x140a2a8b0
template <>
BSEventNotifyControl BSTValueEventSource<DirectionalHitIndicatorResultEvent>::ProcessEvent(const BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >*) {
    BSAutoLock<BSSpinLock> kLocker(DataLock);
    BSTValueEventSink<DirectionalHitIndicatorResultEvent>& rSink = arEvent.rValueEventSink;
    if (OptionalValue.HasValue()) {
        BSTValueEvent<DirectionalHitIndicatorResultEvent> kEvent(OptionalValue.Value());
        rSink.ProcessEvent(kEvent, 0);
    } else {
        BSTValueEvent<DirectionalHitIndicatorResultEvent> kEvent;
        rSink.ProcessEvent(kEvent, 0);
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTValueEventSource_DirectionalHitIndicatorResultEvent_ProcessEvent

// @f4 0x140a2b1e0  bscore/BSTOptional.h:275
namespace ns_BSTOptional_HUDDirectionalHitIndicatorDataArray_SetValueIfDifferent {
// HUDDirectionalHitIndicatorDataModel.cpp: BSTOptional<T>::SetValueIfDifferent.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray(const BSTArray& arRhs);

    const T& operator[](uint32_t i) const { return static_cast<const T*>(this->data)[i]; }

    BSTArray& operator=(const BSTArray& arRhs)
    {
        arRhs.CopyTo(*this);
        return *this;
    }

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDest) const;
};


// The header template's body (out of line in the game, 0x140a318f0). Its body being visible in the unit is what gives
// SetValueIfDifferent the game's register choice (this in rdi, the result in bl).
template <class T, class Functor, class Allocator1, class Allocator2>
bool CompareArrays(const BSTArray<T, Allocator1>& arLeft, const BSTArray<T, Allocator2>& arRight, const Functor& arFunctor)
{
    uint32_t uiSize = arLeft.size;
    if (arRight.size != uiSize)
        return false;
    bool bEqual = true;
    for (uint32_t i = 0; i < uiSize && bEqual; ++i)
        bEqual = arFunctor(arLeft[i], arRight[i]);
    return bEqual;
}

struct HUDDirectionalHitIndicatorData
{
    bool operator==(const HUDDirectionalHitIndicatorData& arRhs) const { return fX == arRhs.fX && fY == arRhs.fY; }

    float fX;   // 00
    float fY;   // 04
};

class HUDDirectionalHitIndicatorDataArray
{
public:
    bool operator==(const HUDDirectionalHitIndicatorDataArray& arRhs) const
    {
        return CompareArrays(ActiveDirectionalHitsA, arRhs.ActiveDirectionalHitsA, ArrayEqualFunctor<HUDDirectionalHitIndicatorData, HUDDirectionalHitIndicatorData>());
    }

    BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator> ActiveDirectionalHitsA;   // 00
};

template <class T>
class BSTOptional
{
public:
    bool HasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    bool operator==(const T& arValue) const { return hasValue && arValue == QValue(); }

    bool SetValueIfDifferent(const T& arValue);

    std::_Align_type<double, sizeof(T)> AlignedBuffer;   // 00
    bool                                 hasValue;        // 18
};

// src: PC_PDB_2019 0x140a2b1e0
template <>
bool BSTOptional<HUDDirectionalHitIndicatorDataArray>::SetValueIfDifferent(const HUDDirectionalHitIndicatorDataArray& arValue)
{
    bool bDifferent = !(*this == arValue);
    if (bDifferent)
        SetValue(arValue);
    return bDifferent;
}
}   // namespace ns_BSTOptional_HUDDirectionalHitIndicatorDataArray_SetValueIfDifferent

// @f4 0x142a79a10  game/interface/hud/HUDDirectionalHitIndicatorDataModel.cpp:28
namespace ns_init_uDirectionalHitIndicatorLifespan {
// src: PC_PDB_2019 0x142a79a10: uDirectionalHitIndicatorLifespan. One definition, two functions: its dynamic initializer 0x142a79a10 and its atexit
// destructor 0x142bc8830.
SettingT<GameSettingCollection> uDirectionalHitIndicatorLifespan("uDirectionalHitIndicatorLifespan", 1000u);
}   // namespace ns_init_uDirectionalHitIndicatorLifespan

// @f4 0x142bc8830
// src: PC_PDB_2019 0x142a79a10: uDirectionalHitIndicatorLifespan. One definition, two functions: its dynamic initializer 0x142a79a10 and its atexit
// destructor 0x142bc8830.
SettingT<GameSettingCollection> uDirectionalHitIndicatorLifespan("uDirectionalHitIndicatorLifespan", 1000u);
