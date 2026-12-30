// Functions of game/interface/hud/HUDNotificationsModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <xmmintrin.h>
#include <stdint.h>
#include "Setting.h"
#include <emmintrin.h>
#include <intrin.h>
#include "NiObject.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/BSTValueState.h"
#include "shared/CanDisplayNextHUDObjective.h"
#include "shared/DispatchObject.h"
#include "shared/FixedString.h"
#include "shared/GlobalEventSourceHolder.h"
#include "shared/LockFields.h"
#include "shared/ManagedObject.h"
#include "shared/OptionalEventValue.h"
#include "shared/OptionalSourceValue.h"
#include "shared/OwnerStandIn.h"
#include "shared/Part.h"
#include "shared/RegisteredObject.h"
#include "shared/SearchValue.h"
#include "shared/ShowingExperienceEvent.h"
#include "shared/BSTOptional.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "shared/XPChangeData.h"
#include "types/HUDNotificationDisplayData.h"
#include "types/ExperienceMeterDisplayEvent.h"
#include "types/BGSBaseAlias.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140a64d70  game/interface/hud/HUDNotificationsModel.cpp:84
namespace ns_HUDNotificationsModel_ctor {
class HUDExperienceUpdateEvent;
struct HUDNotificationEvent;
struct HUDModeEvent;

// src: RTTI and event registration signatures.
enum BSEventNotifyControl { kContinue, kStop };

template <class Event>
class BSTEventSource;


extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array) throw();

// src: PC_PDB_2019 for the class template and its allocator and size bases.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
    BSTArray() throw()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }

private:
    Allocator allocator;
    BSTArrayBase array;
};

// src: RegisterSink symbols and the dynamic sink lists in the event source.
template <class Event>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<Event>* sink) throw();

private:
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegistrations;
    BSTArray<BSTEventSink<Event>*> pendingUnregistrations;
    BSSpinLock lock;
    bool notifying;
};

// src: PC_PDB_2019 for the singleton and its event sources.
class BSTGlobalEvent
{
public:
    struct KillSDMEvent;
    class KillSDMEventSource;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent>
    {
    public:
        explicit EventSource(KillSDMEventSource* shutdownSource) throw();
        BSEventNotifyControl ProcessEvent(const KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
    private:
        void* singletonRegistration;

    public:
        BSTEventSource<Event> source;
    };

    class KillSDMEventSource : public BSTEventSource<KillSDMEvent>
    {
    };

    virtual ~BSTGlobalEvent();
    void* singletonRegistration;
    KillSDMEventSource shutdownSource;
};

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>* BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent;
extern BSTGlobalEvent::EventSource<HUDNotificationEvent>* BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
extern BSTGlobalEvent::EventSource<HUDModeEvent>* BSTSingletonSDMBase_pinstanceS_HUDModeEvent;
extern BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent> BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExperienceUpdateEvent;
extern BSTGlobalEvent::EventSource<HUDNotificationEvent> BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent;
extern BSTGlobalEvent::EventSource<HUDModeEvent> BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent;

// src: PC_PDB_2019 for the HUD mode queries and constructor.
struct HUDModeInitParams;

extern "C" const HUDModeInitParams& nsHUDModes_QQuestUpdateModesA() throw();
extern "C" const HUDModeInitParams& nsHUDModes_QExperienceMeterModesA() throw();
extern "C" const HUDModeInitParams& nsHUDModes_QTutorialTextModesA() throw();

namespace nsHUDModes
{
    const HUDModeInitParams& QMessagesModesA() throw();
}

class HUDModeType;
class HUDModes
{
public:
    explicit HUDModes(const HUDModeInitParams& params) throw();

private:
    BSTArray<HUDModeType> modes;
    const HUDModeInitParams* initParams;
};

// src: PC_PDB_2019 for the inline optional and the value event templates.
template <class T>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}

private:
    union
    {
        T value;
    };
    bool hasValue;
};

class BSTValueEventSourceBase
{
public:
    virtual ~BSTValueEventSourceBase();

private:
    void* valueEventSource;
};

template <class Event>
class BSTValueEventSource : public BSTValueEventSourceBase
{
public:
    BSTValueEventSource() throw();
    ~BSTValueEventSource() throw();

private:
    BSTOptional<typename Event::Value> latestValue;
};

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    BSTValueEventSink() throw();
    ~BSTValueEventSink() throw();
    BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source);

private:
    BSTValueEventSource<Event>* valueEventSource;
    BSTOptional<typename Event::Value> latestValue;
};

// src: Event payload types from the value setter signatures and model layout.
namespace nsHUDTypes
{
    class NotificationInfo;
    class ObjectiveData
    {
        void* objective;
        BSFixedString displayText;
    };
}

struct HUDNotificationDisplayData
{
    BSFixedString displayText;
    BSFixedString vaultBoySwfName;
};

struct ExperienceMeterDisplayData
{
    int32_t experience;
    int32_t level;
};

class HUDTutorialTextEvent { public: typedef BSFixedString Value; };
class HUDObjectiveDisplayEvent { public: typedef nsHUDTypes::ObjectiveData Value; };
class HUDQuestVaultBoySwfName { public: typedef BSFixedString Value; };
class HUDNotificationDisplayEvent { public: typedef HUDNotificationDisplayData Value; };
class ShowingExperienceEvent { public: typedef bool Value; };
class CanDisplayNextHUDObjective { public: typedef bool Value; };
class HasHUDMessagesEvent { public: typedef bool Value; };
class ShowingFeaturedItemVaultBoyEvent { public: typedef bool Value; };
class ExperienceMeterDisplayEvent { public: typedef ExperienceMeterDisplayData Value; };

// src: PC_PDB_2019 for the timer and experience pool types.
#pragma pack(push, 4)
struct ManualCountdownTimer
{
    uint64_t remainingTime;
    bool running;

    ManualCountdownTimer() : remainingTime(0), running(false) {}
};

struct XPChangeData
{
    int32_t initialExperience;
    int32_t earnedExperience;
    int32_t initialLevel;
    int32_t finalLevel;
};
#pragma pack(pop)

struct CountdownTimer
{
    uint64_t startTime;
    uint64_t endTime;
    bool running;

    CountdownTimer() : startTime(0), endTime(0), running(false) {}
};

struct ExperienceModelData;

template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena
{
    struct Block;

public:
    BSTObjectArena()
        : firstBlock(0), lastBlock(&firstBlock), currentBlock(0), freeBlocks(0),
          nextEntry(0), firstEntry(0), size(0)
    {
    }

private:
    Block* firstBlock;
    Block** lastBlock;
    Block* currentBlock;
    Block* freeBlocks;
    T* nextEntry;
    T* firstEntry;
    uint32_t size;
};

namespace nsUIDebug
{
    class UIDebugLogger_NoOp {};
}

// src: reasoned name for an initially unlocked spin lock.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// src: PC_PDB_2019 0x140a64d70
class HUDNotificationsModel :
    public BSTEventSink<HUDExperienceUpdateEvent>,
    public BSTEventSink<HUDNotificationEvent>,
    public BSTEventSink<HUDModeEvent>,
    public nsUIDebug::UIDebugLogger_NoOp
{
public:
    HUDNotificationsModel();
    virtual ~HUDNotificationsModel();

private:
    BSEventNotifyControl ProcessEvent(const HUDExperienceUpdateEvent& event, BSTEventSource<HUDExperienceUpdateEvent>* source);
    BSEventNotifyControl ProcessEvent(const HUDNotificationEvent& event, BSTEventSource<HUDNotificationEvent>* source);
    BSEventNotifyControl ProcessEvent(const HUDModeEvent& event, BSTEventSource<HUDModeEvent>* source);

    HUDModes QuestUpdateModes;
    HUDModes ExperienceMeterModes;
    HUDModes TutorialTextModes;
    HUDModes MessagesModes;
    BSTArray<nsHUDTypes::NotificationInfo> NotificationsA;
    InitializedSpinLock NotificationsArrayLock;
    BSTValueEventSource<HUDTutorialTextEvent> TutorialText;
    BSTValueEventSource<HUDObjectiveDisplayEvent> CurrentObjective;
    BSTValueEventSource<HUDQuestVaultBoySwfName> CurrentQuestVaultBoy;
    BSTValueEventSource<HUDNotificationDisplayEvent> CurrentNotification;
    BSTValueEventSource<ShowingExperienceEvent> ShowingExperience;
    BSTValueEventSink<CanDisplayNextHUDObjective> CanShowNextObjective;
    BSTValueEventSink<HasHUDMessagesEvent> HasHUDMessages;
    BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;
    ManualCountdownTimer DisplayTimer;
    ManualCountdownTimer PostDisplayCooldownTimer;
    ManualCountdownTimer SyncedEventTimer;
    BSTObjectArena<ExperienceModelData, BSTObjectArenaHeapAlloc, 32> ExperienceUpdatesA;
    InitializedSpinLock ExperienceArenaLock;
    BSTValueEventSource<ExperienceMeterDisplayEvent> ExperienceDisplayData;
    BSTOptional<XPChangeData> CurrentSyncedXP;
    ManualCountdownTimer ExperienceDisplayTimer;
    ManualCountdownTimer ExperienceSoundDelayTimer;
    ManualCountdownTimer ExperienceDisplayCooldownTimer;
    CountdownTimer ExperienceSoundCooldownTimer;
};

// src: PC_PDB_2019 0x140a64d70
HUDNotificationsModel::HUDNotificationsModel()
    : QuestUpdateModes(nsHUDModes_QQuestUpdateModesA()),
      ExperienceMeterModes(nsHUDModes_QExperienceMeterModesA()),
      TutorialTextModes(nsHUDModes_QTutorialTextModesA()),
      MessagesModes(nsHUDModes::QMessagesModesA()),
      NotificationsArrayLock(),
      ExperienceArenaLock()
{
    BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>* experienceEvents = BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent;
    if (!experienceEvents)
    {
        experienceEvents = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExperienceUpdateEvent) BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->shutdownSource);
        BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent = experienceEvents;
    }
    experienceEvents->source.RegisterSink(this);

    BSTGlobalEvent::EventSource<HUDNotificationEvent>* notificationEvents = BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
    if (!notificationEvents)
    {
        notificationEvents = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent) BSTGlobalEvent::EventSource<HUDNotificationEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->shutdownSource);
        BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent = notificationEvents;
    }
    notificationEvents->source.RegisterSink(this);

    BSTGlobalEvent::EventSource<HUDModeEvent>* modeEvents = BSTSingletonSDMBase_pinstanceS_HUDModeEvent;
    if (!modeEvents)
    {
        modeEvents = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent) BSTGlobalEvent::EventSource<HUDModeEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->shutdownSource);
        BSTSingletonSDMBase_pinstanceS_HUDModeEvent = modeEvents;
    }
    modeEvents->source.RegisterSink(this);
}
}   // namespace ns_HUDNotificationsModel_ctor

// @f4 0x140a658d0  game/interface/hud/HUDNotificationsModel.cpp:697
namespace ns_HUDNotificationsModel_ProcessEvent_HUDExperienceUpdateEvent {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Vec4 {
    __m128 m;
};

extern "C" {
    void* __fastcall BSTObjectArena_ExperienceModelData_BSTObjectArenaHeapAlloc_32_Reserve(void* p);
    void __fastcall ExperienceModelData_ctor(void* p, __m128* v);
}

struct Obj {
    uint8_t unk0[0x1d0];
    uint8_t m_1d0[0x38];
    BSSpinLock m_208;

    uint32_t target(const float* v);
};

uint32_t Obj::target(const float* v) {
    LockGuard guard(&m_208);
    __m128 tmp = _mm_loadu_ps(v);
    void* p = BSTObjectArena_ExperienceModelData_BSTObjectArenaHeapAlloc_32_Reserve(m_1d0);
    if (p) {
        ExperienceModelData_ctor(p, &tmp);
    }
    return 0;
}
}   // namespace ns_HUDNotificationsModel_ProcessEvent_HUDExperienceUpdateEvent

// @f4 0x140a65970  game/interface/hud/HUDNotificationsModel.cpp:102
namespace ns_HUDNotificationsModel_ProcessEvent_HUDModeEvent {
extern "C" void HUDModes_OnHUDModesChanged(void* self, void* arg);

struct HUDNotificationsModel {
    uint8_t unk00[0x28];
    uint8_t field28[0x20];
    uint8_t field48[0x20];
    uint8_t field68[0x20];
};

extern "C" uint32_t HUDNotificationsModel_ProcessEvent(HUDNotificationsModel* self, void** arEvent)
{
    void* value = *arEvent;
    HUDModes_OnHUDModesChanged(self->field28, value);
    value = *arEvent;
    HUDModes_OnHUDModesChanged(self->field68, value);
    value = *arEvent;
    HUDModes_OnHUDModesChanged(reinterpret_cast<uint8_t*>(self) + 8, value);
    value = *arEvent;
    HUDModes_OnHUDModesChanged(self->field48, value);
    return Continue;
}
}   // namespace ns_HUDNotificationsModel_ProcessEvent_HUDModeEvent

// @f4 0x140a659d0  game/interface/hud/HUDNotificationsModel.cpp:217
namespace ns_HUDNotificationsModel_UpdateNotificationVignette {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);
extern "C" void BSFixedString_dtor(void* self);
extern "C" bool nsHUDNotifications_IsObjectiveNotification(void* self);
extern "C" bool nsHUDNotifications_IsQuestNotification(void* self);
extern "C" bool nsHUDNotifications_IsLocationDiscoveredNotification(void* self);
extern "C" void HUDNotificationsModel_UpdateObjectivesVignette(void* self);
extern "C" void HUDNotificationsModel_UpdateQuestVignette(void* self);
extern "C" void HUDNotificationsModel_UpdateLocationVignette(void* self);
extern "C" uint64_t appTimer_uiLastTime;

struct HUDNotificationsModel {
    uint8_t unk00[0x98];
    uint8_t* NotificationsA_pBuffer;
};

struct Sub {
    uint8_t unk00[0x30];
    uint8_t unk30[0x18];
    uint64_t unk48;
    uint8_t unk50;
};

extern "C" void HUDNotificationsModel_UpdateNotificationVignette(HUDNotificationsModel* self)
{
    uint8_t buf[8];
    BSFixedString_ctor_2(buf, self->NotificationsA_pBuffer + 0x30);
    Sub* sub = reinterpret_cast<Sub*>(self->NotificationsA_pBuffer);
    bool bl;
    if (sub->unk50 != 0 && appTimer_uiLastTime >= sub->unk48) {
        bl = true;
    } else {
        bl = false;
    }
    if (nsHUDNotifications_IsObjectiveNotification(buf)) {
        if (bl) {
            HUDNotificationsModel_UpdateObjectivesVignette(self);
        }
    } else if (nsHUDNotifications_IsQuestNotification(buf)) {
        if (bl) {
            HUDNotificationsModel_UpdateQuestVignette(self);
        }
    } else if (nsHUDNotifications_IsLocationDiscoveredNotification(buf)) {
        if (bl) {
            HUDNotificationsModel_UpdateLocationVignette(self);
        }
    }
    BSFixedString_dtor(buf);
}
}   // namespace ns_HUDNotificationsModel_UpdateNotificationVignette

// @f4 0x140a65a80  game/interface/hud/HUDNotificationsModel.cpp:248
namespace ns_HUDNotificationsModel_UpdateObjectivesVignette {
namespace nsHUDTypes {
struct ObjectiveData;
}
class HUDObjectiveDisplayEvent;

template <class T>
struct BSTValueEventSource {
    void* slot000;
    void* slot008;
    void* slot010;
    void* slot018;
    void* slot020;
    void* slot028;
    void* slot030;
    void* slot038;
    void* slot040;
    void* slot048;
    void* slot050;
    void* slot058;
    void* slot060;
    void* slot068;
    void* slot070;
    void* slot078;
    void* slot080;
    void* slot088;
    void SetValue(nsHUDTypes::ObjectiveData& value);
};

struct ObjectiveHolder {
    void* unk000;
    void* unk008;
    void* unk010;
    nsHUDTypes::ObjectiveData* data;
    void* unk020;
    uint32_t state;
    uint32_t unk02C;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* list;
};

struct LockGuard {
    BSSpinLock* lock;
    LockGuard(BSSpinLock* l) : lock(l) { lock->Lock(0); }
    void Release() { if (lock) lock->Unlock(); }
};

void BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_Remove(void* slot, int a, int b);
bool nsHUDNotifications_IsObjectiveNotification(void* p);
void BSTArray_nsHUDTypes_NotificationInfo_BSTArrayHeapAllocator_Remove(void* slot, int a, int b);
void HUDNotificationsModel_UpdateDisplayTimers(void* self, uint32_t a, uint32_t b);
extern uint32_t uObjectiveVignetteDisplayTime_Min_uValue_str;
extern uint32_t uObjectiveVignetteDisplayTime_Max_uValue_str;

struct HUDNotificationsModel {
    void* unk000;
    void* unk008;
    void* unk010;
    void* QuestUpdateModes_ValidHUDModesA_pBuffer;
    void* unk020;
    void* unk028;
    void* unk030;
    void* ExperienceMeterModes_ValidHUDModesA_pBuffer;
    void* unk040;
    void* unk048;
    void* unk050;
    void* TutorialTextModes_ValidHUDModesA_pBuffer;
    void* unk060;
    void* unk068;
    void* unk070;
    void* MessagesModes_ValidHUDModesA_pBuffer;
    void* unk080;
    void* unk088;
    void* unk090;
    ObjectiveHolder* NotificationsA_pBuffer;
    void* unkA0;
    uint32_t NotificationsA_iSize;
    uint32_t unkAC;
    void* NotificationsArrayLock;
    void* unk0B8;
    void* TutorialText_OptionalValue_AlignedBuffer;
    void* unk0C8;
    void* TutorialText_DataLock;
    BSTValueEventSource<HUDObjectiveDisplayEvent> events;
    uint8_t flagA;
    uint8_t CanShowNextObjective_EventDataStruct_OptionalValue_hasValue;
    uint16_t unk16A;
    BSSpinLock lock;
    uint32_t unk174;
    uint32_t unk178;
    uint32_t unk17C;
    uint32_t unk180;
    uint32_t HasHUDMessages_DataLock_OwningThread;
    uint32_t HasHUDMessages_DataLock_uiLockCount;
    uint32_t unk18C;
    uint32_t unk190;
    uint32_t unk194;
    uint32_t unk198;
    uint32_t ShowingFeaturedItemVaultBoy_DataLock_OwningThread;
    uint32_t ShowingFeaturedItemVaultBoy_DataLock_uiLockCount;
    uint32_t unk1A4;
    uint32_t DisplayTimer_TimeRemaining;
    uint32_t DisplayTimer_CountdownDuration;
    uint8_t DisplayTimer_IsActive;
    void UpdateObjectivesVignette();
};

void HUDNotificationsModel::UpdateObjectivesVignette()
{
    if (NotificationsA_pBuffer->state != 0) {
        LockGuard guard(&lock);
        bool pending = false;
        if (CanShowNextObjective_EventDataStruct_OptionalValue_hasValue != 0)
            pending = flagA == 1;
        guard.Release();
        if (pending) {
            events.SetValue(*NotificationsA_pBuffer->data);
            BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_Remove(&NotificationsA_pBuffer->data, 0, 1);
            DisplayTimer_IsActive = 0;
        }
    }
    if (NotificationsA_pBuffer->state == 0) {
        if (NotificationsA_iSize > 1 && nsHUDNotifications_IsObjectiveNotification(&NotificationsA_pBuffer->list)) {
            BSTArray_nsHUDTypes_NotificationInfo_BSTArrayHeapAllocator_Remove(&NotificationsA_pBuffer, 0, 1);
            return;
        }
        HUDNotificationsModel_UpdateDisplayTimers(this, uObjectiveVignetteDisplayTime_Min_uValue_str, uObjectiveVignetteDisplayTime_Max_uValue_str);
    }
}
}   // namespace ns_HUDNotificationsModel_UpdateObjectivesVignette

// @f4 0x140a65b90  game/interface/hud/HUDNotificationsModel.cpp:315
namespace ns_HUDNotificationsModel_UpdateQuestVignette {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);
uint64_t BSFixedString_dtor(uint64_t);
uint64_t HUDNotificationsModel_UpdateQuestVignette_QuestFailed(uint64_t);
uint64_t HUDNotificationsModel_UpdateQuestVignette_QuestCompleted(uint64_t);
uint64_t HUDNotificationsModel_UpdateQuestVignette_QuestAdded(uint64_t);

extern uint64_t HUDCRC32_HDT_QUEST_ADDED;
extern uint64_t HUDCRC32_HDT_QUEST_COMPLETED;
extern uint64_t HUDCRC32_HDT_QUEST_FAILED;

uint64_t HUDNotificationsModel_UpdateQuestVignette(uint64_t self)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x98);
    BSFixedString_ctor_2(reinterpret_cast<uintptr_t>(&outputValue1), (value1 + 0x30));
    const uint64_t value3 = outputValue1;
    const uint64_t value4 = HUDCRC32_HDT_QUEST_ADDED;
    if (!(value3 != value4)) {
        const uint64_t callResult2 = HUDNotificationsModel_UpdateQuestVignette_QuestAdded(self);
        const uint64_t callResult3 = BSFixedString_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult3;
    }
    const uint64_t value5 = HUDCRC32_HDT_QUEST_COMPLETED;
    if (!(value3 != value5)) {
        const uint64_t callResult2 = HUDNotificationsModel_UpdateQuestVignette_QuestCompleted(self);
        const uint64_t callResult3 = BSFixedString_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult3;
    }
    const uint64_t value6 = HUDCRC32_HDT_QUEST_FAILED;
    if (!(value3 != value6)) {
        const uint64_t callResult2 = HUDNotificationsModel_UpdateQuestVignette_QuestFailed(self);
        const uint64_t callResult3 = BSFixedString_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult3;
    }
    const uint64_t callResult2 = BSFixedString_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace ns_HUDNotificationsModel_UpdateQuestVignette

// @f4 0x140a66a70  game/interface/hud/HUDNotificationsModel.cpp:704
namespace ns_HUDNotificationsModel_CanDisplayXPChange {
// src: reasoned name. What is matched: a required flag at +0xc.
struct ExperienceModelData {
    char unk00[0xc];
    bool ChangeData_SyncedXP;  // 0C
};

bool XPChangeData_operator_eq(const void* key, const ExperienceModelData* value);  // compares the key with the value

// src: reasoned name. An object with a key at +0x230 and a has-key flag at +0x240.
struct HUDNotificationsModel {
    char unk000[0x230];
    char key[0x10];   // 230
    bool CurrentSyncedXP_hasValue;      // 240
    bool CanDisplayXPChange(const ExperienceModelData& value);
};

// src: reasoned name. True when the value is not required, or the matcher has a key equal to it.
bool HUDNotificationsModel::CanDisplayXPChange(const ExperienceModelData& arData)
{
    return !arData.ChangeData_SyncedXP || (CurrentSyncedXP_hasValue && XPChangeData_operator_eq(key, &arData));
}
}   // namespace ns_HUDNotificationsModel_CanDisplayXPChange

// @f4 0x140a66ab0  game/interface/hud/HUDNotificationsModel.cpp:600
namespace ns_HUDNotificationsModel_OnExperienceRollupComplete {
struct XPChangeData {
    XPChangeData(unsigned level, float previousExperience, float experienceDelta, bool syncWithNotification);

    unsigned level;
    float previousExperience;
    float experienceDelta;
    bool syncWithNotification;
};

struct ExperienceModelData {
    explicit ExperienceModelData(const XPChangeData& change);

    XPChangeData change;
    float currentExperience;
    float levelExperience;
    float nextLevelExperience;
    float levelExperienceDelta;
    float previousProgress;
    float currentProgress;
};

template <class T, class Allocator, unsigned PageSize> class BSTObjectArena : public Allocator {
    struct Page {
        T items[PageSize];
        Page* next;
    };

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* write;
    T* read;
    uint32_t count;

public:
    T& Front() { return *read; }
    uint32_t size() const { return count; }

    void PopFront()
    {
        ++read;
        if (read >= head->items + PageSize) {
            Page* next = head->next;
            if (head == tail) {
                tailLink = &head;
                write = nullptr;
                read = nullptr;
                tail = nullptr;
            } else {
                read = next->items;
            }
            head->next = freePages;
            Page* page = head;
            head = next;
            freePages = page;
        }
        --count;
    }
};

extern SettingT<INISettingCollection> uXPNormalDelay;
extern SettingT<INISettingCollection> uXPLevelUpDelay;

struct NotificationTimer {
    explicit NotificationTimer(unsigned delay)
        : remaining(static_cast<float>(delay) * 0.001f), duration(remaining)
    {
    }

    float remaining;
    float duration;
};

template <class T> struct BSTOptional {
    T value;
    bool hasValue;

    template <class A> void Emplace(A argument)
    {
        hasValue = true;
        new (&value) T(argument);
    }
};

struct ExperienceMeterDisplayData {
    unsigned level;
    float progress;
    bool isLevelUp;
    bool isVisible;
};


template <class Event> class BSTValueEventSource {
public:
    virtual ~BSTValueEventSource();
    BSTOptional<ExperienceMeterDisplayData> current;
};

class HUDNotificationsModel {
    void OnExperienceRollupComplete();
    bool CanDisplayXPChange(const ExperienceModelData& experience) const;
    void OnNextExperienceDisplayed(bool merged);

    unsigned char notificationState[0x1d0];
    BSTObjectArena<ExperienceModelData, BSTObjectArenaHeapAlloc, 32> experienceQueue;
    BSSpinLock experienceQueueLock;
    BSTValueEventSource<ExperienceMeterDisplayEvent> experienceMeterDisplay;
    BSSpinLock experienceDisplayLock;
    BSTOptional<XPChangeData> syncedExperience;
    BSTOptional<NotificationTimer> experienceDisplayTimer;
};

// src: PC_PDB_2019 0x140a66ab0
void HUDNotificationsModel::OnExperienceRollupComplete()
{
    const ExperienceModelData oldFrontCopy = experienceQueue.Front();
    experienceQueue.PopFront();
    const XPChangeData& change = oldFrontCopy.change;
    if (!experienceQueue.size()) {
        const unsigned delay = !(experienceMeterDisplay.current.value.progress < 1.0f)
                                   ? uXPLevelUpDelay.uValue.u
                                   : uXPNormalDelay.uValue.u;
        experienceDisplayTimer.Emplace(delay);
    } else {
        ExperienceModelData& next = experienceQueue.Front();
        if (experienceMeterDisplay.current.value.progress < 1.0f &&
            change.level == next.change.level) {
            if (!change.syncWithNotification && CanDisplayXPChange(next)) {
                next.change.previousExperience = change.previousExperience;
                next.previousProgress = oldFrontCopy.previousProgress;
                next.change.experienceDelta += change.experienceDelta;
                OnNextExperienceDisplayed(true);
                return;
            }
            experienceDisplayTimer.Emplace(uXPNormalDelay.uValue.u);
        } else {
            experienceDisplayTimer.Emplace(uXPLevelUpDelay.uValue.u);
        }
    }
}
}   // namespace ns_HUDNotificationsModel_OnExperienceRollupComplete

