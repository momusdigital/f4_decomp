// Functions of game/interface/UIBlurManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"

// @f4 0x1412b8240  game/interface/UIBlurManager.cpp:20
namespace ns_UIBlurManager_ctor {
namespace DefaultObjectsReadyEvent {
struct Event;
}
struct BlurEvent;


class UIBlurManager;
extern UIBlurManager* BSTSingletonSDMBase_pinstanceS_UIBlurManager;

// Makes the one instance of a class known.  src: RTTI
template <class T>
struct BSTSingletonSDM {
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_UIBlurManager = static_cast<T*>(this); }

    uint8_t unk00;
};

// Where blur events are sent from; sinks are kept from +0x10 on.
struct BlurEventSource {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t sinks;
};

// The owner the blur event source is created for.
struct EventOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t allocator;
};

extern BlurEventSource* BSTSingletonSDMBase_pinstanceS_BlurEvent;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_BlurEvent;
extern EventOwner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

BlurEventSource* BSTGlobalEvent_EventSource_BlurEvent_ctor(uint64_t* storage, uint64_t* allocator);
void BSTEventSource_BlurEvent_RegisterSink(uint64_t* sinks, BSTEventSink<BlurEvent>* sink);
void DefaultObjectsReadyEvent_RegisterSink(BSTEventSink<DefaultObjectsReadyEvent::Event>* sink);

// The source of blur events, created on first use.
inline BlurEventSource* GetBlurEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BlurEvent) {
        BSTSingletonSDMBase_pinstanceS_BlurEvent = BSTGlobalEvent_EventSource_BlurEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BlurEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->allocator);
    }
    return BSTSingletonSDMBase_pinstanceS_BlurEvent;
}

// Keeps track of how many things ask for the interface to be blurred.  src: RTTI
class UIBlurManager : public BSTSingletonSDM<UIBlurManager>,
                      public BSTEventSink<DefaultObjectsReadyEvent::Event>,
                      public BSTEventSink<BlurEvent> {
public:
    UIBlurManager();

    uint64_t pBlurEffect;
    uint32_t blurCount;
};

UIBlurManager::UIBlurManager() : blurCount(0)
{
    DefaultObjectsReadyEvent_RegisterSink(this);
    BSTEventSource_BlurEvent_RegisterSink(&GetBlurEventSource()->sinks, this);
}
}   // namespace ns_UIBlurManager_ctor

// @f4 0x1412b8890  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_BlurEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct BlurEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BlurEvent>* BSTSingletonSDMBase_pinstanceS_BlurEvent;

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
    class EventSource<BlurEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BlurEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BlurEvent = static_cast<BSTGlobalEvent::EventSource<BlurEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BlurEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_BlurEvent_ctor
