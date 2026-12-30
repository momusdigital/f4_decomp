// Functions of game/interface/hud/HUDRadiationModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "shared/BSStaticStringT.h"
#include "BSTEventSink.h"
#include "shared/BSTValueRequestEvent.h"
#include "types/PlayerRadiationDamageData.h"
#include "types/CurrentRadsDisplayMagnitude.h"
#include "types/CurrentRadsPercentOfLethal.h"
#include "types/CurrentRadiationSourceCount.h"
#include "types/CountdownTimer.h"

// @f4 0x140aaa290  game/interface/hud/HUDRadiationModel.cpp:169
namespace ns_HUDRadiationModel_dtor {
// src: PC_PDB_2019 0x140aaa290 (Game/Interface/HUD/HUDRadiationModel.cpp)
// HUDRadiationModel::~HUDRadiationModel: unregisters from the end-load-game and active-effect events, then destroys the
// damage arrays, the value event sources and the sound threshold array.

// BSTArrayBase::~BSTArrayBase (not declared in BSTArray.h yet)
void BSTArrayBase_dtor(BSTArrayBase* apArray);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};


template <>
BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> >::~BSTArray();

// src: PC_PDB_2019 (BSTEventSink<T>)
template <class T>
class BSTEventSource;

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const T& aEvent, BSTEventSource<T>* apSource) = 0;
};

// src: PC_PDB_2019 (BSTEventSource<T>, reduced)
template <class T>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<T>* apSink);
};

struct EndLoadGameEvent;

// src: PC_PDB_2019 (BSTGlobalEvent::EventSource<T>: the global event's source after its vtable and lock)
class EndLoadGameEventSource
{
public:
    void* pVtable;                               // 00
    char unk08[0x10 - 0x08];
    BSTEventSource<EndLoadGameEvent> kSource;    // 10
};

// BSTGlobalEvent::EventSource<EndLoadGameEvent>::pInstance
extern EndLoadGameEventSource* BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent;

// src: PC_PDB_2019
struct PlayerActiveEffectChanged
{
    struct Event;
};

// PlayerActiveEffectChanged::UnregisterSink (not bound yet)
void PlayerActiveEffectChanged_UnregisterSink(BSTEventSink<PlayerActiveEffectChanged::Event>* apSink);

// src: PC_PDB_2019 (BSTValueEventSource<T>)
template <class T>
class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();

    char unk08[0x18 - 0x08];
};





// src: PC_PDB_2019
class HUDRadiationModel : public BSTEventSink<PlayerActiveEffectChanged::Event>, public BSTEventSink<EndLoadGameEvent>
{
public:
    virtual ~HUDRadiationModel();
    virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event& aEvent,
                                              BSTEventSource<PlayerActiveEffectChanged::Event>* apSource);
    virtual BSEventNotifyControl ProcessEvent(const EndLoadGameEvent& aEvent, BSTEventSource<EndLoadGameEvent>* apSource);

    BSStaticStringT<22> CurrentRadiationSoundString;                                     // 010
    BSTSmallArray<float, 26> RadSoundTierThresholds;                                     // 038
    BSTValueEventSource<CurrentRadsDisplayMagnitude> PerFrameRadsDosage;                 // 0b0
    BSTValueEventSource<CurrentRadsPercentOfLethal> CurrentPlayerRadsPercent;            // 0c8
    BSTValueEventSource<CurrentRadiationSourceCount> EnvironmentalRadiationSourceCount;  // 0e0
    BSTSmallArray<PlayerRadiationDamageData, 16> EnvironmentalDamageA;                   // 0f8
    BSTSmallArray<PlayerRadiationDamageData, 16> IngestionDamageA;                       // 188
    CountdownTimer RadsSoundTimer;                                                       // 218
    CountdownTimer RadWarningDisplayTimer;                                               // 230
    CountdownTimer IngestionRadiationTimer;                                              // 248
    BSSoundHandle RadsSoundHndl;                                                         // 260
    unsigned int CurrSoundTier;                                                          // 268
    BSSpinLock RadiationDamageArrayLock;                                                 // 26c
};

HUDRadiationModel::~HUDRadiationModel()
{
    if (BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent)
        BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent->kSource.UnregisterSink(this);
    PlayerActiveEffectChanged_UnregisterSink(this);
}
}   // namespace ns_HUDRadiationModel_dtor

// @f4 0x140aad3f0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_CurrentRadiationSourceCount_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct CurrentRadiationSourceCount;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount;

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
    class EventSource<CurrentRadiationSourceCount> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<CurrentRadiationSourceCount> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount = static_cast<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_CurrentRadiationSourceCount_ctor

// @f4 0x140aad4a0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_CurrentRadiationSourceCount {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct CurrentRadiationSourceCount;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount;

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
    class EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_CurrentRadiationSourceCount
