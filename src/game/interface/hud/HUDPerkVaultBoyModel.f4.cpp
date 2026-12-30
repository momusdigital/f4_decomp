// Functions of game/interface/hud/HUDPerkVaultBoyModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <type_traits>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "shared/BSTOptional.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "BSTEventSink.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/BSTValueEvent.h"
#include "BSTSingletonSDM.h"
#include "BSTEventSource.h"
#include "types/BSFixedStringCS.h"
#include "types/BGSPerk.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/HUDPerkVaultBoySwfDisplayEvent.h"

// @f4 0x140a7ad60  game/interface/hud/HUDPerkVaultBoyModel.cpp:32
namespace ns_HUDPerkVaultBoyModel_dtor {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* pData;
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

template <class T>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<T>* pSink);
};

namespace BSTGlobalEvent {

class KillSDMEventSourceBase
{
public:
    virtual ~KillSDMEventSourceBase();

    void* pOwner;
};

template <class T>
class EventSource : public KillSDMEventSourceBase
{
public:
    BSTEventSource<T> kSource;
};

}

template <class T>
class BSTOptional
{
public:
    ~BSTOptional()
    {
        if (bHasValue)
        {
            ((T*)&kStorage)->~T();
            bHasValue = false;
        }
    }

    typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type kStorage;
    bool bHasValue;
};

template <class T>
class BSTValueRequestEvent
{
};

struct HUDPerkVaultBoyData;
class HUDPerkVaultBoySwfDisplayEvent
{
public:
    BSFixedString sSwfName;
    unsigned __int64 uiData0;
    unsigned __int64 uiData1;
};

class ShowingPerkVaultBoyState
{
public:
    bool bShowing;
};

class ShowingVATSCritAnim
{
public:
    bool bShowing;
};

class ShowingDialogueSpeechChallengeAnim
{
public:
    bool bShowing;
};

extern BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent;
extern BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState;
extern BSTGlobalEvent::EventSource<ShowingVATSCritAnim>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;
extern BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;

template <class T>
struct GlobalSource;

template <>
struct GlobalSource<ShowingPerkVaultBoyState>
{
    static BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>* Get() { return BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState; }
};

template <>
struct GlobalSource<ShowingVATSCritAnim>
{
    static BSTGlobalEvent::EventSource<ShowingVATSCritAnim>* Get() { return BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim; }
};

template <>
struct GlobalSource<ShowingDialogueSpeechChallengeAnim>
{
    static BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>* Get() { return BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim; }
};

template <>
struct GlobalSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >
{
    static BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >* Get() { return BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent; }
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    virtual ~BSTValueEventSink()
    {
        BSTGlobalEvent::EventSource<T>* pSource = GlobalSource<T>::Get();
        if (pSource)
            pSource->kSource.UnregisterSink(this);
    }

    BSTOptional<T> Value;
    BSSpinLock ValueLock;
};

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
    virtual ~BSTValueEventSource()
    {
        BSTGlobalEvent::EventSource<BSTValueRequestEvent<T> >* pSource = GlobalSource<BSTValueRequestEvent<T> >::Get();
        if (pSource)
            pSource->kSource.UnregisterSink(this);
        ClearValue();
    }

    void ClearValue();

    BSTOptional<T> Value;
    BSSpinLock ValueLock;
};

template <class T, class Alloc, int N>
class BSTObjectArena;

void BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_dtor(BSTObjectArena<HUDPerkVaultBoyData, BSTObjectArenaHeapAlloc, 32>* pArena);

template <class T, class Alloc, int N>
class BSTObjectArena
{
public:
    ~BSTObjectArena()
    {
        BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_dtor(this);
    }

    void* pData[7];
};

class CountdownTimer
{
public:
    float fDuration;
    float fRemaining;
    unsigned __int64 uiStamp;
};

class HUDPerkVaultBoyModel : public BSTEventSink<HUDPerkVaultBoyData>
{
public:
    virtual ~HUDPerkVaultBoyModel();

    BSTObjectArena<HUDPerkVaultBoyData, BSTObjectArenaHeapAlloc, 32> DisplayDataA;
    BSTValueEventSource<HUDPerkVaultBoySwfDisplayEvent> CurrentPerkVB;
    BSTValueEventSink<ShowingPerkVaultBoyState> HUDShowingVaultBoy;
    BSTValueEventSink<ShowingVATSCritAnim> VATSShowingAnim;
    BSTValueEventSink<ShowingDialogueSpeechChallengeAnim> ShowingSpeechChallenge;
    CountdownTimer CooldownTimer;
    BSSpinLock DataLock;
};

