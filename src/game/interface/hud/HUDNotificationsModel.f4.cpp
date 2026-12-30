// Functions of game/interface/hud/HUDNotificationsModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "Setting.h"
#include "shared/BSIMusicType.h"
#include "shared/BSTOptional.h"
#include "shared/XPChangeData.h"
#include "BSTEventSource.h"
#include "shared/HUDModes.h"
#include "BSTArray_inst.h"
#include "shared/CanDisplayNextHUDObjective.h"
#include "shared/BSTValueEventSink.h"
#include "BSTEventSink.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/BSTValueEvent.h"
#include "shared/ShowingExperienceEvent.h"
#include "BSTSingletonSDM.h"
#include "types/BSFixedStringCS.h"
#include "types/BGSQuestObjective.h"
#include "types/MapMarkerData.h"
#include "types/HUDQuestVaultBoySwfName.h"
#include "types/ManualCountdownTimer.h"
#include "types/ExperienceMeterDisplayData.h"
#include "types/CountdownTimer.h"
#include "types/HUDTutorialTextEvent.h"
#include "types/HUDNotificationDisplayEvent.h"

// @f4 0x140a65800  game/interface/hud/HUDNotificationsModel.cpp:499
namespace ns_HUDNotificationsModel_ProcessEvent_HUDNotificationEvent {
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


class TESQuest;

// An optional experience change.  src: PC_PDB_2019 (BSTOptional<XPChangeData> layout)
struct Unknown_OptionalXP {
    XPChangeData Value;
    bool hasValue;
};

// Sent to show a notification on the HUD.  src: PC_PDB_2019 (HUDNotificationEvent)
struct HUDNotificationEvent {
    HUDNotificationEvent(const HUDNotificationEvent& arEvent);
    ~HUDNotificationEvent();

    BSFixedString MessageType;
    BSFixedStringCS MessageTitle;
    TESQuest* pQuest;
    BGSQuestObjective* pObjective;
    const MapMarkerData* pMarkerData;
    Unknown_OptionalXP XPChange;
    bool SuppressNotification;
};

class HUDNotificationsModel;

// What the lambda handed to ForEachReverse captures: the model, the event and whether an entry took the event.
struct Unknown_Captures {
    HUDNotificationsModel* pModel;
    const HUDNotificationEvent* pEvent;
    bool* pHandled;
};

// The BSTArray<nsHUDTypes::NotificationInfo> of the model.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_NotificationArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // ForEachReverse<lambda> and Add<HUDNotificationEvent>.  src: PC_PDB_2019 0x140a68d70, f4decomp_symbols.json 0x140a67da0
    void BSTArray_ForEachReverse_nsHUDTypes(const Unknown_Captures& arFunctor);
    uint32_t BSTArray_Add_NotificationInfo(HUDNotificationEvent aItem);
};

// A BSTArray<HUDModeType> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_ModeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};


namespace nsHUDNotifications {
// IsObjectiveNotification.  src: PC_PDB_2019 0x140ae29d0
bool IsObjectiveNotification(const BSFixedString& arType);
}

class HUDExperienceUpdateEvent;
class HUDModeEvent;

namespace nsUIDebug {
// src: PC_PDB_2019 (nsUIDebug::UIDebugLogger_NoOp)
class UIDebugLogger_NoOp {
};
}

// The model behind the HUD's notifications; only the members up to the notification lock are modelled.
// src: PC_PDB_2019 (HUDNotificationsModel)
class HUDNotificationsModel : public BSTEventSink<HUDExperienceUpdateEvent>,
                              public BSTEventSink<HUDNotificationEvent>,
                              public BSTEventSink<HUDModeEvent>,
                              public nsUIDebug::UIDebugLogger_NoOp {
private:
    virtual BSEventNotifyControl ProcessEvent(const HUDNotificationEvent& arEvent, BSTEventSource<HUDNotificationEvent>*);

    HUDModes QuestUpdateModes;
    HUDModes ExperienceMeterModes;
    HUDModes TutorialTextModes;
    HUDModes MessagesModes;
    Unknown_NotificationArray NotificationsA;
    BSSpinLock NotificationsArrayLock;
};

// Queues the notification, unless it is an objective update a queued notification took over.
// src: PC_PDB_2019 0x140a65800
BSEventNotifyControl HUDNotificationsModel::ProcessEvent(const HUDNotificationEvent& arEvent, BSTEventSource<HUDNotificationEvent>*)
{
    BSAutoLock<BSSpinLock> lock(NotificationsArrayLock);
    bool addToExisting = false;
    if (nsHUDNotifications::IsObjectiveNotification(arEvent.MessageType)) {
        Unknown_Captures findMatchFunctor = { this, &arEvent, &addToExisting };
        NotificationsA.BSTArray_ForEachReverse_nsHUDTypes(findMatchFunctor);
    }
    if (!addToExisting) {
        NotificationsA.BSTArray_Add_NotificationInfo(arEvent);
    }
    return BSEventNotify_Continue;
}
}   // namespace ns_HUDNotificationsModel_ProcessEvent_HUDNotificationEvent

// @f4 0x140a66380  game/interface/hud/HUDNotificationsModel.cpp:333
namespace ns_HUDNotificationsModel_UpdateLocationVignette {
// src: PC_PDB_2019 0x140a66380

class BSFixedStringCS
{
public:
    BSFixedStringCS();
    BSFixedStringCS(const BSFixedStringCS& arOther);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);
    const char* pData;
};


namespace UIUtils
{
    void PlayMenuSound(const char* apSoundName);
}

extern "C" unsigned int uNotificationSyncedXPStartDelayMS_uValue_str;   // display time of a notification, in milliseconds
extern "C" unsigned int uLocationTextDisplayTime_uValue_str;
extern "C" float appTimer_fRealTimeDelta;         // frame time

namespace nsHUDTypes
{
    class ObjectiveData
    {
    public:
        char pad00[0x10];
    };
}


struct QuestVaultBoyData
{
    char pad00[0xe8];
    BSFixedString sVaultBoySwf;   // +E8
};

namespace nsHUDTypes
{
    struct NotificationInfo
    {
        BSFixedStringCS sText;                          // +00
        BSFixedStringCS sTitle;                         // +08
        BSFixedString sSound;                           // +10
        BSTArray<ObjectiveData, BSTArrayHeapAllocator> ObjectivesA;      // +18
        char pad30[0x38 - 0x30];
        QuestVaultBoyData* pVaultBoy;                   // +38
        char pad40[0x58 - 0x40];
        XPChangeData kXPData;                           // +58
    };
}

struct HUDNotificationDisplayData
{
    BSFixedStringCS sTitle;   // +00
    BSFixedStringCS sText;    // +08
};


template <class Event>
class BSTValueEventSource;

template <>
class BSTValueEventSource<HUDNotificationDisplayEvent>
{
public:
    bool HasValue()
    {
        BSAutoLock<BSSpinLock> kLock(kLock_);
        return bHasValue;
    }
    void SetValue(HUDNotificationDisplayData& arValue);
    void* pSinks;                       // +00
    HUDNotificationDisplayData kValue;  // +08
    bool bHasValue;                     // +18
    char pad19[0x20 - 0x19];
    BSSpinLock kLock_;                  // +20
};

class BGSMusicTypeBase
{
public:
    virtual ~BGSMusicTypeBase();
    char pad08[0x20 - 0x08];
};

class BGSMusicType : public BGSMusicTypeBase, public BSIMusicType
{
};

BGSMusicType* BGSAudio_QBattleMusic();   // the battle music type

namespace BSMusicManager
{
    const BSIMusicType* QCurrentMusic();
}

class HUDObjectiveDisplayEvent;

