// src/f4staging/f4blk_140a20000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x140a2a1a0
namespace f4m_140a2a1a0 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { FUN_1400244d0(lock, 0); }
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
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class DirectionalHitIndicatorResultEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { FUN_141b42770(other); }
    ~BSFixedStringCS() { FUN_141b427e0(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return FUN_141b42850(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& FUN_141b42850(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void FUN_141b42770(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void FUN_141b427e0();

    void* data;
};

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// The indicators to show: an array of plain items.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned (a BSTArray whose items need no destructor)
struct HUDDirectionalHitIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HUDDirectionalHitIndicatorDataArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

template <>
struct BSTValueEventValue<DirectionalHitIndicatorResultEvent> {
    typedef HUDDirectionalHitIndicatorDataArray Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void ClearValue();
    // BSTValueEventSource<DirectionalHitIndicatorResultEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void FUN_140a29f10();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces that there is none.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<DirectionalHitIndicatorResultEvent>::ClearValue()
{
    BSAutoLock locker(dataLock);
    optionalValue.Reset();
    FUN_140a29f10();
}
}   // namespace f4m_140a2a1a0

// @f4 0x140a2a8b0
namespace f4m_140a2a8b0 {
void FUN_141b10fc0(BSTArrayBase* apThis);              // BSTArrayBase::~BSTArrayBase
void FUN_141b11250(BSTArrayHeapAllocator* apThis);     // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

enum BSEventNotifyControl { BSEventNotifyControl_Continue = 0, BSEventNotifyControl_Stop = 1 };

struct HUDDirectionalHitIndicatorData {
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(const BSTArray& arOther);
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(static_cast<BSTArrayBase*>(this));
        FUN_141b11250(static_cast<Allocator*>(this));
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

template <class Event> class BSTEventSource;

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
}   // namespace f4m_140a2a8b0
