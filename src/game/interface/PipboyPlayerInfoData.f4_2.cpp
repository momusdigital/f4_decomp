// Functions of game/interface/PipboyPlayerInfoData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTEventSink.h"

// @f4 0x140c3e6e0  bscore/BSTGlobalEvent.h:112
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct PerkPointIncreaseEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>* BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent;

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
    class EventSource<PerkPointIncreaseEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PerkPointIncreaseEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent = static_cast<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