template <>
class BSTValueEventSource<HUDQuestVaultBoySwfName>
{
public:
    void SetValue(const BSFixedString& arValue);
    char pad00[0x20];
};

template <>
class BSTValueEventSource<HUDObjectiveDisplayEvent>
{
public:
    void SetValue(const nsHUDTypes::ObjectiveData& arValue);
    char pad00[0x28];
};




class HUDNotificationsModel
{
public:
    void UpdateLocationVignette();
private:
    void UpdateDisplayTimers(unsigned int auiDisplayTime, unsigned int auiCooldownTime);
    bool IsExperienceMeterReadyToShowSyncedXP(const XPChangeData& arData) const;
    void SetSyncedXPUpdate(const XPChangeData& arData, unsigned int auiDisplayTime);

    char pad00[0x98];
    nsHUDTypes::NotificationInfo* pNotifications;                           // +98 (NotificationsA)
    char padA0[0xd8 - 0xa0];
    BSTValueEventSource<HUDObjectiveDisplayEvent> CurrentObjective;         // +D8
    BSTValueEventSource<HUDQuestVaultBoySwfName> CurrentQuestVaultBoy;      // +100
    BSTValueEventSource<HUDNotificationDisplayEvent> CurrentNotification;   // +120
    char pad148[0x160 - 0x148];
    BSTValueEventSink<CanDisplayNextHUDObjective> CanShowNextObjective;     // +160
    char pad178[0x1a8 - 0x178];
    ManualCountdownTimer DisplayTimer;                                      // +1A8
    ManualCountdownTimer PostDisplayCooldownTimer;                          // +1B4
    ManualCountdownTimer SyncedEventTimer;                                  // +1C0
};

void HUDNotificationsModel::UpdateLocationVignette()
{
    if (!CurrentNotification.HasValue()) {
        nsHUDTypes::NotificationInfo& rInfo = pNotifications[0];
        if (IsExperienceMeterReadyToShowSyncedXP(rInfo.kXPData)) {
            HUDNotificationDisplayData newData;
            newData.sText = pNotifications[0].sText;
            newData.sTitle = pNotifications[0].sTitle;
            CurrentNotification.SetValue(newData);
            const BSIMusicType* pBattleMusic = BGSAudio_QBattleMusic();
            if (BSMusicManager::QCurrentMusic() != pBattleMusic)
                UIUtils::PlayMenuSound(pNotifications[0].sSound.QString());
            UIUtils::PlayMenuSound("UIDiscoverLocation");
            SetSyncedXPUpdate(rInfo.kXPData, uNotificationSyncedXPStartDelayMS_uValue_str);
        }
    }
    else {
        UpdateDisplayTimers(uLocationTextDisplayTime_uValue_str, uLocationTextDisplayTime_uValue_str);
    }
}
}   // namespace ns_HUDNotificationsModel_UpdateLocationVignette

// @f4 0x140a66d70  game/interface/hud/HUDNotificationsModel.cpp:659
namespace ns_HUDNotificationsModel_ClearSyncedXPUpdate {
template <class T>
struct BSTOptional {
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T value;
    bool hasValue;
};


struct ManualCountdownTimer {
    void Start(float a_duration)
    {
        TimeRemaining = a_duration;
        CountdownDuration = a_duration;
        IsActive = true;
    }
    void Stop() { IsActive = false; }

    float TimeRemaining;       // +0x00
    float CountdownDuration;   // +0x04
    bool IsActive;             // +0x08
};

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent();
    __forceinline void ClearValue()
    {
        BSAutoLock<BSSpinLock> guard(DataLock);
        OptionalValue.Reset();
        BroadcastEvent();
    }

    uint64_t unk00;
    BSTOptional<ExperienceMeterDisplayData> OptionalValue;   // +0x08
    BSSpinLock DataLock;                                     // +0x18
};

class ExperienceMeterDisplayEvent;

extern uint32_t uNotificationPostDisplayCooldown_uValue_str;

class HUDNotificationsModel {
public:
    uint8_t unk000[0x210];
    BSTValueEventSource<ExperienceMeterDisplayEvent> ExperienceDisplayData;   // +0x210
    BSTOptional<XPChangeData> CurrentSyncedXP;                               // +0x230
    ManualCountdownTimer ExperienceDisplayTimer;                             // +0x244
    ManualCountdownTimer ExperienceSoundDelayTimer;                          // +0x250
    ManualCountdownTimer ExperienceDisplayCooldownTimer;                     // +0x25c

private:
    void ClearSyncedXPUpdate();
};

// src: PC_PDB_2019 0x140a66d70
// Drops the shown and the synced XP update, stops the display timer and starts the display cooldown
// (the setting is in milliseconds).
void HUDNotificationsModel::ClearSyncedXPUpdate()
{
    ExperienceDisplayData.ClearValue();
    CurrentSyncedXP.Reset();
    ExperienceDisplayTimer.Stop();
    ExperienceDisplayCooldownTimer.Start(static_cast<float>(uNotificationPostDisplayCooldown_uValue_str) * 0.001f);
}
}   // namespace ns_HUDNotificationsModel_ClearSyncedXPUpdate

// @f4 0x140a67da0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_NotificationInfo {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString destructor)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// The case-sensitive pooled string handle.  src: f4decomp_symbols.json (BSFixedStringCS destructor)
class BSFixedStringCS {
public:
    ~BSFixedStringCS();

    const char* data;
};

class TESQuest;
class MapMarkerData;

// An optional value.  src: PC_PDB_2019 BSTOptional<XPChangeData>
template <class T>
class BSTOptional {
public:
    ~BSTOptional() { Reset(); }

    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T value;
    bool hasValue;
};

// A HUD notification.  src: PC_PDB_2019 HUDNotificationEvent
struct HUDNotificationEvent {
    HUDNotificationEvent(const HUDNotificationEvent& aRHS);

    BSFixedString MessageType;
    BSFixedStringCS MessageTitle;
    TESQuest* pQuest;
    BGSQuestObjective* pObjective;
    const MapMarkerData* pMarkerData;
    BSTOptional<XPChangeData> XPChange;
    bool SuppressNotification;
};

// A countdown.  src: PC_PDB_2019 CountdownTimer
class CountdownTimer {
public:
    uint64_t StartTime;
    uint64_t EndTime;
    bool IsActive;
};

// A BSTArray<nsHUDTypes::ObjectiveData> on the heap allocator.
class Unknown_ObjectiveArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

namespace nsHUDTypes {

// A notification the HUD shows.  src: PC_PDB_2019 nsHUDTypes::NotificationInfo
class NotificationInfo {
public:
    NotificationInfo(const HUDNotificationEvent& aEvent);

    BSFixedStringCS Title;
    BSFixedStringCS Prefix;
    BSFixedString strSoundName;
    Unknown_ObjectiveArray ObjectivesA;
    BSFixedString MessageType;
    TESQuest* pQuest;
    CountdownTimer WaitTime;
    BSTOptional<XPChangeData> XPChange;
};

}

// A BSTArray on the heap allocator.
template <class T>
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class A>
    static void Construct(T* item, A aArg)
    {
        new (item) T(aArg);
    }

    // Appends an item built from the argument and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x140a67da0 (BSTArray<nsHUDTypes::NotificationInfo>::Add<HUDNotificationEvent>)
    template <class A>
    uint32_t BSTArray_Add_NotificationInfo(A aP0)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Construct(static_cast<T*>(data) + index, aP0);
        }
        return index;
    }
};

template uint32_t Unknown_Array<nsHUDTypes::NotificationInfo>::BSTArray_Add_NotificationInfo<HUDNotificationEvent>(HUDNotificationEvent aP0);
}   // namespace ns_BSTArray_Add_NotificationInfo

