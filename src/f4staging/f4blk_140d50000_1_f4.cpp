// src/f4staging/f4blk_140d50000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x140d515e0
namespace f4m_140d515e0 {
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
class HUDSubtitleDisplayEvent;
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

// The value of HUDSubtitleDisplayEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedStringCS)
struct HUDSubtitleDisplayData {
    BSFixedStringCS first;
    BSFixedStringCS second;
};
template <>
struct BSTValueEventValue<HUDSubtitleDisplayEvent> {
    typedef HUDSubtitleDisplayData Type;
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
    // BSTValueEventSource<HUDSubtitleDisplayEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void FUN_140d4b150();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<HUDSubtitleDisplayEvent>::ProcessEvent(const BSTValueRequestEvent<HUDSubtitleDisplayEvent>& event, BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<HUDSubtitleDisplayEvent> >* requester = event.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<HUDSubtitleDisplayEvent>(optionalValue.GetValue()), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<HUDSubtitleDisplayEvent>(), 0);
    }
    return kContinue;
}
}   // namespace f4m_140d515e0

// @f4 0x140d51870
namespace f4m_140d51870 {
struct PositionPlayerEvent
{
    enum EVENT_TYPE : int;
    EVENT_TYPE eType;
};

template <class T> class BSTEventSource;
enum BSEventNotifyControl { kContinue };

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

// Only the first of its five sink bases is needed here.
class PathManagerPositionPlayerAdapter : public BSTEventSink<PositionPlayerEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>*);
};

class BSPathManager
{
public:
    BSPathManager();
    static BSPathManager* QInstance();
    void CompleteAllBackgroundPaths();

    // Layout from the constructor (0x1424a4830): it clears 0x00, 0x08, 0x10 and the flag at 0x19.
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint8_t uiUnknown18;
    bool bUnknown19; // set on event type 1, cleared on type 2; meaning unknown
};

extern BSPathManager DAT_1458cd0a8;
extern unsigned int DAT_1458cd0c8;
void FUN_142b51850();

inline BSPathManager* BSPathManager::QInstance()
{
    if (!(DAT_1458cd0c8 & 1))
    {
        DAT_1458cd0c8 |= 1;
        new (&DAT_1458cd0a8) BSPathManager;
        atexit(FUN_142b51850);
    }
    return &DAT_1458cd0a8;
}

// Memory-context guard name is inferred.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
private:
    uint32_t previous;
};

// src: PC_PDB_2019 0x140d51870
BSEventNotifyControl PathManagerPositionPlayerAdapter::ProcessEvent(
    const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>*)
{
    MemoryContextScope context(71);
    if (arEvent.eType == 1)
    {
        BSPathManager::QInstance()->bUnknown19 = true;
    }
    else if (arEvent.eType == 2)
    {
        BSPathManager::QInstance()->CompleteAllBackgroundPaths();
        BSPathManager::QInstance()->bUnknown19 = false;
    }
    return kContinue;
}
}   // namespace f4m_140d51870