// @f4 0x140a66c90  game/interface/hud/HUDNotificationsModel.cpp:635
namespace ns_HUDNotificationsModel_OnNextExperienceDisplayed {
struct HUDNotificationsModel {
    uint8_t unk000[0x250];
    float ExperienceSoundDelayTimer_TimeRemaining;
    float ExperienceSoundDelayTimer_CountdownDuration;
    uint8_t ExperienceSoundDelayTimer_IsActive;
    uint8_t unk259[0x270 - 0x259];
    uint64_t ExperienceSoundCooldownTimer_EndTime;
    uint8_t ExperienceSoundCooldownTimer_IsActive;
    void OnNextExperienceDisplayed(bool force);
};

extern uint8_t bCanPlayAnotherSoundIfAlreadyDisplaying_uValue_str;
extern uint32_t uDelayBeforePlayingXPSoundMS_uValue_str;
extern uint64_t appTimer_uiLastTime;
extern float real_3a83126f;

void HUDNotificationsModel::OnNextExperienceDisplayed(bool aExperienceMeterCurrentlyDisplaying)
{
    if (aExperienceMeterCurrentlyDisplaying) {
        if (bCanPlayAnotherSoundIfAlreadyDisplaying_uValue_str != 0) {
            if (ExperienceSoundCooldownTimer_IsActive != 0) {
                uint64_t counter = ExperienceSoundCooldownTimer_EndTime;
                if (appTimer_uiLastTime < counter)
                    return;
            }
        } else {
            return;
        }
    }
    if (ExperienceSoundDelayTimer_IsActive == 0 || ExperienceSoundDelayTimer_TimeRemaining <= 0.0f) {
        uint32_t ticks = uDelayBeforePlayingXPSoundMS_uValue_str;
        ExperienceSoundDelayTimer_IsActive = 1;
        float seconds = (float)(int64_t)ticks * real_3a83126f;
        ExperienceSoundDelayTimer_TimeRemaining = seconds;
        ExperienceSoundDelayTimer_CountdownDuration = seconds;
    }
}
}   // namespace ns_HUDNotificationsModel_OnNextExperienceDisplayed

// @f4 0x140a66d00  game/interface/hud/HUDNotificationsModel.cpp:648
namespace ns_HUDNotificationsModel_SetSyncedXPUpdate {
extern float real_3a83126f;

struct HUDNotificationsModel
{
    uint8_t unk00[0x230];
    float CurrentSyncedXP_AlignedBuffer__Val;
    float b;
    float c;
    float d;
    uint8_t CurrentSyncedXP_hasValue;
    uint8_t unk241[0x25c - 0x241];
    float ExperienceDisplayCooldownTimer_TimeRemaining;
    float ExperienceDisplayCooldownTimer_CountdownDuration;
    uint8_t ExperienceDisplayCooldownTimer_IsActive;
    void SetSyncedXPUpdate(const float* values, unsigned int milliseconds);
};

void HUDNotificationsModel::SetSyncedXPUpdate(const float* arXPChange, unsigned int aStartDelayMS)
{
    CurrentSyncedXP_AlignedBuffer__Val = arXPChange[0];
    b = arXPChange[1];
    c = arXPChange[2];
    d = arXPChange[3];

    if (!CurrentSyncedXP_hasValue)
        CurrentSyncedXP_hasValue = 1;

    ExperienceDisplayCooldownTimer_IsActive = 1;
    float seconds = (float)(int64_t)aStartDelayMS * real_3a83126f;
    ExperienceDisplayCooldownTimer_TimeRemaining = seconds;
    ExperienceDisplayCooldownTimer_CountdownDuration = seconds;
}
}   // namespace ns_HUDNotificationsModel_SetSyncedXPUpdate

// @f4 0x140a66ec0  game/interface/hud/HUDNotificationsModel.cpp:676
namespace ns_HUDNotificationsModel_IsExperienceMeterReadyToShowSyncedXP {
extern "C" void BSSpinLock_Lock(BSSpinLock* self, uint32_t a);
extern "C" bool HUDNotificationsModel_IsShowingXP(void* self);
extern "C" bool XPChangeData_operator_eq(void* self, void* a);

struct Lock {
    uint32_t owningThread;
    volatile long lockCount;
};

struct Cls {
    uint8_t unk00[0x1f8];
    void* unk_1f8;
    uint32_t unk200;
    uint8_t unk204[4];
    Lock lock208;
};

extern "C" bool HUDNotificationsModel_IsExperienceMeterReadyToShowSyncedXP(Cls* self, void* arXPChangeData)
{
    Lock* lock = &self->lock208;
    BSSpinLock_Lock(reinterpret_cast<BSSpinLock*>(lock), 0);
    bool result;
    if (!HUDNotificationsModel_IsShowingXP(self) && self->unk200 != 0 && XPChangeData_operator_eq(self->unk_1f8, arXPChangeData)) {
        result = true;
    } else {
        result = false;
    }
    if (lock != nullptr) {
        long old = lock->lockCount;
        long val = old - 1;
        if (val == 0) {
            lock->owningThread = static_cast<uint32_t>(val);
            _mm_mfence();
            _InterlockedCompareExchange(&lock->lockCount, val, old);
        } else {
            _InterlockedDecrement(&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_HUDNotificationsModel_IsExperienceMeterReadyToShowSyncedXP

// @f4 0x140a66f60  game/interface/hud/HUDNotificationsModel.cpp:682
// src: reasoned name. The handle checked for validity.
class CheckedHandle {
public:
    bool XPChangeData_operator_eq();
};

// src: reasoned name. An owner with a handle at +0x1f8 and a 32-bit count at +0x200.
class HandleOwner {
public:
    bool HUDNotificationsModel_IsFrontXPChange() const;

    char unk000[0x1f8];
    CheckedHandle* handle;  // 1f8
    uint32_t count;         // 200
};

// Whether there is something and the handle is valid.
bool HandleOwner::HUDNotificationsModel_IsFrontXPChange() const
{
    return count && handle->XPChangeData_operator_eq();
}

// @f4 0x140a67050  shared/tesforms/character/BGSBaseAlias.h:166
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t HUDNotificationsModel_lambda_1a1336f5_operator_call(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::HUDNotificationsModel_lambda_1a1336f5_operator_call(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}

// @f4 0x140a67080  shared/tesforms/character/BGSBaseAlias.h:166

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t HUDNotificationsModel_lambda_1a1336f5_helper_func_cdecl(BGSBaseAlias* object)
{
    if (object) {
        object->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x140a67130  game/interface/hud/HUDNotificationsModel.cpp:140
namespace ns_HUDNotificationsModel_lambda_f313a7d9_operator_call {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag byte at +0x110 kept under its spin lock at +0x118.
struct LockedFlagOwner_118_110 {
    char unk000[0x110];
    bool flag;  // 110
    char unk111[0x7];
    BSSpinLock lock;  // 118
};

// src: reasoned name. A functor holding the object.
struct LockedFlagReader_118_110 {
    LockedFlagOwner_118_110* owner;  // 00
};

// src: reasoned name (one instance of a functor template). Reads the owner's flag under its lock.
bool HUDNotificationsModel_lambda_f313a7d9_operator_call(LockedFlagReader_118_110* reader)
{
    LockedFlagOwner_118_110* owner = reader->owner;
    BSAutoSpinLock locker(&owner->lock);
    return owner->flag;
}
}   // namespace ns_HUDNotificationsModel_lambda_f313a7d9_operator_call

// @f4 0x140a671b0  game/interface/hud/HUDNotificationsModel.cpp:143
namespace ns_HUDNotificationsModel_lambda_0cb0d514_operator_call {

// Tests whether one HUD notification is a quest notification.  src: PDB 1.10.155
bool nsHUDNotifications_IsQuestNotification(const BSFixedString* text);

// One queued HUD notification; only its text is inspected here.  src: PDB 1.10.155
struct NotificationEntry {
    uint8_t pad0[0x30];
    BSFixedString text;
    uint8_t pad1[0x38];
};

// The notifications queue: a heap block plus the shared array base.  src: PDB 1.10.155
struct NotificationArray : BSTArrayHeapAllocator, BSTArrayBase {};

// The model that owns the queue.  src: PDB 1.10.155
struct HUDNotificationsModel {
    uint8_t pad0[0x98];
    NotificationArray notifications;
};

// The predicate's capture: the notifications model.  src: PDB 1.10.155
struct QuestNotificationPredicate {
    HUDNotificationsModel* model;

    // True when any queued notification is a quest notification.  src: PDB 1.10.155
    char operator()() const;
};

char QuestNotificationPredicate::operator()() const
{
    const NotificationArray* const queue = &model->notifications;
    const NotificationEntry* end = nullptr;
    const NotificationEntry* iter = nullptr;

    if (queue->size != 0) {
        iter = static_cast<const NotificationEntry*>(queue->data);
        end = iter + queue->size;
    }

    for (const NotificationEntry* it = iter; it != end; ++it) {
        if (nsHUDNotifications_IsQuestNotification(&it->text))
            return 1;
    }
    return 0;
}
}   // namespace ns_HUDNotificationsModel_lambda_0cb0d514_operator_call

// @f4 0x140a67230  game/interface/hud/HUDNotificationsModel.cpp:149
namespace ns_HUDNotificationsModel_lambda_7adbdffe_operator_call {
// addr: 0x140a67230
// src: public symbol name, PC_PDB_2019 0x140a67230
struct Item { char pad[0x30]; char sub[0x40]; };
struct Arr {
    char pad[0x98]; Item* data; char pad2[0x8]; unsigned int count;
    bool AnyMatch() const;
};
struct Ref { Arr* p; };
bool nsHUDNotifications_IsQuestNotification(void* p);
bool Arr::AnyMatch() const {
    Item* it = count == 0 ? 0 : data;
    Item* last = count == 0 ? 0 : data + count;
    for (; it != last; ++it) {
        if (nsHUDNotifications_IsQuestNotification(it->sub)) return true;
    }
    return false;
}
bool HUDNotificationsModel_lambda_7adbdffe_operator_call(Ref** self) { return (*self)->p->AnyMatch(); }
}   // namespace ns_HUDNotificationsModel_lambda_7adbdffe_operator_call

// @f4 0x140a67320  game/interface/hud/HUDNotificationsModel.cpp:153
namespace ns_HUDNotificationsModel_lambda_a798ac73_operator_call {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x181 and a state byte at +0x180 under its spin lock at +0x184.
struct LockedStateOwner_184_181_180 {
    char unk000[0x180];
    uint8_t state;  // 180
    bool flag;  // 181
    char unk182[0x2];
    BSSpinLock lock;  // 184
};

// src: reasoned name. A functor holding the object.
struct LockedStateReader_184_181_180 {
    LockedStateOwner_184_181_180* owner;  // 00
};

// src: reasoned name (one instance of a functor template). Under the owner's lock, whether the flag is set and the
// state is 1.
bool HUDNotificationsModel_lambda_a798ac73_operator_call(LockedStateReader_184_181_180* reader)
{
    LockedStateOwner_184_181_180* owner = reader->owner;
    BSAutoSpinLock locker(&owner->lock);
    bool result = false;
    if (owner->flag) {
        result = owner->state == 1;
    }
    return result;
}
}   // namespace ns_HUDNotificationsModel_lambda_a798ac73_operator_call

// @f4 0x140a673b0  game/interface/hud/HUDNotificationsModel.cpp:154
namespace ns_HUDNotificationsModel_lambda_1beeb77a_operator_call {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x199 and a state byte at +0x198 under its spin lock at +0x19c.
struct LockedStateOwner_19c_199_198 {
    char unk000[0x198];
    uint8_t state;  // 198
    bool flag;  // 199
    char unk19A[0x2];
    BSSpinLock lock;  // 19C
};

// src: reasoned name. A functor holding the object.
struct LockedStateReader_19c_199_198 {
    LockedStateOwner_19c_199_198* owner;  // 00
};

// src: reasoned name (one instance of a functor template). Under the owner's lock, whether the flag is set and the
// state is 1.
bool HUDNotificationsModel_lambda_1beeb77a_operator_call(LockedStateReader_19c_199_198* reader)
{
    LockedStateOwner_19c_199_198* owner = reader->owner;
    BSAutoSpinLock locker(&owner->lock);
    bool result = false;
    if (owner->flag) {
        result = owner->state == 1;
    }
    return result;
}
}   // namespace ns_HUDNotificationsModel_lambda_1beeb77a_operator_call

// @f4 0x140a67460  game/interface/hud/HUDNotificationsModel.cpp:160
namespace ns_HUDNotificationsModel_lambda_00dd95b4_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
    Object5* m10; // +0x10
    Object7* m18; // +0x18
    Object8* m20; // +0x20
    Object10* m28; // +0x28
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object3* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x74];
    unsigned char m74; // +0x74
};

struct Object4
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object5
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object6* m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x34];
    unsigned char m34; // +0x34
};

struct Object7
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object8
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object9* m8; // +0x8
};

struct Object9
{
    uint8_t pad0[0x94];
    unsigned char m94; // +0x94
};

struct Object10
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

unsigned char HUDNotificationsModel_lambda_f313a7d9_operator_call(void*, void*);
unsigned char HUDNotificationsModel_lambda_a798ac73_operator_call(void*, void*);
unsigned char HUDNotificationsModel_lambda_1beeb77a_operator_call(void*);

bool HUDNotificationsModel_lambda_00dd95b4_operator_call(Object* apArg1)
{
    Object2* value4 = apArg1->m0;
    if (value4->m1 == 0)
    {
        Object2* value = value4;
        (&value4->m0)[0] = value4->m8->m74;
        value->m1 = 1;
        value4 = value;
    }
    if (value4->m0 != 0)
    {
        Object4* value6 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object4* value5 = apArg1->m8;
            value5->m0 = HUDNotificationsModel_lambda_1beeb77a_operator_call(&apArg1->m8->m8);
            if (value5->m1 == 0)
            {
                value5->m1 = 1;
            }
            value6 = value5;
        }
        if (value6->m0 == 0)
        {
            Object5* value10 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object5* value7 = apArg1->m10;
                apArg1->m10->m0 = apArg1->m10->m8->m34;
                value7->m1 = 1;
                value10 = value7;
            }
            void* value13 = value6;
            if (value10->m0 != 0)
            {
                Object7* value12 = apArg1->m18;
                if (apArg1->m18->m1 == 0)
                {
                    Object7* value11 = apArg1->m18;
                    value11->m0 = HUDNotificationsModel_lambda_f313a7d9_operator_call(&apArg1->m18->m8, value10);
                    if (value11->m1 == 0)
                    {
                        value11->m1 = 1;
                    }
                    value12 = value11;
                }
                if (value12->m0 != 0)
                {
                    return false;
                }
                value13 = value12;
            }
            Object8* value17 = apArg1->m20;
            if (apArg1->m20->m1 == 0)
            {
                Object8* value14 = apArg1->m20;
                apArg1->m20->m0 = apArg1->m20->m8->m94;
                value14->m1 = 1;
                value17 = value14;
            }
            void* value20 = value13;
            if (value17->m0 != 0)
            {
                Object10* value19 = apArg1->m28;
                if (apArg1->m28->m1 == 0)
                {
                    Object10* value18 = apArg1->m28;
                    value18->m0 = HUDNotificationsModel_lambda_a798ac73_operator_call(&apArg1->m28->m8, value17);
                    if (value18->m1 == 0)
                    {
                        value18->m1 = 1;
                    }
                    value19 = value18;
                }
                if (value19->m0 != 0)
                {
                    return false;
                }
                value20 = value19;
            }
            return true;
        }
    }
    return false;
}
}   // namespace ns_HUDNotificationsModel_lambda_00dd95b4_operator_call

// @f4 0x140a67590  game/interface/hud/HUDNotificationsModel.cpp:171
namespace ns_HUDNotificationsModel_lambda_ac7b54ec_operator_call {
// src: reasoned name. An object whose first field is its name text.
struct NamedText {
    const char* name;  // 00
};

// src: modding community (BSFixedString: one pooled string handle).
struct PooledName {
    void* handle;  // 00
};

void BSFixedString_ctor_2(PooledName* string, const char* text);  // BSFixedString's constructor from text

// src: reasoned name. Makes a BSFixedString of the object's name in the result and returns it.
PooledName* HUDNotificationsModel_lambda_ac7b54ec_operator_call(const NamedText* object, PooledName* result)
{
    BSFixedString_ctor_2(result, object->name);
    return result;
}
}   // namespace ns_HUDNotificationsModel_lambda_ac7b54ec_operator_call

// @f4 0x140a675f0  game/interface/hud/HUDNotificationsModel.cpp:182
namespace ns_HUDNotificationsModel_lambda_f9bdea5a_operator_call {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag byte at +0xc8 kept under its spin lock at +0xd0.
struct LockedFlagOwner_d0_c8 {
    char unk000[0xc8];
    bool flag;  // C8
    char unk0C9[0x7];
    BSSpinLock lock;  // D0
};

// src: reasoned name. A functor holding the object.
struct LockedFlagReader_d0_c8 {
    LockedFlagOwner_d0_c8* owner;  // 00
};

// src: reasoned name (one instance of a functor template). Reads the owner's flag under its lock.
bool HUDNotificationsModel_lambda_f9bdea5a_operator_call(LockedFlagReader_d0_c8* reader)
{
    LockedFlagOwner_d0_c8* owner = reader->owner;
    BSAutoSpinLock locker(&owner->lock);
    return owner->flag;
}
}   // namespace ns_HUDNotificationsModel_lambda_f9bdea5a_operator_call

// @f4 0x140a676c0  game/interface/hud/HUDNotificationsModel.cpp:184
namespace ns_HUDNotificationsModel_lambda_e1192457_operator_call {
// HUDNotificationsModel_lambda_e1192457_operator_call: a closure's test: true when its cached flag is set and nsHUDNotifications_IsQuestNotification accepts the target's part at
// +0x30 of the object at +0x98. The flag is worked out once, as "the cached count is above 0", and the count is read
// once from its owner (+0xa8). The closure, the caches and the target are private stand-ins in own words.

// A value that is filled in on first use (built in place, like an optional).
template <class T>
struct Cached
{
    void Emplace(const T& newValue)
    {
        new (&value) T(newValue);
        known = true;
    }

    void Assign(const T& newValue)
    {
        if (known)
            value = newValue;
        else
            Emplace(newValue);
    }

    T value;
    bool known;
};

struct CountOwner
{
    uint8_t unknown000[0xa8];
    uint32_t count;
};

struct CachedCount : Cached<uint32_t>
{
    uint32_t Get()
    {
        if (!known)
            Emplace(owner->count);
        return value;
    }

    CountOwner* owner;
};

struct CachedFlag : Cached<bool>
{
    bool Get()
    {
        if (!known)
            Assign(source->Get() > 0);
        return value;
    }

    CachedCount* source;
};

struct TargetPart
{
    uint8_t unknown000[0x8];
};

bool nsHUDNotifications_IsQuestNotification(TargetPart* part);

struct PartOwner
{
    uint8_t unknown000[0x30];
    TargetPart part;
};

struct TargetHolder
{
    uint8_t unknown000[0x98];
    PartOwner* owner;
};

struct FlagTest
{
    bool HUDNotificationsModel_lambda_e1192457_operator_call();

    CachedFlag* flag;
    TargetHolder* target;
};

bool FlagTest::HUDNotificationsModel_lambda_e1192457_operator_call()
{
    return flag->Get() && nsHUDNotifications_IsQuestNotification(&target->owner->part);
}
}   // namespace ns_HUDNotificationsModel_lambda_e1192457_operator_call

// @f4 0x140a67760  game/interface/hud/HUDNotificationsModel.cpp:185
namespace ns_HUDNotificationsModel_lambda_5a4d9b69_operator_call {
// HUDNotificationsModel data used by the cached notification count.  // src: PDB 1.10.155
struct NotificationModel
{
    unsigned __int64 unk00, unk08, unk10, unk18;
    unsigned __int64 unk20, unk28, unk30, unk38;
    unsigned __int64 unk40, unk48, unk50, unk58;
    unsigned __int64 unk60, unk68, unk70, unk78;
    unsigned __int64 unk80, unk88, unk90, unk98;
    unsigned __int64 unkA0;
    unsigned int notificationCount; // +0xa8
};

// The cached flag is published after its value, so a reader that sees the
// flag set always sees the new value.  // src: PDB 1.10.155
union ValueFlag
{
    bool hasValue;
    volatile bool published;
};

// BSTOptional<unsigned int> with the lambda that computes the count.  // src: PDB 1.10.155
struct NotificationCountCache
{
    unsigned int count;            // AlignedBuffer._Val, +0
    ValueFlag flag;                // hasValue, +4
    NotificationModel* model;      // Functor.__this, +8
};

// BSTOptional<bool> with the lambda that consumes the count.  // src: PDB 1.10.155
struct HasNotificationsCache
{
    bool hasNotifications;         // AlignedBuffer._Val, +0
    bool hasValue;                 // +1
    NotificationCountCache* countCache; // Functor.numNotifications, +8
};

struct NotificationOwner // HUDNotificationsModel  // src: PDB 1.10.155
{
    char pad[0x98];
    const char* objectiveName; // +0x98
};

// capture object of <lambda_5a4d9b6998c55d50b8bbb597146f5757>  // src: PDB 1.10.155
struct NotificationLambda
{
    HasNotificationsCache* hasNotifications;
    NotificationOwner* owner; // __this
};

bool nsHUDNotifications_IsObjectiveNotification(const char* name); // nsHUDNotifications::IsObjectiveNotification  // src: PDB 1.10.155

// <lambda_5a4d9b6998c55d50b8bbb597146f5757>::operator()  // src: PDB 1.10.155
bool HUDNotificationsModel_lambda_5a4d9b69_operator_call(NotificationLambda* ctx)
{
    HasNotificationsCache* state = ctx->hasNotifications;
    if (state->hasValue == 0)
    {
        NotificationCountCache* cache = state->countCache;
        if (cache->flag.hasValue == 0)
        {
            cache->count = cache->model->notificationCount;
            cache->flag.published = true;
        }
        bool wasUnchecked = state->hasValue == 0;
        state->hasNotifications = cache->count > 0;
        if (wasUnchecked)
            state->hasValue = true;
    }
    return state->hasNotifications && nsHUDNotifications_IsObjectiveNotification(ctx->owner->objectiveName + 0x30);
}
}   // namespace ns_HUDNotificationsModel_lambda_5a4d9b69_operator_call

// @f4 0x140a67800  game/interface/hud/HUDNotificationsModel.cpp:186
namespace ns_HUDNotificationsModel_lambda_b38698cc_operator_call {
// HUDNotificationsModel_lambda_b38698cc_operator_call: a closure's test: true when its cached flag is set and nsHUDNotifications_IsLocationDiscoveredNotification accepts the target's part at
// +0x30 of the object at +0x98. The flag is worked out once, as "the cached count is above 0", and the count is read
// once from its owner (+0xa8). The closure, the caches and the target are private stand-ins in own words.

// A value that is filled in on first use (built in place, like an optional).
template <class T>
struct Cached
{
    void Emplace(const T& newValue)
    {
        new (&value) T(newValue);
        known = true;
    }

    void Assign(const T& newValue)
    {
        if (known)
            value = newValue;
        else
            Emplace(newValue);
    }

    T value;
    bool known;
};

struct CountOwner
{
    uint8_t unknown000[0xa8];
    uint32_t count;
};

struct CachedCount : Cached<uint32_t>
{
    uint32_t Get()
    {
        if (!known)
            Emplace(owner->count);
        return value;
    }

    CountOwner* owner;
};

struct CachedFlag : Cached<bool>
{
    bool Get()
    {
        if (!known)
            Assign(source->Get() > 0);
        return value;
    }

    CachedCount* source;
};

struct TargetPart
{
    uint8_t unknown000[0x8];
};

bool nsHUDNotifications_IsLocationDiscoveredNotification(TargetPart* part);

struct PartOwner
{
    uint8_t unknown000[0x30];
    TargetPart part;
};

struct TargetHolder
{
    uint8_t unknown000[0x98];
    PartOwner* owner;
};

struct FlagTest
{
    bool HUDNotificationsModel_lambda_b38698cc_operator_call();

    CachedFlag* flag;
    TargetHolder* target;
};

bool FlagTest::HUDNotificationsModel_lambda_b38698cc_operator_call()
{
    return flag->Get() && nsHUDNotifications_IsLocationDiscoveredNotification(&target->owner->part);
}
}   // namespace ns_HUDNotificationsModel_lambda_b38698cc_operator_call

// @f4 0x140a678a0  game/interface/hud/HUDNotificationsModel.cpp:188
namespace ns_HUDNotificationsModel_lambda_8228188a_operator_call {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

unsigned char HUDNotificationsModel_lambda_f9bdea5a_operator_call(void*);
unsigned char HUDNotificationsModel_lambda_e1192457_operator_call(void*);

unsigned char HUDNotificationsModel_lambda_8228188a_operator_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = HUDNotificationsModel_lambda_f9bdea5a_operator_call(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Type2_8* v1 = apThis->p8;
	if (!v1->u1)
	{
	unsigned char r1 = HUDNotificationsModel_lambda_e1192457_operator_call(&apThis->p8->k8);
	v1->u0 = (unsigned char)r1;
	if (!v1->u1)
	{
	v1->u1 = 1;
	}
	}
	if (v1->u0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_HUDNotificationsModel_lambda_8228188a_operator_call

// @f4 0x140a67940  game/interface/hud/HUDNotificationsModel.cpp:194
namespace ns_HUDNotificationsModel_lambda_3d999aff_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    Object2* m0;
    Object5* m8;
    Object7* m10;
    Object9* m18;
};

struct Object2
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object3* m8;
};

struct Object3
{
    unsigned int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0xa8];
    int ma8;
};

struct Object5
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object6* m8;
};

struct Object6
{
    uint8_t pad0[0x1bc];
    unsigned char m1bc;
};

struct Object7
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object8* m8;
};

struct Object8
{
    uint8_t pad0[0x34];
    unsigned char m34;
};

struct Object9
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    unsigned char m8;
};

unsigned char HUDNotificationsModel_lambda_8228188a_operator_call(void*);

bool HUDNotificationsModel_lambda_3d999aff_operator_call(Object* apArg1)
{
    Object2* p0 = apArg1->m0;
    if (p0->m1 == 0)
    {
        Object3* p08 = p0->m8;
        if (p08->m4 == 0)
        {
            (&p08->m0)[0] = p08->m8->ma8;
            p08->m4 = 1;
        }
        p0->m0 = (p08->m0 > 0);
        if (p0->m1 == 0)
        {
            p0->m1 = 1;
        }
    }
    if (p0->m0 != 0)
    {
        Object5* p8 = apArg1->m8;
        if (p8->m1 == 0)
        {
            (&p8->m0)[0] = p8->m8->m1bc;
            p8->m1 = 1;
        }
        if (p8->m0 == 0)
        {
            Object7* p10 = apArg1->m10;
            if (p10->m1 == 0)
            {
                (&p10->m0)[0] = p10->m8->m34;
                p10->m1 = 1;
            }
            if (p10->m0 != 0)
            {
                Object9* p18 = apArg1->m18;
                if (p18->m1 == 0)
                {
                    p18->m0 = HUDNotificationsModel_lambda_8228188a_operator_call(&p18->m8);
                    if (p18->m1 == 0)
                    {
                        p18->m1 = 1;
                    }
                }
                if (p18->m0 == 0)
                {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace ns_HUDNotificationsModel_lambda_3d999aff_operator_call

// @f4 0x140a67a20  game/interface/hud/HUDNotificationsModel.cpp:206
namespace ns_HUDNotificationsModel_lambda_7e4df549_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
    Object4* m10; // +0x10
    Object5* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0xa8];
    int ma8; // +0xa8
};

struct Object3
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object4
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object5
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object6* m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x94];
    unsigned char m94; // +0x94
};

unsigned char HUDNotificationsModel_IsShowingXP(void*);
unsigned char HUDNotificationsModel_lambda_a798ac73_operator_call(void*);
unsigned char HUDNotificationsModel_lambda_f9bdea5a_operator_call(void*);

bool HUDNotificationsModel_lambda_7e4df549_operator_call(Object* apArg1)
{
    unsigned char result = HUDNotificationsModel_IsShowingXP(apArg1->m0);
    if (result == 0 && apArg1->m0->ma8 == 0)
    {
        Object3* value4 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object3* value2 = apArg1->m8;
            unsigned char result2 = HUDNotificationsModel_lambda_f9bdea5a_operator_call(&apArg1->m8->m8);
            value2->m0 = result2;
            if (value2->m1 == 0)
            {
                value2->m1 = 1;
            }
            value4 = value2;
        }
        void* value12 = value4;
        if (value4->m0 == 0)
        {
            Object4* value7 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object4* value5 = apArg1->m10;
                unsigned char result3 = HUDNotificationsModel_lambda_a798ac73_operator_call(&apArg1->m10->m8);
                value5->m0 = result3;
                if (value5->m1 == 0)
                {
                    value5->m1 = 1;
                }
                value7 = value5;
            }
            if (value7->m0 == 0)
            {
                Object5* value11 = apArg1->m18;
                if (apArg1->m18->m1 == 0)
                {
                    Object5* value8 = apArg1->m18;
                    apArg1->m18->m0 = apArg1->m18->m8->m94;
                    value8->m1 = 1;
                    value11 = value8;
                }
                if (value11->m0 != 0)
                {
                    return true;
                }
            }
            value12 = value7;
        }
    }
    return false;
}
}   // namespace ns_HUDNotificationsModel_lambda_7e4df549_operator_call