// @f4 0x140a67e80  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ObjectiveData {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString destructor)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// The case-sensitive pooled string handle.  src: f4decomp_symbols.json (BSFixedStringCS destructor)
class BSFixedStringCS {
public:
    ~BSFixedStringCS();

    const char* data;
};

class TESQuest;
class MapMarkerData;

// An optional value.  src: PC_PDB_2019 BSTOptional<XPChangeData>
template <class T>
class BSTOptional {
public:
    ~BSTOptional() { Reset(); }

    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T value;
    bool hasValue;
};

// A HUD notification.  src: PC_PDB_2019 HUDNotificationEvent
struct HUDNotificationEvent {
    HUDNotificationEvent(const HUDNotificationEvent& aRHS);

    BSFixedString MessageType;
    BSFixedStringCS MessageTitle;
    TESQuest* pQuest;
    BGSQuestObjective* pObjective;
    const MapMarkerData* pMarkerData;
    BSTOptional<XPChangeData> XPChange;
    bool SuppressNotification;
};

namespace nsHUDTypes {

// A quest objective the HUD shows.  src: PC_PDB_2019 nsHUDTypes::ObjectiveData
class ObjectiveData {
public:
    ObjectiveData(const HUDNotificationEvent& aEvent);

    BSFixedStringCS strObjectiveName;
    bool bCompleted;
    bool OrWithPrevious;
};

}

// A BSTArray on the heap allocator.
template <class T>
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class A>
    static void Construct(T* item, A aArg)
    {
        new (item) T(aArg);
    }

    // Appends an item built from the argument and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x140a67e80 (BSTArray<nsHUDTypes::ObjectiveData>::Add<HUDNotificationEvent>)
    template <class A>
    uint32_t BSTArray_Add_ObjectiveData(A aP0)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Construct(static_cast<T*>(data) + index, aP0);
        }
        return index;
    }
};

template uint32_t Unknown_Array<nsHUDTypes::ObjectiveData>::BSTArray_Add_ObjectiveData<HUDNotificationEvent>(HUDNotificationEvent aP0);

}   // namespace ns_BSTArray_Add_ObjectiveData

// @f4 0x140a68450  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_NotificationInfo {
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct ParamList {
    void BSFixedStringCS_dtor();
};

struct ScriptParam {
    __forceinline ~ScriptParam() {
        if (bound) {
            bound = false;
        }
        params.BSFixedStringCS_dtor();
    }

    BSFixedString name;
    ParamList params;
    uint8_t unk09[0x2f];
    bool bound;
    uint8_t unk39[0x37];
};

void nsHUDTypes_NotificationInfo_ctor(ScriptParam* dest, const ScriptParam& source);

struct ParamArray {
    void BSTArray_ConstructItems_nsHUDTypes(uint32_t start, uint32_t count, ScriptParam& value);

    ScriptParam* data;
};

// Copies value into count slots from start, then destroys the by-value argument.
void ParamArray::BSTArray_ConstructItems_nsHUDTypes(uint32_t aiStartIndex, uint32_t aiCount, ScriptParam& aP0) {
    ScriptParam* item = &data[aiStartIndex];
    if (aiCount) {
        uint64_t remaining = aiCount;
        do {
            if (item) {
                nsHUDTypes_NotificationInfo_ctor(item, aP0);
            }
            ++item;
        } while (--remaining);
    }
    aP0.~ScriptParam();
}
}   // namespace ns_BSTArray_ConstructItems_NotificationInfo

// @f4 0x140a6b6f0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct HUDNotificationEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDNotificationEvent>* BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;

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
    class EventSource<HUDNotificationEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDNotificationEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent = static_cast<BSTGlobalEvent::EventSource<HUDNotificationEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDNotificationEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor

// @f4 0x140a6b7a0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDObjective {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class CanDisplayNextHUDObjective;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective;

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
    class EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDObjective

// @f4 0x140a6b850  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_HUDNotificationDisplayEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDNotificationDisplayEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent;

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
    class EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_HUDNotificationDisplayEvent

// @f4 0x140a6b900  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_HUDObjectiveDisplayEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDObjectiveDisplayEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent;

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
    class EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_HUDObjectiveDisplayEvent

// @f4 0x140a6b9b0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_HUDTutorialTextEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDTutorialTextEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent;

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
    class EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HUDTutorialTextEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_HUDTutorialTextEvent

// @f4 0x140a6ba60  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_ShowingExperienceEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ShowingExperienceEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent;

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
    class EventSource<BSTValueRequestEvent<ShowingExperienceEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<ShowingExperienceEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_ShowingExperienceEvent

// @f4 0x140a6bb10  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_CanDisplayNextHUDObjective_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class CanDisplayNextHUDObjective;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective;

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
    class EventSource<CanDisplayNextHUDObjective> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<CanDisplayNextHUDObjective> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective = static_cast<BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_CanDisplayNextHUDObjective_ctor

// @f4 0x140a6bbc0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_HUDExperienceUpdateEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDExperienceUpdateEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>* BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent;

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
    class EventSource<HUDExperienceUpdateEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDExperienceUpdateEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent = static_cast<BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDExperienceUpdateEvent_ctor

// @f4 0x140a6bc70  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_HUDNotificationDisplayEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDNotificationDisplayEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent;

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
    class EventSource<HUDNotificationDisplayEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDNotificationDisplayEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent = static_cast<BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDNotificationDisplayEvent_ctor

// @f4 0x140a6bd20  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDObjectiveDisplayEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent;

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
    class EventSource<HUDObjectiveDisplayEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDObjectiveDisplayEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent = static_cast<BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_ctor

// @f4 0x140a6bdd0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_HUDTutorialTextEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDTutorialTextEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDTutorialTextEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent;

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
    class EventSource<HUDTutorialTextEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDTutorialTextEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent = static_cast<BSTGlobalEvent::EventSource<HUDTutorialTextEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDTutorialTextEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDTutorialTextEvent_ctor

// @f4 0x140a6be80  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ShowingExperienceEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ShowingExperienceEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent;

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
    class EventSource<ShowingExperienceEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ShowingExperienceEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent = static_cast<BSTGlobalEvent::EventSource<ShowingExperienceEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ShowingExperienceEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingExperienceEvent_ctor

// @f4 0x140a6d510  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_HUDNotificationDisplayEvent_dtor {

void BSFixedStringCS_dtor(void* a_string);

// The other one-pointer string kind the value holds; its destructor is the routine at 0x141b427e0.
struct PooledStringB
{
	~PooledStringB() { BSFixedStringCS_dtor(this); }

	const char* m_data;
};

// The value this source holds: two one-pointer strings (layout from this destructor).
class HUDNotificationDisplayEvent
{
public:
	PooledStringB m_first;
	PooledStringB m_second;
};


template <class Event>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}
	virtual int ProcessEvent(const Event* a_event, void* a_source);
};


// The global source of value requests; value event sources register with its sink list at +0x10.
struct ValueRequestEventSourceLayout
{
	void* m_unk00;
	void* m_unk08;
	void* m_sinks;
};

extern ValueRequestEventSourceLayout* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent;

void BSTEventSource_UnregisterSink_HUDNotificationDisplayEvent(void* a_sinks, void* a_sink);
void BSTValueEventSource_HUDNotificationDisplayEvent_ClearValue(void* a_source);

// A value event source: answers value requests for T with the value it holds (the lock after the value).
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
	virtual ~BSTValueEventSource();

	BSTOptional<T> m_value;
	void* m_lock;
};

