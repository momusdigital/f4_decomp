// src/f4staging/f4blk_140a30000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x140a33860
namespace f4m_140a33860 {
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
class ExplosiveIndicatorResultEvent;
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
struct HUDExplosiveIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HUDExplosiveIndicatorDataArray()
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
struct BSTValueEventValue<ExplosiveIndicatorResultEvent> {
    typedef HUDExplosiveIndicatorDataArray Type;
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
    // BSTValueEventSource<ExplosiveIndicatorResultEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void FUN_140a33630();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces that there is none.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<ExplosiveIndicatorResultEvent>::ClearValue()
{
    BSAutoLock locker(dataLock);
    optionalValue.Reset();
    FUN_140a33630();
}
}   // namespace f4m_140a33860

// @f4 0x140a33ea0
namespace f4m_140a33ea0 {
// src: PC_PDB_2019 0x140a33ea0

class ExplosiveIndicatorResultEvent;

// One explosive entry of the indicator data; this source only moves the array, never the entry.
class HUDExplosiveIndicatorData
{
};

// The array base and its allocator are in the shared header; the template itself is not,
// so its destructor is written here. The constructors and the base's destructor are out of line.
void FUN_141b10fc0(void* arrayBase);
void FUN_141b11250(void* arrayAllocator);

template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data)
        {
            T* pItem = static_cast<T*>(data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                pItem[i].~T();
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(static_cast<BSTArrayBase*>(this));
        FUN_141b11250(static_cast<Alloc*>(this));
    }
};

// The indicator data a value source caches: one heap array of explosive entries. The PDB does
// not name this class, and its copy constructor is out of line at 0x140a32570.
class Unknown140a32570
{
public:
    Unknown140a32570() {}
    Unknown140a32570(const Unknown140a32570& arOther);      // 0x140a32570

    BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator> ActiveExplosivesA;    // 0x00
};

// A value that is built in place and destroyed only while it is present.
template <class T>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue)
        {
            GetValue().~T();
            hasValue = false;
        }
    }

    const T& GetValue() const { return *reinterpret_cast<const T*>(Storage); }

    __declspec(align(8)) unsigned char Storage[sizeof(T)];    // 0x00
    bool hasValue;                                            // sizeof(T)
};

// The value a sink receives: built in place, destroyed only while it is valid.
template <class T>
class BSTValueEvent
{
public:
    BSTValueEvent() : bIsValueValid(false) {}

    explicit BSTValueEvent(const T& arValue) : bIsValueValid(false)
    {
        new (Storage) T(arValue);
        bIsValueValid = true;
    }

    ~BSTValueEvent()
    {
        if (bIsValueValid)
            reinterpret_cast<T*>(Storage)->~T();
    }

    __declspec(align(8)) unsigned char Storage[sizeof(T)];    // 0x00
    bool bIsValueValid;                                      // sizeof(T)
};

enum BSEventNotifyControl { kContinue = 0, kStop = 1 };

template <class T> class BSTEventSource;

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// The sink a value is handed to.
template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const BSTValueEvent<T>& arEvent, BSTEventSource<BSTValueEvent<T>>* apSource);
};

// The request a sink makes of a value source: which sink wants the cached value.
template <class T>
class BSTValueRequestEvent
{
public:
    BSTValueEventSink<Unknown140a32570>& rValueEventSink;   // 0x00
};

// The source half of a value broadcast: caches the last value and hands it to the requester.
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T>>
{
private:
    virtual BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<T>& arEvent, BSTEventSource<BSTValueRequestEvent<T>>* apSource);

public:
    BSTOptional<Unknown140a32570> OptionalValue;    // 0x08
    BSSpinLock                    DataLock;         // 0x28
};

BSEventNotifyControl BSTValueEventSource<ExplosiveIndicatorResultEvent>::ProcessEvent(
    const BSTValueRequestEvent<ExplosiveIndicatorResultEvent>& arEvent,
    BSTEventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>* apSource)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTValueEventSink<Unknown140a32570>& sink = arEvent.rValueEventSink;

    if (OptionalValue.hasValue)
    {
        BSTValueEvent<Unknown140a32570> value(OptionalValue.GetValue());
        sink.ProcessEvent(value, 0);
    }
    else
    {
        BSTValueEvent<Unknown140a32570> value;
        sink.ProcessEvent(value, 0);
    }

    return kContinue;
}

// The one instantiation this unit needs.
template class BSTValueEventSource<ExplosiveIndicatorResultEvent>;
}   // namespace f4m_140a33ea0