// @f4 0x140a67b00  game/interface/hud/HUDNotificationsModel.cpp:509
namespace ns_HUDNotificationsModel_lambda_f971ccf4_operator_call {
struct TESQuest;

// BSTOptional<XPChangeData> payload: the optional's storage plus its flag.  src: PDB 1.10.155
struct XPChangeOptional {
    unsigned char buffer[16]; // std::_Align_type<double,16> AlignedBuffer
    bool hasValue;            // +0x10
};

// A HUD notification as it is queued.  src: PDB 1.10.155
class BGSQuestObjective;
class MapMarkerData;
struct HUDNotificationEvent {
    void* MessageType;               // +0x00  BSFixedString
    void* MessageTitle;              // +0x08  BSFixedStringCS
    TESQuest* pQuest;                // +0x10
    BGSQuestObjective* pObjective;                // +0x18  BGSQuestObjective
    const MapMarkerData* pMarkerData;         // +0x20  MapMarkerData
    XPChangeOptional XPChange;       // +0x28
    bool SuppressNotification;       // +0x38
};

// BSTArray<nsHUDTypes::ObjectiveData, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct ObjectiveArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// nsHUDTypes::NotificationInfo, fields this function touches.  src: PDB 1.10.155
struct NotificationInfo {
    void* Title;                 // +0x00  BSFixedStringCS
    void* Prefix;                // +0x08  BSFixedStringCS
    void* strSoundName;          // +0x10  BSFixedString
    ObjectiveArray ObjectivesA;  // +0x18
    void* MessageType;           // +0x30  BSFixedString
    TESQuest* pQuest;            // +0x38
};

// Capture of HUDNotificationsModel::ProcessEvent's notification lambda.  src: PDB 1.10.155
struct NotificationCapture {
    void* model;                        // +0x00  HUDNotificationsModel
    const HUDNotificationEvent* arEvent; // +0x08
    bool* addToExisting;                 // +0x10
};

HUDNotificationEvent* HUDNotificationEvent_ctor_HUDNotificationsModel(HUDNotificationEvent* pEvent, const HUDNotificationEvent* pSource);
void BSTArray_Add_ObjectiveData(ObjectiveArray* pObjectives, HUDNotificationEvent* pEvent);

// HUDNotificationsModel::ProcessEvent::<lambda_f971...>::operator()  // src: PDB 1.10.155
bool HUDNotificationsModel_lambda_f971ccf4_operator_call(NotificationCapture* self, NotificationInfo* arInfo)
{
    const HUDNotificationEvent* pEvent = self->arEvent;
    if (arInfo->pQuest == pEvent->pQuest) {
        HUDNotificationEvent copy;
        HUDNotificationEvent* pCopy = HUDNotificationEvent_ctor_HUDNotificationsModel(&copy, pEvent);
        BSTArray_Add_ObjectiveData(&arInfo->ObjectivesA, pCopy);
        *self->addToExisting = true;
    }
    return *self->addToExisting == false;
}
}   // namespace ns_HUDNotificationsModel_lambda_f971ccf4_operator_call

// @f4 0x140a67b70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDNotificationsModel_lambda_e17b9097_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDNotificationsModel_lambda_e17b9097_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDNotificationsModel_lambda_e17b9097_operator_call

// @f4 0x140a67bf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDNotificationsModel_lambda_3f1edebe_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDNotificationsModel_lambda_3f1edebe_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDNotificationsModel_lambda_3f1edebe_operator_call

// @f4 0x140a67c80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDNotificationsModel_lambda_308d7cf7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDNotificationsModel_lambda_308d7cf7_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDNotificationsModel_lambda_308d7cf7_operator_call

// @f4 0x140a67cd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDNotificationsModel_lambda_308d7cf7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDNotificationsModel_lambda_308d7cf7_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDNotificationsModel_lambda_308d7cf7_helper_func_cdecl

// @f4 0x140a67d50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDNotificationsModel_lambda_58f7649e_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDNotificationsModel_lambda_58f7649e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDNotificationsModel_lambda_58f7649e_operator_call

// @f4 0x140a67d70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDNotificationsModel_lambda_58f7649e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDNotificationsModel_lambda_58f7649e_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDNotificationsModel_lambda_58f7649e_helper_func_cdecl

// @f4 0x140a67f60  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_Add_ExperienceModelData {
// Arena-backed entry list.  src: reasoned from BSTObjectArena_ExperienceModelData_BSTObjectArenaHeapAlloc_32_Reserve (bump allocator,
// count at +0x30) and ExperienceModelData_ctor (fills a 0x28-byte entry).
struct EntryArena {
    void* block00;
    void* block08;
    void* block10;
    void* block18;
    void* block20;
    void* block28;
    uint32_t count;
};

struct EntryData;

void* BSTObjectArena_ExperienceModelData_BSTObjectArenaHeapAlloc_32_Reserve(EntryArena* arena);
void ExperienceModelData_ctor(void* entry, const EntryData* data);

int BSTObjectArena_Add_ExperienceModelData(EntryArena* arena, const EntryData* aP0)
{
    void* entry = BSTObjectArena_ExperienceModelData_BSTObjectArenaHeapAlloc_32_Reserve(arena);
    if (entry)
        ExperienceModelData_ctor(entry, aP0);
    return arena->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_ExperienceModelData

// @f4 0x140a67fa0  bscore/BSTOptional.h:106
namespace ns_ConditionalClearValue_BSTValueEventSource_HUDTutorialTextEvent {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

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

class Obj
{
public:
    bool ConditionalClearValue_BSTValueEventSource_HUDTutorialTextEvent(uint32_t useLock);
    void BSTValueEventSource_HUDTutorialTextEvent_ClearValue() throw();

    void* vtable;           // 0x00
    char pad08[8];
    uint8_t ready;          // 0x10
    char pad11[7];
    BSSpinLock lock;        // 0x18
};

bool Obj::ConditionalClearValue_BSTValueEventSource_HUDTutorialTextEvent(uint32_t aeCondition)
{
    if (aeCondition) {
        uint8_t isReady;
        {
            BSAutoLock guard(&lock);
            isReady = ready;
        }
        if (!isReady)
            return false;
    }
    BSTValueEventSource_HUDTutorialTextEvent_ClearValue();
    return true;
}
}   // namespace ns_ConditionalClearValue_BSTValueEventSource_HUDTutorialTextEvent

// @f4 0x140a684c0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_ObjectiveData {
class BSFixedString;
class BSFixedStringCS;
extern void BSFixedString_dtor(BSFixedString*) throw();
extern void BSFixedStringCS_dtor(BSFixedStringCS*) throw();

class BSFixedString {
    const void* entry;
public:
    ~BSFixedString() { BSFixedString_dtor(this); }
};
class BSFixedStringCS {
    const void* entry;
public:
    ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
};


class TESQuest;
class BGSQuestObjective;
struct MapMarkerData;
struct HUDNotificationEvent {
    BSFixedString MessageType;
    BSFixedStringCS MessageTitle;
    TESQuest* pQuest;
    BGSQuestObjective* pObjective;
    const MapMarkerData* pMarkerData;
    BSTOptional<XPChangeData> XPChange;
    bool SuppressNotification;
};

namespace nsHUDTypes {
    class ObjectiveData {
        unsigned char objectiveState[16];
    };
}

extern nsHUDTypes::ObjectiveData* nsHUDTypes_ObjectiveData_ctor_HUDNotificationEvent(nsHUDTypes::ObjectiveData*, const HUDNotificationEvent&) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<>
template<>
// src: PC_PDB_2019 0x140a684c0
void BSTArray<nsHUDTypes::ObjectiveData, BSTArrayHeapAllocator>::ConstructItems<HUDNotificationEvent>(
    unsigned aiStartIndex, unsigned aiCount, HUDNotificationEvent aP0)
{
    nsHUDTypes::ObjectiveData* next = static_cast<nsHUDTypes::ObjectiveData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        if (next)
            nsHUDTypes_ObjectiveData_ctor_HUDNotificationEvent(next, aP0);
}
}   // namespace ns_BSTArray_ConstructItems_ObjectiveData

// @f4 0x140a685f0  bscore/bstarrayalg.h:197
namespace ns_Find_HUDNotificationEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_HUDNotificationEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HUDNotificationEvent_ArrayEqualFunctor

// @f4 0x140a68640  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HUDNotificationEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_HUDNotificationEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HUDNotificationEvent

// @f4 0x140a68690  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_CanDisplayNextHUDObjective_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_CanDisplayNextHUDObjective_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_CanDisplayNextHUDObjective_ArrayEqualFunctor

// @f4 0x140a686e0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_CanDisplayNextHUDObjective {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_CanDisplayNextHUDObjective(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_CanDisplayNextHUDObjective

// @f4 0x140a68730  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_HUDNotificationDisplayEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_HUDNotificationDisplayEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_HUDNotificationDisplayEvent_ArrayEqualFunctor

// @f4 0x140a68780  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDNotificationDisplayEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_HUDNotificationDisplayEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDNotificationDisplayEvent

// @f4 0x140a687d0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_HUDObjectiveDisplayEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_HUDObjectiveDisplayEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_HUDObjectiveDisplayEvent_ArrayEqualFunctor

// @f4 0x140a68820  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDObjectiveDisplayEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_HUDObjectiveDisplayEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDObjectiveDisplayEvent

// @f4 0x140a68870  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_HUDTutorialTextEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_HUDTutorialTextEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_HUDTutorialTextEvent_ArrayEqualFunctor

// @f4 0x140a688c0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDTutorialTextEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_HUDTutorialTextEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDTutorialTextEvent

// @f4 0x140a68910  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_ShowingExperienceEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_ShowingExperienceEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_ShowingExperienceEvent_ArrayEqualFunctor

// @f4 0x140a68960  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ShowingExperienceEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_ShowingExperienceEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ShowingExperienceEvent

// @f4 0x140a689b0  bscore/bstarrayalg.h:197
namespace ns_Find_CanDisplayNextHUDObjective_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_CanDisplayNextHUDObjective_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_CanDisplayNextHUDObjective_ArrayEqualFunctor

// @f4 0x140a68a00  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_CanDisplayNextHUDObjective {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_CanDisplayNextHUDObjective(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_CanDisplayNextHUDObjective

// @f4 0x140a68a50  bscore/bstarrayalg.h:197
namespace ns_Find_HUDExperienceUpdateEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_HUDExperienceUpdateEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HUDExperienceUpdateEvent_ArrayEqualFunctor

// @f4 0x140a68aa0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HUDExperienceUpdateEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_HUDExperienceUpdateEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HUDExperienceUpdateEvent

// @f4 0x140a68af0  bscore/bstarrayalg.h:197
namespace ns_Find_HUDNotificationDisplayEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_HUDNotificationDisplayEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HUDNotificationDisplayEvent_ArrayEqualFunctor

// @f4 0x140a68b40  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HUDNotificationDisplayEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_HUDNotificationDisplayEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HUDNotificationDisplayEvent

// @f4 0x140a68b90  bscore/bstarrayalg.h:197
namespace ns_Find_HUDObjectiveDisplayEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_HUDObjectiveDisplayEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HUDObjectiveDisplayEvent_ArrayEqualFunctor

// @f4 0x140a68be0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HUDObjectiveDisplayEvent {
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: reasoned name (index of the first element equal to item, or -1)
int PointerArray_Find(PointerArray* arArray, void* const& arValue)
{
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == arValue)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HUDObjectiveDisplayEvent

// @f4 0x140a68c30  bscore/bstarrayalg.h:197
namespace ns_Find_HUDTutorialTextEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_HUDTutorialTextEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HUDTutorialTextEvent_ArrayEqualFunctor

// @f4 0x140a68c80  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HUDTutorialTextEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_HUDTutorialTextEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HUDTutorialTextEvent

// @f4 0x140a68cd0  bscore/bstarrayalg.h:197
namespace ns_Find_ShowingExperienceEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ShowingExperienceEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ShowingExperienceEvent_ArrayEqualFunctor

// @f4 0x140a68d20  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ShowingExperienceEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ShowingExperienceEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ShowingExperienceEvent

// @f4 0x140a68d70  bscore/BSTArray.h:724
namespace ns_BSTArray_ForEachReverse_nsHUDTypes {
// addr: 0x140a68d70
// src: public symbol name, PC_PDB_2019 0x140a68d70
// BSTArray<NotificationInfo>::ForEachReverse with a functor that appends a copy of an event to the matching entry.

struct Event
{
    unsigned char data[0x40];
};

struct Info
{
    unsigned char pad00[0x18];
    unsigned char events[0x20];
    unsigned long long handle;
    unsigned char pad40[0x30];
};

struct Array
{
    Info* data;
    unsigned int cap;
    unsigned int pad;
    unsigned int size;
};

struct HUDNotificationEvent
{
    unsigned char pad00[0x10];
    unsigned long long handle;
};

struct Functor
{
    void* field00;
    HUDNotificationEvent* event;
    bool* found;
};

Event* HUDNotificationEvent_ctor_HUDNotificationsModel(Event* apDest, const void* apSrc);
void BSTArray_Add_ObjectiveData(void* apArray, Event* apItem);

int BSTArray_ForEachReverse_nsHUDTypes(Array* apThis, Functor& arFunctor)
{
    int result = 1;
    for (int i = (int)apThis->size - 1; i >= 0; --i)
    {
        if (result != 1)
        {
            break;
        }
        Info& info = apThis->data[i];
        if (info.handle == arFunctor.event->handle)
        {
            Event copy;
            BSTArray_Add_ObjectiveData(info.events, HUDNotificationEvent_ctor_HUDNotificationsModel(&copy, arFunctor.event));
            *arFunctor.found = true;
        }
        result = (*arFunctor.found == false);
    }
    return result;
}
}   // namespace ns_BSTArray_ForEachReverse_nsHUDTypes

// @f4 0x140a68e10  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_HUDNotificationEvent {
// Creates the shared instance on first use from the given argument.
// src: reasoned name unknown; kept as the placeholder.

extern void* BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;       // the instance
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent[];   // its storage

void* BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(void* storage, void* argument);

void BSTSingletonSDM_InitSDM_HUDNotificationEvent(void* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent)
        BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent = BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent, aArg1);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_HUDNotificationEvent