// src: RTTI (the vtable ??_7?$BSTValueEventSource@VHUDNotificationDisplayEvent@@@@6B@ this destructor installs)
// Unregisters from the global source of value requests, clears the held value through BSTValueEventSource_HUDNotificationDisplayEvent_ClearValue, then the
// members and the base are destroyed.
template <>
BSTValueEventSource<HUDNotificationDisplayEvent>::~BSTValueEventSource()
{
	if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent)
		BSTEventSource_UnregisterSink_HUDNotificationDisplayEvent(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent->m_sinks, this);
	BSTValueEventSource_HUDNotificationDisplayEvent_ClearValue(this);
}
}   // namespace ns_BSTValueEventSource_HUDNotificationDisplayEvent_dtor

// @f4 0x140a6d580  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_HUDObjectiveDisplayEvent_dtor {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);



// src: modding community (Buffout 4 PDB)
class HUDObjectiveDisplayEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor_2(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_operator_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_operator_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor_2(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

namespace nsHUDTypes {
// The value of HUDObjectiveDisplayEvent: a string and 8 bytes of plain data.  src: modding community (Buffout 4 PDB,
// name); layout src: reasoned (one BSFixedStringCS destroyed, 16 bytes before the flag)
struct ObjectiveData {
    BSFixedStringCS text;
    uint32_t pad08;
    uint32_t pad0C;
};
}
template <>
struct BSTValueEventValue<HUDObjectiveDisplayEvent> {
    typedef nsHUDTypes::ObjectiveData Type;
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
    // BSTEventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>::UnregisterSink  // src: modding community (Buffout 4 PDB)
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
    // BSTValueEventSource<HUDObjectiveDisplayEvent>::ClearValue  // src: modding community (Buffout 4 PDB)
    void ClearValue();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// The global source of value requests for HUDObjectiveDisplayEvent, when it exists.  src: reasoned
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent;

// Stops answering requests and announces that the value is gone.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSource<HUDObjectiveDisplayEvent>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent->source.UnregisterSink(this);
    }
    ClearValue();
}
}   // namespace ns_BSTValueEventSource_HUDObjectiveDisplayEvent_dtor

// @f4 0x140a6da70
namespace ns_nsHUDTypes_NotificationInfo_dtor {
// src: PC_PDB_2019 0x140a6da70

class TESQuest;

// An array's destructor is not declared by the shared header yet.
void BSTArrayBase_dtor(void* arrayBase);
void BSTArrayHeapAllocator_dtor(void* arrayAllocator);

// A reference-counted string the game keeps in a fixed-string cache.
class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;                    // 0x00
};

// A fixed string whose text carries its code page in a tag.
class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    void* pData;                    // 0x00
};




namespace nsHUDTypes
{

// One objective line of a notification.
struct ObjectiveData
{
    BSFixedStringCS text;           // 0x00
    uint32_t        index;          // 0x08
    uint32_t        state;          // 0x0C
};

// An array that owns the heap block its allocator hands out.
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
            {
                pItem[i].~T();
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(static_cast<BSTArrayBase*>(this));
        BSTArrayHeapAllocator_dtor(static_cast<Alloc*>(this));
    }
};

class NotificationInfo
{
public:
    ~NotificationInfo();

    BSFixedStringCS Title;                                      // 0x00
    BSFixedStringCS Prefix;                                     // 0x08
    BSFixedString   strSoundName;                               // 0x10
    BSTArray<ObjectiveData, BSTArrayHeapAllocator> ObjectivesA; // 0x18
    BSFixedString   MessageType;                                // 0x30
    TESQuest*       pQuest;                                     // 0x38
    CountdownTimer  WaitTime;                                   // 0x40
    BSTOptional<XPChangeData> XPChange;                         // 0x58
};

NotificationInfo::~NotificationInfo()
{
}

}
}   // namespace ns_nsHUDTypes_NotificationInfo_dtor

// @f4 0x140a6e6a0
namespace ns_BSTValueEventSource_HUDObjectiveDisplayEvent_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140a6e6a0
// Game/Interface/HUD/HUDNotificationsModel.cpp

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

class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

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

namespace nsHUDTypes
{
    // Reasoned from BSTValueEventSource<HUDObjectiveDisplayEvent>::SetValue (0x140a74f30): a string and two bytes.
    struct ObjectiveData
    {
        BSFixedStringCS strText;
        unsigned char cState;
        unsigned char cFlags;
    };
}

class HUDObjectiveDisplayEvent
{
public:
    typedef nsHUDTypes::ObjectiveData ValueType;
};


// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >'s singleton pointer
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent;

