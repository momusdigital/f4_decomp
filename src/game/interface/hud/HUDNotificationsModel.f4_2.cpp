// Functions of game/interface/hud/HUDNotificationsModel in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "shared/BSTObjectArenaHeapAlloc.h"

// @f4 0x140a64ff0  game/interface/hud/HUDNotificationsModel.cpp:92
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
// src: PC_PDB_2019 0x140a64ff0
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString
{
public:
    ~BSFixedString();
    const char* pData;
};

class BSFixedStringCS
{
public:
    ~BSFixedStringCS();
    const char* pData;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* apSink);
};

template <class Event>
struct EventSourceHolder
{
    char pad00[0x10];
    BSTEventSource<Event> kSource;   // +10
};

template <class T>
class BSTOptional
{
public:
    ~BSTOptional()
    {
        if (bHasValue) {
            QValue().~T();
            bHasValue = false;
        }
    }
    T& QValue() { return *reinterpret_cast<T*>(cStorage); }
    union
    {
        char cStorage[sizeof(T)];
        void* pAlign;
    };
    bool bHasValue;
};

template <class T>
class BSTOptionalSmall
{
public:
    ~BSTOptionalSmall()
    {
        if (bHasValue)
            bHasValue = false;
    }
    T kValue;
    bool bHasValue;
};

template <class E> class BSTValueRequestEvent;
template <class E> struct GlobalSource;


struct HUDModeEvent;
struct HUDNotificationEvent;
class HUDExperienceUpdateEvent;
class ShowingFeaturedItemVaultBoyEvent;
class HasHUDMessagesEvent;
class CanDisplayNextHUDObjective;

class HUDQuestVaultBoySwfName
{
public:
    BSFixedString sSwfName;
};

class HUDObjectiveDisplayEvent
{
public:
    BSFixedStringCS sText;
    char pad08[8];
};

class HUDTutorialTextEvent
{
public:
    BSFixedString sText;
};

class HUDNotificationDisplayEvent;
class ShowingExperienceEvent;
class ExperienceMeterDisplayEvent;

extern "C" EventSourceHolder<HUDModeEvent>* BSTSingletonSDMBase_pinstanceS_HUDModeEvent;
template <> struct GlobalSource<HUDModeEvent > { static EventSourceHolder<HUDModeEvent >* Get() { return BSTSingletonSDMBase_pinstanceS_HUDModeEvent; } };
extern "C" EventSourceHolder<HUDNotificationEvent>* BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
template <> struct GlobalSource<HUDNotificationEvent > { static EventSourceHolder<HUDNotificationEvent >* Get() { return BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent; } };
extern "C" EventSourceHolder<HUDExperienceUpdateEvent>* BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent;
template <> struct GlobalSource<HUDExperienceUpdateEvent > { static EventSourceHolder<HUDExperienceUpdateEvent >* Get() { return BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent; } };
extern "C" EventSourceHolder<ShowingFeaturedItemVaultBoyEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;
template <> struct GlobalSource<ShowingFeaturedItemVaultBoyEvent > { static EventSourceHolder<ShowingFeaturedItemVaultBoyEvent >* Get() { return BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent; } };
extern "C" EventSourceHolder<HasHUDMessagesEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent;
template <> struct GlobalSource<HasHUDMessagesEvent > { static EventSourceHolder<HasHUDMessagesEvent >* Get() { return BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent; } };
extern "C" EventSourceHolder<CanDisplayNextHUDObjective>* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective;
template <> struct GlobalSource<CanDisplayNextHUDObjective > { static EventSourceHolder<CanDisplayNextHUDObjective >* Get() { return BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective; } };
extern "C" EventSourceHolder<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName;
template <> struct GlobalSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > { static EventSourceHolder<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >* Get() { return BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName; } };
extern "C" EventSourceHolder<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent;
template <> struct GlobalSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > { static EventSourceHolder<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >* Get() { return BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent; } };
extern "C" EventSourceHolder<BSTValueRequestEvent<HUDTutorialTextEvent>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent;
template <> struct GlobalSource<BSTValueRequestEvent<HUDTutorialTextEvent> > { static EventSourceHolder<BSTValueRequestEvent<HUDTutorialTextEvent> >* Get() { return BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent; } };

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    virtual ~BSTValueEventSink()
    {
        EventSourceHolder<Event>* pHolder = GlobalSource<Event>::Get();
        if (pHolder)
            pHolder->kSource.UnregisterSink(this);
    }
    BSTOptionalSmall<bool> kOptional;   // +08
    BSSpinLock kLock;                    // +0C
    char pad14[4];
};