// @f4 0x140a68e40  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_CanDisplayNextHUDObjective {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDObjective[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective;
void* BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDObjective(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_CanDisplayNextHUDObjective(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective = BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDObjective(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDObjective, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_CanDisplayNextHUDObjective

// @f4 0x140a68e70  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDNotificationDisplayEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDNotificationDisplayEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent;
void* BSTGlobalEvent_EventSource_ctor_HUDNotificationDisplayEvent(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDNotificationDisplayEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent = BSTGlobalEvent_EventSource_ctor_HUDNotificationDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDNotificationDisplayEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDNotificationDisplayEvent

// @f4 0x140a68ea0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDObjectiveDisplayEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDObjectiveDisplayEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent;
void* BSTGlobalEvent_EventSource_ctor_HUDObjectiveDisplayEvent(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDObjectiveDisplayEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent = BSTGlobalEvent_EventSource_ctor_HUDObjectiveDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDObjectiveDisplayEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDObjectiveDisplayEvent

// @f4 0x140a68ed0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDTutorialTextEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDTutorialTextEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent;
void* BSTGlobalEvent_EventSource_ctor_HUDTutorialTextEvent(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDTutorialTextEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent = BSTGlobalEvent_EventSource_ctor_HUDTutorialTextEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDTutorialTextEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDTutorialTextEvent

// @f4 0x140a68f00  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingExperienceEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingExperienceEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent;
void* BSTGlobalEvent_EventSource_ctor_ShowingExperienceEvent(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingExperienceEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent = BSTGlobalEvent_EventSource_ctor_ShowingExperienceEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingExperienceEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingExperienceEvent

// @f4 0x140a68f30  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_CanDisplayNextHUDObjective {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDObjective[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective;
void* BSTGlobalEvent_EventSource_CanDisplayNextHUDObjective_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_CanDisplayNextHUDObjective(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective = BSTGlobalEvent_EventSource_CanDisplayNextHUDObjective_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDObjective, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_CanDisplayNextHUDObjective

// @f4 0x140a68f60  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_HUDExperienceUpdateEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExperienceUpdateEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent;
void* BSTGlobalEvent_EventSource_HUDExperienceUpdateEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_HUDExperienceUpdateEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent = BSTGlobalEvent_EventSource_HUDExperienceUpdateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExperienceUpdateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_HUDExperienceUpdateEvent

// @f4 0x140a68f90  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDNotificationDisplayEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDNotificationDisplayEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent;
void* BSTGlobalEvent_EventSource_HUDNotificationDisplayEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDNotificationDisplayEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent = BSTGlobalEvent_EventSource_HUDNotificationDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDNotificationDisplayEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDNotificationDisplayEvent

// @f4 0x140a68fc0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDObjectiveDisplayEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDObjectiveDisplayEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent;
void* BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDObjectiveDisplayEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent = BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDObjectiveDisplayEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDObjectiveDisplayEvent

// @f4 0x140a68ff0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDTutorialTextEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDTutorialTextEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent;
void* BSTGlobalEvent_EventSource_HUDTutorialTextEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDTutorialTextEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent = BSTGlobalEvent_EventSource_HUDTutorialTextEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDTutorialTextEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDTutorialTextEvent

// @f4 0x140a69020  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingExperienceEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingExperienceEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent;
void* BSTGlobalEvent_EventSource_ShowingExperienceEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingExperienceEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent = BSTGlobalEvent_EventSource_ShowingExperienceEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingExperienceEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingExperienceEvent

// @f4 0x140a69050  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_HUDNotificationEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
void* BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_HUDNotificationEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent = BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_HUDNotificationEvent

// @f4 0x140a69080  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_CanDisplayNextHUDObjective {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDObjective;

void* BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDObjective(void* owner, void* arg);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_CanDisplayNextHUDObjective(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective == NULL) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective = BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDObjective(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDObjective, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_CanDisplayNextHUDObjective

// @f4 0x140a690b0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDNotificationDisplayEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDNotificationDisplayEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent;
void* BSTGlobalEvent_EventSource_ctor_HUDNotificationDisplayEvent(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDNotificationDisplayEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent = BSTGlobalEvent_EventSource_ctor_HUDNotificationDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDNotificationDisplayEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDNotificationDisplayEvent

// @f4 0x140a690e0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDObjectiveDisplayEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDObjectiveDisplayEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent;
void* BSTGlobalEvent_EventSource_ctor_HUDObjectiveDisplayEvent(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDObjectiveDisplayEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent = BSTGlobalEvent_EventSource_ctor_HUDObjectiveDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDObjectiveDisplayEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDObjectiveDisplayEvent

// @f4 0x140a69110  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDTutorialTextEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDTutorialTextEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent;
void* BSTGlobalEvent_EventSource_ctor_HUDTutorialTextEvent(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDTutorialTextEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent = BSTGlobalEvent_EventSource_ctor_HUDTutorialTextEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDTutorialTextEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDTutorialTextEvent

// @f4 0x140a69140  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingExperienceEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingExperienceEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent;
void* BSTGlobalEvent_EventSource_ctor_ShowingExperienceEvent(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingExperienceEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent = BSTGlobalEvent_EventSource_ctor_ShowingExperienceEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingExperienceEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingExperienceEvent

// @f4 0x140a69170  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_CanDisplayNextHUDObjective {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDObjective[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective;
void* BSTGlobalEvent_EventSource_CanDisplayNextHUDObjective_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_CanDisplayNextHUDObjective(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective = BSTGlobalEvent_EventSource_CanDisplayNextHUDObjective_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDObjective, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_CanDisplayNextHUDObjective

// @f4 0x140a691a0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_HUDExperienceUpdateEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExperienceUpdateEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent;
void* BSTGlobalEvent_EventSource_HUDExperienceUpdateEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_HUDExperienceUpdateEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent = BSTGlobalEvent_EventSource_HUDExperienceUpdateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExperienceUpdateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_HUDExperienceUpdateEvent

// @f4 0x140a691d0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDNotificationDisplayEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDNotificationDisplayEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent;
void* BSTGlobalEvent_EventSource_HUDNotificationDisplayEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_HUDNotificationDisplayEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent = BSTGlobalEvent_EventSource_HUDNotificationDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDNotificationDisplayEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDNotificationDisplayEvent

// @f4 0x140a69200  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDObjectiveDisplayEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDObjectiveDisplayEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent;
void* BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_HUDObjectiveDisplayEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent = BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDObjectiveDisplayEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDObjectiveDisplayEvent

// @f4 0x140a69230  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDTutorialTextEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDTutorialTextEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent;
void* BSTGlobalEvent_EventSource_HUDTutorialTextEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_HUDTutorialTextEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent = BSTGlobalEvent_EventSource_HUDTutorialTextEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDTutorialTextEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDTutorialTextEvent

// @f4 0x140a69260  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ShowingExperienceEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingExperienceEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent;
void* BSTGlobalEvent_EventSource_ShowingExperienceEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_ShowingExperienceEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent = BSTGlobalEvent_EventSource_ShowingExperienceEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingExperienceEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ShowingExperienceEvent

// @f4 0x140a69290  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HUDNotificationEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_HUDNotificationEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_HUDNotificationEvent_ArrayEqualFunctor

// @f4 0x140a692f0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HUDNotificationEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_HUDNotificationEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_HUDNotificationEvent

// @f4 0x140a69350  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_CanDisplayNextHUDObjective_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTValueRequestEvent_CanDisplayNextHUDObjective_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_CanDisplayNextHUDObjective_ArrayEqualFunctor

// @f4 0x140a693b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_CanDisplayNextHUDObjective {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_CanDisplayNextHUDObjective(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_CanDisplayNextHUDObjective

// @f4 0x140a69410  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_HUDNotificationDisplayEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTValueRequestEvent_HUDNotificationDisplayEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_HUDNotificationDisplayEvent_ArrayEqualFunctor

// @f4 0x140a69470  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDNotificationDisplayEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_HUDNotificationDisplayEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDNotificationDisplayEvent

// @f4 0x140a694d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_HUDObjectiveDisplayEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTValueRequestEvent_HUDObjectiveDisplayEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_HUDObjectiveDisplayEvent_ArrayEqualFunctor

// @f4 0x140a69530  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDObjectiveDisplayEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_HUDObjectiveDisplayEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDObjectiveDisplayEvent

// @f4 0x140a69590  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_HUDTutorialTextEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTValueRequestEvent_HUDTutorialTextEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_HUDTutorialTextEvent_ArrayEqualFunctor

// @f4 0x140a695f0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDTutorialTextEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_HUDTutorialTextEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDTutorialTextEvent

// @f4 0x140a69650  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_ShowingExperienceEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTValueRequestEvent_ShowingExperienceEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_ShowingExperienceEvent_ArrayEqualFunctor

// @f4 0x140a696b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingExperienceEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingExperienceEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingExperienceEvent

// @f4 0x140a69710  bscore/bstarrayalg.h:305
namespace ns_IsInArray_CanDisplayNextHUDObjective_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_CanDisplayNextHUDObjective_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_CanDisplayNextHUDObjective_ArrayEqualFunctor

// @f4 0x140a69770  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_CanDisplayNextHUDObjective {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_CanDisplayNextHUDObjective(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_CanDisplayNextHUDObjective

// @f4 0x140a697d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HUDExperienceUpdateEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_HUDExperienceUpdateEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_HUDExperienceUpdateEvent_ArrayEqualFunctor

// @f4 0x140a69830  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HUDExperienceUpdateEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_HUDExperienceUpdateEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_HUDExperienceUpdateEvent

// @f4 0x140a69890  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HUDNotificationDisplayEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_HUDNotificationDisplayEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_HUDNotificationDisplayEvent_ArrayEqualFunctor

// @f4 0x140a698f0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HUDNotificationDisplayEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_HUDNotificationDisplayEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_HUDNotificationDisplayEvent

// @f4 0x140a69950  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HUDObjectiveDisplayEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_HUDObjectiveDisplayEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_HUDObjectiveDisplayEvent_ArrayEqualFunctor

// @f4 0x140a699b0  bscore/bstarrayalg.h:310
struct SearchArray
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

bool IsInArray_BSTEventSink_HUDObjectiveDisplayEvent(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found != -1;
}

// @f4 0x140a69a10  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HUDTutorialTextEvent_ArrayEqualFunctor {
struct BSTEventSinkHUDTutorialTextEvent;  // BSTEventSink<HUDTutorialTextEvent>

// BSTArray<BSTEventSink<HUDTutorialTextEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HUDTutorialTextEvent>*, BSTEventSink<HUDTutorialTextEvent>*>: tells whether two items are the same.
struct BSTEventSinkHUDTutorialTextEventEqualFunctor {
    bool operator()(const BSTEventSinkHUDTutorialTextEvent* a, const BSTEventSinkHUDTutorialTextEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHUDTutorialTextEventPtrArray& arArray, BSTEventSinkHUDTutorialTextEvent*& arValue, BSTEventSinkHUDTutorialTextEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkHUDTutorialTextEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_HUDTutorialTextEvent_ArrayEqualFunctor

// @f4 0x140a69a70  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HUDTutorialTextEvent {
// A BSTArray of pointers: the heap block, then the element count.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Whether the array holds the given pointer.
bool IsInArray_BSTEventSink_HUDTutorialTextEvent(PointerArray* arArray, void* const& arValue)
{
    uint32_t index = 0xFFFFFFFF;
    uint32_t count = arArray->size;
    for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_IsInArray_BSTEventSink_HUDTutorialTextEvent

// @f4 0x140a69ad0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ShowingExperienceEvent_ArrayEqualFunctor {
struct BSTEventSinkShowingExperienceEvent;  // BSTEventSink<ShowingExperienceEvent>

// BSTArray<BSTEventSink<ShowingExperienceEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ShowingExperienceEvent>*, BSTEventSink<ShowingExperienceEvent>*>: tells whether two items are the same.
struct BSTEventSinkShowingExperienceEventEqualFunctor {
    bool operator()(const BSTEventSinkShowingExperienceEvent* a, const BSTEventSinkShowingExperienceEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkShowingExperienceEventPtrArray& arArray, BSTEventSinkShowingExperienceEvent*& arValue, BSTEventSinkShowingExperienceEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkShowingExperienceEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ShowingExperienceEvent_ArrayEqualFunctor

// @f4 0x140a69b30  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ShowingExperienceEvent {
struct BSTEventSinkShowingExperienceEvent;  // BSTEventSink<ShowingExperienceEvent>

// BSTArray<BSTEventSink<ShowingExperienceEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkShowingExperienceEventPtrArray& arArray, BSTEventSinkShowingExperienceEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkShowingExperienceEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ShowingExperienceEvent

// @f4 0x140a69b90  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_CanDisplayNextHUDObjective {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDObjective[];
Manager* BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDObjective(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDObjective_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_CanDisplayNextHUDObjective(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDObjective(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDObjective, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective = manager;
    }
    BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDObjective_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_CanDisplayNextHUDObjective

// @f4 0x140a69be0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_ExperienceMeterDisplayEvent {
struct Event;

struct EventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
};

struct EventRegistry
{
    void* dispatch;
    void* owner;
    EventSource source;
};

extern EventRegistry* BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent;
extern EventRegistry* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern EventRegistry BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExperienceMeterDisplayEvent;

EventRegistry* BSTGlobalEvent_EventSource_ExperienceMeterDisplayEvent_ctor(EventRegistry* storage, EventSource* parent);
void BSTEventSource_ExperienceMeterDisplayEvent_Notify(EventSource* source, Event* sink);

void BSTGlobalEvent_Notify_ExperienceMeterDisplayEvent(Event* arEvent)
{
    EventRegistry* registry = BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent;
    if (!registry)
    {
        registry = BSTGlobalEvent_EventSource_ExperienceMeterDisplayEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExperienceMeterDisplayEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->source);
        BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent = registry;
    }

    return BSTEventSource_ExperienceMeterDisplayEvent_Notify(&registry->source, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_ExperienceMeterDisplayEvent

// @f4 0x140a69c30  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDNotificationDisplayEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDNotificationDisplayEvent[];
Manager* BSTGlobalEvent_EventSource_HUDNotificationDisplayEvent_ctor(void* storage, void* source);
void BSTEventSource_HUDNotificationDisplayEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_HUDNotificationDisplayEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_HUDNotificationDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDNotificationDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent = manager;
    }
    BSTEventSource_HUDNotificationDisplayEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDNotificationDisplayEvent

// @f4 0x140a69c80  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDObjectiveDisplayEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDObjectiveDisplayEvent[];
Manager* BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_ctor(void* storage, void* source);
void BSTEventSource_HUDObjectiveDisplayEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_HUDObjectiveDisplayEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDObjectiveDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent = manager;
    }
    BSTEventSource_HUDObjectiveDisplayEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDObjectiveDisplayEvent

// @f4 0x140a69cd0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDQuestVaultBoySwfName {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDQuestVaultBoySwfName;
Owner* BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_ctor(Pool* pool, Part* part);
void BSTEventSource_HUDQuestVaultBoySwfName_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_HUDQuestVaultBoySwfName(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName)
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName = BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDQuestVaultBoySwfName, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_HUDQuestVaultBoySwfName_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDQuestVaultBoySwfName

// @f4 0x140a69d20  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDTutorialTextEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDTutorialTextEvent;
Owner* BSTGlobalEvent_EventSource_HUDTutorialTextEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_HUDTutorialTextEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_HUDTutorialTextEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent = BSTGlobalEvent_EventSource_HUDTutorialTextEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDTutorialTextEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_HUDTutorialTextEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDTutorialTextEvent

// @f4 0x140a69d70  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_ShowingExperienceEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingExperienceEvent[];
Manager* BSTGlobalEvent_EventSource_ShowingExperienceEvent_ctor(void* storage, void* source);
void BSTEventSource_ShowingExperienceEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_ShowingExperienceEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ShowingExperienceEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingExperienceEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent = manager;
    }
    BSTEventSource_ShowingExperienceEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_ShowingExperienceEvent

// @f4 0x140a69f00  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_HUDQuestVaultBoySwfName {
// The engine's global event source and the sinks registered with it. The
// shared headers do not model the event classes yet, so they stay opaque here.
struct BSTEventSinkBase;
struct BSTEventSourceBase;

extern BSTEventSourceBase* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDQuestVaultBoySwfName;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

extern BSTEventSourceBase* BSTGlobalEvent_EventSource_ctor_HUDQuestVaultBoySwfName(void* storage, char* owner);
extern void BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_RegisterSink(char* source, BSTEventSinkBase* sink);

// Registers a sink with the global event source, creating the source from its
// static buffer on first use.
void BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_HUDQuestVaultBoySwfName(BSTEventSinkBase* apSink) {
    BSTEventSourceBase* source = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_HUDQuestVaultBoySwfName(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDQuestVaultBoySwfName, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName = source;
    }
    return BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_RegisterSink((char*)source + 0x10, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_HUDQuestVaultBoySwfName

// @f4 0x140a69fa0  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_ShowingExperienceEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingExperienceEvent[];
Manager* BSTGlobalEvent_EventSource_ctor_ShowingExperienceEvent(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_RegisterSink(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_ShowingExperienceEvent(void* apSink)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_ShowingExperienceEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingExperienceEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent = manager;
    }
    BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_RegisterSink(manager->items, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_ShowingExperienceEvent

// @f4 0x140a6a1b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_HUDNotificationEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_HUDNotificationEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDNotificationEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140a6a1d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_CanDisplayNextHUDObjective {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_CanDisplayNextHUDObjective(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_CanDisplayNextHUDObjective

// @f4 0x140a6a1f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_HUDNotificationDisplayEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_HUDNotificationDisplayEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_HUDNotificationDisplayEvent

// @f4 0x140a6a210  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_HUDObjectiveDisplayEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_HUDObjectiveDisplayEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_HUDObjectiveDisplayEvent

// @f4 0x140a6a230  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_HUDTutorialTextEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_HUDTutorialTextEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_HUDTutorialTextEvent

// @f4 0x140a6a250  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ShowingExperienceEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ShowingExperienceEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ShowingExperienceEvent

// @f4 0x140a6a270  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_CanDisplayNextHUDObjective {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_CanDisplayNextHUDObjective(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_CanDisplayNextHUDObjective

// @f4 0x140a6a290  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_HUDExperienceUpdateEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_HUDExperienceUpdateEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_HUDExperienceUpdateEvent

// @f4 0x140a6a2b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_HUDNotificationDisplayEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_HUDNotificationDisplayEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_HUDNotificationDisplayEvent

// @f4 0x140a6a2d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_HUDObjectiveDisplayEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_HUDObjectiveDisplayEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_HUDObjectiveDisplayEvent

// @f4 0x140a6a2f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_HUDTutorialTextEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_HUDTutorialTextEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDTutorialTextEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140a6a310  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_ShowingExperienceEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ShowingExperienceEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ShowingExperienceEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140a6a330  bscore/BSTArray.inl:43
namespace ns_BSTArray_nsHUDTypes_NotificationInfo_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_nsHUDTypes_NotificationInfo_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_nsHUDTypes_NotificationInfo_BSTArrayHeapAllocator_ctor

// @f4 0x140a6a490  bscore/bstcachedcalculation.h:48
namespace ns_BSTCachedCalculation_lambda_09310c68_ctor {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_lambda_09310c68_ctor(void* rcx, void* aFunctor)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(aFunctor);
    return rcx;
}
}   // namespace ns_BSTCachedCalculation_lambda_09310c68_ctor

// @f4 0x140a6a4a0  bscore/bstcachedcalculation.h:48
// src: reasoned name. A value with a cleared byte at +0x4 and a pointer at +0x8.
struct FlaggedPointer_4_8 {
    char unk00[0x4];
    bool flag;      // 4
    char unk5[0x3];
    void* pointer;  // 8
};

// src: reasoned name (one instance of a constructor, written out as a free function). Clears the flag, takes the
// pointer the handle holds and returns the value.
FlaggedPointer_4_8* BSTCachedCalculation_lambda_13219fb9_ctor(FlaggedPointer_4_8* value, void* const* pointer)
{
    value->flag = false;
    value->pointer = *pointer;
    return value;
}

// @f4 0x140a6a4b0  bscore/bstcachedcalculation.h:48
namespace ns_BSTCachedCalculation_lambda_139ac0ba_ctor {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_lambda_139ac0ba_ctor(void* rcx, void* aFunctor)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(aFunctor);
    return rcx;
}
}   // namespace ns_BSTCachedCalculation_lambda_139ac0ba_ctor

// @f4 0x140a6a4c0  bscore/bstcachedcalculation.h:48
namespace ns_BSTCachedCalculation_lambda_1beeb77a_ctor {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_lambda_1beeb77a_ctor(void* rcx, void* aFunctor)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(aFunctor);
    return rcx;
}
}   // namespace ns_BSTCachedCalculation_lambda_1beeb77a_ctor

// @f4 0x140a6a4d0  bscore/bstcachedcalculation.h:48
namespace ns_BSTCachedCalculation_lambda_3d999aff_ctor {
// src: reasoned name. A 32-byte value of four pointer-sized fields.
struct FourWordValue {
    void* word0;
    void* word1;
    void* word2;
    void* word3;
};

// src: reasoned name. A value with a cleared byte at +1 and the four words at +8.
struct FlaggedFourWords {
    uint8_t unk00;       // 00
    bool flag;           // 01
    char unk02[6];       // 02
    FourWordValue value; // 08
};

// src: reasoned name (one instance of a constructor, written out as a free function). Clears the flag, copies the
// four words field by field and returns the value.
FlaggedFourWords* BSTCachedCalculation_lambda_3d999aff_ctor(FlaggedFourWords* value, const FourWordValue* aFunctor)
{
    value->flag = false;
    value->value.word0 = aFunctor->word0;
    value->value.word1 = aFunctor->word1;
    value->value.word2 = aFunctor->word2;
    value->value.word3 = aFunctor->word3;
    return value;
}
}   // namespace ns_BSTCachedCalculation_lambda_3d999aff_ctor

// @f4 0x140a6a500  bscore/bstcachedcalculation.h:48
namespace ns_BSTCachedCalculation_lambda_41098087_ctor {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_lambda_41098087_ctor(void* rcx, void* aFunctor)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(aFunctor);
    return rcx;
}
}   // namespace ns_BSTCachedCalculation_lambda_41098087_ctor

// @f4 0x140a6a510  bscore/bstcachedcalculation.h:48
namespace ns_BSTCachedCalculation_lambda_5a4d9b69_ctor {
struct TargetStruct
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint64_t unk08;
    uint64_t unk10;
};

struct SourceStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTCachedCalculation_lambda_5a4d9b69_ctor(TargetStruct* self, SourceStruct* aFunctor)
{
    self->unk01 = 0;
    self->unk08 = aFunctor->unk00;
    self->unk10 = aFunctor->unk08;

    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_5a4d9b69_ctor

// @f4 0x140a6a530  bscore/bstcachedcalculation.h:48
namespace ns_BSTCachedCalculation_lambda_7adbdffe_ctor {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_lambda_7adbdffe_ctor(void* rcx, void* aFunctor)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(aFunctor);
    return rcx;
}
}   // namespace ns_BSTCachedCalculation_lambda_7adbdffe_ctor

// @f4 0x140a6a540  bscore/bstcachedcalculation.h:48
namespace ns_BSTCachedCalculation_lambda_7e4df549_ctor {
// src: reasoned name. A 32-byte value of four pointer-sized fields.
struct FourWordValue {
    void* word0;
    void* word1;
    void* word2;
    void* word3;
};

// src: reasoned name. A value with a cleared byte at +1 and the four words at +8.
struct FlaggedFourWords {
    uint8_t unk00;       // 00
    bool flag;           // 01
    char unk02[6];       // 02
    FourWordValue value; // 08
};

// src: reasoned name (one instance of a constructor, written out as a free function). Clears the flag, copies the
// four words field by field and returns the value.
FlaggedFourWords* BSTCachedCalculation_lambda_7e4df549_ctor(FlaggedFourWords* value, const FourWordValue* aFunctor)
{
    value->flag = false;
    value->value.word0 = aFunctor->word0;
    value->value.word1 = aFunctor->word1;
    value->value.word2 = aFunctor->word2;
    value->value.word3 = aFunctor->word3;
    return value;
}
}   // namespace ns_BSTCachedCalculation_lambda_7e4df549_ctor

// @f4 0x140a6a570  bscore/bstcachedcalculation.h:48
namespace ns_BSTCachedCalculation_lambda_8228188a_ctor {
struct TargetStruct
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint64_t unk08;
    uint64_t unk10;
};

struct SourceStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTCachedCalculation_lambda_8228188a_ctor(TargetStruct* self, SourceStruct* aFunctor)
{
    self->unk01 = 0;
    self->unk08 = aFunctor->unk00;
    self->unk10 = aFunctor->unk08;

    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_8228188a_ctor

// @f4 0x140a6a590  bscore/bstcachedcalculation.h:48
namespace ns_BSTCachedCalculation_lambda_9191157d_ctor {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_lambda_9191157d_ctor(void* rcx, void* aFunctor)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(aFunctor);
    return rcx;
}
}   // namespace ns_BSTCachedCalculation_lambda_9191157d_ctor

// @f4 0x140a6a5a0  bscore/bstcachedcalculation.h:48
namespace ns_BSTCachedCalculation_lambda_a798ac73_ctor {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_lambda_a798ac73_ctor(void* rcx, void* aFunctor)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(aFunctor);
    return rcx;
}
}   // namespace ns_BSTCachedCalculation_lambda_a798ac73_ctor

// @f4 0x140a6a5b0  bscore/bstcachedcalculation.h:48
// src: reasoned name. A value with a cleared byte at +0x8 and a pointer at +0x10.
struct FlaggedPointer_8_10 {
    char unk00[0x8];
    bool flag;      // 8
    char unk9[0x7];
    void* pointer;  // 10
};

// src: reasoned name (one instance of a constructor, written out as a free function). Clears the flag, takes the
// pointer the handle holds and returns the value.
FlaggedPointer_8_10* BSTCachedCalculation_lambda_ac7b54ec_ctor(FlaggedPointer_8_10* value, void* const* pointer)
{
    value->flag = false;
    value->pointer = *pointer;
    return value;
}

// @f4 0x140a6a5c0  bscore/bstcachedcalculation.h:48
namespace ns_BSTCachedCalculation_lambda_b38698cc_ctor {
struct TargetStruct
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint64_t unk08;
    uint64_t unk10;
};

struct SourceStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTCachedCalculation_lambda_b38698cc_ctor(TargetStruct* self, SourceStruct* aFunctor)
{
    self->unk01 = 0;
    self->unk08 = aFunctor->unk00;
    self->unk10 = aFunctor->unk08;

    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_b38698cc_ctor

// @f4 0x140a6a5e0  bscore/bstcachedcalculation.h:48
namespace ns_BSTCachedCalculation_lambda_b9739edb_ctor {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_lambda_b9739edb_ctor(void* rcx, void* aFunctor)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(aFunctor);
    return rcx;
}
}   // namespace ns_BSTCachedCalculation_lambda_b9739edb_ctor

// @f4 0x140a6a5f0  bscore/bstcachedcalculation.h:48
namespace ns_BSTCachedCalculation_lambda_bd77612a_ctor {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_lambda_bd77612a_ctor(void* rcx, void* aFunctor)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(aFunctor);
    return rcx;
}
}   // namespace ns_BSTCachedCalculation_lambda_bd77612a_ctor

// @f4 0x140a6a600  bscore/bstcachedcalculation.h:48
namespace ns_BSTCachedCalculation_lambda_dcc96a88_ctor {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_lambda_dcc96a88_ctor(void* rcx, void* aFunctor)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(aFunctor);
    return rcx;
}
}   // namespace ns_BSTCachedCalculation_lambda_dcc96a88_ctor

// @f4 0x140a6a610  bscore/bstcachedcalculation.h:48
struct Binding;
struct BindingContext;

struct BindingPayload
{
    Binding* binding;
    BindingContext* context;
};

struct PendingBinding
{
    bool enabled;
    bool complete;
    BindingPayload payload;

    PendingBinding* BSTCachedCalculation_lambda_e1192457_ctor(const BindingPayload& source);
};

PendingBinding* PendingBinding::BSTCachedCalculation_lambda_e1192457_ctor(const BindingPayload& source)
{
    complete = false;
    payload.binding = source.binding;
    payload.context = source.context;
    return this;
}

// @f4 0x140a6a630  bscore/bstcachedcalculation.h:48
namespace ns_BSTCachedCalculation_lambda_f313a7d9_ctor {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_lambda_f313a7d9_ctor(void* rcx, void* aFunctor)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(aFunctor);
    return rcx;
}
}   // namespace ns_BSTCachedCalculation_lambda_f313a7d9_ctor

// @f4 0x140a6a640  bscore/bstcachedcalculation.h:48
namespace ns_BSTCachedCalculation_lambda_f9bdea5a_ctor {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_lambda_f9bdea5a_ctor(void* rcx, void* aFunctor)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(aFunctor);
    return rcx;
}
}   // namespace ns_BSTCachedCalculation_lambda_f9bdea5a_ctor

// @f4 0x140a6a650
extern const char BSTEventSink_HUDNotificationEvent_vftable[];

DispatchObject* BSTEventSink_HUDNotificationEvent_ctor(DispatchObject* self)
{
    self->dispatch = BSTEventSink_HUDNotificationEvent_vftable;
    return self;
}

// @f4 0x140a6a660
namespace ns_BSTEventSink_BSTValueRequestEvent_ExperienceMeterDisplayEvent_ctor {
extern const char BSTEventSink_BSTValueRequestEvent_ExperienceMeterDisplayEvent_vftable[];

DispatchObject* BSTEventSink_BSTValueRequestEvent_ExperienceMeterDisplayEvent_ctor(DispatchObject* self)
{
    self->dispatch = BSTEventSink_BSTValueRequestEvent_ExperienceMeterDisplayEvent_vftable;
    return self;
}
}   // namespace ns_BSTEventSink_BSTValueRequestEvent_ExperienceMeterDisplayEvent_ctor

// @f4 0x140a6a670
namespace ns_BSTEventSink_BSTValueRequestEvent_HUDNotificationDisplayEvent_ctor {
extern const char BSTEventSink_BSTValueRequestEvent_HUDNotificationDisplayEvent_vftable[];

DispatchObject* BSTEventSink_BSTValueRequestEvent_HUDNotificationDisplayEvent_ctor(DispatchObject* self)
{
    self->dispatch = BSTEventSink_BSTValueRequestEvent_HUDNotificationDisplayEvent_vftable;
    return self;
}
}   // namespace ns_BSTEventSink_BSTValueRequestEvent_HUDNotificationDisplayEvent_ctor

// @f4 0x140a6a680
extern const char BSTEventSink_BSTValueRequestEvent_HUDObjectiveDisplayEvent_vftable[];

DispatchObject* BSTEventSink_BSTValueRequestEvent_HUDObjectiveDisplayEvent_ctor(DispatchObject* self)
{
    self->dispatch = BSTEventSink_BSTValueRequestEvent_HUDObjectiveDisplayEvent_vftable;
    return self;
}

// @f4 0x140a6a690
namespace ns_BSTEventSink_BSTValueRequestEvent_HUDQuestVaultBoySwfName_ctor {
extern const char BSTEventSink_BSTValueRequestEvent_HUDQuestVaultBoySwfName_vftable[];

DispatchObject* BSTEventSink_BSTValueRequestEvent_HUDQuestVaultBoySwfName_ctor(DispatchObject* self)
{
    self->dispatch = BSTEventSink_BSTValueRequestEvent_HUDQuestVaultBoySwfName_vftable;
    return self;
}
}   // namespace ns_BSTEventSink_BSTValueRequestEvent_HUDQuestVaultBoySwfName_ctor

// @f4 0x140a6a6a0
namespace ns_BSTEventSink_BSTValueRequestEvent_HUDTutorialTextEvent_ctor {
extern const char BSTEventSink_BSTValueRequestEvent_HUDTutorialTextEvent_vftable[];

DispatchObject* BSTEventSink_BSTValueRequestEvent_HUDTutorialTextEvent_ctor(DispatchObject* self)
{
    self->dispatch = BSTEventSink_BSTValueRequestEvent_HUDTutorialTextEvent_vftable;
    return self;
}
}   // namespace ns_BSTEventSink_BSTValueRequestEvent_HUDTutorialTextEvent_ctor

// @f4 0x140a6a6b0
namespace ns_BSTEventSink_BSTValueRequestEvent_ShowingExperienceEvent_ctor {
extern const char BSTEventSink_BSTValueRequestEvent_ShowingExperienceEvent_vftable[];

DispatchObject* BSTEventSink_BSTValueRequestEvent_ShowingExperienceEvent_ctor(DispatchObject* self)
{
    self->dispatch = BSTEventSink_BSTValueRequestEvent_ShowingExperienceEvent_vftable;
    return self;
}
}   // namespace ns_BSTEventSink_BSTValueRequestEvent_ShowingExperienceEvent_ctor

// @f4 0x140a6a6c0
namespace ns_BSTEventSink_CanDisplayNextHUDObjective_ctor {
extern const char BSTEventSink_CanDisplayNextHUDObjective_vftable[];

DispatchObject* BSTEventSink_CanDisplayNextHUDObjective_ctor(DispatchObject* self)
{
    self->dispatch = BSTEventSink_CanDisplayNextHUDObjective_vftable;
    return self;
}
}   // namespace ns_BSTEventSink_CanDisplayNextHUDObjective_ctor

// @f4 0x140a6a6d0
extern const char BSTEventSink_HUDExperienceUpdateEvent_vftable[];

DispatchObject* BSTEventSink_HUDExperienceUpdateEvent_ctor(DispatchObject* self)
{
    self->dispatch = BSTEventSink_HUDExperienceUpdateEvent_vftable;
    return self;
}

// @f4 0x140a6a6e0  bscore/bstevent.h:126
namespace ns_BSTEventSource_HUDNotificationEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A6A6E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A6A6E0();
};

// Starts unlocked with empty lists.
LockedLists140A6A6E0::LockedLists140A6A6E0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_HUDNotificationEvent_ctor

// @f4 0x140a6a750  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDObjective_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A6A750 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A6A750();
};

// Starts unlocked with empty lists.
LockedLists140A6A750::LockedLists140A6A750() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDObjective_ctor

// @f4 0x140a6a7c0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDNotificationDisplayEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A6A7C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A6A7C0();
};

// Starts unlocked with empty lists.
LockedLists140A6A7C0::LockedLists140A6A7C0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDNotificationDisplayEvent_ctor

// @f4 0x140a6a830  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDObjectiveDisplayEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A6A830 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A6A830();
};

// Starts unlocked with empty lists.
LockedLists140A6A830::LockedLists140A6A830() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDObjectiveDisplayEvent_ctor

// @f4 0x140a6a8a0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_ctor {
// BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct BSSpinLock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object {
    Object* BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_ctor();

    BSSpinLock  lock;    // 00
    Array first;   // 08
    Array second;  // 20
    Array third;   // 38
    bool            flag;    // 50
};

Object* Object::BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array::Array();
    second.Array::Array();
    third.Array::Array();
    flag = false;
    return this;
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_ctor

// @f4 0x140a6a910  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A6A910 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A6A910();
};

// Starts unlocked with empty lists.
LockedLists140A6A910::LockedLists140A6A910() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_ctor

// @f4 0x140a6a980  bscore/bstevent.h:126
namespace ns_BSTEventSource_CanDisplayNextHUDObjective_ctor {
struct BSSpinLock
{
    union
    {
        struct
        {
            volatile uint32_t owner;
            volatile uint32_t depth;
        };
        volatile uint64_t state;
    };

    void Reset()
    {
        owner = 0;
        depth = 0;
        (void)state;
    }
};

struct ListenerStorage
{
    void* entries;
    uint32_t capacity;
};

struct ListenerArray
{
    ListenerStorage storage;
    uint32_t count;
};

struct EventSource
{
    BSSpinLock lock;
    ListenerArray listeners;
    ListenerArray pendingAdds;
    ListenerArray pendingRemoves;
    bool dispatching;
};

void BSTArrayHeapAllocator_ctor(ListenerStorage* storage);
void BSTArrayBase_ctor(uint32_t* count);

inline void InitializeListeners(ListenerArray& listeners)
{
    BSTArrayHeapAllocator_ctor(&listeners.storage);
    BSTArrayBase_ctor(&listeners.count);
}

EventSource* BSTEventSource_CanDisplayNextHUDObjective_ctor(EventSource* source)
{
    source->lock.Reset();
    InitializeListeners(source->listeners);
    InitializeListeners(source->pendingAdds);
    InitializeListeners(source->pendingRemoves);
    source->dispatching = false;
    return source;
}
}   // namespace ns_BSTEventSource_CanDisplayNextHUDObjective_ctor

// @f4 0x140a6a9f0  bscore/bstevent.h:126
namespace ns_BSTEventSource_HUDExperienceUpdateEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A6A9F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A6A9F0();
};

// Starts unlocked with empty lists.
LockedLists140A6A9F0::LockedLists140A6A9F0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_HUDExperienceUpdateEvent_ctor

// @f4 0x140a6aa60  bscore/bstevent.h:126
namespace ns_BSTEventSource_HUDNotificationDisplayEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A6AA60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A6AA60();
};

// Starts unlocked with empty lists.
LockedLists140A6AA60::LockedLists140A6AA60() : flag(false)
{
}
}   // namespace ns_BSTEventSource_HUDNotificationDisplayEvent_ctor

// @f4 0x140a6aad0  bscore/bstevent.h:126
namespace ns_BSTEventSource_HUDObjectiveDisplayEvent_ctor {
// One sink list of an event source.  src: PDB 1.10.155
struct ObjectiveSinkArray {
    BSTArrayHeapAllocator allocator;  // +0x00 (16 bytes)
    BSTArrayBase base;                // +0x10 (8 bytes)
};

// BSTEventSource<HUDObjectiveDisplayEvent>  // src: PDB 1.10.155
struct BSTEventSource_HUDObjectiveDisplayEvent {
    union {
        BSSpinLock mLock;
        struct {
            uint32_t owningThread;
            volatile uint32_t lockCount;
        };
        volatile uint64_t mLockPair;
    };                                    // +0x00 (8 bytes)
    ObjectiveSinkArray pSinksA;           // +0x08 (24 bytes)
    ObjectiveSinkArray pPendingRegistersA;// +0x20 (24 bytes)
    ObjectiveSinkArray pPendingUnregistersA; // +0x38 (24 bytes)
    uint8_t cNotifying;                   // +0x50
};

BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* a);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a);

BSTEventSource_HUDObjectiveDisplayEvent* BSTEventSource_HUDObjectiveDisplayEvent_ctor(BSTEventSource_HUDObjectiveDisplayEvent* self)
{
    ObjectiveSinkArray* pSinks = &self->pSinksA;
    self->owningThread = 0;
    self->lockCount = 0;
    (void)self->mLockPair;
    BSTArrayHeapAllocator_ctor(&pSinks->allocator);
    BSTArrayBase_ctor(&pSinks->base);
    BSTArrayHeapAllocator_ctor(&self->pPendingRegistersA.allocator);
    BSTArrayBase_ctor(&self->pPendingRegistersA.base);
    BSTArrayHeapAllocator_ctor(&self->pPendingUnregistersA.allocator);
    BSTArrayBase_ctor(&self->pPendingUnregistersA.base);
    self->cNotifying = 0;
    return self;
}
}   // namespace ns_BSTEventSource_HUDObjectiveDisplayEvent_ctor

// @f4 0x140a6ab40  bscore/bstevent.h:126
namespace ns_BSTEventSource_HUDTutorialTextEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A6AB40 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A6AB40();
};

// Starts unlocked with empty lists.
LockedLists140A6AB40::LockedLists140A6AB40() : flag(false)
{
}
}   // namespace ns_BSTEventSource_HUDTutorialTextEvent_ctor

// @f4 0x140a6abb0  bscore/bstevent.h:126
namespace ns_BSTEventSource_ShowingExperienceEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A6ABB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A6ABB0();
};

// Starts unlocked with empty lists.
LockedLists140A6ABB0::LockedLists140A6ABB0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ShowingExperienceEvent_ctor