template <>
inline BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >* BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >::GetInstance()
{
    return BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent;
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

// BSTValueEventSource<HUDObjectiveDisplayEvent>::`scalar deleting destructor'
void* BSTValueEventSource_HUDObjectiveDisplayEvent_scalar_deleting_dtor(BSTValueEventSource<HUDObjectiveDisplayEvent>* p, unsigned int uiFlags)
{
    p->BSTValueEventSource<HUDObjectiveDisplayEvent>::~BSTValueEventSource();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_BSTValueEventSource_HUDObjectiveDisplayEvent_scalar_deleting_dtor

// @f4 0x140a6e750
namespace ns_BSTValueEventSource_HUDQuestVaultBoySwfName_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140a6e750
// Game/Interface/HUD/HUDNotificationsModel.cpp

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

// The value type, from BSTValueEventSource<HUDQuestVaultBoySwfName>::SetValue(const BSFixedString&) (0x140a74fd0).
class HUDQuestVaultBoySwfName
{
public:
    typedef BSFixedString ValueType;
};

template <class Event>
class BSTValueRequestEvent
{
};

// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >'s singleton pointer
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName;

template <>
inline BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >* BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >::GetInstance()
{
    return BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName;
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

// BSTValueEventSource<HUDQuestVaultBoySwfName>::`scalar deleting destructor'
void* BSTValueEventSource_HUDQuestVaultBoySwfName_scalar_deleting_dtor(BSTValueEventSource<HUDQuestVaultBoySwfName>* p, unsigned int uiFlags)
{
    p->BSTValueEventSource<HUDQuestVaultBoySwfName>::~BSTValueEventSource();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_BSTValueEventSource_HUDQuestVaultBoySwfName_scalar_deleting_dtor

// @f4 0x140a6e800
namespace ns_BSTValueEventSource_HUDTutorialTextEvent_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140a6e800
// Game/Interface/HUD/HUDNotificationsModel.cpp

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

// The value type: BSTValueEventSource<HUDTutorialTextEvent>::OptionalValue is a BSTOptional<BSFixedString>.
class HUDTutorialTextEvent
{
public:
    typedef BSFixedString ValueType;
};

template <class Event>
class BSTValueRequestEvent
{
};

// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >'s singleton pointer
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent;

template <>
inline BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >* BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >::GetInstance()
{
    return BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent;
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

// BSTValueEventSource<HUDTutorialTextEvent>::`scalar deleting destructor'
void* BSTValueEventSource_HUDTutorialTextEvent_scalar_deleting_dtor(BSTValueEventSource<HUDTutorialTextEvent>* p, unsigned int uiFlags)
{
    p->BSTValueEventSource<HUDTutorialTextEvent>::~BSTValueEventSource();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_BSTValueEventSource_HUDTutorialTextEvent_scalar_deleting_dtor

// @f4 0x140a6f7e0  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_ExperienceMeterDisplayEvent_BroadcastEvent {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};


class ExperienceMeterDisplayEvent;

namespace BSTGlobalEvent
{
	template <class Event>
	class EventSource
	{
	public:
		EventSource(void* manager);

		char pad[0x10];
		char sinks[0x20];
	};
}

extern BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent;
extern BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent> BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExperienceMeterDisplayEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

struct ExperienceMeterDisplayEvent
{
	uint32_t OptionalValue_AlignedBuffer__Val;
	uint32_t b;
	uint32_t c;
	bool OptionalValue_hasValue;
};

void BSTEventSource_ExperienceMeterDisplayEvent_Notify(void* sinks, ExperienceMeterDisplayEvent* ev);

struct Meter
{
	char pad00[8];
	uint32_t a;				// 0x08
	uint32_t b;				// 0x0c
	uint32_t c;				// 0x10
	bool active;			// 0x14
	char pad15[3];
	BSSpinLock lock;		// 0x18

	void BSTValueEventSource_ExperienceMeterDisplayEvent_BroadcastEvent();
};

static BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>* GetSource()
{
	BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>* src = BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent;
	if (!src) {
		src = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExperienceMeterDisplayEvent) BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
		BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent = src;
	}
	return src;
}

void Meter::BSTValueEventSource_ExperienceMeterDisplayEvent_BroadcastEvent()
{
	BSAutoLock guard(&lock);
	if (active) {
		ExperienceMeterDisplayEvent ev;
		ev.OptionalValue_AlignedBuffer__Val = a;
		ev.b = b;
		ev.c = c;
		ev.OptionalValue_hasValue = true;
		BSTEventSource_ExperienceMeterDisplayEvent_Notify(GetSource()->sinks, &ev);
	} else {
		ExperienceMeterDisplayEvent ev;
		ev.OptionalValue_hasValue = false;
		BSTEventSource_ExperienceMeterDisplayEvent_Notify(GetSource()->sinks, &ev);
	}
}
}   // namespace ns_BSTValueEventSource_ExperienceMeterDisplayEvent_BroadcastEvent

// @f4 0x140a70360  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_HUDNotificationDisplayEvent_ClearValue {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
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

    BSTOptional& operator=(const T& other)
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
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor_2(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor_2(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// What a HUD notification shows: two strings.  src: reasoned (destroyed as two BSFixedStringCS)
struct HUDNotificationDisplayData {
    BSFixedStringCS first;
    BSFixedStringCS second;
};
template <>
struct BSTValueEventValue<HUDNotificationDisplayEvent> {
    typedef HUDNotificationDisplayData Type;
};


// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};




// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void ClearValue();
    // BSTValueEventSource<HUDNotificationDisplayEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces that there is none.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<HUDNotificationDisplayEvent>::ClearValue()
{
    BSAutoLock locker(dataLock);
    optionalValue.Reset();
    BroadcastEvent();
}
}   // namespace ns_BSTValueEventSource_HUDNotificationDisplayEvent_ClearValue

// @f4 0x140a70630  bscore/BSTValueEvent.h:400
namespace ns_BSTValueEventSource_HUDNotificationDisplayEvent_ClearValueIfHasValue {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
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
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor_2(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_operator_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_operator_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor_2(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// The value of HUDNotificationDisplayEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedStringCS)
struct HUDNotificationDisplayData {
    BSFixedStringCS first;
    BSFixedStringCS second;
};
template <>
struct BSTValueEventValue<HUDNotificationDisplayEvent> {
    typedef HUDNotificationDisplayData Type;
};


// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};




// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void ClearValueIfHasValue();
    // BSTValueEventSource<HUDNotificationDisplayEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces it, when there is one.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<HUDNotificationDisplayEvent>::ClearValueIfHasValue()
{
    BSAutoLock locker(dataLock);
    if (optionalValue.HasValue()) {
        optionalValue.Reset();
        BroadcastEvent();
    }
}
}   // namespace ns_BSTValueEventSource_HUDNotificationDisplayEvent_ClearValueIfHasValue

// @f4 0x140a728f0  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_ExperienceMeterDisplayEvent_ProcessEvent {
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

// An optional value.  src: PC_PDB_2019 BSTOptional<ExperienceMeterDisplayData>
template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const T& aValue) : value(aValue), hasValue(true) {}

    T value;
    bool hasValue;
};



// Sent to show the experience meter.  src: PC_PDB_2019 ExperienceMeterDisplayEvent
class ExperienceMeterDisplayEvent : public BSTValueEvent<ExperienceMeterDisplayData> {
public:
    ExperienceMeterDisplayEvent() {}
    ExperienceMeterDisplayEvent(const ExperienceMeterDisplayData& aValue) : BSTValueEvent<ExperienceMeterDisplayData>(aValue) {}
};

// Asks a value event source to send its current value to one sink.  src: PC_PDB_2019 BSTValueRequestEvent
template <class T>
class BSTValueRequestEvent {
public:
    BSTEventSink<T>& rValueEventSink;
};

// The source of the experience meter's value.  src: PC_PDB_2019 (BSTValueEventSource<ExperienceMeterDisplayEvent>)
class Unknown_ValueEventSource : public BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > {
public:
    // ProcessEvent.  src: PC_PDB_2019 0x140a728f0
    BSEventNotifyControl BSTValueEventSource_ExperienceMeterDisplayEvent_ProcessEvent(const BSTValueRequestEvent<ExperienceMeterDisplayEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >*);

    // Sends the current value, or none, to one sink.
    void SendValue(BSTEventSink<ExperienceMeterDisplayEvent>& arSink)
    {
        if (OptionalValue.hasValue) {
            arSink.ProcessEvent(ExperienceMeterDisplayEvent(OptionalValue.value), nullptr);
        } else {
            arSink.ProcessEvent(ExperienceMeterDisplayEvent(), nullptr);
        }
    }

    BSTOptional<ExperienceMeterDisplayData> OptionalValue;
    BSSpinLock DataLock;
};

// Sends the current value, or none, to the sink that asked for it.
// src: PC_PDB_2019 0x140a728f0
BSEventNotifyControl Unknown_ValueEventSource::BSTValueEventSource_ExperienceMeterDisplayEvent_ProcessEvent(const BSTValueRequestEvent<ExperienceMeterDisplayEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >*)
{
    BSAutoLock<BSSpinLock> guard(DataLock);
    SendValue(arEvent.rValueEventSink);
    return BSEventNotify_Continue;
}
}   // namespace ns_BSTValueEventSource_ExperienceMeterDisplayEvent_ProcessEvent

// @f4 0x140a729a0  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_HUDNotificationDisplayEvent_ProcessEvent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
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
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor_2(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_operator_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_operator_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor_2(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// The value of HUDNotificationDisplayEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedStringCS)
struct HUDNotificationDisplayData {
    BSFixedStringCS first;
    BSFixedStringCS second;
};
template <>
struct BSTValueEventValue<HUDNotificationDisplayEvent> {
    typedef HUDNotificationDisplayData Type;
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
    // BSTValueEventSource<HUDNotificationDisplayEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_HUDNotificationDisplayEvent_BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<HUDNotificationDisplayEvent>::ProcessEvent(const BSTValueRequestEvent<HUDNotificationDisplayEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<HUDNotificationDisplayEvent> >* requester = arEvent.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<HUDNotificationDisplayEvent>(optionalValue.GetValue()), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<HUDNotificationDisplayEvent>(), 0);
    }
    return kContinue;
}
}   // namespace ns_BSTValueEventSource_HUDNotificationDisplayEvent_ProcessEvent

// @f4 0x140a72a90  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_HUDObjectiveDisplayEvent_ProcessEvent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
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

    __forceinline BSTOptional& operator=(T& other)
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
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDObjectiveDisplayEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor_2(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_operator_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_operator_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor_2(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

namespace nsHUDTypes {
// The value of HUDObjectiveDisplayEvent: a string and two flags.  src: modding community (Buffout 4 PDB, name);
// layout src: reasoned (copied as a BSFixedStringCS and two bytes)
struct ObjectiveData {
    BSFixedStringCS text;
    bool flag0;
    bool flag1;
};
}
template <>
struct BSTValueEventValue<HUDObjectiveDisplayEvent> {
    typedef nsHUDTypes::ObjectiveData Type;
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

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<HUDObjectiveDisplayEvent>::ProcessEvent(const BSTValueRequestEvent<HUDObjectiveDisplayEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<HUDObjectiveDisplayEvent> >* requester = arEvent.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<HUDObjectiveDisplayEvent>(optionalValue.GetValue()), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<HUDObjectiveDisplayEvent>(), 0);
    }
    return kContinue;
}
}   // namespace ns_BSTValueEventSource_HUDObjectiveDisplayEvent_ProcessEvent

// @f4 0x140a72b70  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_HUDQuestVaultBoySwfName_ProcessEvent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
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

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDQuestVaultBoySwfName;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};
template <>
struct BSTValueEventValue<HUDQuestVaultBoySwfName> {
    typedef BSFixedString Type;  // src: reasoned (copied and destroyed as a BSFixedString)
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(const ValueType& value) { optionalValue = value; }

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

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<HUDQuestVaultBoySwfName>::ProcessEvent(const BSTValueRequestEvent<HUDQuestVaultBoySwfName>& arEvent, BSTEventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<HUDQuestVaultBoySwfName> >* requester = arEvent.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<HUDQuestVaultBoySwfName>(optionalValue.GetValue()), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<HUDQuestVaultBoySwfName>(), 0);
    }
    return kContinue;
}
}   // namespace ns_BSTValueEventSource_HUDQuestVaultBoySwfName_ProcessEvent

// @f4 0x140a72c40  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_HUDTutorialTextEvent_ProcessEvent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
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

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDTutorialTextEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};
template <>
struct BSTValueEventValue<HUDTutorialTextEvent> {
    typedef BSFixedString Type;  // src: reasoned (copied and destroyed as a BSFixedString)
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(const ValueType& value) { optionalValue = value; }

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

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<HUDTutorialTextEvent>::ProcessEvent(const BSTValueRequestEvent<HUDTutorialTextEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<HUDTutorialTextEvent> >* requester = arEvent.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<HUDTutorialTextEvent>(optionalValue.GetValue()), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<HUDTutorialTextEvent>(), 0);
    }
    return kContinue;
}
}   // namespace ns_BSTValueEventSource_HUDTutorialTextEvent_ProcessEvent

