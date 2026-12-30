#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "shared/ShowingExperienceEvent.h"

// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;


// BSTArray<BSTEventSink<Event>*>
template <class Event>
struct BSTEventSinkArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// The sinks of one event type, and those waiting to be added or removed while it sends.  src: RTTI
template <class Event>
class BSTEventSource {
public:
    // BSTEventSource<ShowingExperienceEvent >::RegisterSink  // src: modding community (Buffout 4 PDB)
    void RegisterSink(BSTEventSink<Event>* sink);

    BSSpinLock lock;
    BSTEventSinkArray<Event> sinks;
    BSTEventSinkArray<Event> pendingRegisters;
    BSTEventSinkArray<Event> pendingUnregisters;
    bool notifying;
};

// The singleton bases: empty classes (BSTSingletonSDMBase has two bases, so it takes 8 bytes).  src: RTTI
template <class T>
struct BSTSingletonSDMOpStaticBuffer {
};

template <class T, class Buffer>
struct BSTSDMTraits {
};

template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class Buffer>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Buffer> > : BSTSDMTraits<T, Buffer>, Buffer {
};

template <class T, template <class> class Buffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Buffer<T> > > {
};

// Global events: one source for each event type, all torn down together.  src: RTTI
class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent, BSTSingletonSDMOpStaticBuffer> {
public:
    struct KillSDMEvent;
    template <class Event>
    class EventSource;

    // The source of KillSDM events.  src: modding community (Buffout 4 PDB)
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {
    };

    template <class Event>
    static void RegisterSink(BSTEventSink<Event>* sink);

    virtual ~BSTGlobalEvent();

    KillSDMEventSource killSDMSource;
};


template <class Event>
class BSTGlobalEvent::EventSource : public BSTSingletonSDM<EventSource<Event>, ::BSTSingletonSDMOpStaticBuffer>,
                                    public BSTEventSink<KillSDMEvent>,
                                    public BSTEventSource<Event> {
};

// BSTGlobalEvent::EventSource<ShowingExperienceEvent >::EventSource  // src: modding community (Buffout 4 PDB)
BSTGlobalEvent::EventSource<ShowingExperienceEvent >* BSTGlobalEvent_EventSource_ShowingExperienceEvent_ctor(void* storage,
                                                                    BSTGlobalEvent::KillSDMEventSource* killSDMSource);

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;  // the singleton
extern BSTGlobalEvent::EventSource<ShowingExperienceEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent;  // the singleton of this event's source
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingExperienceEvent[13];  // its static buffer

// src: modding community (Buffout 4 PDB)
template <>
void BSTGlobalEvent::RegisterSink<ShowingExperienceEvent >(BSTEventSink<ShowingExperienceEvent >* sink)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent = BSTGlobalEvent_EventSource_ShowingExperienceEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingExperienceEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->killSDMSource);
    }
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent->RegisterSink(sink);
}