// src: PC_PDB_2019 0x140a7ad60
HUDPerkVaultBoyModel::~HUDPerkVaultBoyModel()
{
    BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>* pSource = BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
    if (pSource)
        pSource->kSource.UnregisterSink(this);
}
}   // namespace ns_HUDPerkVaultBoyModel_dtor

// @f4 0x140a7cbe0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct HUDPerkVaultBoyData;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;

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
    class EventSource<HUDPerkVaultBoyData> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDPerkVaultBoyData> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = static_cast<BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor

// @f4 0x140a7cc90  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ShowingDialogueSpeechChallengeAnim;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;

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
    class EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7cd40  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ShowingVATSCritAnim;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;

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
    class EventSource<BSTValueRequestEvent<ShowingVATSCritAnim> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<ShowingVATSCritAnim> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor

// @f4 0x140a7cdf0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ShowingDialogueSpeechChallengeAnim;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;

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
    class EventSource<ShowingDialogueSpeechChallengeAnim> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ShowingDialogueSpeechChallengeAnim> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim = static_cast<BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_ctor

// @f4 0x140a7cea0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ShowingVATSCritAnim;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ShowingVATSCritAnim>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;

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
    class EventSource<ShowingVATSCritAnim> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ShowingVATSCritAnim> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim = static_cast<BSTGlobalEvent::EventSource<ShowingVATSCritAnim>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ShowingVATSCritAnim>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor

// @f4 0x140a7d830  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_dtor {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);



// src: modding community (Buffout 4 PDB)

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_operator_assign(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_operator_assign(const BSFixedString& other);

    void* data;
};

// The value of HUDPerkVaultBoySwfDisplayEvent: a string and 16 bytes of plain data.  src: modding community (Buffout
// 4 PDB, name); layout src: reasoned (one BSFixedString destroyed, 24 bytes before the flag)
struct HUDPerkVaultBoyData {
    BSFixedString name;
    uint32_t pad08;
    uint32_t pad0C;
    uint32_t pad10;
    uint32_t pad14;
};
template <>
struct BSTValueEventValue<HUDPerkVaultBoySwfDisplayEvent> {
    typedef HUDPerkVaultBoyData Type;
};


// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    // BSTEventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<Event>* sink);
};

namespace BSTGlobalEvent {
// A global event source: an event source that goes away with the data model.  src: modding community (Buffout 4 PDB)
template <class Event>
class EventSource {
public:
    uint8_t pad00[0x10];
    BSTEventSource<Event> source;  // src: reasoned (+0x10)
};
}

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};


// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    ~BSTValueEventSource();
    // BSTValueEventSource<HUDPerkVaultBoySwfDisplayEvent>::ClearValue  // src: modding community (Buffout 4 PDB)
    void ClearValue();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// The global source of value requests for HUDPerkVaultBoySwfDisplayEvent, when it exists.  src: reasoned
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent;

// Stops answering requests and announces that the value is gone.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSource<HUDPerkVaultBoySwfDisplayEvent>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent->source.UnregisterSink(this);
    }
    ClearValue();
}
}   // namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_dtor

// @f4 0x140a7de70
namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140a7de70
// Game/Interface/HUD/HUDPerkVaultBoyModel.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Layout from BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>'s constructor (0x140a6bd20).  src: modding community (names)
template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* pSink);

    struct SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    };

    BSSpinLock kLock;
    SinkArray SinksA;
    SinkArray PendingRegisterA;
    SinkArray PendingUnregisterA;
    bool bNotifying;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};


template <class Traits>
struct BSTSingletonSDMBase : public Traits
{
};

template <class T, class Policy>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Policy> >, public Policy
{
};

namespace BSTGlobalEvent
{
    struct KillSDMEvent;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent>,
                        public BSTSingletonSDM<EventSource<Event>, BSTSingletonSDMOpStaticBuffer<EventSource<Event> > >
    {
    public:
        static EventSource* GetInstance();

        BSTEventSource<Event> kSource;
    };

    template <class Event>
    inline void UnregisterSink(BSTEventSink<Event>* pSink)
    {
        if (EventSource<Event>* pSource = EventSource<Event>::GetInstance())
            pSource->kSource.UnregisterSink(pSink);
    }
}

// The value type's layout is from BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData's copy
// constructor (0x140a780f0): a string, an 8-byte value and three bytes.  Its member names are placeholders (the real ones are not known).