template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> >
{
public:
    virtual ~BSTValueEventSource()
    {
        EventSourceHolder<BSTValueRequestEvent<Event> >* pHolder = GlobalSource<BSTValueRequestEvent<Event> >::Get();
        if (pHolder)
            pHolder->kSource.UnregisterSink(this);
        ClearValue();
    }
    void ClearValue();
    BSTOptional<Event> kOptional;   // +08
    BSSpinLock kLock;
};


template <>
class BSTValueEventSource<HUDNotificationDisplayEvent> : public BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> >
{
public:
    virtual ~BSTValueEventSource();
    char pad08[0x28 - 0x08];
};

template <>
class BSTValueEventSource<ShowingExperienceEvent> : public BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> >
{
public:
    virtual ~BSTValueEventSource();
    char pad08[0x18 - 0x08];
};

template <>
class BSTValueEventSource<ExperienceMeterDisplayEvent> : public BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >
{
public:
    virtual ~BSTValueEventSource();
    char pad08[0x20 - 0x08];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        T* p = static_cast<T*>(this->data);
        if (p) {
            const uint32_t uiSize = size;
            if (uiSize) {
                unsigned __int64 n = uiSize;
                do {
                    p->~T();
                    ++p;
                } while (--n);
            }
            this->Deallocate();
            size = 0;
        }
    }
};

struct HUDModes
{
    BSTArray<BSFixedString, BSTArrayHeapAllocator> ModesA;
    char pad18[8];
};

namespace nsHUDTypes
{
    struct NotificationInfo
    {
        ~NotificationInfo();
        char pad00[0x70];
    };
}

struct ExperienceModelData;

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    ~BSTObjectArena();
    void* pPad00[7];
};

struct ManualCountdownTimer
{
    float fRemaining;
    float fDuration;
    bool bRunning;
};

struct CountdownTimer
{
    char pad00[0x18];
};

struct XPChangeData
{
    char pad00[0x10];
};

namespace nsUIDebug
{
    class UIDebugLogger_NoOp
    {
    };
}

class HUDNotificationsModel :
    public BSTEventSink<HUDExperienceUpdateEvent>,
    public BSTEventSink<HUDNotificationEvent>,
    public BSTEventSink<HUDModeEvent>,
    public nsUIDebug::UIDebugLogger_NoOp
{
public:
    virtual ~HUDNotificationsModel();

    HUDModes QuestUpdateModes;                                                       // +18
    HUDModes ExperienceMeterModes;                                                   // +38
    HUDModes TutorialTextModes;                                                      // +58
    HUDModes MessagesModes;                                                          // +78
    BSTArray<nsHUDTypes::NotificationInfo, BSTArrayHeapAllocator> NotificationsA;    // +98
    BSSpinLock NotificationsArrayLock;                                               // +B0
    BSTValueEventSource<HUDTutorialTextEvent> TutorialText;                          // +B8
    BSTValueEventSource<HUDObjectiveDisplayEvent> CurrentObjective;                  // +D8
    BSTValueEventSource<HUDQuestVaultBoySwfName> CurrentQuestVaultBoy;               // +100
    BSTValueEventSource<HUDNotificationDisplayEvent> CurrentNotification;            // +120
    BSTValueEventSource<ShowingExperienceEvent> ShowingExperience;                   // +148
    BSTValueEventSink<CanDisplayNextHUDObjective> CanShowNextObjective;              // +160
    BSTValueEventSink<HasHUDMessagesEvent> HasHUDMessages;                           // +178
    BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy; // +190
    ManualCountdownTimer DisplayTimer;                                               // +1A8
    ManualCountdownTimer PostDisplayCooldownTimer;                                   // +1B4
    ManualCountdownTimer SyncedEventTimer;                                           // +1C0
    BSTObjectArena<ExperienceModelData, BSTObjectArenaHeapAlloc, 32> ExperienceUpdatesA;   // +1D0
    BSSpinLock ExperienceArenaLock;                                                  // +208
    BSTValueEventSource<ExperienceMeterDisplayEvent> ExperienceDisplayData;          // +210
    BSTOptionalSmall<XPChangeData> CurrentSyncedXP;                                  // +230
    ManualCountdownTimer ExperienceDisplayTimer;                                     // +244
    ManualCountdownTimer ExperienceSoundDelayTimer;                                  // +250
    ManualCountdownTimer ExperienceDisplayCooldownTimer;                             // +25C
    CountdownTimer ExperienceSoundCooldownTimer;                                     // +268
};

HUDNotificationsModel::~HUDNotificationsModel()
{
    if (GlobalSource<HUDModeEvent>::Get())
        GlobalSource<HUDModeEvent>::Get()->kSource.UnregisterSink(this);
    if (GlobalSource<HUDNotificationEvent>::Get())
        GlobalSource<HUDNotificationEvent>::Get()->kSource.UnregisterSink(this);
    if (GlobalSource<HUDExperienceUpdateEvent>::Get())
        GlobalSource<HUDExperienceUpdateEvent>::Get()->kSource.UnregisterSink(this);
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