// @f4 0x140a74e90  bscore/BSTValueEvent.h:367
namespace ns_BSTValueEventSource_HUDNotificationDisplayEvent_SetValue {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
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
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor_2(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_operator_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_operator_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor_2(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// The value of HUDNotificationDisplayEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedStringCS)
struct HUDNotificationDisplayData {
    BSFixedStringCS first;
    BSFixedStringCS second;
};
template <>
struct BSTValueEventValue<HUDNotificationDisplayEvent> {
    typedef HUDNotificationDisplayData Type;
};


// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};




// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void SetValue(ValueType& value);
    // BSTValueEventSource<HUDNotificationDisplayEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Stores the value and sends it.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<HUDNotificationDisplayEvent>::SetValue(ValueType& arValue)
{
    BSAutoLock locker(dataLock);
    optionalValue = arValue;
    BroadcastEvent();
}
}   // namespace ns_BSTValueEventSource_HUDNotificationDisplayEvent_SetValue

// @f4 0x140a74f30  bscore/BSTValueEvent.h:367
namespace ns_BSTValueEventSource_HUDObjectiveDisplayEvent_SetValue {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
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

    __forceinline BSTOptional& operator=(T& other)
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
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDObjectiveDisplayEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor_2(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_operator_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_operator_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor_2(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

namespace nsHUDTypes {
// The value of HUDObjectiveDisplayEvent: a string and two flags.  src: modding community (Buffout 4 PDB, name);
// layout src: reasoned (copied as a BSFixedStringCS and two bytes)
struct ObjectiveData {
    BSFixedStringCS text;
    bool flag0;
    bool flag1;
};
}
template <>
struct BSTValueEventValue<HUDObjectiveDisplayEvent> {
    typedef nsHUDTypes::ObjectiveData Type;
};


// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};




// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void SetValue(ValueType& value);
    // BSTValueEventSource<HUDObjectiveDisplayEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Stores the value and sends it.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<HUDObjectiveDisplayEvent>::SetValue(ValueType& arValue)
{
    BSAutoLock locker(dataLock);
    optionalValue = arValue;
    BroadcastEvent();
}
}   // namespace ns_BSTValueEventSource_HUDObjectiveDisplayEvent_SetValue

// @f4 0x140a74fd0  bscore/BSTValueEvent.h:367
namespace ns_BSTValueEventSource_HUDQuestVaultBoySwfName_SetValue {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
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

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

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
    bool operator==(const BSFixedString& other) const { return data == other.data; }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_operator_assign(const BSFixedString& other);

    void* data;
};
template <>
struct BSTValueEventValue<HUDQuestVaultBoySwfName> {
    typedef BSFixedString Type;  // src: reasoned (copied and destroyed as a BSFixedString)
};


// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};




// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void SetValue(const ValueType& value);
    // BSTValueEventSource<HUDQuestVaultBoySwfName>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Stores the value and sends it.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<HUDQuestVaultBoySwfName>::SetValue(const ValueType& arValue)
{
    BSAutoLock locker(dataLock);
    optionalValue = arValue;
    BroadcastEvent();
}
}   // namespace ns_BSTValueEventSource_HUDQuestVaultBoySwfName_SetValue

// @f4 0x140a751d0  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_HUDTutorialTextEvent_SetValueIfDifferent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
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

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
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

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_operator_assign(other); }
    bool operator==(const BSFixedString& other) const { return data == other.data; }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_operator_assign(const BSFixedString& other);

    void* data;
};
template <>
struct BSTValueEventValue<HUDTutorialTextEvent> {
    typedef BSFixedString Type;  // src: reasoned (copied and destroyed as a BSFixedString)
};


// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};




// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    bool SetValueIfDifferent(const ValueType& value);
    // BSTValueEventSource<HUDTutorialTextEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Stores the value and sends it when it differs from the one held; true when it did.  src: modding community (Buffout 4 PDB)
template <>
bool BSTValueEventSource<HUDTutorialTextEvent>::SetValueIfDifferent(const ValueType& arValue)
{
    BSAutoLock locker(dataLock);
    bool changed = !(optionalValue == arValue);
    if (changed) {
        optionalValue = arValue;
        BroadcastEvent();
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_HUDTutorialTextEvent_SetValueIfDifferent

// @f4 0x140a75290  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_ShowingExperienceEvent_SetValueIfDifferent {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTValueEventSource_ShowingExperienceEvent_BroadcastEvent(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool BSTValueEventSource_ShowingExperienceEvent_SetValueIfDifferent(LockedValue* object, const uint8_t* arValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *arValue);
    if (changed) {
        object->value = *arValue;
        if (!hadValue)
            object->hasValue = 1;
        BSTValueEventSource_ShowingExperienceEvent_BroadcastEvent(object);
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_ShowingExperienceEvent_SetValueIfDifferent

// @f4 0x142a7fde0  game/interface/hud/HUDNotificationsModel.cpp:72
namespace ns_init_bCanPlayAnotherSoundIfAlreadyDisplaying {
// src: PC_PDB_2019 0x142a7fde0: bCanPlayAnotherSoundIfAlreadyDisplaying. One definition, two functions: its dynamic initializer 0x142a7fde0 and its atexit
// destructor 0x142bca380.
SettingT<INISettingCollection> bCanPlayAnotherSoundIfAlreadyDisplaying("bCanPlayAnotherSoundIfAlreadyDisplaying:Interface", false);
}   // namespace ns_init_bCanPlayAnotherSoundIfAlreadyDisplaying

// @f4 0x142a7ff20  game/interface/hud/HUDNotificationsModel.cpp:73
namespace ns_init_uDelayBeforePlayingXPSoundMS {
// src: PC_PDB_2019 0x142a7ff20: uDelayBeforePlayingXPSoundMS. One definition, two functions: its dynamic initializer 0x142a7ff20 and its atexit
// destructor 0x142bca440.
SettingT<INISettingCollection> uDelayBeforePlayingXPSoundMS("uDelayBeforePlayingXPSoundMS:Interface", 317u);
}   // namespace ns_init_uDelayBeforePlayingXPSoundMS

// @f4 0x142a7ff80  game/interface/hud/HUDNotificationsModel.cpp:55
namespace ns_init_uDelayBetweenLastObjectiveAndQuestCompleteOrFailed {
// src: PC_PDB_2019 0x142a7ff80: uDelayBetweenLastObjectiveAndQuestCompleteOrFailed. One definition, two functions: its dynamic initializer 0x142a7ff80 and its atexit
// destructor 0x142bca480.
SettingT<INISettingCollection> uDelayBetweenLastObjectiveAndQuestCompleteOrFailed("uDelayBetweenLastObjectiveAndQuestCompleteOrFailed:Interface", 1000u);
}   // namespace ns_init_uDelayBetweenLastObjectiveAndQuestCompleteOrFailed

// @f4 0x142a7ffe0  game/interface/hud/HUDNotificationsModel.cpp:56
namespace ns_init_uLocationTextDisplayTime {
// src: PC_PDB_2019 0x142a7ffe0: uLocationTextDisplayTime. One definition, two functions: its dynamic initializer 0x142a7ffe0 and its atexit
// destructor 0x142bca4c0.
SettingT<INISettingCollection> uLocationTextDisplayTime("uLocationTextDisplayTime:Interface", 4000u);
}   // namespace ns_init_uLocationTextDisplayTime

// @f4 0x142a80040  game/interface/hud/HUDNotificationsModel.cpp:59
namespace ns_init_uNotificationPostDisplayCooldown {
// src: PC_PDB_2019 0x142a80040: uNotificationPostDisplayCooldown. One definition, two functions: its dynamic initializer 0x142a80040 and its atexit
// destructor 0x142bca500.
SettingT<INISettingCollection> uNotificationPostDisplayCooldown("uNotificationPostDisplayCooldown:Interface", 2000u);
}   // namespace ns_init_uNotificationPostDisplayCooldown

// @f4 0x142a800a0  game/interface/hud/HUDNotificationsModel.cpp:66
namespace ns_init_uNotificationSyncedXPStartDelayMS {
// src: PC_PDB_2019 0x142a800a0: uNotificationSyncedXPStartDelayMS. One definition, two functions: its dynamic initializer 0x142a800a0 and its atexit
// destructor 0x142bca540.
SettingT<INISettingCollection> uNotificationSyncedXPStartDelayMS("uNotificationSyncedXPStartDelayMS:Interface", 1000u);
}   // namespace ns_init_uNotificationSyncedXPStartDelayMS

// @f4 0x142a80100  game/interface/hud/HUDNotificationsModel.cpp:61
namespace ns_init_uObjectiveVignetteDisplayTime_Max {
// src: PC_PDB_2019 0x142a80100: uObjectiveVignetteDisplayTime_Max. One definition, two functions: its dynamic initializer 0x142a80100 and its atexit
// destructor 0x142bca580.
SettingT<INISettingCollection> uObjectiveVignetteDisplayTime_Max("uObjectiveVignetteDisplayTime_Max:Interface", 8000u);
}   // namespace ns_init_uObjectiveVignetteDisplayTime_Max

// @f4 0x142a80160  game/interface/hud/HUDNotificationsModel.cpp:60
namespace ns_init_uObjectiveVignetteDisplayTime_Min {
// src: PC_PDB_2019 0x142a80160: uObjectiveVignetteDisplayTime_Min. One definition, two functions: its dynamic initializer 0x142a80160 and its atexit
// destructor 0x142bca5c0.
SettingT<INISettingCollection> uObjectiveVignetteDisplayTime_Min("uObjectiveVignetteDisplayTime_Min:Interface", 4000u);
}   // namespace ns_init_uObjectiveVignetteDisplayTime_Min

// @f4 0x142a801c0  game/interface/hud/HUDNotificationsModel.cpp:57
namespace ns_init_uQuestVignetteDisplayTime_Max {
// src: PC_PDB_2019 0x142a801c0: uQuestVignetteDisplayTime_Max. One definition, two functions: its dynamic initializer 0x142a801c0 and its atexit
// destructor 0x142bca600.
SettingT<INISettingCollection> uQuestVignetteDisplayTime_Max("uQuestVignetteDisplayTime_Max:Interface", 10000u);
}   // namespace ns_init_uQuestVignetteDisplayTime_Max

// @f4 0x142a80220  game/interface/hud/HUDNotificationsModel.cpp:58
namespace ns_init_uQuestVignetteDisplayTime_Min {
// src: PC_PDB_2019 0x142a80220: uQuestVignetteDisplayTime_Min. One definition, two functions: its dynamic initializer 0x142a80220 and its atexit
// destructor 0x142bca640.
SettingT<INISettingCollection> uQuestVignetteDisplayTime_Min("uQuestVignetteDisplayTime_Min:Interface", 6000u);
}   // namespace ns_init_uQuestVignetteDisplayTime_Min

// @f4 0x142a80280  game/interface/hud/HUDNotificationsModel.cpp:70
namespace ns_init_uXPCooldownTimer {
// src: PC_PDB_2019 0x142a80280: uXPCooldownTimer. One definition, two functions: its dynamic initializer 0x142a80280 and its atexit
// destructor 0x142bca680.
SettingT<INISettingCollection> uXPCooldownTimer("uXPCooldownTimer:Interface", 250u);
}   // namespace ns_init_uXPCooldownTimer

// @f4 0x142a802e0  game/interface/hud/HUDNotificationsModel.cpp:68
namespace ns_init_uXPLevelUpDelay {
// src: PC_PDB_2019 0x142a802e0: uXPLevelUpDelay. One definition, two functions: its dynamic initializer 0x142a802e0 and its atexit
// destructor 0x142bca6c0.
SettingT<INISettingCollection> uXPLevelUpDelay("uXPLevelUpDelay:Interface", 5250u);
}   // namespace ns_init_uXPLevelUpDelay

// @f4 0x142a80340  game/interface/hud/HUDNotificationsModel.cpp:69
namespace ns_init_uXPNormalDelay {
// src: PC_PDB_2019 0x142a80340: uXPNormalDelay. One definition, two functions: its dynamic initializer 0x142a80340 and its atexit
// destructor 0x142bca700.
SettingT<INISettingCollection> uXPNormalDelay("uXPNormalDelay:Interface", 1000u);
}   // namespace ns_init_uXPNormalDelay

// @f4 0x142a803a0  game/interface/hud/HUDNotificationsModel.cpp:71
namespace ns_init_uXPSoundCooldownTimer {
// src: PC_PDB_2019 0x142a803a0: uXPSoundCooldownTimer. One definition, two functions: its dynamic initializer 0x142a803a0 and its atexit
// destructor 0x142bca740.
SettingT<INISettingCollection> uXPSoundCooldownTimer("uXPSoundCooldownTimer:Interface", 1000u);
}   // namespace ns_init_uXPSoundCooldownTimer

// @f4 0x142bca380
namespace ns_atexit_bCanPlayAnotherSoundIfAlreadyDisplaying {
// src: PC_PDB_2019 0x142a7fde0: bCanPlayAnotherSoundIfAlreadyDisplaying. One definition, two functions: its dynamic initializer 0x142a7fde0 and its atexit
// destructor 0x142bca380.
SettingT<INISettingCollection> bCanPlayAnotherSoundIfAlreadyDisplaying("bCanPlayAnotherSoundIfAlreadyDisplaying:Interface", false);
}   // namespace ns_atexit_bCanPlayAnotherSoundIfAlreadyDisplaying

// @f4 0x142bca3c0
// src: PC_PDB_2019 0x142a7fe40: fQuestFadePerSecond. One definition, two functions: its dynamic initializer 0x142a7fe40 and its atexit
// destructor 0x142bca3c0.
SettingT<INISettingCollection> fQuestFadePerSecond("fQuestFadePerSecond:Interface", 150.0f);

// @f4 0x142bca400
// src: PC_PDB_2019 0x142a7feb0: fXPAnimSpeed. One definition, two functions: its dynamic initializer 0x142a7feb0 and its atexit
// destructor 0x142bca400.
SettingT<INISettingCollection> fXPAnimSpeed("fXPAnimSpeed:Interface", 0.0025f);

// @f4 0x142bca440
namespace ns_atexit_uDelayBeforePlayingXPSoundMS {
// src: PC_PDB_2019 0x142a7ff20: uDelayBeforePlayingXPSoundMS. One definition, two functions: its dynamic initializer 0x142a7ff20 and its atexit
// destructor 0x142bca440.
SettingT<INISettingCollection> uDelayBeforePlayingXPSoundMS("uDelayBeforePlayingXPSoundMS:Interface", 317u);
}   // namespace ns_atexit_uDelayBeforePlayingXPSoundMS

// @f4 0x142bca480
namespace ns_atexit_uDelayBetweenLastObjectiveAndQuestCompleteOrFailed {
// src: PC_PDB_2019 0x142a7ff80: uDelayBetweenLastObjectiveAndQuestCompleteOrFailed. One definition, two functions: its dynamic initializer 0x142a7ff80 and its atexit
// destructor 0x142bca480.
SettingT<INISettingCollection> uDelayBetweenLastObjectiveAndQuestCompleteOrFailed("uDelayBetweenLastObjectiveAndQuestCompleteOrFailed:Interface", 1000u);
}   // namespace ns_atexit_uDelayBetweenLastObjectiveAndQuestCompleteOrFailed

// @f4 0x142bca4c0
namespace ns_atexit_uLocationTextDisplayTime {
// src: PC_PDB_2019 0x142a7ffe0: uLocationTextDisplayTime. One definition, two functions: its dynamic initializer 0x142a7ffe0 and its atexit
// destructor 0x142bca4c0.
SettingT<INISettingCollection> uLocationTextDisplayTime("uLocationTextDisplayTime:Interface", 4000u);
}   // namespace ns_atexit_uLocationTextDisplayTime

// @f4 0x142bca500
namespace ns_atexit_uNotificationPostDisplayCooldown {
// src: PC_PDB_2019 0x142a80040: uNotificationPostDisplayCooldown. One definition, two functions: its dynamic initializer 0x142a80040 and its atexit
// destructor 0x142bca500.
SettingT<INISettingCollection> uNotificationPostDisplayCooldown("uNotificationPostDisplayCooldown:Interface", 2000u);
}   // namespace ns_atexit_uNotificationPostDisplayCooldown

// @f4 0x142bca540
namespace ns_atexit_uNotificationSyncedXPStartDelayMS {
// src: PC_PDB_2019 0x142a800a0: uNotificationSyncedXPStartDelayMS. One definition, two functions: its dynamic initializer 0x142a800a0 and its atexit
// destructor 0x142bca540.
SettingT<INISettingCollection> uNotificationSyncedXPStartDelayMS("uNotificationSyncedXPStartDelayMS:Interface", 1000u);
}   // namespace ns_atexit_uNotificationSyncedXPStartDelayMS

// @f4 0x142bca580
namespace ns_atexit_uObjectiveVignetteDisplayTime_Max {
// src: PC_PDB_2019 0x142a80100: uObjectiveVignetteDisplayTime_Max. One definition, two functions: its dynamic initializer 0x142a80100 and its atexit
// destructor 0x142bca580.
SettingT<INISettingCollection> uObjectiveVignetteDisplayTime_Max("uObjectiveVignetteDisplayTime_Max:Interface", 8000u);
}   // namespace ns_atexit_uObjectiveVignetteDisplayTime_Max

// @f4 0x142bca5c0
namespace ns_atexit_uObjectiveVignetteDisplayTime_Min {
// src: PC_PDB_2019 0x142a80160: uObjectiveVignetteDisplayTime_Min. One definition, two functions: its dynamic initializer 0x142a80160 and its atexit
// destructor 0x142bca5c0.
SettingT<INISettingCollection> uObjectiveVignetteDisplayTime_Min("uObjectiveVignetteDisplayTime_Min:Interface", 4000u);
}   // namespace ns_atexit_uObjectiveVignetteDisplayTime_Min

// @f4 0x142bca600
namespace ns_atexit_uQuestVignetteDisplayTime_Max {
// src: PC_PDB_2019 0x142a801c0: uQuestVignetteDisplayTime_Max. One definition, two functions: its dynamic initializer 0x142a801c0 and its atexit
// destructor 0x142bca600.
SettingT<INISettingCollection> uQuestVignetteDisplayTime_Max("uQuestVignetteDisplayTime_Max:Interface", 10000u);
}   // namespace ns_atexit_uQuestVignetteDisplayTime_Max

// @f4 0x142bca640
namespace ns_atexit_uQuestVignetteDisplayTime_Min {
// src: PC_PDB_2019 0x142a80220: uQuestVignetteDisplayTime_Min. One definition, two functions: its dynamic initializer 0x142a80220 and its atexit
// destructor 0x142bca640.
SettingT<INISettingCollection> uQuestVignetteDisplayTime_Min("uQuestVignetteDisplayTime_Min:Interface", 6000u);
}   // namespace ns_atexit_uQuestVignetteDisplayTime_Min

// @f4 0x142bca680
namespace ns_atexit_uXPCooldownTimer {
// src: PC_PDB_2019 0x142a80280: uXPCooldownTimer. One definition, two functions: its dynamic initializer 0x142a80280 and its atexit
// destructor 0x142bca680.
SettingT<INISettingCollection> uXPCooldownTimer("uXPCooldownTimer:Interface", 250u);
}   // namespace ns_atexit_uXPCooldownTimer

// @f4 0x142bca6c0
namespace ns_atexit_uXPLevelUpDelay {
// src: PC_PDB_2019 0x142a802e0: uXPLevelUpDelay. One definition, two functions: its dynamic initializer 0x142a802e0 and its atexit
// destructor 0x142bca6c0.
SettingT<INISettingCollection> uXPLevelUpDelay("uXPLevelUpDelay:Interface", 5250u);
}   // namespace ns_atexit_uXPLevelUpDelay

// @f4 0x142bca700
namespace ns_atexit_uXPNormalDelay {
// src: PC_PDB_2019 0x142a80340: uXPNormalDelay. One definition, two functions: its dynamic initializer 0x142a80340 and its atexit
// destructor 0x142bca700.
SettingT<INISettingCollection> uXPNormalDelay("uXPNormalDelay:Interface", 1000u);
}   // namespace ns_atexit_uXPNormalDelay

// @f4 0x142bca740
namespace ns_atexit_uXPSoundCooldownTimer {
// src: PC_PDB_2019 0x142a803a0: uXPSoundCooldownTimer. One definition, two functions: its dynamic initializer 0x142a803a0 and its atexit
// destructor 0x142bca740.
SettingT<INISettingCollection> uXPSoundCooldownTimer("uXPSoundCooldownTimer:Interface", 1000u);
}   // namespace ns_atexit_uXPSoundCooldownTimer