struct HUDPerkVaultBoyData
{
    BSFixedString strSwfName;
    BGSPerk* pPerk;
    bool bShow;
    bool bPlaySound;
    bool bAnimate;
};

class HUDPerkVaultBoySwfDisplayEvent
{
public:
    typedef HUDPerkVaultBoyData ValueType;
};

template <class Event>
class BSTValueRequestEvent
{
};

// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >'s singleton pointer
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent;

template <>
inline BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >* BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >::GetInstance()
{
    return BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent;
}

template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> >
{
public:
    virtual ~BSTValueEventSource()
    {
        BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<Event> >(this);
        ClearValue();
    }

    void ClearValue();

    BSTOptional<typename Event::ValueType> OptionalValue;
    BSSpinLock DataLock;
};

// BSTValueEventSource<HUDPerkVaultBoySwfDisplayEvent>::`scalar deleting destructor'
void* BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_scalar_deleting_dtor(BSTValueEventSource<HUDPerkVaultBoySwfDisplayEvent>* p, unsigned int uiFlags)
{
    p->BSTValueEventSource<HUDPerkVaultBoySwfDisplayEvent>::~BSTValueEventSource();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_scalar_deleting_dtor

// @f4 0x140a7fc80  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 BGSSoundDescriptorForm

// What the perk Vault Boy shows.  src: PC_PDB_2019 HUDPerkVaultBoyData
struct HUDPerkVaultBoyData {
    BSFixedString SwfName;
    const BGSSoundDescriptorForm* pSoundForm;
    bool VATSCritAppliedAnim;
    bool VATSCritFilledAnim;
    bool DialogueSpeechChallengeAnim;
};

// An optional value in aligned storage.  src: PC_PDB_2019 BSTOptional<HUDPerkVaultBoyData> (layout);
// f4decomp_symbols.json (BSTOptional::Create, BSTOptional::DestructValue)
template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const T& aValue) : hasValue(false) { Create(aValue); }
    ~BSTOptional() { DestructValue(); }

    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }

private:
    void Create(const T& aValue)
    {
        new (&AlignedBuffer) T(aValue);
        hasValue = true;
    }
    void DestructValue()
    {
        if (hasValue) {
            Value().~T();
        }
    }

public:
    std::_Align_type<double, sizeof(T)> AlignedBuffer;
    bool hasValue;
};

// An event that carries an optional value.  src: PC_PDB_2019 BSTValueEvent<HUDPerkVaultBoyData>
template <class T>
class BSTValueEvent {
public:
    BSTValueEvent() {}
    BSTValueEvent(const T& aValue) : OptionalValue(aValue) {}

    BSTOptional<T> OptionalValue;
};

// Sent to show a perk Vault Boy animation.  src: PC_PDB_2019 HUDPerkVaultBoySwfDisplayEvent
class HUDPerkVaultBoySwfDisplayEvent : public BSTValueEvent<HUDPerkVaultBoyData> {
public:
    HUDPerkVaultBoySwfDisplayEvent() {}
    HUDPerkVaultBoySwfDisplayEvent(const HUDPerkVaultBoyData& aValue) : BSTValueEvent<HUDPerkVaultBoyData>(aValue) {}
};

// Asks a value event source to send its current value to one sink.  src: PC_PDB_2019 BSTValueRequestEvent
template <class T>
class BSTValueRequestEvent {
public:
    BSTEventSink<T>& rValueEventSink;
};

// The source of the perk Vault Boy's value.  src: PC_PDB_2019 (BSTValueEventSource<HUDPerkVaultBoySwfDisplayEvent>)
class Unknown_ValueEventSource : public BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > {
public:
    // ProcessEvent.  src: PC_PDB_2019 0x140a7fc80
    BSEventNotifyControl BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ProcessEvent(const BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >*);

    BSTOptional<HUDPerkVaultBoyData> OptionalValue;
    BSSpinLock DataLock;
};

// Sends the current value, or none, to the sink that asked for it.
// src: PC_PDB_2019 0x140a7fc80
BSEventNotifyControl Unknown_ValueEventSource::BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ProcessEvent(const BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >*)
{
    BSAutoLock<BSSpinLock> guard(DataLock);
    BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>& rSink = arEvent.rValueEventSink;
    if (OptionalValue.hasValue) {
        rSink.ProcessEvent(HUDPerkVaultBoySwfDisplayEvent(OptionalValue.Value()), nullptr);
    } else {
        rSink.ProcessEvent(HUDPerkVaultBoySwfDisplayEvent(), nullptr);
    }
    return BSEventNotify_Continue;
}
}   // namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ProcessEvent