// @f4 0x140a6ac60  bscore/BSTOptional.h:155
namespace ns_BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel {
extern "C" void BSFixedStringCS_ctor_2(void* self, void* other);

struct BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct* BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel(BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct* self, BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct* arValue)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor_2(self, arValue);
    BSFixedStringCS_ctor_2(&self->unk08, &arValue->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace ns_BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel

// @f4 0x140a6ace0  bscore/BSTOptional.h:155
namespace ns_BSTOptional_BSFixedString_ctor_HUDNotificationsModel {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalInPlaceF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedString_ctor_2(OptionalInPlaceF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF8* BSTOptional_BSFixedString_ctor_HUDNotificationsModel(OptionalInPlaceF8* optional)
{
    optional->present = false;
    BSFixedString_ctor_2(optional);
    optional->present = true;
    return optional;
}
}   // namespace ns_BSTOptional_BSFixedString_ctor_HUDNotificationsModel

// @f4 0x140a6ad00  bscore/BSTOptional.h:155
namespace ns_BSTOptional_nsHUDTypes_ObjectiveData_ctor_HUDNotificationsModel {
extern "C" void BSFixedStringCS_ctor_2(void* self);

struct BSTOptional_nsHUDTypes_ObjectiveData_ctor_HUDNotificationsModel_Struct {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
};

extern "C" BSTOptional_nsHUDTypes_ObjectiveData_ctor_HUDNotificationsModel_Struct* BSTOptional_nsHUDTypes_ObjectiveData_ctor_HUDNotificationsModel(BSTOptional_nsHUDTypes_ObjectiveData_ctor_HUDNotificationsModel_Struct* self, BSTOptional_nsHUDTypes_ObjectiveData_ctor_HUDNotificationsModel_Struct* arValue)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor_2(self);
    self->unk08 = arValue->unk08;
    self->unk09 = arValue->unk09;
    self->unk10 = 1;
    return self;
}
}   // namespace ns_BSTOptional_nsHUDTypes_ObjectiveData_ctor_HUDNotificationsModel

// @f4 0x140a6b2c0  bscore/BSTValueEvent.h:133
namespace ns_BSTValueEvent_HUDNotificationDisplayData_ctor {
extern "C" void BSFixedStringCS_ctor_2(void* self, void* other);

struct BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct* BSTValueEvent_HUDNotificationDisplayData_ctor(BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct* self, BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct* arEventValue)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor_2(self, arEventValue);
    BSFixedStringCS_ctor_2(&self->unk08, &arEventValue->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace ns_BSTValueEvent_HUDNotificationDisplayData_ctor

// @f4 0x140a6b310  bscore/BSTValueEvent.h:133
namespace ns_BSTValueEvent_BSFixedString_ctor {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalInPlaceF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedString_ctor_2(OptionalInPlaceF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF8* BSTValueEvent_BSFixedString_ctor(OptionalInPlaceF8* optional)
{
    optional->present = false;
    BSFixedString_ctor_2(optional);
    optional->present = true;
    return optional;
}
}   // namespace ns_BSTValueEvent_BSFixedString_ctor

// @f4 0x140a6b340  bscore/BSTValueEvent.h:133
namespace ns_BSTValueEvent_nsHUDTypes_ObjectiveData_ctor {
extern "C" void BSFixedStringCS_ctor_2(void* self);

struct BSTOptional_nsHUDTypes_ObjectiveData_ctor_HUDNotificationsModel_Struct {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
};

extern "C" BSTOptional_nsHUDTypes_ObjectiveData_ctor_HUDNotificationsModel_Struct* BSTValueEvent_nsHUDTypes_ObjectiveData_ctor(BSTOptional_nsHUDTypes_ObjectiveData_ctor_HUDNotificationsModel_Struct* self, BSTOptional_nsHUDTypes_ObjectiveData_ctor_HUDNotificationsModel_Struct* arEventValue)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor_2(self);
    self->unk08 = arEventValue->unk08;
    self->unk09 = arEventValue->unk09;
    self->unk10 = 1;
    return self;
}
}   // namespace ns_BSTValueEvent_nsHUDTypes_ObjectiveData_ctor

// @f4 0x140a6b390  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_CanDisplayNextHUDObjective_ctor {
// Value event CanDisplayNextHUDObjective.  src: RTTI
class CanDisplayNextHUDObjective {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDObjective[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDObjective[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_CanDisplayNextHUDObjective_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDObjective(void* buffer, void* manager);
void BSTEventSource_CanDisplayNextHUDObjective_RegisterSink(void* source, BSTEventSink<CanDisplayNextHUDObjective>* sink);
void BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDObjective_Notify(void* source, BSTValueRequestEvent<CanDisplayNextHUDObjective>* event);

template <>
BSTValueEventSink<CanDisplayNextHUDObjective>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_CanDisplayNextHUDObjective_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDObjective, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective = holder;
    }
    BSTEventSource_CanDisplayNextHUDObjective_RegisterSink(holder->source, this);

    BSTValueRequestEvent<CanDisplayNextHUDObjective> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDObjective(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDObjective, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDObjective_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_CanDisplayNextHUDObjective_ctor

// @f4 0x140a6b440  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_ExperienceMeterDisplayEvent_ctor {
// Payload of the experience meter display event: three 32-bit fields.
// src: RTTI (?$BSTValueEventSource@VExperienceMeterDisplayEvent@@)
class ExperienceMeterDisplayEvent
{
public:
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

// The spin lock's inline constructor.  The shared spin-lock header gives the two state
// words as plain fields and declares no constructor; in the engine both words are
// volatile, so construction clears them with two stores and returns the cleared value.
// src: reasoned from the constructor's code, which every value event source shares.
struct BSSpinLockInit
{
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    BSSpinLockInit() : owningThread(0), lockCount(0) {}
};

// The source's has-value flag, cleared when the source is constructed.
// src: reasoned name (the notify path tests it before dispatching).
struct ValueFlag
{
    bool value;
    ValueFlag() : value(false) {}
};

// Distributes the last value of an event to the sinks registered with it.
// src: RTTI (?$BSTValueEventSource@VExperienceMeterDisplayEvent@@)
template <class T>
class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();

    BSTValueEventSource();

    T value;              // 0x08
    ValueFlag hasValue;   // 0x14
    BSSpinLockInit lock;  // 0x18
};

// The static buffer and the pointer of the global event source this source registers
// itself with, and the pointer to that source once it exists.
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExperienceMeterDisplayEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent;

extern void* BSTGlobalEvent_EventSource_ctor_ExperienceMeterDisplayEvent(void* storage, char* owner);
extern void BSTEventSource_RegisterSink_ExperienceMeterDisplayEvent(char* source, void* sink);
extern void BSTValueEventSource_ExperienceMeterDisplayEvent_BroadcastEvent(void* source);

// Clears the flag and the lock, registers the source with the global experience meter
// event source (creating that source on first use), then publishes the current value.
template <class T>
BSTValueEventSource<T>::BSTValueEventSource() : lock()
{
    void* source = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent;
    if (!source)
    {
        source = BSTGlobalEvent_EventSource_ctor_ExperienceMeterDisplayEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExperienceMeterDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent = source;
    }
    BSTEventSource_RegisterSink_ExperienceMeterDisplayEvent((char*)source + 0x10, this);
    BSTValueEventSource_ExperienceMeterDisplayEvent_BroadcastEvent(this);
}

template BSTValueEventSource<ExperienceMeterDisplayEvent>::BSTValueEventSource();
}   // namespace ns_BSTValueEventSource_ExperienceMeterDisplayEvent_ctor

// @f4 0x140a6b4b0  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_HUDNotificationDisplayEvent_ctor {
extern "C" void* BSTValueEventSource_HUDNotificationDisplayEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDNotificationDisplayEvent[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_HUDNotificationDisplayEvent(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_HUDNotificationDisplayEvent(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_HUDNotificationDisplayEvent_BroadcastEvent(void* self);

struct PadBase {
    uint8_t pad00[0x10];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_HUDNotificationDisplayEvent_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x7];
    LockFields lock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_VHUDNotificationDisplayEve value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent = BSTGlobalEvent_EventSource_ctor_HUDNotificationDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDNotificationDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTEventSource_RegisterSink_HUDNotificationDisplayEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent + 0x10, this);
    BSTValueEventSource_HUDNotificationDisplayEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_HUDNotificationDisplayEvent_ctor

// @f4 0x140a6b520  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_HUDObjectiveDisplayEvent_ctor {
extern "C" void* BSTValueEventSource_HUDObjectiveDisplayEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDObjectiveDisplayEvent[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_HUDObjectiveDisplayEvent(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_HUDObjectiveDisplayEvent(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_HUDObjectiveDisplayEvent_BroadcastEvent(void* self);

struct PadBase {
    uint8_t pad00[0x10];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_HUDObjectiveDisplayEvent_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x7];
    LockFields lock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_VHUDObjectiveDisplayEvent_ value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent = BSTGlobalEvent_EventSource_ctor_HUDObjectiveDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDObjectiveDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTEventSource_RegisterSink_HUDObjectiveDisplayEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent + 0x10, this);
    BSTValueEventSource_HUDObjectiveDisplayEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_HUDObjectiveDisplayEvent_ctor

// @f4 0x140a6b590  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_HUDQuestVaultBoySwfName_ctor {
// The event source vtable.  src: RTTI
// (??_7?$BSTValueEventSource@VHUDQuestVaultBoySwfName@@@@6B@)
extern "C" char BSTValueEventSource_HUDQuestVaultBoySwfName_vftable[];

// The lazily created global dispatcher and its source object.
// src: reasoned names
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName;
extern "C" char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDQuestVaultBoySwfName[];

// Creates the dispatcher.  src: traced callee
extern "C" void* BSTGlobalEvent_EventSource_ctor_HUDQuestVaultBoySwfName(void* a, void* b);

// Registers the sink with the dispatcher.  src: traced callee
extern "C" void BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_RegisterSink(void* a, void* self);

// Finishes construction.  src: traced callee
extern "C" void BSTValueEventSource_HUDQuestVaultBoySwfName_BroadcastEvent(void* self);

// The value event source.  src: RTTI name
struct HUDQuestVaultBoySwfNameSource {
    void* vtable;         // 0x00
    uint8_t pad08[8];     // 0x08
    volatile uint8_t field10;  // 0x10
    uint8_t pad11[7];     // 0x11
    union {
        struct {
            volatile uint32_t field18;  // 0x18
            volatile uint32_t field1c;  // 0x1c
        };
        volatile uint64_t qword18;      // 0x18
    };
};

// Constructs the event source and registers it with the dispatcher.
// src: reasoned name
HUDQuestVaultBoySwfNameSource* BSTValueEventSource_HUDQuestVaultBoySwfName_ctor(HUDQuestVaultBoySwfNameSource* self)
{
    self->vtable = BSTValueEventSource_HUDQuestVaultBoySwfName_vftable;
    self->field10 = 0;
    self->field18 = 0;
    self->field1c = 0;
    (void)self->qword18;

    void*& dispatcher = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName;
    if (dispatcher == NULL)
        dispatcher = BSTGlobalEvent_EventSource_ctor_HUDQuestVaultBoySwfName(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDQuestVaultBoySwfName, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);

    BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_RegisterSink((char*)dispatcher + 0x10, self);
    BSTValueEventSource_HUDQuestVaultBoySwfName_BroadcastEvent(self);
    return self;
}
}   // namespace ns_BSTValueEventSource_HUDQuestVaultBoySwfName_ctor

// @f4 0x140a6b600  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_HUDTutorialTextEvent_ctor {
extern "C" void* BSTValueEventSource_HUDTutorialTextEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDTutorialTextEvent[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_HUDTutorialTextEvent(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_RegisterSink(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_HUDTutorialTextEvent_BroadcastEvent(void* self);

struct PadBase {
    uint8_t pad00[0x8];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_HUDTutorialTextEvent_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x7];
    LockFields lock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_VHUDTutorialTextEvent_6B value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent = BSTGlobalEvent_EventSource_ctor_HUDTutorialTextEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDTutorialTextEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent + 0x10, this);
    BSTValueEventSource_HUDTutorialTextEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_HUDTutorialTextEvent_ctor

// @f4 0x140a6b670  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_ShowingExperienceEvent_ctor {
extern "C" void* BSTValueEventSource_ShowingExperienceEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingExperienceEvent[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_ShowingExperienceEvent(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_RegisterSink(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_ShowingExperienceEvent_BroadcastEvent(void* self);

struct PadBase {
    uint8_t pad00[0x1];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_ShowingExperienceEvent_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x2];
    LockFields lock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_VShowingExperienceEvent_6B value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent = BSTGlobalEvent_EventSource_ctor_ShowingExperienceEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingExperienceEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent + 0x10, this);
    BSTValueEventSource_ShowingExperienceEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_ShowingExperienceEvent_ctor

// @f4 0x140a6bf70
namespace ns_HUDNotificationDisplayData_ctor_HUDNotificationsModel {
void BSFixedStringCS_ctor_2(NiObject* object1, NiObject* object2);

NiObject* HUDNotificationDisplayData_ctor_HUDNotificationsModel(NiObject* object1, NiObject* object2)
{
    BSFixedStringCS_ctor_2(object1, object2);
    BSFixedStringCS_ctor_2(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    return object1;
}
}   // namespace ns_HUDNotificationDisplayData_ctor_HUDNotificationsModel

// @f4 0x140a6bfa0
namespace ns_HUDNotificationDisplayData_ctor_HUDNotificationsModel_2 {
// HUDNotificationDisplayData_ctor_HUDNotificationsModel_2: runs BSFixedStringCS_ctor on itself and BSFixedStringCS_ctor on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct BSFixedStringCS {
    uint64_t pData;  // 00

    void BSFixedStringCS_ctor();
};

struct HUDNotificationDisplayData {
    uint64_t PrefixText;  // 00
    BSFixedStringCS part;  // 08

    void BSFixedStringCS_ctor();
    HUDNotificationDisplayData* HUDNotificationDisplayData_ctor_HUDNotificationsModel_2();
};

HUDNotificationDisplayData* HUDNotificationDisplayData::HUDNotificationDisplayData_ctor_HUDNotificationsModel_2()
{
    BSFixedStringCS_ctor();
    part.BSFixedStringCS_ctor();
    return this;
}
}   // namespace ns_HUDNotificationDisplayData_ctor_HUDNotificationsModel_2

// @f4 0x140a6bfc0  game/interface/hud/HUDEvents.h:154
namespace ns_HUDNotificationDisplayEvent_ctor {
extern "C" void BSFixedStringCS_ctor_2(void* self, void* other);

struct BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct* HUDNotificationDisplayEvent_ctor(BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct* self, BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct* arValue)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor_2(self, arValue);
    BSFixedStringCS_ctor_2(&self->unk08, &arValue->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace ns_HUDNotificationDisplayEvent_ctor

// @f4 0x140a6c010
namespace ns_HUDNotificationEvent_ctor_HUDNotificationsModel {
struct Entry;
struct Key;

struct HUDNotificationEvent
{
    BSFixedString name;
    uint64_t MessageTitle;
    uint64_t pQuest;
    uint64_t pObjective;
    uint64_t pMarkerData;
    uint32_t XPChange_AlignedBuffer__Val;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    bool XPChange_hasValue;
    uint8_t unk39;
    uint8_t unk3a;
    uint8_t unk3b;
    uint8_t SuppressNotification;
};
void BSFixedString_ctor_2(Entry*,Key*);
void BSFixedStringCS_ctor_2(uint64_t* dest, uint64_t* src);

HUDNotificationEvent* HUDNotificationEvent_ctor_HUDNotificationsModel(HUDNotificationEvent* dest, const HUDNotificationEvent& src)
{
    uint8_t* out = (uint8_t*)dest;
    const uint8_t* in = (const uint8_t*)&src;

    BSFixedString_ctor_2((Entry*)&dest->name, (Key*)&src.name);

    uint64_t* dstTail = (uint64_t*)(out + 8);
    uint64_t* srcTail = (uint64_t*)(in + 8);
    BSFixedStringCS_ctor_2(dstTail, srcTail);

    *(uint64_t*)(out + 0x10) = *(const uint64_t*)(in + 0x10);
    *(uint64_t*)(out + 0x18) = *(const uint64_t*)(in + 0x18);
    *(uint64_t*)(out + 0x20) = *(const uint64_t*)(in + 0x20);
    out[0x38] = 0;
    if (in[0x38])
    {
        *(uint32_t*)(out + 0x28) = *(const uint32_t*)(in + 0x28);
        *(uint32_t*)(out + 0x2c) = *(const uint32_t*)(in + 0x2c);
        *(uint32_t*)(out + 0x30) = *(const uint32_t*)(in + 0x30);
        *(uint32_t*)(out + 0x34) = *(const uint32_t*)(in + 0x34);
        out[0x38] = 1;
    }
    out[0x3c] = in[0x3c];
    return dest;
}
}   // namespace ns_HUDNotificationEvent_ctor_HUDNotificationsModel

// @f4 0x140a6c090  game/interface/hud/HUDEvents.h:147
namespace ns_HUDObjectiveDisplayEvent_ctor {
extern "C" void BSFixedStringCS_ctor_2(void* self);

struct BSTOptional_nsHUDTypes_ObjectiveData_ctor_HUDNotificationsModel_Struct {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
};

extern "C" BSTOptional_nsHUDTypes_ObjectiveData_ctor_HUDNotificationsModel_Struct* HUDObjectiveDisplayEvent_ctor(BSTOptional_nsHUDTypes_ObjectiveData_ctor_HUDNotificationsModel_Struct* self, BSTOptional_nsHUDTypes_ObjectiveData_ctor_HUDNotificationsModel_Struct* arValue)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor_2(self);
    self->unk08 = arValue->unk08;
    self->unk09 = arValue->unk09;
    self->unk10 = 1;
    return self;
}
}   // namespace ns_HUDObjectiveDisplayEvent_ctor

// @f4 0x140a6c0e0  game/interface/hud/HUDEvents.h:220
namespace ns_HUDQuestVaultBoySwfName_ctor {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct HUDQuestVaultBoySwfName {
    char value[0x8];  // 00
    bool OptionalValue_hasValue;       // 8
};

void BSFixedString_ctor_2(HUDQuestVaultBoySwfName* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
HUDQuestVaultBoySwfName* HUDQuestVaultBoySwfName_ctor(HUDQuestVaultBoySwfName* optional)
{
    optional->OptionalValue_hasValue = false;
    BSFixedString_ctor_2(optional);
    optional->OptionalValue_hasValue = true;
    return optional;
}
}   // namespace ns_HUDQuestVaultBoySwfName_ctor

// @f4 0x140a6c110  game/interface/hud/HUDEvents.h:406
namespace ns_HUDTutorialTextEvent_ctor {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct HUDTutorialTextEvent {
    char value[0x8];  // 00
    bool OptionalValue_hasValue;       // 8
};

void BSFixedString_ctor_2(HUDTutorialTextEvent* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
HUDTutorialTextEvent* HUDTutorialTextEvent_ctor(HUDTutorialTextEvent* optional)
{
    optional->OptionalValue_hasValue = false;
    BSFixedString_ctor_2(optional);
    optional->OptionalValue_hasValue = true;
    return optional;
}
}   // namespace ns_HUDTutorialTextEvent_ctor

// @f4 0x140a6c150
namespace ns_nsHUDTypes_ObjectiveData_ctor_HUDNotificationsModel {
// src: reasoned name. A string followed by two bytes.
struct ObjectiveData {
    void* strObjectiveName;   // 00
    uint8_t bCompleted;  // 08
    uint8_t OrWithPrevious; // 09
};

void BSFixedStringCS_ctor_2(void* string, const void* other);  // copies the string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the string and
// both bytes and returns the copy.
ObjectiveData* nsHUDTypes_ObjectiveData_ctor_HUDNotificationsModel(ObjectiveData* value, const ObjectiveData* other)
{
    BSFixedStringCS_ctor_2(&value->strObjectiveName, &other->strObjectiveName);
    value->bCompleted = other->bCompleted;
    value->OrWithPrevious = other->OrWithPrevious;
    return value;
}
}   // namespace ns_nsHUDTypes_ObjectiveData_ctor_HUDNotificationsModel

// @f4 0x140a6c1d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_HUDNotificationEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkHUDNotificationEvent;  // BSTEventSink<HUDNotificationEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDNotificationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_HUDNotificationEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDNotificationEventPtrArray::BSTArray_BSTEventSink_HUDNotificationEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_HUDNotificationEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140a6c210  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_CanDisplayNextHUDObjective {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjective;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_CanDisplayNextHUDObjective();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray::BSTArray_dtor_BSTValueRequestEvent_CanDisplayNextHUDObjective()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_CanDisplayNextHUDObjective

// @f4 0x140a6c250  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_HUDNotificationDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_HUDNotificationDisplayEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray::BSTArray_dtor_BSTValueRequestEvent_HUDNotificationDisplayEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_HUDNotificationDisplayEvent

// @f4 0x140a6c290  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_HUDObjectiveDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_HUDObjectiveDisplayEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray::BSTArray_dtor_BSTValueRequestEvent_HUDObjectiveDisplayEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_HUDObjectiveDisplayEvent

// @f4 0x140a6c2d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_HUDTutorialTextEvent {
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEvent;  // BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_HUDTutorialTextEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray::BSTArray_dtor_HUDTutorialTextEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_HUDTutorialTextEvent

// @f4 0x140a6c310  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ShowingExperienceEvent {
struct BSTEventSinkBSTValueRequestEventShowingExperienceEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ShowingExperienceEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray::BSTArray_dtor_ShowingExperienceEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ShowingExperienceEvent

// @f4 0x140a6c350  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_CanDisplayNextHUDObjective {
struct BSTEventSinkCanDisplayNextHUDObjective;  // BSTEventSink<CanDisplayNextHUDObjective>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CanDisplayNextHUDObjective>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_CanDisplayNextHUDObjective();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCanDisplayNextHUDObjectivePtrArray::BSTArray_dtor_BSTEventSink_CanDisplayNextHUDObjective()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_CanDisplayNextHUDObjective

// @f4 0x140a6c390  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_HUDExperienceUpdateEvent {
struct BSTEventSinkHUDExperienceUpdateEvent;  // BSTEventSink<HUDExperienceUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDExperienceUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDExperienceUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_HUDExperienceUpdateEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDExperienceUpdateEventPtrArray::BSTArray_dtor_HUDExperienceUpdateEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_HUDExperienceUpdateEvent

// @f4 0x140a6c3d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_HUDNotificationDisplayEvent {
struct BSTEventSinkHUDNotificationDisplayEvent;  // BSTEventSink<HUDNotificationDisplayEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDNotificationDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_HUDNotificationDisplayEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDNotificationDisplayEventPtrArray::BSTArray_dtor_BSTEventSink_HUDNotificationDisplayEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_HUDNotificationDisplayEvent

// @f4 0x140a6c410  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_HUDObjectiveDisplayEvent {
struct BSTEventSinkHUDObjectiveDisplayEvent;  // BSTEventSink<HUDObjectiveDisplayEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDObjectiveDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_HUDObjectiveDisplayEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDObjectiveDisplayEventPtrArray::BSTArray_dtor_BSTEventSink_HUDObjectiveDisplayEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_HUDObjectiveDisplayEvent

// @f4 0x140a6c450  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_HUDTutorialTextEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkHUDTutorialTextEvent;  // BSTEventSink<HUDTutorialTextEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDTutorialTextEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_HUDTutorialTextEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDTutorialTextEventPtrArray::BSTArray_BSTEventSink_HUDTutorialTextEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_HUDTutorialTextEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140a6c490  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_ShowingExperienceEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkShowingExperienceEvent;  // BSTEventSink<ShowingExperienceEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingExperienceEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ShowingExperienceEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingExperienceEventPtrArray::BSTArray_BSTEventSink_ShowingExperienceEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ShowingExperienceEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140a6c4d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_nsHUDTypes_NotificationInfo_BSTArrayHeapAllocator_dtor {
extern void nsHUDTypes_NotificationInfo_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_nsHUDTypes_NotificationInfo_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                nsHUDTypes_NotificationInfo_dtor(data);
                data += 0x70;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_nsHUDTypes_NotificationInfo_BSTArrayHeapAllocator_dtor

// @f4 0x140a6c540  bscore/BSTArray.inl:155
namespace ns_BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_dtor {
extern void BSFixedStringCS_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedStringCS_dtor(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_dtor

// @f4 0x140a6c780
namespace ns_BSTCachedCalculation_lambda_ac7b54ec_dtor {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTCachedCalculation_lambda_ac7b54ec_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace ns_BSTCachedCalculation_lambda_ac7b54ec_dtor

// @f4 0x140a6c8a0
namespace ns_BSTEventSource_HUDNotificationEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_HUDNotificationEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_HUDNotificationEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_HUDNotificationEvent_dtor

// @f4 0x140a6c940
namespace ns_BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDObjective_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDObjective_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDObjective_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDObjective_dtor

// @f4 0x140a6c9e0
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDNotificationDisplayEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_BSTValueRequestEvent_HUDNotificationDisplayEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_BSTValueRequestEvent_HUDNotificationDisplayEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDNotificationDisplayEvent_dtor

// @f4 0x140a6ca80
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDObjectiveDisplayEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_BSTValueRequestEvent_HUDObjectiveDisplayEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_BSTValueRequestEvent_HUDObjectiveDisplayEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDObjectiveDisplayEvent_dtor

// @f4 0x140a6cb20
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_dtor

// @f4 0x140a6cbc0
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_dtor

// @f4 0x140a6cc60
namespace ns_BSTEventSource_CanDisplayNextHUDObjective_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_CanDisplayNextHUDObjective_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_CanDisplayNextHUDObjective_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_CanDisplayNextHUDObjective_dtor

// @f4 0x140a6cd00
namespace ns_BSTEventSource_HUDExperienceUpdateEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_HUDExperienceUpdateEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_HUDExperienceUpdateEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_HUDExperienceUpdateEvent_dtor

// @f4 0x140a6cda0
namespace ns_BSTEventSource_HUDNotificationDisplayEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_HUDNotificationDisplayEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_HUDNotificationDisplayEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_HUDNotificationDisplayEvent_dtor

// @f4 0x140a6ce40
namespace ns_BSTEventSource_HUDObjectiveDisplayEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_HUDObjectiveDisplayEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_HUDObjectiveDisplayEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_HUDObjectiveDisplayEvent_dtor

// @f4 0x140a6cee0
namespace ns_BSTEventSource_HUDTutorialTextEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_HUDTutorialTextEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_HUDTutorialTextEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_HUDTutorialTextEvent_dtor

// @f4 0x140a6cf80
namespace ns_BSTEventSource_ShowingExperienceEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_ShowingExperienceEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_ShowingExperienceEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_ShowingExperienceEvent_dtor

// @f4 0x140a6d020  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_ExperienceModelData_BSTObjectArenaHeapAlloc_32_dtor {
// Block allocator release (MemoryManager free of one block).
void BSTObjectArenaHeapAlloc_Deallocate(void* allocator, void* block);

// One queued entry: 0x28 bytes, contents not touched here.
struct QueueEntry
{
    void* data[5];
};

// Entries live in fixed blocks of 32, chained through 'next'.
struct QueueBlock
{
    QueueEntry entries[32];
    QueueBlock* next;
};

// src: reasoned name (FIFO of fixed-size blocks; Clear pops every entry,
// then frees the remaining used and spare blocks)
class BlockQueue
{
public:
    void Clear();

private:
    void ReleaseHead(QueueBlock* block, QueueBlock* next)
    {
        if (block == tail)
        {
            writePos = 0;
            readPos = 0;
            tailLink = &head;
            tail = 0;
        }
        else
        {
            readPos = next->entries;
        }
        BSTObjectArenaHeapAlloc_Deallocate(this, block);
        head = next;
    }

    QueueBlock* head;        // 00
    QueueBlock** tailLink;   // 08
    QueueBlock* tail;        // 10
    QueueBlock* spareBlocks; // 18
    QueueEntry* writePos;    // 20
    QueueEntry* readPos;     // 28
    uint32_t count;          // 30
};

void BlockQueue::Clear()
{
    while (count)
    {
        QueueBlock* block = head;
        ++readPos;
        if (readPos >= block->entries + 32)
        {
            ReleaseHead(block, block->next);
        }
        --count;
    }
    while (head)
    {
        ReleaseHead(head, head->next);
    }
    tail = 0;
    writePos = 0;
    readPos = 0;
    tailLink = &head;
    while (spareBlocks)
    {
        QueueBlock* next = spareBlocks->next;
        BSTObjectArenaHeapAlloc_Deallocate(this, spareBlocks);
        spareBlocks = next;
    }
}
}   // namespace ns_BSTObjectArena_ExperienceModelData_BSTObjectArenaHeapAlloc_32_dtor

// @f4 0x140a6d120  bscore/BSTOptional.h:178
namespace ns_BSTOptional_HUDNotificationDisplayData_dtor {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTOptional_HUDNotificationDisplayData_dtor(char* self)
{
    uint8_t value1 = *((self + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((self + 0x8));
        BSFixedStringCS_dtor(self);
        *((self + 0x10)) = 0;
    }
}
}   // namespace ns_BSTOptional_HUDNotificationDisplayData_dtor

// @f4 0x140a6d150  bscore/BSTOptional.h:178
namespace ns_BSTOptional_nsHUDTypes_ObjectiveData_dtor {
extern "C" void BSFixedStringCS_dtor(void* param);

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint8_t flag_10;
};

void BSTOptional_nsHUDTypes_ObjectiveData_dtor(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor(self);
        self->flag_10 = 0;
    }
}
}   // namespace ns_BSTOptional_nsHUDTypes_ObjectiveData_dtor

// @f4 0x140a6d3c0
namespace ns_BSTValueEvent_HUDNotificationDisplayData_dtor {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTValueEvent_HUDNotificationDisplayData_dtor(char* self)
{
    uint8_t value1 = *((self + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((self + 0x8));
        BSFixedStringCS_dtor(self);
        *((self + 0x10)) = 0;
    }
}
}   // namespace ns_BSTValueEvent_HUDNotificationDisplayData_dtor

// @f4 0x140a6d3f0
namespace ns_BSTValueEvent_BSFixedString_dtor {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTValueEvent_BSFixedString_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace ns_BSTValueEvent_BSFixedString_dtor

// @f4 0x140a6d410
namespace ns_BSTValueEvent_nsHUDTypes_ObjectiveData_dtor {
extern "C" void BSFixedStringCS_dtor(void* param);

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint8_t flag_10;
};

void BSTValueEvent_nsHUDTypes_ObjectiveData_dtor(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor(self);
        self->flag_10 = 0;
    }
}
}   // namespace ns_BSTValueEvent_nsHUDTypes_ObjectiveData_dtor

// @f4 0x140a6d430  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_CanDisplayNextHUDObjective_dtor {
// BSTValueEventSink<CanDisplayNextHUDObjective>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_CanDisplayNextHUDObjective {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<CanDisplayNextHUDObjective> and of its base BSTEventSink<CanDisplayNextHUDObjective> (src: RTTI)
extern const void* const BSTValueEventSink_CanDisplayNextHUDObjective_vftable[];
extern const void* const BSTEventSink_CanDisplayNextHUDObjective_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective;
// BSTEventSource<CanDisplayNextHUDObjective>::UnregisterSink
void BSTEventSource_CanDisplayNextHUDObjective_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<CanDisplayNextHUDObjective> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_CanDisplayNextHUDObjective(BSTValueEventSink_CanDisplayNextHUDObjective* sink)
{
    sink->vtable = BSTValueEventSink_CanDisplayNextHUDObjective_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective) {
        BSTEventSource_CanDisplayNextHUDObjective_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_CanDisplayNextHUDObjective_vftable;
}
}   // namespace ns_BSTValueEventSink_CanDisplayNextHUDObjective_dtor

// @f4 0x140a6d480  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_ExperienceMeterDisplayEvent_dtor {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ExperienceMeterDisplayEvent): the event; its value is 12 bytes.
class ExperienceMeterDisplayEvent {
public:
    uint8_t value[12];
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent;  // where requests come from

void BSTEventSource_UnregisterSink_ExperienceMeterDisplayEvent(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_ExperienceMeterDisplayEvent_BroadcastEvent(BSTValueEventSource<ExperienceMeterDisplayEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<ExperienceMeterDisplayEvent>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent) {
        BSTEventSource_UnregisterSink_ExperienceMeterDisplayEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_ExperienceMeterDisplayEvent_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<ExperienceMeterDisplayEvent>'s destructor, written out as a free function).
void BSTValueEventSource_ExperienceMeterDisplayEvent_dtor(BSTValueEventSource<ExperienceMeterDisplayEvent>* source)
{
    source->BSTValueEventSource<ExperienceMeterDisplayEvent>::~BSTValueEventSource();
}
}   // namespace ns_BSTValueEventSource_ExperienceMeterDisplayEvent_dtor

// @f4 0x140a6d5e0  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_HUDQuestVaultBoySwfName_dtor {
// The global event source holder; its sink array starts at +0x10.
// src: reasoned name
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName;

// The derived source vtable installed first.  src: RTTI
extern "C" char BSTValueEventSource_HUDQuestVaultBoySwfName_vftable[];
// The base sink vtable installed last.  src: RTTI
extern "C" char BSTEventSink_BSTValueRequestEvent_HUDQuestVaultBoySwfName_vftable[];

// Unregisters the sink from the source's array.  src: traced callee
extern "C" void BSTEventSource_UnregisterSink_HUDQuestVaultBoySwfName(void* pSinkArray, void* pSink);
// Releases the source's own members.  src: traced callee
extern "C" void BSTValueEventSource_HUDQuestVaultBoySwfName_ClearValue(void* pSelf);

// Ownership-checked string; only its destructor is needed here.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString();
};

// The value event source: the vtable, the name string and the "name set" flag.
// src: RTTI (BSTValueEventSource<HUDQuestVaultBoySwfName>)
struct ValueEventSource {
    void* m_pVtable;      // +0x00
    void* m_pName8;       // +0x08
    uint8_t m_uc10;       // +0x10
};

// Destroys the event source.  src: RTTI
void BSTValueEventSource_HUDQuestVaultBoySwfName_dtor(ValueEventSource* self)
{
    BSFixedString* pName = (BSFixedString*)&self->m_pName8;

    self->m_pVtable = BSTValueEventSource_HUDQuestVaultBoySwfName_vftable;

    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName != NULL)
        BSTEventSource_UnregisterSink_HUDQuestVaultBoySwfName(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName + 0x10, self);

    BSTValueEventSource_HUDQuestVaultBoySwfName_ClearValue(self);

    if (self->m_uc10 != 0)
    {
        pName->~BSFixedString();
        self->m_uc10 = 0;
    }

    self->m_pVtable = BSTEventSink_BSTValueRequestEvent_HUDQuestVaultBoySwfName_vftable;
}
}   // namespace ns_BSTValueEventSource_HUDQuestVaultBoySwfName_dtor

// @f4 0x140a6d640  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_HUDTutorialTextEvent_dtor {
// src: RTTI (BSTValueEventSource<HUDTutorialTextEvent>, BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>)
// Destructor: stops listening to the global request source (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent, sink list at +0x10, BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_UnregisterSink),
// shuts the source down (ClearValue) and drops the stored value.

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

// src: RTTI (HUDTutorialTextEvent)
class HUDTutorialTextEvent
{
public:
    BSFixedString text;   // 00
};


struct RequestSource
{
    char unk00[0x10];
    char sinks[8];   // 10
};

extern RequestSource* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent;   // the BSTValueRequestEvent<HUDTutorialTextEvent> source
void BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_UnregisterSink(void* sinks, void* sink) throw();   // removes a sink

// src: RTTI (BSTEventSink<T>)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const T& event, void* source) = 0;
};


// src: RTTI (BSTValueEventSource<T>)
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
    virtual ~BSTValueEventSource()
    {
        RequestSource* source = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent;
        if (source)
            BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_UnregisterSink(source->sinks, this);
        ClearValue();
    }
    virtual int ProcessEvent(const BSTValueRequestEvent<T>& event, void* source);

    void ClearValue() throw();

    BSTOptional<T> optionalValue;   // 08
};

template BSTValueEventSource<HUDTutorialTextEvent>::~BSTValueEventSource();
}   // namespace ns_BSTValueEventSource_HUDTutorialTextEvent_dtor

// @f4 0x140a6d6a0  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_ShowingExperienceEvent_dtor {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<ShowingExperienceEvent>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent;  // where requests come from

void BSTEventSource_UnregisterSink_ShowingExperienceEvent(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_ShowingExperienceEvent_BroadcastEvent(BSTValueEventSource<ShowingExperienceEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<ShowingExperienceEvent>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent) {
        BSTEventSource_UnregisterSink_ShowingExperienceEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_ShowingExperienceEvent_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<ShowingExperienceEvent>'s destructor, written out as a free function).
void BSTValueEventSource_ShowingExperienceEvent_dtor(BSTValueEventSource<ShowingExperienceEvent>* source)
{
    source->BSTValueEventSource<ShowingExperienceEvent>::~BSTValueEventSource();
}
}   // namespace ns_BSTValueEventSource_ShowingExperienceEvent_dtor

// @f4 0x140a6d730
namespace ns_BSTGlobalEvent_EventSource_HUDNotificationEvent_dtor {
namespace BSTGlobalEvent
{
    struct KillSDMEvent;
}

// src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

struct BSSpinLock
{
    void BSTEventSource_HUDNotificationEvent_dtor(); // destructor

    uint8_t unk00[8];
};

struct Manager;

extern Manager* BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent; // the singleton

// The singleton that sinks the KillSDM event.
struct Manager : BSTEventSink<BSTGlobalEvent::KillSDMEvent>
{
    void BSTGlobalEvent_EventSource_HUDNotificationEvent_dtor();

    uint64_t         unk08;
    BSSpinLock member; // 0x10
};

// Destructor: destroys the member, runs the sink destructor and clears the singleton.
void Manager::BSTGlobalEvent_EventSource_HUDNotificationEvent_dtor()
{
    member.BSTEventSource_HUDNotificationEvent_dtor();
    this->BSTEventSink<BSTGlobalEvent::KillSDMEvent>::~BSTEventSink();
    BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDNotificationEvent_dtor

// @f4 0x140a6d760
namespace ns_BSTGlobalEvent_EventSource_dtor_CanDisplayNextHUDObjective {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_CanDisplayNextHUDObjective();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDObjective_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_dtor_CanDisplayNextHUDObjective()
{
    BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDObjective_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_CanDisplayNextHUDObjective

// @f4 0x140a6d790
namespace ns_BSTGlobalEvent_EventSource_dtor_HUDNotificationDisplayEvent {
void BSTEventSource_BSTValueRequestEvent_HUDNotificationDisplayEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent;

void BSTGlobalEvent_EventSource_dtor_HUDNotificationDisplayEvent(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_HUDNotificationDisplayEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_HUDNotificationDisplayEvent

// @f4 0x140a6d7c0
namespace ns_BSTGlobalEvent_EventSource_dtor_HUDObjectiveDisplayEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_HUDObjectiveDisplayEvent();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_HUDObjectiveDisplayEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_dtor_HUDObjectiveDisplayEvent()
{
    BSTEventSource_BSTValueRequestEvent_HUDObjectiveDisplayEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_HUDObjectiveDisplayEvent

// @f4 0x140a6d7f0
namespace ns_BSTGlobalEvent_EventSource_dtor_HUDTutorialTextEvent {
void BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent;

void BSTGlobalEvent_EventSource_dtor_HUDTutorialTextEvent(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_HUDTutorialTextEvent

// @f4 0x140a6d820
namespace ns_BSTGlobalEvent_EventSource_dtor_ShowingExperienceEvent {
void BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent;

void BSTGlobalEvent_EventSource_dtor_ShowingExperienceEvent(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_ShowingExperienceEvent

// @f4 0x140a6d850
namespace ns_BSTGlobalEvent_EventSource_CanDisplayNextHUDObjective_dtor {
void BSTEventSource_CanDisplayNextHUDObjective_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective;

void BSTGlobalEvent_EventSource_CanDisplayNextHUDObjective_dtor(RegisteredObject* self)
{
    BSTEventSource_CanDisplayNextHUDObjective_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_CanDisplayNextHUDObjective_dtor

// @f4 0x140a6d880
namespace ns_BSTGlobalEvent_EventSource_HUDExperienceUpdateEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_HUDExperienceUpdateEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_HUDExperienceUpdateEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_HUDExperienceUpdateEvent_dtor()
{
    BSTEventSource_HUDExperienceUpdateEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDExperienceUpdateEvent_dtor

// @f4 0x140a6d8b0
namespace ns_BSTGlobalEvent_EventSource_HUDNotificationDisplayEvent_dtor {
void BSTEventSource_HUDNotificationDisplayEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent;

void BSTGlobalEvent_EventSource_HUDNotificationDisplayEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_HUDNotificationDisplayEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDNotificationDisplayEvent_dtor

// @f4 0x140a6d8e0
namespace ns_BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_dtor {
void BSTEventSource_HUDObjectiveDisplayEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent;

void BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_HUDObjectiveDisplayEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_dtor

// @f4 0x140a6d910
namespace ns_BSTGlobalEvent_EventSource_HUDTutorialTextEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_HUDTutorialTextEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_HUDTutorialTextEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_HUDTutorialTextEvent_dtor()
{
    BSTEventSource_HUDTutorialTextEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDTutorialTextEvent_dtor

// @f4 0x140a6d940
namespace ns_BSTGlobalEvent_EventSource_ShowingExperienceEvent_dtor {
// The object being initialised: a vtable, then the sink base at 0x10.
// src: RTTI (BSTEventSink<KillSDMEvent>)
struct SinkBase {
    unsigned char unknown00[0x38];  // 0x00
};

struct SinkObject {
    void* vtbl;                     // 0x00
    unsigned char unknown08[8];     // 0x08
    SinkBase base;                  // 0x10
};

extern "C" void BSTEventSource_ShowingExperienceEvent_dtor(SinkBase* base);
extern "C" void* BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;  // ??_7BSTEventSink<KillSDMEvent>
extern "C" void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent;

// Initialises the sink: builds its base, installs the vtable and clears the
// registered sink.  src: reasoned name
void InitSink(SinkObject* self)
{
    BSTEventSource_ShowingExperienceEvent_dtor(&self->base);
    self->vtbl = &BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent = 0;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingExperienceEvent_dtor

// @f4 0x140a6d990
namespace ns_HUDNotificationDisplayData_dtor {

void BSFixedStringCS_dtor(HUDNotificationDisplayData* obj);

void HUDNotificationDisplayData_dtor(HUDNotificationDisplayData* obj)
{
    BSFixedStringCS_dtor(reinterpret_cast<HUDNotificationDisplayData*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedStringCS_dtor(obj);
}
}   // namespace ns_HUDNotificationDisplayData_dtor

// @f4 0x140a6d9b0
namespace ns_HUDNotificationDisplayEvent_dtor {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void HUDNotificationDisplayEvent_dtor(char* self)
{
    uint8_t value1 = *((self + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((self + 0x8));
        BSFixedStringCS_dtor(self);
        *((self + 0x10)) = 0;
    }
}
}   // namespace ns_HUDNotificationDisplayEvent_dtor

// @f4 0x140a6d9e0
namespace ns_HUDNotificationEvent_dtor {
uint64_t BSFixedStringCS_dtor(uint64_t);
uint64_t BSFixedString_dtor(uint64_t);

uint64_t HUDNotificationEvent_dtor(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x38);
    if (value1 == 0) {
        const uint64_t callResult1 = BSFixedStringCS_dtor((self + 8));
        return BSFixedString_dtor(self);
    }
    *reinterpret_cast<uint8_t*>(self + 0x38) = 0;
    const uint64_t callResult1 = BSFixedStringCS_dtor((self + 8));
    return BSFixedString_dtor(self);
}
}   // namespace ns_HUDNotificationEvent_dtor

// @f4 0x140a6da10
namespace ns_HUDObjectiveDisplayEvent_dtor {
extern "C" void BSFixedStringCS_dtor(void* param);

struct HUDObjectiveDisplayEvent {
    uint64_t OptionalValue_AlignedBuffer__Val;
    uint64_t unk_field_2;
    uint8_t OptionalValue_hasValue;
};

void HUDObjectiveDisplayEvent_dtor(HUDObjectiveDisplayEvent* self) {
    if (self->OptionalValue_hasValue != 0) {
        BSFixedStringCS_dtor(self);
        self->OptionalValue_hasValue = 0;
    }
}
}   // namespace ns_HUDObjectiveDisplayEvent_dtor

// @f4 0x140a6da30
namespace ns_HUDQuestVaultBoySwfName_dtor {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void HUDQuestVaultBoySwfName_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace ns_HUDQuestVaultBoySwfName_dtor

// @f4 0x140a6da50
namespace ns_HUDTutorialTextEvent_dtor {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void HUDTutorialTextEvent_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace ns_HUDTutorialTextEvent_dtor

// @f4 0x140a6db40
namespace ns_HUDNotificationDisplayData_operator_assign {
void BSFixedStringCS_operator_assign(NiObject* object1, NiObject* object2);

NiObject* HUDNotificationDisplayData_operator_assign(NiObject* object1, NiObject* object2)
{
    BSFixedStringCS_operator_assign(object1, object2);
    BSFixedStringCS_operator_assign(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    return object1;
}
}   // namespace ns_HUDNotificationDisplayData_operator_assign

// @f4 0x140a6db70
namespace ns_nsHUDTypes_ObjectiveData_operator_assign {
// src: reasoned name. A string followed by two bytes.
struct StringWithTwoBytes {
    void* string;   // 00
    uint8_t first;  // 08
    uint8_t second; // 09
};

void BSFixedStringCS_operator_assign(void* string, const void* other);  // copies the string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the string and
// both bytes and returns the copy.
StringWithTwoBytes* nsHUDTypes_ObjectiveData_operator_assign(StringWithTwoBytes* value, const StringWithTwoBytes* other)
{
    BSFixedStringCS_operator_assign(&value->string, &other->string);
    value->first = other->first;
    value->second = other->second;
    return value;
}
}   // namespace ns_nsHUDTypes_ObjectiveData_operator_assign

// @f4 0x140a6ded0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_00dd95b4_operator_call {
uint8_t HUDNotificationsModel_lambda_00dd95b4_operator_call(uint8_t* context);

struct CachedValue
{
    uint8_t value;
    bool ready;
    uint8_t unknown002[0x6];
    uint8_t context[1];
};

CachedValue* BSTCachedCalculation_lambda_00dd95b4_operator_call(CachedValue* object)
{
    if (!object->ready)
    {
        uint8_t computed = HUDNotificationsModel_lambda_00dd95b4_operator_call(object->context);
        bool stillNotReady = !object->ready;
        object->value = computed;
        if (stillNotReady)
            object->ready = true;
    }
    return object;
}
}   // namespace ns_BSTCachedCalculation_lambda_00dd95b4_operator_call

// @f4 0x140a6df50  bscore/bstcachedcalculation.h:54
// _lambda_1beeb77a8f08ad88852ac5bdc70d1e9a_: computes the value (its type has no name in C++).
struct Calculation1beeb77a8f08ad88852ac5bdc70d1e9a {
    void* owner;  // the captured object

    // _lambda_1beeb77a8f08ad88852ac5bdc70d1e9a_::operator()  // src: modding community (Buffout 4 PDB)
    bool HUDNotificationsModel_lambda_1beeb77a_operator_call();
};

// BSTCachedCalculation<_lambda_1beeb77a8f08ad88852ac5bdc70d1e9a_>: a value computed on first use.
struct CachedCalculation1beeb77a8f08ad88852ac5bdc70d1e9a {
    bool value;
    bool cached;
    Calculation1beeb77a8f08ad88852ac5bdc70d1e9a calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_lambda_1beeb77a_operator_call();
};

// Computes the value the first time and returns it.
bool& CachedCalculation1beeb77a8f08ad88852ac5bdc70d1e9a::BSTCachedCalculation_lambda_1beeb77a_operator_call()
{
    if (!cached) {
        value = calculation.HUDNotificationsModel_lambda_1beeb77a_operator_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}

// @f4 0x140a6df90  bscore/bstcachedcalculation.h:54
// _lambda_3d999affbd9235e74a929e678753b667_: computes the value (its type has no name in C++).
struct Calculation3d999affbd9235e74a929e678753b667 {
    void* owner;  // the captured object

    // _lambda_3d999affbd9235e74a929e678753b667_::operator()  // src: modding community (Buffout 4 PDB)
    bool HUDNotificationsModel_lambda_3d999aff_operator_call();
};

// BSTCachedCalculation<_lambda_3d999affbd9235e74a929e678753b667_>: a value computed on first use.
struct CachedCalculation3d999affbd9235e74a929e678753b667 {
    bool value;
    bool cached;
    Calculation3d999affbd9235e74a929e678753b667 calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_lambda_3d999aff_operator_call();
};

// Computes the value the first time and returns it.
bool& CachedCalculation3d999affbd9235e74a929e678753b667::BSTCachedCalculation_lambda_3d999aff_operator_call()
{
    if (!cached) {
        value = calculation.HUDNotificationsModel_lambda_3d999aff_operator_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}

// @f4 0x140a6dff0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_7e4df549_operator_call {
unsigned char HUDNotificationsModel_lambda_7e4df549_operator_call(void* object);

struct FlaggedValue {
    uint8_t value;
    uint8_t initialized;
    uint16_t field_2;
    uint32_t field_4;
    uint64_t field_8;
};

FlaggedValue* BSTCachedCalculation_lambda_7e4df549_operator_call(FlaggedValue* object)
{
    if (object->initialized == 0) {
        object->value = HUDNotificationsModel_lambda_7e4df549_operator_call(&object->field_8);
        if (object->initialized == 0) {
            object->initialized = 1;
        }
    }
    return object;
}
}   // namespace ns_BSTCachedCalculation_lambda_7e4df549_operator_call

// @f4 0x140a6e030  bscore/bstcachedcalculation.h:54
// _lambda_8228188a208cfa56238c454f2b1538a0_: computes the value (its type has no name in C++).
struct Calculation8228188a208cfa56238c454f2b1538a0 {
    void* owner;  // the captured object

    // _lambda_8228188a208cfa56238c454f2b1538a0_::operator()  // src: modding community (Buffout 4 PDB)
    bool HUDNotificationsModel_lambda_8228188a_operator_call();
};

// BSTCachedCalculation<_lambda_8228188a208cfa56238c454f2b1538a0_>: a value computed on first use.
struct CachedCalculation8228188a208cfa56238c454f2b1538a0 {
    bool value;
    bool cached;
    Calculation8228188a208cfa56238c454f2b1538a0 calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_lambda_8228188a_operator_call();
};

// Computes the value the first time and returns it.
bool& CachedCalculation8228188a208cfa56238c454f2b1538a0::BSTCachedCalculation_lambda_8228188a_operator_call()
{
    if (!cached) {
        value = calculation.HUDNotificationsModel_lambda_8228188a_operator_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}

// @f4 0x140a6e0b0  bscore/bstcachedcalculation.h:54
// _lambda_a798ac73dd199e8f73b89c7c69881aa7_: computes the value (its type has no name in C++).
struct Calculationa798ac73dd199e8f73b89c7c69881aa7 {
    void* owner;  // the captured object

    // _lambda_a798ac73dd199e8f73b89c7c69881aa7_::operator()  // src: modding community (Buffout 4 PDB)
    bool HUDNotificationsModel_lambda_a798ac73_operator_call();
};

// BSTCachedCalculation<_lambda_a798ac73dd199e8f73b89c7c69881aa7_>: a value computed on first use.
struct CachedCalculationa798ac73dd199e8f73b89c7c69881aa7 {
    bool value;
    bool cached;
    Calculationa798ac73dd199e8f73b89c7c69881aa7 calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_lambda_a798ac73_operator_call();
};

// Computes the value the first time and returns it.
bool& CachedCalculationa798ac73dd199e8f73b89c7c69881aa7::BSTCachedCalculation_lambda_a798ac73_operator_call()
{
    if (!cached) {
        value = calculation.HUDNotificationsModel_lambda_a798ac73_operator_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}

// @f4 0x140a6e0f0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_ac7b54ec_operator_call {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};

void BSFixedString_ctor_2(void*, void*);
void BSFixedString_ctor_3(Object*, void*);
void BSFixedString_dtor(void*);
void BSFixedString_operator_assign_2(Object*, void*);

Object* BSTCachedCalculation_lambda_ac7b54ec_operator_call(Object* apArg1)
{
    __int64 tmp;
    if (apArg1->m8 == 0)
    {
        BSFixedString_ctor_2(&tmp, apArg1->m10);
        if (apArg1->m8 != 0)
        {
            BSFixedString_operator_assign_2(apArg1, &tmp);
            BSFixedString_dtor(&tmp);
            return apArg1;
        }
        BSFixedString_ctor_3(apArg1, &tmp);
        apArg1->m8 = 1;
        BSFixedString_dtor(&tmp);
    }
    return apArg1;
}
}   // namespace ns_BSTCachedCalculation_lambda_ac7b54ec_operator_call

// @f4 0x140a6e1b0  bscore/bstcachedcalculation.h:54
// _lambda_e1192457b1dfb72cbbede24aeed85ccc_: computes the value (its type has no name in C++).
struct Calculatione1192457b1dfb72cbbede24aeed85ccc {
    void* owner;  // the captured object

    // _lambda_e1192457b1dfb72cbbede24aeed85ccc_::operator()  // src: modding community (Buffout 4 PDB)
    bool HUDNotificationsModel_lambda_e1192457_operator_call();
};

// BSTCachedCalculation<_lambda_e1192457b1dfb72cbbede24aeed85ccc_>: a value computed on first use.
struct CachedCalculatione1192457b1dfb72cbbede24aeed85ccc {
    bool value;
    bool cached;
    Calculatione1192457b1dfb72cbbede24aeed85ccc calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_lambda_e1192457_operator_call();
};

// Computes the value the first time and returns it.
bool& CachedCalculatione1192457b1dfb72cbbede24aeed85ccc::BSTCachedCalculation_lambda_e1192457_operator_call()
{
    if (!cached) {
        value = calculation.HUDNotificationsModel_lambda_e1192457_operator_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}

// @f4 0x140a6e1f0  bscore/bstcachedcalculation.h:54
// _lambda_f313a7d94a8e69c7603a027283ca3c4a_: computes the value (its type has no name in C++).
struct Calculationf313a7d94a8e69c7603a027283ca3c4a {
    void* owner;  // the captured object

    // _lambda_f313a7d94a8e69c7603a027283ca3c4a_::operator()  // src: modding community (Buffout 4 PDB)
    bool HUDNotificationsModel_lambda_f313a7d9_operator_call();
};

// BSTCachedCalculation<_lambda_f313a7d94a8e69c7603a027283ca3c4a_>: a value computed on first use.
struct CachedCalculationf313a7d94a8e69c7603a027283ca3c4a {
    bool value;
    bool cached;
    Calculationf313a7d94a8e69c7603a027283ca3c4a calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_lambda_f313a7d9_operator_call();
};

// Computes the value the first time and returns it.
bool& CachedCalculationf313a7d94a8e69c7603a027283ca3c4a::BSTCachedCalculation_lambda_f313a7d9_operator_call()
{
    if (!cached) {
        value = calculation.HUDNotificationsModel_lambda_f313a7d9_operator_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}

// @f4 0x140a6e230  bscore/bstcachedcalculation.h:54
// _lambda_f9bdea5afe0439879a1da2862c6abb1f_: computes the value (its type has no name in C++).
struct Calculationf9bdea5afe0439879a1da2862c6abb1f {
    void* owner;  // the captured object

    // _lambda_f9bdea5afe0439879a1da2862c6abb1f_::operator()  // src: modding community (Buffout 4 PDB)
    bool HUDNotificationsModel_lambda_f9bdea5a_operator_call();
};

// BSTCachedCalculation<_lambda_f9bdea5afe0439879a1da2862c6abb1f_>: a value computed on first use.
struct CachedCalculationf9bdea5afe0439879a1da2862c6abb1f {
    bool value;
    bool cached;
    Calculationf9bdea5afe0439879a1da2862c6abb1f calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_lambda_f9bdea5a_operator_call();
};

// Computes the value the first time and returns it.
bool& CachedCalculationf9bdea5afe0439879a1da2862c6abb1f::BSTCachedCalculation_lambda_f9bdea5a_operator_call()
{
    if (!cached) {
        value = calculation.HUDNotificationsModel_lambda_f9bdea5a_operator_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}

// @f4 0x140a6e280
namespace ns_BSTEventSink_HUDNotificationEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct HUDNotificationEvent;

// src: RTTI (BSTEventSink<HUDNotificationEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HUDNotificationEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDNotificationEvent>::BSTEventSink_HUDNotificationEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HUDNotificationEvent_scalar_deleting_dtor

// @f4 0x140a6e2d0
namespace ns_BSTEventSink_scalar_deleting_dtor_ExperienceMeterDisplayEvent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_ExperienceMeterDisplayEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_ExperienceMeterDisplayEvent(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_ExperienceMeterDisplayEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_ExperienceMeterDisplayEvent

// @f4 0x140a6e320
namespace ns_BSTEventSink_scalar_deleting_dtor_HUDNotificationDisplayEvent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_HUDNotificationDisplayEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_HUDNotificationDisplayEvent(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_HUDNotificationDisplayEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_HUDNotificationDisplayEvent

// @f4 0x140a6e370
namespace ns_BSTEventSink_scalar_deleting_dtor_HUDObjectiveDisplayEvent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_HUDObjectiveDisplayEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_HUDObjectiveDisplayEvent(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_HUDObjectiveDisplayEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_HUDObjectiveDisplayEvent

// @f4 0x140a6e3c0
namespace ns_BSTEventSink_scalar_deleting_dtor_HUDQuestVaultBoySwfName {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const BSTEventSink_BSTValueRequestEvent_HUDQuestVaultBoySwfName_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* BSTEventSink_scalar_deleting_dtor_HUDQuestVaultBoySwfName(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::BSTEventSink_scalar_deleting_dtor_HUDQuestVaultBoySwfName(uint32_t flags)
{
    vftable = BSTEventSink_BSTValueRequestEvent_HUDQuestVaultBoySwfName_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_HUDQuestVaultBoySwfName

// @f4 0x140a6e410
namespace ns_BSTEventSink_scalar_deleting_dtor_HUDTutorialTextEvent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_HUDTutorialTextEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_HUDTutorialTextEvent(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_HUDTutorialTextEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_HUDTutorialTextEvent

// @f4 0x140a6e460
namespace ns_BSTEventSink_scalar_deleting_dtor_ShowingExperienceEvent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_ShowingExperienceEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_ShowingExperienceEvent(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_ShowingExperienceEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_ShowingExperienceEvent

// @f4 0x140a6e4b0
namespace ns_BSTEventSink_CanDisplayNextHUDObjective_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (BSTEventSink<CanDisplayNextHUDObjective>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_CanDisplayNextHUDObjective_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<CanDisplayNextHUDObjective>::BSTEventSink_CanDisplayNextHUDObjective_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_CanDisplayNextHUDObjective_scalar_deleting_dtor

// @f4 0x140a6e500
namespace ns_BSTEventSink_HUDExperienceUpdateEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HUDExperienceUpdateEvent;

// src: RTTI (BSTEventSink<HUDExperienceUpdateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HUDExperienceUpdateEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDExperienceUpdateEvent>::BSTEventSink_HUDExperienceUpdateEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HUDExperienceUpdateEvent_scalar_deleting_dtor

// @f4 0x140a6e550
namespace ns_BSTValueEventSink_CanDisplayNextHUDObjective_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

extern BSTValueEventSourceSingleton<CanDisplayNextHUDObjective>* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective;  // the event's value source

void BSTEventSource_CanDisplayNextHUDObjective_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<CanDisplayNextHUDObjective>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective) {
        BSTEventSource_CanDisplayNextHUDObjective_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<CanDisplayNextHUDObjective>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<CanDisplayNextHUDObjective>* BSTValueEventSink_CanDisplayNextHUDObjective_scalar_deleting_dtor(BSTValueEventSink<CanDisplayNextHUDObjective>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<CanDisplayNextHUDObjective>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_CanDisplayNextHUDObjective_scalar_deleting_dtor

// @f4 0x140a6e5e0
namespace ns_BSTValueEventSource_ExperienceMeterDisplayEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_ExperienceMeterDisplayEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_ExperienceMeterDisplayEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_ExperienceMeterDisplayEvent_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTValueEventSource_ExperienceMeterDisplayEvent_scalar_deleting_dtor

// @f4 0x140a6e640
namespace ns_BSTValueEventSource_HUDNotificationDisplayEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_HUDNotificationDisplayEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_HUDNotificationDisplayEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_HUDNotificationDisplayEvent_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTValueEventSource_HUDNotificationDisplayEvent_scalar_deleting_dtor

// @f4 0x140a6e8b0
namespace ns_BSTValueEventSource_ShowingExperienceEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_ShowingExperienceEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_ShowingExperienceEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_ShowingExperienceEvent_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTValueEventSource_ShowingExperienceEvent_scalar_deleting_dtor

// @f4 0x140a6e910
namespace ns_BSTGlobalEvent_EventSource_HUDNotificationEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_HUDNotificationEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDNotificationEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDNotificationEvent(void* object, uint32_t flags) {
    BSTEventSource_HUDNotificationEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDNotificationEvent_scalar_deleting_dtor

// @f4 0x140a6e980
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_CanDisplayNextHUDObjective {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_scalar_deleting_dtor_CanDisplayNextHUDObjective(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDObjective_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_scalar_deleting_dtor_CanDisplayNextHUDObjective(uint32_t flags)
{
    BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDObjective_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_CanDisplayNextHUDObjective

// @f4 0x140a6e9f0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_HUDNotificationDisplayEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_HUDNotificationDisplayEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDNotificationDisplayEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDNotificationDisplayEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_HUDNotificationDisplayEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_HUDNotificationDisplayEvent

// @f4 0x140a6ea60
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDObjectiveDisplayEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_HUDObjectiveDisplayEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDObjectiveDisplayEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDObjectiveDisplayEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_HUDObjectiveDisplayEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDObjectiveDisplayEvent

// @f4 0x140a6ead0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDTutorialTextEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDTutorialTextEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDTutorialTextEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDTutorialTextEvent

// @f4 0x140a6eb40
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingExperienceEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventShowingExperienceEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventShowingExperienceEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingExperienceEvent

// @f4 0x140a6ebb0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_CanDisplayNextHUDObjective {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_CanDisplayNextHUDObjective_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfCanDisplayNextHUDObjective; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfCanDisplayNextHUDObjective(void* object, uint32_t flags) {
    BSTEventSource_CanDisplayNextHUDObjective_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_CanDisplayNextHUDObjective

// @f4 0x140a6ec20
namespace ns_BSTGlobalEvent_EventSource_HUDExperienceUpdateEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_HUDExperienceUpdateEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDExperienceUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDExperienceUpdateEvent(void* object, uint32_t flags) {
    BSTEventSource_HUDExperienceUpdateEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDExperienceUpdateEvent_scalar_deleting_dtor

// @f4 0x140a6ec90
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDNotificationDisplayEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDNotificationDisplayEvent(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_HUDNotificationDisplayEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDNotificationDisplayEvent(uint32_t flags)
{
    BSTEventSource_HUDNotificationDisplayEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDNotificationDisplayEvent

// @f4 0x140a6ed00
namespace ns_BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_scalar_deleting_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_scalar_deleting_dtor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_HUDObjectiveDisplayEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_scalar_deleting_dtor(uint32_t flags)
{
    BSTEventSource_HUDObjectiveDisplayEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_scalar_deleting_dtor

// @f4 0x140a6ed70
namespace ns_BSTGlobalEvent_EventSource_HUDTutorialTextEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_HUDTutorialTextEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDTutorialTextEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDTutorialTextEvent(void* object, uint32_t flags) {
    BSTEventSource_HUDTutorialTextEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDTutorialTextEvent_scalar_deleting_dtor

// @f4 0x140a6ede0
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_ShowingExperienceEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfShowingExperienceEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfShowingExperienceEvent(void* object, uint32_t flags) {
    BSTEventSource_ShowingExperienceEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x140a6ee50
namespace ns_HUDNotificationDisplayData_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedStringCS_dtor(void* ptr);
void BSFixedStringCS_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* HUDNotificationDisplayData_scalar_deleting_dtor(uint8_t* self, uint32_t flags) {
    BSFixedStringCS_dtor(self + 8);
    BSFixedStringCS_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_HUDNotificationDisplayData_scalar_deleting_dtor

// @f4 0x140a6eec0
namespace ns_HUDNotificationsModel_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDNotificationsModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDNotificationsModel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDNotificationsModel_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_HUDNotificationsModel_scalar_deleting_dtor

// @f4 0x140a6ef20
namespace ns_nsHUDTypes_NotificationInfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void nsHUDTypes_NotificationInfo_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* nsHUDTypes_NotificationInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    nsHUDTypes_NotificationInfo_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_nsHUDTypes_NotificationInfo_scalar_deleting_dtor

// @f4 0x140a6ef80
namespace ns_nsHUDTypes_ObjectiveData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* nsHUDTypes_ObjectiveData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedStringCS_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_nsHUDTypes_ObjectiveData_scalar_deleting_dtor

// @f4 0x140a6efe0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_HUDNotificationEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_HUDNotificationEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDNotificationEvent_BSTArrayHeapAllocator_Add

// @f4 0x140a6f040  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTValueRequestEvent_CanDisplayNextHUDObjective {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTValueRequestEvent_CanDisplayNextHUDObjective(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_CanDisplayNextHUDObjective

// @f4 0x140a6f0a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTValueRequestEvent_HUDNotificationDisplayEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTValueRequestEvent_HUDNotificationDisplayEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_HUDNotificationDisplayEvent

// @f4 0x140a6f100  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_HUDObjectiveDisplayEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_HUDObjectiveDisplayEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_HUDObjectiveDisplayEvent

// @f4 0x140a6f160  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_HUDTutorialTextEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_HUDTutorialTextEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_HUDTutorialTextEvent

// @f4 0x140a6f1c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_ShowingExperienceEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_ShowingExperienceEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ShowingExperienceEvent

// @f4 0x140a6f220  bscore/BSTArray.inl:584
struct ArrayEntry;

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ArrayEntry** Slot(uint32_t index) const
    {
        return static_cast<ArrayEntry**>(allocator.data) + index;
    }
};

template <class Item>
inline void CopyConstructEntry(Item* destination, const Item& source)
{
    new (destination) Item(source);
}

uint32_t BSTArray_Add_BSTEventSink_CanDisplayNextHUDObjective(EntryArray* array, ArrayEntry* const& value)
{
    const uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->allocator);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(value));
    if (index != UINT32_MAX)
        CopyConstructEntry(array->Slot(index), value);
    return index;
}

// @f4 0x140a6f280  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_HUDExperienceUpdateEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_HUDExperienceUpdateEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDExperienceUpdateEvent_BSTArrayHeapAllocator_Add

// @f4 0x140a6f2e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_HUDNotificationDisplayEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_HUDNotificationDisplayEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_HUDNotificationDisplayEvent

// @f4 0x140a6f340  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_HUDObjectiveDisplayEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_HUDObjectiveDisplayEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDObjectiveDisplayEvent_BSTArrayHeapAllocator_Add

// @f4 0x140a6f3a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_HUDTutorialTextEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_HUDTutorialTextEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDTutorialTextEvent_BSTArrayHeapAllocator_Add

// @f4 0x140a6f400  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ShowingExperienceEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ShowingExperienceEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ShowingExperienceEvent_BSTArrayHeapAllocator_Add

// @f4 0x140a6f460  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HUDNotificationEvent {
struct BSTEventSinkHUDNotificationEvent;  // BSTEventSink<HUDNotificationEvent>

// BSTArray<BSTEventSink<HUDNotificationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDNotificationEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDNotificationEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_HUDNotificationEvent

// @f4 0x140a6f4a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_CanDisplayNextHUDObjective {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjective;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjective*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_CanDisplayNextHUDObjective

// @f4 0x140a6f4e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDNotificationDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDNotificationDisplayEvent

// @f4 0x140a6f520  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDObjectiveDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDObjectiveDisplayEvent

// @f4 0x140a6f560  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDTutorialTextEvent {
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEvent;  // BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDTutorialTextEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDTutorialTextEvent

// @f4 0x140a6f5a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingExperienceEvent {
struct BSTEventSinkBSTValueRequestEventShowingExperienceEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventShowingExperienceEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingExperienceEvent

// @f4 0x140a6f5e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_CanDisplayNextHUDObjective {
struct BSTEventSinkCanDisplayNextHUDObjective;  // BSTEventSink<CanDisplayNextHUDObjective>

// BSTArray<BSTEventSink<CanDisplayNextHUDObjective>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCanDisplayNextHUDObjectivePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCanDisplayNextHUDObjective*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_CanDisplayNextHUDObjective

// @f4 0x140a6f620  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HUDExperienceUpdateEvent {
struct BSTEventSinkHUDExperienceUpdateEvent;  // BSTEventSink<HUDExperienceUpdateEvent>

// BSTArray<BSTEventSink<HUDExperienceUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDExperienceUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDExperienceUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDExperienceUpdateEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_HUDExperienceUpdateEvent

// @f4 0x140a6f660  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDNotificationDisplayEvent {
struct BSTEventSinkHUDNotificationDisplayEvent;  // BSTEventSink<HUDNotificationDisplayEvent>

// BSTArray<BSTEventSink<HUDNotificationDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDNotificationDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDNotificationDisplayEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDNotificationDisplayEvent

// @f4 0x140a6f6a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDObjectiveDisplayEvent {
struct BSTEventSinkHUDObjectiveDisplayEvent;  // BSTEventSink<HUDObjectiveDisplayEvent>

// BSTArray<BSTEventSink<HUDObjectiveDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDObjectiveDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDObjectiveDisplayEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDObjectiveDisplayEvent

// @f4 0x140a6f6e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDTutorialTextEvent {
struct BSTEventSinkHUDTutorialTextEvent;  // BSTEventSink<HUDTutorialTextEvent>

// BSTArray<BSTEventSink<HUDTutorialTextEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDTutorialTextEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDTutorialTextEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDTutorialTextEvent

// @f4 0x140a6f720  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_ShowingExperienceEvent {
struct BSTEventSinkShowingExperienceEvent;  // BSTEventSink<ShowingExperienceEvent>

// BSTArray<BSTEventSink<ShowingExperienceEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowingExperienceEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowingExperienceEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_ShowingExperienceEvent

// @f4 0x140a6f760  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_nsHUDTypes {
// A BSTArray of 0x70-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray70 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x70-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_nsHUDTypes(HeapArray70* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x70);
}
}   // namespace ns_BSTArray_AddUninitialized_nsHUDTypes

// @f4 0x140a6f7a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_AddUninitialized {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_AddUninitialized(HeapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace ns_BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140a6f8c0  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_HUDNotificationDisplayEvent_BroadcastEvent {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Opt_a6f8c0 {
    uint64_t s1;
    uint64_t s2;
    uint8_t has;
    uint8_t unk11[7];
};

struct Mgr_a6f8c0 {
    uint8_t unk00[0x10];
    uint8_t sub10[8];
};

struct Obj_a6f8c0 {
    uint8_t unk00[8];
    uint64_t s1;
    uint64_t s2;
    uint8_t has;
    uint8_t unk19[7];
    BSSpinLock lock;
};

extern Mgr_a6f8c0* BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDNotificationDisplayEvent;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

extern "C" void __fastcall BSFixedStringCS_ctor_2(uint64_t* dst, uint64_t* src);
extern "C" void __fastcall BSFixedStringCS_dtor(uint64_t* s);
extern "C" Mgr_a6f8c0* __fastcall BSTGlobalEvent_EventSource_HUDNotificationDisplayEvent_ctor(void* p1, void* p2);
extern "C" void __fastcall BSTEventSource_HUDNotificationDisplayEvent_Notify(void* sub, Opt_a6f8c0* opt);

void __fastcall LocalTarget(Obj_a6f8c0* self) {
    LockGuard guard(&self->lock);
    if (self->has) {
        Opt_a6f8c0 opt;
        opt.has = 0;
        BSFixedStringCS_ctor_2(&opt.s1, &self->s1);
        BSFixedStringCS_ctor_2(&opt.s2, &self->s2);
        opt.has = 1;
        Mgr_a6f8c0* mgr = BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent;
        if (!mgr) {
            mgr = BSTGlobalEvent_EventSource_HUDNotificationDisplayEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDNotificationDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent = mgr;
        }
        BSTEventSource_HUDNotificationDisplayEvent_Notify(mgr->sub10, &opt);
        if (opt.has) {
            BSFixedStringCS_dtor(&opt.s2);
            BSFixedStringCS_dtor(&opt.s1);
        }
    } else {
        Opt_a6f8c0 opt2;
        opt2.has = 0;
        Mgr_a6f8c0* mgr = BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent;
        if (!mgr) {
            mgr = BSTGlobalEvent_EventSource_HUDNotificationDisplayEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDNotificationDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent = mgr;
        }
        BSTEventSource_HUDNotificationDisplayEvent_Notify(mgr->sub10, &opt2);
        if (opt2.has) {
            BSFixedStringCS_dtor(&opt2.s2);
            BSFixedStringCS_dtor(&opt2.s1);
        }
    }
}
}   // namespace ns_BSTValueEventSource_HUDNotificationDisplayEvent_BroadcastEvent

// @f4 0x140a6f9f0  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_HUDObjectiveDisplayEvent_BroadcastEvent {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Opt_a6f9f0 {
    uint64_t str;
    uint8_t b0;
    uint8_t b1;
    uint8_t unk0a[6];
    uint8_t has;
    uint8_t unk11[7];
};

struct Mgr_a6f9f0 {
    uint8_t unk00[0x10];
    uint8_t sub10[8];
};

struct Obj_a6f9f0 {
    uint8_t unk00[8];
    uint64_t str;
    uint8_t b0;
    uint8_t b1;
    uint8_t unk12[6];
    uint8_t has;
    uint8_t unk19[7];
    BSSpinLock lock;
};

extern Mgr_a6f9f0* BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDObjectiveDisplayEvent;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

extern "C" void __fastcall BSFixedStringCS_ctor_2(uint64_t* dst, uint64_t* src);
extern "C" void __fastcall BSFixedStringCS_dtor(uint64_t* s);
extern "C" Mgr_a6f9f0* __fastcall BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_ctor(void* p1, void* p2);
extern "C" void __fastcall BSTEventSource_HUDObjectiveDisplayEvent_Notify(void* sub, Opt_a6f9f0* opt);

void __fastcall LocalTarget(Obj_a6f9f0* self) {
    LockGuard guard(&self->lock);
    if (self->has) {
        Opt_a6f9f0 opt;
        opt.has = 0;
        BSFixedStringCS_ctor_2(&opt.str, &self->str);
        opt.has = 1;
        opt.b0 = self->b0;
        opt.b1 = self->b1;
        Mgr_a6f9f0* mgr = BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent;
        if (!mgr) {
            mgr = BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDObjectiveDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent = mgr;
        }
        BSTEventSource_HUDObjectiveDisplayEvent_Notify(mgr->sub10, &opt);
        if (opt.has) {
            BSFixedStringCS_dtor(&opt.str);
        }
    } else {
        Opt_a6f9f0 opt2;
        opt2.has = 0;
        Mgr_a6f9f0* mgr = BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent;
        if (!mgr) {
            mgr = BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDObjectiveDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent = mgr;
        }
        BSTEventSource_HUDObjectiveDisplayEvent_Notify(mgr->sub10, &opt2);
        if (opt2.has) {
            BSFixedStringCS_dtor(&opt2.str);
        }
    }
}
}   // namespace ns_BSTValueEventSource_HUDObjectiveDisplayEvent_BroadcastEvent

// @f4 0x140a6fb00  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_HUDQuestVaultBoySwfName_BroadcastEvent {
// Two-word key taken from the owner and handed to a work entry.
struct Key {
    uint32_t unk00;
    uint32_t unk04;
};

// Work entry: a payload pointer and a flag telling whether it was filled in.
struct Entry {
    Entry() : valid(false) {}

    void* payload;
    bool valid;
};

// Inner object of the manager that queues entries.
struct Sink {
    uint32_t Type;
};

// Queues work entries; the sink sits at +0x10.
struct Manager {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    Sink sink;
};

// The object this function runs on.
struct Owner {
    uint32_t unk00;
    uint32_t unk04;
    Key key;
    bool enabled;
    uint8_t unk11;
    uint16_t unk12;
    uint32_t unk14;
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t mode);
void BSFixedString_ctor_2(Entry* entry, Key* key);
Manager* BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_ctor(void* type, void* context);
void BSTEventSource_HUDQuestVaultBoySwfName_Notify(Sink* sink, Entry* entry);
void BSFixedString_dtor(Entry* entry);

extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDQuestVaultBoySwfName;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;

// Queues one work entry built from the owner's key, then releases the lock.
void BSTValueEventSource_HUDQuestVaultBoySwfName_BroadcastEvent(Owner* self)
{
    BSSpinLock* held = &self->lock;
    BSSpinLock_Lock(held, 0);

    if (self->enabled) {
        Entry entry;
        BSFixedString_ctor_2(&entry, &self->key);
        entry.valid = true;
        Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;
        if (manager == 0) {
            manager = BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDQuestVaultBoySwfName, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName = manager;
        }
        BSTEventSource_HUDQuestVaultBoySwfName_Notify(&manager->sink, &entry);
        if (entry.valid)
            BSFixedString_dtor(&entry);
    } else {
        Entry entry;
        Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;
        if (manager == 0) {
            manager = BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDQuestVaultBoySwfName, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName = manager;
        }
        BSTEventSource_HUDQuestVaultBoySwfName_Notify(&manager->sink, &entry);
        if (entry.valid)
            BSFixedString_dtor(&entry);
    }

    if (held != 0) {
        uint32_t previous = held->lockCount;
        uint32_t remaining = previous - 1;
        if (remaining == 0) {
            held->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&held->lockCount, remaining, previous);
        } else {
            _InterlockedDecrement((long*)&held->lockCount);
        }
    }
}
}   // namespace ns_BSTValueEventSource_HUDQuestVaultBoySwfName_BroadcastEvent

// @f4 0x140a6fc00  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_HUDTutorialTextEvent_BroadcastEvent {
// The unit already defines Blocker, Entry and Key for an earlier match in this file, so they stay
// incomplete here; this function only forwards pointers to them and converts at the call boundary.
struct Blocker;
struct Entry;
struct Key;

// Key read out of the publisher: two words.
struct RequestKey
{
    uint32_t unk00;
    uint32_t unk04;
};

// Work request built on the stack and handed to the manager.
struct Request
{
    Request() : valid(false) {}

    void* unk00;   // 00
    bool valid;    // 08
};

// Inner object of the manager that receives the requests.
struct TaskSink
{
    uint32_t unk00;
};

struct TaskManager
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t RefCount;
    uint32_t unk0c;
    TaskSink sink;    // 10
};

// Word plus reference count kept at 0x18 of the publisher.
struct BSSpinLock
{
    uint32_t OwningThread;       // 00
    volatile long count;  // 04
};

// The object the entry point works on.
struct Publisher
{
    uint32_t m_status;
    uint32_t m_id;
    RequestKey key;    // 08
    bool enabled;      // 10
    uint8_t unk11;
    uint16_t unk12;
    uint32_t unk14;
    BSSpinLock blocker;  // 18
};

void BSSpinLock_Lock(Blocker* blocker, int mode);
void BSFixedString_ctor_2(Entry* entry, Key* key);
void BSFixedString_dtor(Entry* entry);
TaskManager* BSTGlobalEvent_EventSource_HUDTutorialTextEvent_ctor(void* type, void* context);
void BSTEventSource_HUDTutorialTextEvent_Notify(void* target, Request* request);

extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDTutorialTextEvent;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern TaskManager* BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent;

// Publishes a work request to the second manager, then drops the publisher's block reference.
void BSTValueEventSource_HUDTutorialTextEvent_BroadcastEvent(Publisher* self)
{
    BSSpinLock* blocker = &self->blocker;
    BSSpinLock_Lock((Blocker*)blocker, 0);

    if (self->enabled) {
        Request request;
        BSFixedString_ctor_2((Entry*)&request, (Key*)&self->key);
        request.valid = true;
        TaskManager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent;
        if (manager == 0) {
            manager = BSTGlobalEvent_EventSource_HUDTutorialTextEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDTutorialTextEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent = manager;
        }
        BSTEventSource_HUDTutorialTextEvent_Notify(&manager->sink, &request);
        if (request.valid)
            BSFixedString_dtor((Entry*)&request);
    } else {
        Request request;
        TaskManager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent;
        if (manager == 0) {
            manager = BSTGlobalEvent_EventSource_HUDTutorialTextEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDTutorialTextEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent = manager;
        }
        BSTEventSource_HUDTutorialTextEvent_Notify(&manager->sink, &request);
        if (request.valid)
            BSFixedString_dtor((Entry*)&request);
    }

    if (blocker != 0) {
        long expected = blocker->count;
        long next = expected - 1;
        if (next == 0) {
            blocker->OwningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&blocker->count, next, expected);
        } else {
            _InterlockedDecrement(&blocker->count);
        }
    }
}
}   // namespace ns_BSTValueEventSource_HUDTutorialTextEvent_BroadcastEvent

// @f4 0x140a6fd00  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_ShowingExperienceEvent_BroadcastEvent {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingExperienceEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_ShowingExperienceEvent_ctor(void* table, char* name);
void BSTEventSource_ShowingExperienceEvent_Notify(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_ShowingExperienceEvent_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent)
            BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent = BSTGlobalEvent_EventSource_ShowingExperienceEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingExperienceEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_ShowingExperienceEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent)
            BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent = BSTGlobalEvent_EventSource_ShowingExperienceEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingExperienceEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_ShowingExperienceEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent->registry, &request);
    }
    Release(lock);
}
}   // namespace ns_BSTValueEventSource_ShowingExperienceEvent_BroadcastEvent

// @f4 0x140a6fdd0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_HUDNotificationEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkHUDNotificationEvent;  // BSTEventSink<HUDNotificationEvent>

// BSTArray<BSTEventSink<HUDNotificationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDNotificationEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_HUDNotificationEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140a6fe00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_CanDisplayNextHUDObjective {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjective;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_CanDisplayNextHUDObjective

// @f4 0x140a6fe30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_HUDNotificationDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_HUDNotificationDisplayEvent

// @f4 0x140a6fe60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_HUDObjectiveDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_HUDObjectiveDisplayEvent

// @f4 0x140a6fe90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_HUDTutorialTextEvent {
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEvent;  // BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_HUDTutorialTextEvent

// @f4 0x140a6fec0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ShowingExperienceEvent {
struct BSTEventSinkBSTValueRequestEventShowingExperienceEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ShowingExperienceEvent

// @f4 0x140a6fef0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_CanDisplayNextHUDObjective {
struct BSTEventSinkCanDisplayNextHUDObjective;  // BSTEventSink<CanDisplayNextHUDObjective>

// BSTArray<BSTEventSink<CanDisplayNextHUDObjective>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCanDisplayNextHUDObjectivePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_CanDisplayNextHUDObjective

// @f4 0x140a6ff20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_HUDExperienceUpdateEvent {
struct BSTEventSinkHUDExperienceUpdateEvent;  // BSTEventSink<HUDExperienceUpdateEvent>

// BSTArray<BSTEventSink<HUDExperienceUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDExperienceUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDExperienceUpdateEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_HUDExperienceUpdateEvent

// @f4 0x140a6ff50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_HUDNotificationDisplayEvent {
struct BSTEventSinkHUDNotificationDisplayEvent;  // BSTEventSink<HUDNotificationDisplayEvent>

// BSTArray<BSTEventSink<HUDNotificationDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDNotificationDisplayEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_HUDNotificationDisplayEvent

// @f4 0x140a6ff80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_HUDObjectiveDisplayEvent {
struct BSTEventSinkHUDObjectiveDisplayEvent;  // BSTEventSink<HUDObjectiveDisplayEvent>

// BSTArray<BSTEventSink<HUDObjectiveDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDObjectiveDisplayEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_HUDObjectiveDisplayEvent

// @f4 0x140a6ffb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_HUDTutorialTextEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkHUDTutorialTextEvent;  // BSTEventSink<HUDTutorialTextEvent>

// BSTArray<BSTEventSink<HUDTutorialTextEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDTutorialTextEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_HUDTutorialTextEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140a6ffe0  bscore/BSTArray.inl:1188
// A BSTArray with the heap allocator: the allocator's block followed by the element count.
struct BSTHeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: reasoned name (BSTArray::clear: empties the array, optionally releasing its block)
void BSTHeapArray_Clear(BSTHeapArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}

// @f4 0x140a70010  bscore/BSTArray.inl:1188
namespace ns_BSTArray_nsHUDTypes_NotificationInfo_BSTArrayHeapAllocator_Clear {
extern "C" void nsHUDTypes_NotificationInfo_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
    uint64_t v12;
    uint64_t v13;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_nsHUDTypes_NotificationInfo_BSTArrayHeapAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                nsHUDTypes_NotificationInfo_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_nsHUDTypes_NotificationInfo_BSTArrayHeapAllocator_Clear

// @f4 0x140a70080  bscore/BSTArray.inl:1188
namespace ns_BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_Clear {
extern "C" void BSFixedStringCS_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedStringCS_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_Clear

// @f4 0x140a700f0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_ExperienceModelData_BSTObjectArenaHeapAlloc_32_Clear {
struct QueueElem {
    uint64_t payload[5];
};

struct QueuePage {
    QueueElem items[32];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 32) {
            q->ReleaseHeadPage(abFreeMemory);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(abFreeMemory);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (abFreeMemory) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_ExperienceModelData_BSTObjectArenaHeapAlloc_32_Clear

// @f4 0x140a70220  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ExperienceModelData_BSTObjectArenaHeapAlloc_32_ClearFront {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Item {
    char data[40];
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* q, bool abFreeMemory)
{
    unsigned char take = abFreeMemory;
    q->curItem += 1;
    Page* cur = q->head;
    Item* pageEnd = cur->items + 32;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace ns_BSTObjectArena_ExperienceModelData_BSTObjectArenaHeapAlloc_32_ClearFront

// @f4 0x140a702b0  bscore/BSTOptional.h:187
namespace ns_BSTOptional_HUDNotificationDisplayData_ClearValue {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTOptional_HUDNotificationDisplayData_ClearValue(char* self)
{
    uint8_t value1 = *((self + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((self + 0x8));
        BSFixedStringCS_dtor(self);
        *((self + 0x10)) = 0;
    }
}
}   // namespace ns_BSTOptional_HUDNotificationDisplayData_ClearValue

// @f4 0x140a702e0  bscore/BSTOptional.h:187
namespace ns_BSTOptional_nsHUDTypes_ObjectiveData_ClearValue {
extern "C" void BSFixedStringCS_dtor(void* param);

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint8_t flag_10;
};

void BSTOptional_nsHUDTypes_ObjectiveData_ClearValue(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor(self);
        self->flag_10 = 0;
    }
}
}   // namespace ns_BSTOptional_nsHUDTypes_ObjectiveData_ClearValue

// @f4 0x140a70300  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_ExperienceMeterDisplayEvent_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0xc-byte held value, its flag at
// +0x14 and the lock at +0x18.
struct ValueSourceFieldsF14L18 {
    void* vtable;            // 00
    char value[0xc];        // 08
    bool present;            // 14
    char pad15[0x3];     // 15
    BSSpinLock lock;         // 18
};

void BSTValueEventSource_ExperienceMeterDisplayEvent_BroadcastEvent(ValueSourceFieldsF14L18* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ExperienceMeterDisplayEvent_ClearValue(ValueSourceFieldsF14L18* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_ExperienceMeterDisplayEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_ExperienceMeterDisplayEvent_ClearValue

// @f4 0x140a703f0  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_HUDObjectiveDisplayEvent_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void BSFixedStringCS_dtor(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x10 bytes): destroying it releases what it holds.
struct KeptSourceValue_10 {
    ~KeptSourceValue_10() { BSFixedStringCS_dtor(this); }

    char unk[0x10];
};

// src: reasoned name. A value that may be absent; resetting it destroys the value when present.
template <class T>
struct OptionalKeptValue {
    void Reset()
    {
        if (present) {
            reinterpret_cast<T*>(storage)->~T();
            present = false;
        }
    }

    char storage[sizeof(T)];
    bool present;
};

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x18) under its spin lock at +0x20.
struct LockedValueSource_20_18 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_10> value;  // 8
    char unk019[0x7];
    BSSpinLock lock;  // 20
};

void BSTValueEventSource_HUDObjectiveDisplayEvent_BroadcastEvent(LockedValueSource_20_18* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value when present, then tells the sinks.
void BSTValueEventSource_HUDObjectiveDisplayEvent_ClearValue(LockedValueSource_20_18* source)
{
    BSAutoSpinLock locker(&source->lock);
    source->value.Reset();
    BSTValueEventSource_HUDObjectiveDisplayEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_HUDObjectiveDisplayEvent_ClearValue

// @f4 0x140a70470  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_HUDQuestVaultBoySwfName_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void BSFixedString_dtor(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x8 bytes): destroying it releases what it holds.
struct KeptSourceValue_8 {
    ~KeptSourceValue_8() { BSFixedString_dtor(this); }

    char unk[0x8];
};

// src: reasoned name. A value that may be absent; resetting it destroys the value when present.
template <class T>
struct OptionalKeptValue {
    void Reset()
    {
        if (present) {
            reinterpret_cast<T*>(storage)->~T();
            present = false;
        }
    }

    char storage[sizeof(T)];
    bool present;
};

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x10) under its spin lock at +0x18.
struct LockedValueSource_18_10 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_8> value;  // 8
    char unk011[0x7];
    BSSpinLock lock;  // 18
};

void BSTValueEventSource_HUDQuestVaultBoySwfName_BroadcastEvent(LockedValueSource_18_10* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value when present, then tells the sinks.
void BSTValueEventSource_HUDQuestVaultBoySwfName_ClearValue(LockedValueSource_18_10* source)
{
    BSAutoSpinLock locker(&source->lock);
    source->value.Reset();
    BSTValueEventSource_HUDQuestVaultBoySwfName_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_HUDQuestVaultBoySwfName_ClearValue

// @f4 0x140a704f0  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_HUDTutorialTextEvent_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void BSFixedString_dtor(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x8 bytes): destroying it releases what it holds.
struct KeptSourceValue_8 {
    ~KeptSourceValue_8() { BSFixedString_dtor(this); }

    char unk[0x8];
};

// src: reasoned name. A value that may be absent; resetting it destroys the value when present.
template <class T>
struct OptionalKeptValue {
    void Reset()
    {
        if (present) {
            reinterpret_cast<T*>(storage)->~T();
            present = false;
        }
    }

    char storage[sizeof(T)];
    bool present;
};

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x10) under its spin lock at +0x18.
struct LockedValueSource_18_10 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_8> value;  // 8
    char unk011[0x7];
    BSSpinLock lock;  // 18
};

void BSTValueEventSource_HUDTutorialTextEvent_BroadcastEvent(LockedValueSource_18_10* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value when present, then tells the sinks.
void BSTValueEventSource_HUDTutorialTextEvent_ClearValue(LockedValueSource_18_10* source)
{
    BSAutoSpinLock locker(&source->lock);
    source->value.Reset();
    BSTValueEventSource_HUDTutorialTextEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_HUDTutorialTextEvent_ClearValue

// @f4 0x140a70570  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_ShowingExperienceEvent_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void BSTValueEventSource_ShowingExperienceEvent_BroadcastEvent(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ShowingExperienceEvent_ClearValue(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_ShowingExperienceEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_ShowingExperienceEvent_ClearValue

// @f4 0x140a705d0  bscore/BSTValueEvent.h:400
namespace ns_BSTValueEventSource_ExperienceMeterDisplayEvent_ClearValueIfHasValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a pending flag at +0x14 kept under its spin lock at +0x18.
struct LockedPendingOwner_18_14 {
    char unk000[0x14];
    bool pending;  // 14
    char unk015[0x3];
    BSSpinLock lock;  // 18
};

void BSTValueEventSource_ExperienceMeterDisplayEvent_BroadcastEvent(LockedPendingOwner_18_14* owner) throw();  // handles the pending work

// src: reasoned name (one instance of a template). Under the object's lock, clears the pending flag and handles the
// work when it was set.
void BSTValueEventSource_ExperienceMeterDisplayEvent_ClearValueIfHasValue(LockedPendingOwner_18_14* owner)
{
    BSAutoSpinLock locker(&owner->lock);
    if (owner->pending) {
        owner->pending = false;
        BSTValueEventSource_ExperienceMeterDisplayEvent_BroadcastEvent(owner);
    }
}
}   // namespace ns_BSTValueEventSource_ExperienceMeterDisplayEvent_ClearValueIfHasValue

// @f4 0x140a706b0  bscore/BSTValueEvent.h:400
namespace ns_BSTValueEventSource_HUDObjectiveDisplayEvent_ClearValueIfHasValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void BSFixedStringCS_dtor(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x10 bytes): destroying it releases what it holds.
struct KeptSourceValue_10 {
    ~KeptSourceValue_10() { BSFixedStringCS_dtor(this); }

    char unk[0x10];
};

// src: reasoned name. A value that may be absent; resetting it destroys the value when present.
template <class T>
struct OptionalKeptValue {
    void Reset()
    {
        if (present) {
            reinterpret_cast<T*>(storage)->~T();
            present = false;
        }
    }

    char storage[sizeof(T)];
    bool present;
};

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x18) under its spin lock at +0x20.
struct LockedValueSource_20_18 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_10> value;  // 8
    char unk019[0x7];
    BSSpinLock lock;  // 20
};

void BSTValueEventSource_HUDObjectiveDisplayEvent_BroadcastEvent(LockedValueSource_20_18* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value and, when there was one, tells the sinks.
void BSTValueEventSource_HUDObjectiveDisplayEvent_ClearValueIfHasValue(LockedValueSource_20_18* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->value.present) {
        source->value.Reset();
        BSTValueEventSource_HUDObjectiveDisplayEvent_BroadcastEvent(source);
    }
}
}   // namespace ns_BSTValueEventSource_HUDObjectiveDisplayEvent_ClearValueIfHasValue

// @f4 0x140a70720  bscore/BSTValueEvent.h:400
namespace ns_BSTValueEventSource_HUDQuestVaultBoySwfName_ClearValueIfHasValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void BSFixedString_dtor(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x8 bytes): destroying it releases what it holds.
struct KeptSourceValue_8 {
    ~KeptSourceValue_8() { BSFixedString_dtor(this); }

    char unk[0x8];
};

// src: reasoned name. A value that may be absent; resetting it destroys the value when present.
template <class T>
struct OptionalKeptValue {
    void Reset()
    {
        if (present) {
            reinterpret_cast<T*>(storage)->~T();
            present = false;
        }
    }

    char storage[sizeof(T)];
    bool present;
};

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x10) under its spin lock at +0x18.
struct LockedValueSource_18_10 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_8> value;  // 8
    char unk011[0x7];
    BSSpinLock lock;  // 18
};

void BSTValueEventSource_HUDQuestVaultBoySwfName_BroadcastEvent(LockedValueSource_18_10* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value and, when there was one, tells the sinks.
void BSTValueEventSource_HUDQuestVaultBoySwfName_ClearValueIfHasValue(LockedValueSource_18_10* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->value.present) {
        source->value.Reset();
        BSTValueEventSource_HUDQuestVaultBoySwfName_BroadcastEvent(source);
    }
}
}   // namespace ns_BSTValueEventSource_HUDQuestVaultBoySwfName_ClearValueIfHasValue

// @f4 0x140a707a0  bscore/BSTOptional.h:348
namespace ns_BSTOptional_HUDNotificationDisplayData_Create {
// BSFixedString copy constructor.
void BSFixedStringCS_ctor_2(FixedString* string, const FixedString* source);

// A pair of names and a "set" flag.
struct NamePair {
    FixedString first;   // 00
    FixedString second;  // 08
    bool set;                     // 10
};

// Copy-construct the names of `source` into `pair` (when there is storage) and mark it set.
void BSTOptional_HUDNotificationDisplayData_Create(NamePair* pair, const NamePair* arValue)
{
    if (pair != NULL)
    {
        BSFixedStringCS_ctor_2(&pair->first, &arValue->first);
        BSFixedStringCS_ctor_2(&pair->second, &arValue->second);
    }
    pair->set = true;
}
}   // namespace ns_BSTOptional_HUDNotificationDisplayData_Create

// @f4 0x140a707f0  bscore/BSTOptional.h:358
namespace ns_BSTOptional_BSFixedString_Create_HUDNotificationsModel {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalPlacedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedString_ctor_3(OptionalPlacedF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void BSTOptional_BSFixedString_Create_HUDNotificationsModel(OptionalPlacedF8* optional)
{
    if (optional) {
        BSFixedString_ctor_3(optional);
    }
    optional->present = true;
}
}   // namespace ns_BSTOptional_BSFixedString_Create_HUDNotificationsModel

// @f4 0x140a70820  bscore/BSTOptional.h:348
namespace ns_BSTOptional_nsHUDTypes_ObjectiveData_Create {
struct Optional;
void BSFixedStringCS_ctor_2(Optional* target, const Optional* source); // copies the value's first member

// An optional value: two flag bytes after the value's first member, engaged flag at 0x10.
struct Optional
{
    // The value.
    struct Value
    {
        void CopyFrom(const Value& other)
        {
            BSFixedStringCS_ctor_2((Optional*)this, (const Optional*)&other);
            a = other.a;
            b = other.b;
        }

        uint8_t unk00[8];
        uint8_t a; // 0x08
        uint8_t b; // 0x09
    } value;
    uint8_t unk0A[6];
    bool    engaged; // 0x10
};

// Constructs the value in place (null-safe) and marks it engaged.
void BSTOptional_nsHUDTypes_ObjectiveData_Create(Optional* target, const Optional* arValue)
{
    if (target)
    {
        target->value.CopyFrom(arValue->value);
    }
    target->engaged = true;
}
}   // namespace ns_BSTOptional_nsHUDTypes_ObjectiveData_Create

// @f4 0x140a70a00  bscore/BSTArray.inl:1452
namespace ns_BSTArray_nsHUDTypes_NotificationInfo_BSTArrayHeapAllocator_DestructItems {
void nsHUDTypes_NotificationInfo_dtor(void* element);  // the element's destructor

// src: reasoned name. One 0x70-byte element.
struct Element70 {
    char unk[0x70];
};

// src: reasoned name. An array of elements.
struct Element70Array {
    Element70* data;  // 00
};

// src: reasoned name (one instance of an array template). Destroys count elements from the index.
void BSTArray_nsHUDTypes_NotificationInfo_BSTArrayHeapAllocator_DestructItems(Element70Array* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    Element70* element = array->data + aiStartIndex;
    if (aiCount) {
        uint64_t left = aiCount;
        do {
            nsHUDTypes_NotificationInfo_dtor(element);
            ++element;
        } while (--left);
    }
}
}   // namespace ns_BSTArray_nsHUDTypes_NotificationInfo_BSTArrayHeapAllocator_DestructItems

// @f4 0x140a70a40  bscore/BSTArray.inl:1452
namespace ns_BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_DestructItems {
void BSFixedStringCS_dtor(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_DestructItems(Owner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* entry = &owner->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSFixedStringCS_dtor(entry);
        ++entry;
    }
}
}   // namespace ns_BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_DestructItems

// @f4 0x140a70a80  bscore/BSTOptional.h:368
namespace ns_BSTOptional_HUDNotificationDisplayData_DestructValue {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringValue {
    void* handle;  // 00
};

// src: reasoned name. An optional value made of two BSFixedStrings, and whether there is one.
struct OptionalPooledStringPair10 {
    PooledStringValue first;   // 00
    PooledStringValue second;  // 08
    bool present;              // 10
};

void BSFixedStringCS_dtor(PooledStringValue* string);  // BSFixedString's destructor

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Releases both
// strings (last first) and marks the optional empty.
void BSTOptional_HUDNotificationDisplayData_DestructValue(OptionalPooledStringPair10* optional)
{
    BSFixedStringCS_dtor(&optional->second);
    BSFixedStringCS_dtor(&optional->first);
    optional->present = false;
}
}   // namespace ns_BSTOptional_HUDNotificationDisplayData_DestructValue

// @f4 0x140a70ab0  bscore/BSTOptional.h:368
namespace ns_BSTOptional_nsHUDTypes_ObjectiveData_DestructValue {
// An object with a byte flag at +0x10.  src: reasoned name
struct Object {
    char unknown000[0x10];
    uint8_t flag;

    void BSTOptional_nsHUDTypes_ObjectiveData_DestructValue();
};

void BSFixedStringCS_dtor(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::BSTOptional_nsHUDTypes_ObjectiveData_DestructValue()
{
    BSFixedStringCS_dtor(this);
    flag = 0;
}
}   // namespace ns_BSTOptional_nsHUDTypes_ObjectiveData_DestructValue

// @f4 0x140a70b00  bscore/BSTValueEvent.h:224
namespace ns_BSTValueEventSink_CanDisplayNextHUDObjective_HasValueAndValueIs {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool BSTValueEventSink_CanDisplayNextHUDObjective_HasValueAndValueIs(ValueEventSinkFields<uint8_t>* sink, const uint8_t* arVal)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *arVal;
    }
    return same;
}
}   // namespace ns_BSTValueEventSink_CanDisplayNextHUDObjective_HasValueAndValueIs

// @f4 0x140a70b80  bscore/BSTOptional.h:306
// src: reasoned name. An object with an enabled flag at +0xc.
struct EnabledAtc {
    char unk00[0xc];
    bool enabled;  // c
};

bool ExperienceMeterDisplayData_operator_eq(EnabledAtc* object);  // the further test

// src: reasoned name (one instance of a test template). True when the object is enabled and passes 0x140a64350.
bool BSTOptional_ExperienceMeterDisplayData_IsEqualValue(EnabledAtc* object)
{
    if (object->enabled && ExperienceMeterDisplayData_operator_eq(object)) {
        return true;
    }
    return false;
}

// @f4 0x140a70bd0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_HUDNotificationEvent {
// BSTGlobalEvent::EventSource<HUDNotificationEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDNotificationEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDNotificationEvent();
};

extern BSTGlobalEvent_EventSourceHUDNotificationEvent* BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDNotificationEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDNotificationEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDNotificationEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent) {
        BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent->~BSTGlobalEvent_EventSourceHUDNotificationEvent();
        BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_HUDNotificationEvent

// @f4 0x140a70c00  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_CanDisplayNextHUDObjective {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjectiveSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjectiveSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective->~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_CanDisplayNextHUDObjective

// @f4 0x140a70c30  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDNotificationDisplayEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDNotificationDisplayEvent

// @f4 0x140a70c60  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDObjectiveDisplayEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDObjectiveDisplayEvent

// @f4 0x140a70c90  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDTutorialTextEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDTutorialTextEvent

// @f4 0x140a70cc0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ShowingExperienceEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ShowingExperienceEvent

// @f4 0x140a70cf0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_CanDisplayNextHUDObjective {
// BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective {
public:
    virtual ~BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective();
};

extern BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceCanDisplayNextHUDObjectiveSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCanDisplayNextHUDObjectiveSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective->~BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective();
        BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_CanDisplayNextHUDObjective

// @f4 0x140a70d20  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_HUDExperienceUpdateEvent {
// BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent();
};

extern BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent* BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDExperienceUpdateEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDExperienceUpdateEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent->~BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_HUDExperienceUpdateEvent

// @f4 0x140a70d50  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDNotificationDisplayEvent {
// BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDNotificationDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDNotificationDisplayEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent->~BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDNotificationDisplayEvent

// @f4 0x140a70d80  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDObjectiveDisplayEvent {
// BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDObjectiveDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDObjectiveDisplayEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent->~BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDObjectiveDisplayEvent

// @f4 0x140a70db0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDTutorialTextEvent {
// BSTGlobalEvent::EventSource<HUDTutorialTextEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDTutorialTextEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDTutorialTextEvent();
};

extern BSTGlobalEvent_EventSourceHUDTutorialTextEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDTutorialTextEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDTutorialTextEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDTutorialTextEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent->~BSTGlobalEvent_EventSourceHUDTutorialTextEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDTutorialTextEvent

// @f4 0x140a70de0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ShowingExperienceEvent {
// BSTGlobalEvent::EventSource<ShowingExperienceEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingExperienceEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingExperienceEvent();
};

extern BSTGlobalEvent_EventSourceShowingExperienceEvent* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingExperienceEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingExperienceEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingExperienceEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent->~BSTGlobalEvent_EventSourceShowingExperienceEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ShowingExperienceEvent

// @f4 0x140a70e10  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_HUDNotificationEvent {
// BSTGlobalEvent::EventSource<HUDNotificationEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDNotificationEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDNotificationEvent();
};

extern BSTGlobalEvent_EventSourceHUDNotificationEvent* BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDNotificationEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDNotificationEvent>>>>
struct BSTGlobalEvent_EventSourceHUDNotificationEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDNotificationEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent) {
        BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent->~BSTGlobalEvent_EventSourceHUDNotificationEvent();
        BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_HUDNotificationEvent

// @f4 0x140a70e40  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_CanDisplayNextHUDObjective {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjectiveSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjectiveSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective->~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_CanDisplayNextHUDObjective

// @f4 0x140a70e70  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDNotificationDisplayEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDNotificationDisplayEvent

// @f4 0x140a70ea0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDObjectiveDisplayEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDObjectiveDisplayEvent

// @f4 0x140a70ed0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDTutorialTextEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDTutorialTextEvent

// @f4 0x140a70f00  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ShowingExperienceEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ShowingExperienceEvent

// @f4 0x140a70f30  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_CanDisplayNextHUDObjective {
// BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective {
public:
    virtual ~BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective();
};

extern BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>>>>
struct BSTGlobalEvent_EventSourceCanDisplayNextHUDObjectiveSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCanDisplayNextHUDObjectiveSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective->~BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective();
        BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_CanDisplayNextHUDObjective

// @f4 0x140a70f60  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_HUDExperienceUpdateEvent {
// BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent();
};

extern BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent* BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>>>>
struct BSTGlobalEvent_EventSourceHUDExperienceUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDExperienceUpdateEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent->~BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_HUDExperienceUpdateEvent

// @f4 0x140a70f90  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDNotificationDisplayEvent {
// BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>>>>
struct BSTGlobalEvent_EventSourceHUDNotificationDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDNotificationDisplayEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent->~BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDNotificationDisplayEvent

// @f4 0x140a70fc0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDObjectiveDisplayEvent {
// BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>>>>
struct BSTGlobalEvent_EventSourceHUDObjectiveDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDObjectiveDisplayEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent->~BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDObjectiveDisplayEvent

// @f4 0x140a70ff0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDTutorialTextEvent {
// BSTGlobalEvent::EventSource<HUDTutorialTextEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDTutorialTextEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDTutorialTextEvent();
};

extern BSTGlobalEvent_EventSourceHUDTutorialTextEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDTutorialTextEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDTutorialTextEvent>>>>
struct BSTGlobalEvent_EventSourceHUDTutorialTextEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDTutorialTextEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent->~BSTGlobalEvent_EventSourceHUDTutorialTextEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDTutorialTextEvent

// @f4 0x140a71020  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ShowingExperienceEvent {
// BSTGlobalEvent::EventSource<ShowingExperienceEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingExperienceEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingExperienceEvent();
};

extern BSTGlobalEvent_EventSourceShowingExperienceEvent* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingExperienceEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingExperienceEvent>>>>
struct BSTGlobalEvent_EventSourceShowingExperienceEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingExperienceEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent->~BSTGlobalEvent_EventSourceShowingExperienceEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ShowingExperienceEvent

// @f4 0x140a71050  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_HUDNotificationEvent {
struct BSTEventSinkHUDNotificationEvent;  // BSTEventSink<HUDNotificationEvent>

// BSTArray<BSTEventSink<HUDNotificationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDNotificationEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHUDNotificationEvent*));
}
}   // namespace ns_BSTArray_MoveItems_HUDNotificationEvent

// @f4 0x140a71080  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_CanDisplayNextHUDObjective {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjective;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjective*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_CanDisplayNextHUDObjective

// @f4 0x140a710b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDNotificationDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDNotificationDisplayEvent

// @f4 0x140a710e0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDObjectiveDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDObjectiveDisplayEvent

// @f4 0x140a71110  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDTutorialTextEvent {
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEvent;  // BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventHUDTutorialTextEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDTutorialTextEvent

// @f4 0x140a71140  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ShowingExperienceEvent {
struct BSTEventSinkBSTValueRequestEventShowingExperienceEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventShowingExperienceEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ShowingExperienceEvent

// @f4 0x140a71170  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_CanDisplayNextHUDObjective {
struct BSTEventSinkCanDisplayNextHUDObjective;  // BSTEventSink<CanDisplayNextHUDObjective>

// BSTArray<BSTEventSink<CanDisplayNextHUDObjective>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCanDisplayNextHUDObjectivePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkCanDisplayNextHUDObjective*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_CanDisplayNextHUDObjective

// @f4 0x140a711a0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_HUDExperienceUpdateEvent {
struct BSTEventSinkHUDExperienceUpdateEvent;  // BSTEventSink<HUDExperienceUpdateEvent>

// BSTArray<BSTEventSink<HUDExperienceUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDExperienceUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDExperienceUpdateEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHUDExperienceUpdateEvent*));
}
}   // namespace ns_BSTArray_MoveItems_HUDExperienceUpdateEvent

// @f4 0x140a711d0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_HUDNotificationDisplayEvent {
struct BSTEventSinkHUDNotificationDisplayEvent;  // BSTEventSink<HUDNotificationDisplayEvent>

// BSTArray<BSTEventSink<HUDNotificationDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDNotificationDisplayEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHUDNotificationDisplayEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_HUDNotificationDisplayEvent

// @f4 0x140a71200  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_HUDObjectiveDisplayEvent {
struct BSTEventSinkHUDObjectiveDisplayEvent;  // BSTEventSink<HUDObjectiveDisplayEvent>

// BSTArray<BSTEventSink<HUDObjectiveDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDObjectiveDisplayEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHUDObjectiveDisplayEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_HUDObjectiveDisplayEvent

// @f4 0x140a71230  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_HUDTutorialTextEvent {
struct BSTEventSinkHUDTutorialTextEvent;  // BSTEventSink<HUDTutorialTextEvent>

// BSTArray<BSTEventSink<HUDTutorialTextEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDTutorialTextEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHUDTutorialTextEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_HUDTutorialTextEvent

// @f4 0x140a71260  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_ShowingExperienceEvent {
struct BSTEventSinkShowingExperienceEvent;  // BSTEventSink<ShowingExperienceEvent>

// BSTArray<BSTEventSink<ShowingExperienceEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkShowingExperienceEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkShowingExperienceEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_ShowingExperienceEvent

// @f4 0x140a71290  bscore/BSTArray.inl:1478
namespace ns_BSTArray_nsHUDTypes_NotificationInfo_BSTArrayHeapAllocator_MoveItems {
// A BSTArray of 0x70-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray70 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::MoveItems, one instance of the template). Moves count 0x70-byte items from
// srcIndex to destIndex inside the block.
void BSTArray_nsHUDTypes_NotificationInfo_BSTArrayHeapAllocator_MoveItems(HeapArray70* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, 0x70);
}
}   // namespace ns_BSTArray_nsHUDTypes_NotificationInfo_BSTArrayHeapAllocator_MoveItems

// @f4 0x140a712c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_MoveItems {
struct NsHUDTypes_ObjectiveData;  // nsHUDTypes::ObjectiveData

// BSTArray<nsHUDTypes::ObjectiveData, BSTArrayHeapAllocator>
struct NsHUDTypes_ObjectiveDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NsHUDTypes_ObjectiveDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(nsHUDTypes::ObjectiveData) */);
}
}   // namespace ns_BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_MoveItems

// @f4 0x140a712f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDObjective_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDObjective_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDObjective_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDObjective_Notify

// @f4 0x140a715f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_ExperienceMeterDisplayEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ExperienceMeterDisplayEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ExperienceMeterDisplayEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ExperienceMeterDisplayEvent_Notify

// @f4 0x140a718f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_HUDNotificationDisplayEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_HUDNotificationDisplayEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_HUDNotificationDisplayEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_HUDNotificationDisplayEvent_Notify

// @f4 0x140a71bf0  bscore/bstevent.h:207
namespace ns_BSTEventSource_HUDObjectiveDisplayEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_HUDObjectiveDisplayEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_HUDObjectiveDisplayEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_HUDObjectiveDisplayEvent_Notify
