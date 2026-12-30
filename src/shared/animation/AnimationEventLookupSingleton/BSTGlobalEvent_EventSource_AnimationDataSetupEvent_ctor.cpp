#include "f4_common.h"
#include "BSTArray.h"
#include "BSTEventSink.h"

// The animation-data-setup event; only its name is needed here.
// src: RTTI (EventSource<AnimationDataSetupEvent>)
struct AnimationDataSetupEvent;

// The event notification result.  src: RTTI (ProcessEvent's return type)
enum BSEventNotifyControl { kContinue = 0, kStop = 1 };

template <class Event> class BSTEventSource;

// The array allocator and base constructors.  src: traced callees
extern "C" void* BSTArrayHeapAllocator_ctor(void* alloc);
extern "C" void* BSTArrayBase_ctor(void* base);
// Registers the new event source with the global event manager.  src: traced callee
extern "C" void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* mgr, void* source);
// The singleton instance pointer this source registers itself in.
// src: reasoned name (the global the event-source accessors test and cache)
extern "C" void* BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;

// The engine's spin lock for event-source lists.  The two fields are volatile
// (spin locks are polled), which is what the two separate zero stores show.
// src: reasoned name
struct SpinLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    SpinLock() : owningThread(0), lockCount(0) {}
};

// One list of event sinks: the array block and its element count.
// src: reasoned name (layout from BSTArray.h)
struct SinkList {
    BSTArrayHeapAllocator alloc;  // 0x00
    BSTArrayBase base;            // 0x10

    SinkList()
    {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

// The engine's event source: a lock, three sink lists and the notifying flag.
// src: RTTI (BSTEventSource<AnimationDataSetupEvent>)
template <class Event>
class BSTEventSource {
public:
    BSTEventSource() : lock(), sinks(), pendingRegisters(), pendingUnregisters(), notifying(false) {}

private:
    SpinLock lock;                // 0x00
    SinkList sinks;               // 0x08
    SinkList pendingRegisters;    // 0x20
    SinkList pendingUnregisters;  // 0x38
    bool notifying;               // 0x50
};

namespace BSTGlobalEvent {

// The global shutdown event the source listens for.  src: RTTI
struct KillSDMEvent {};

// The singleton storage policy, empty in this build.  src: RTTI
template <class T> struct BSTSingletonSDMOpStaticBuffer {};

// The singleton base: registers the owning object in the instance pointer.
// src: RTTI (BSTSingletonSDM/Base/Traits chain)
template <class T, class Op>
struct BSTSingletonSDM {
    uint8_t pad;  // 0x00

    BSTSingletonSDM()
    {
        if (this)
            BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent = (reinterpret_cast<char*>(this) - 8);
        else
            BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent = NULL;
    }
};

}  // namespace BSTGlobalEvent


namespace BSTGlobalEvent {

// The global event source for one event type: a shutdown-event sink and the
// event source base, both wrapped in the singleton storage.
// src: RTTI (EventSource<AnimationDataSetupEvent>)
template <class Event>
struct EventSource : BSTSingletonSDM<EventSource<Event>, BSTSingletonSDMOpStaticBuffer<EventSource<Event>>>,
                     ::BSTEventSink<KillSDMEvent>,
                     ::BSTEventSource<Event> {
    EventSource(void* mgr);

    virtual BSEventNotifyControl ProcessEvent(const KillSDMEvent& ev, ::BSTEventSource<KillSDMEvent>* src);
};

}  // namespace BSTGlobalEvent

// Builds the source, then registers it with the global event manager.
// src: reasoned name (the accessors call this to create the singleton)
template <class Event>
BSTGlobalEvent::EventSource<Event>::EventSource(void* mgr)
    : BSTSingletonSDM<EventSource<Event>, BSTGlobalEvent::BSTSingletonSDMOpStaticBuffer<EventSource<Event>>>(),
      ::BSTEventSink<KillSDMEvent>(),
      ::BSTEventSource<Event>()
{
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(mgr, this);
}

// Shutdown events are handled by the manager, not here.  src: reasoned name
template <class Event>
BSEventNotifyControl BSTGlobalEvent::EventSource<Event>::ProcessEvent(const KillSDMEvent&, ::BSTEventSource<KillSDMEvent>*)
{
    return kContinue;
}

template struct BSTGlobalEvent::EventSource<AnimationDataSetupEvent>;
