// Functions of game/interface/hud/HUDNotificationsModel in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include <functional>
#include <new>
#include <utility>
#include "BSTArray.h"
#include "shared/CanDisplayNextHUDObjective.h"
#include "types/BSInputEventReceiver.h"
#include "types/BSInputEventQueue.h"
#include "types/HelpMessageManager.h"
#include "types/HUDQuestVaultBoySwfName.h"
#include "types/HUDNotificationDisplayEvent.h"

// @f4 0x140a65430  game/interface/hud/HUDNotificationsModel.cpp:118
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_HUDNotificationsModel_UpdateHUDModel {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace nsHUDTypes { struct NotificationInfo; }

struct OptionalString {
  __declspec(align(8)) char storage[8];
  bool valid;
  OptionalString() : valid(false) {}
  BSFixedString &value() { return *reinterpret_cast<BSFixedString *>(storage); }
  void Set(BSFixedString &&s) {
    if (valid)
      value() = std::move(s);
    else {
      new (storage) BSFixedString(std::move(s));
      valid = true;
    }
  }
  ~OptionalString() {
    if (valid) {
      value().~BSFixedString();
      valid = false;
    }
  }
};
template <class T, class F> struct Deferred {
  T value;
  bool valid;
  F fn;
  Deferred(F f) : valid(false), fn(f) {}
  ~Deferred() { valid = false; }
};
class HUDNotificationsModel;
// Each of the simple predicates captures only the model.
struct ModelQuery {
  HUDNotificationsModel *model;
  ModelQuery(HUDNotificationsModel *owner) : model(owner) {}
};
typedef Deferred<bool, ModelQuery> Flag;
typedef Deferred<unsigned, ModelQuery> Count;
struct TutorialCheck {
  Flag *tutorialMode, *vaultBoy, *questMode, *vignette, *messageMode, *messages;
};
// The tutorial check runs once before the queue is read.
struct TutorialPredicate {
  bool value, valid;
  TutorialCheck fn;
  explicit TutorialPredicate(TutorialCheck f) : valid(false), fn(f) {}
};
struct CountCheck {
  Count *count;
};
struct CachedTutorial {
  OptionalString result;
  OptionalString *message;
};
struct Pending {
  Deferred<bool, CountCheck> *notifications;
  HUDNotificationsModel *model;
};
struct TutorialBlock {
  Flag *tutorial;
  Deferred<bool, Pending> *notifications;
};
struct NotificationCheck {
  Deferred<bool, CountCheck> *notifications;
  Flag *cooldown, *questMode;
  Deferred<bool, TutorialBlock> *blocked;
};
struct ReminderCheck {
  HUDNotificationsModel *model;
  Flag *tutorial, *messages, *messageMode;
};
// Each predicate receives its own capture block.
extern bool HUDNotificationsModel_lambda_00dd95b4_operator_call(TutorialCheck *), HUDNotificationsModel_lambda_3d999aff_operator_call(NotificationCheck *),
    HUDNotificationsModel_lambda_7e4df549_operator_call(ReminderCheck *);
extern HelpMessageManager *BSTSingletonSDMBase_pinstanceS_HelpMessageManager;
extern BSInputEventQueue *BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
extern float appTimer_fRealTimeDelta;
// The queue takes the manager at its base address. The manager fills an
// optional string by reference.
extern void HelpMessageManager_UpdateHelpMessages(HelpMessageManager *, OptionalString &);
// Both calls receive the tutorial event source as their first argument.
extern bool BSTValueEventSource_HUDTutorialTextEvent_SetValueIfDifferent(void *, const BSFixedString &);
extern void BSTValueEventSource_HUDTutorialTextEvent_ClearValue(void *);

// The broadcast takes the source object alone.
extern void BSTValueEventSource_ShowingExperienceEvent_BroadcastEvent(void *);
namespace nsLevelUpMenu {
void TickLevelUpReminder();
}
struct StringSource {
  void *source;
  struct {
    const char *text;
    bool valid;
  } optional;
  BSSpinLock lock;
};
struct OptionalBool {
  bool value, hasValue;
  bool operator==(bool other) const { return hasValue && value == other; }
  bool Update(bool v) {
    const bool changed = !(*this == v);
    if (changed)
      *this = v;
    return changed;
  }
  void operator=(bool other) {
    if (hasValue)
      value = other;
    else {
      new (&value) bool(other);
      hasValue = true;
    }
  }
};
struct BoolSource {
  void *source;
  OptionalBool optional;
  BSSpinLock lock;
  __forceinline bool SetValueIfDifferent(const bool &v) {
    BSAutoLock<BSSpinLock> guard(lock);
    const bool changed = optional.Update(v);
    if (changed)
      BSTValueEventSource_ShowingExperienceEvent_BroadcastEvent(this);
    return changed;
  }
};
class HUDNotificationsModel {
  void UpdateNotificationVignette();
  void UpdateExperienceMeter();
  bool IsShowingXP() const;
  struct HUDModes {
    void *modeStorage;
    unsigned modeData[5];
    bool bCanBeVisible;
  };
  char eventSinks[24];
  HUDModes QuestUpdateModes, ExperienceMeterModes, TutorialTextModes,
      MessagesModes;
  BSTArray<nsHUDTypes::NotificationInfo, BSTArrayHeapAllocator> NotificationsA;
  BSSpinLock NotificationsArrayLock;
  StringSource TutorialText;
  char CurrentObjective[40];
  StringSource CurrentQuestVaultBoy;
  char CurrentNotification[40];
  BoolSource ShowingExperience;
  char CanShowNextObjective[24], HasHUDMessages[24],
      ShowingFeaturedItemVaultBoy[24];
  struct ManualCountdownTimer {
    float remaining, original;
    bool active;
    void Update() {
      remaining -= appTimer_fRealTimeDelta;
      if (remaining < 0)
        remaining = 0;
    }
    bool Done() const { return active && remaining == 0; }
  } DisplayTimer, PostDisplayCooldownTimer;

public:
  void UpdateHUDModel();
};
// src: PC_PDB_2019 0x140a65430
void HUDNotificationsModel::UpdateHUDModel() {
  BSAutoLock<BSSpinLock> guard(NotificationsArrayLock);
  if (QuestUpdateModes.bCanBeVisible && PostDisplayCooldownTimer.active) {
    PostDisplayCooldownTimer.Update();
    if (PostDisplayCooldownTimer.Done())
      PostDisplayCooldownTimer.active = false;
  }
  ModelQuery currentlyShowingQuestVaultBoy(this);
  Flag postDisplayCooldown(this);
  Flag showingQuestVignette(currentlyShowingQuestVaultBoy);
  const ModelQuery modeQuery(this);
  const auto modes = std::cref(modeQuery);
  Flag isValidTutorialHUDMode(modes), isValidQuestUpdateMode(modes),
      isValidMessageMode(modes), hasHUDMessages(this),
      showingFeaturedItemVaultBoy(this);
  TutorialCheck canShowTutorialTextFn = {
      &isValidTutorialHUDMode, &showingFeaturedItemVaultBoy,
      &isValidQuestUpdateMode, &showingQuestVignette,
      &isValidMessageMode,     &hasHUDMessages};
  TutorialPredicate canShowTutorialText(canShowTutorialTextFn);

  OptionalString nextHelpMessage;
  if (HUDNotificationsModel_lambda_00dd95b4_operator_call(&canShowTutorialText.fn)) {
    BSTSingletonSDMBase_pinstanceS_BSInputEventQueue->StartInputProcessing(*BSTSingletonSDMBase_pinstanceS_HelpMessageManager);
    HelpMessageManager_UpdateHelpMessages(BSTSingletonSDMBase_pinstanceS_HelpMessageManager, nextHelpMessage);
  }

  CachedTutorial text;
  text.message = &nextHelpMessage;
  OptionalString &nextTutorialText = text.result;
  if (text.message->valid) {
    {
      BSFixedString message(text.message->value());
      nextTutorialText.Set(std::move(message));
    }
    BSTValueEventSource_HUDTutorialTextEvent_SetValueIfDifferent(&TutorialText, nextTutorialText.value());
  } else {
    bool valid;
    {
      BSAutoLock<BSSpinLock> lock(TutorialText.lock);
      valid = TutorialText.optional.valid;
    }
    if (valid)
      BSTValueEventSource_HUDTutorialTextEvent_ClearValue(&TutorialText);
  }
  Count numNotifications(this);
  Flag showingTutorial(this);
  CountCheck countCapture = {&numNotifications};
  Deferred<bool, CountCheck> hasNotifications(countCapture);

  Pending pending = {&hasNotifications, this};
  Deferred<bool, Pending> getHasPendingQuestNotifications(pending);
  TutorialBlock block = {&showingTutorial, &getHasPendingQuestNotifications};
  Deferred<bool, TutorialBlock> tutorialBlockingQuestNotification(block);
  {
    NotificationCheck canShowNotificationFn = {
        &hasNotifications, &postDisplayCooldown, &isValidQuestUpdateMode,
        &tutorialBlockingQuestNotification};
    Deferred<bool, NotificationCheck> canShowNotification(
        canShowNotificationFn);
    if (HUDNotificationsModel_lambda_3d999aff_operator_call(&canShowNotification.fn))
      UpdateNotificationVignette();
  }
  UpdateExperienceMeter();
  ShowingExperience.SetValueIfDifferent(IsShowingXP());
  {
    ReminderCheck ticklevelUpReminderFn = {
        this, &showingTutorial, &hasHUDMessages, &isValidMessageMode};
    Deferred<bool, ReminderCheck> ticklevelUpReminder(ticklevelUpReminderFn);
    if (HUDNotificationsModel_lambda_7e4df549_operator_call(&ticklevelUpReminder.fn))
      nsLevelUpMenu::TickLevelUpReminder();
  }
}
}   // namespace ns_HUDNotificationsModel_UpdateHUDModel
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140a65c20  game/interface/hud/HUDNotificationsModel.cpp:367
namespace ns_HUDNotificationsModel_UpdateQuestVignette_QuestAdded {
// src: PC_PDB_2019 0x140a65c20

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

extern "C" unsigned int uNotificationSyncedXPStartDelayMS_uValue_str;   // display time of a quest notification, in milliseconds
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

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }
    void Remove(uint32_t auiIndex, uint32_t auiCount);
};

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
    };
}

class HUDNotificationDisplayEvent
{
public:
    BSFixedStringCS sTitle;   // +00
    BSFixedStringCS sText;    // +08
};

template <class T>
class BSTOptional
{
public:
    BSTOptional& operator=(const T& arValue)
    {
        if (bHasValue) {
            kValue = arValue;
        }
        else {
            new (&kValue) T(arValue);
            bHasValue = true;
        }
        return *this;
    }
    bool HasValue() const { return bHasValue; }
    T kValue;        // +00
    bool bHasValue;  // +10
};

template <class Event>
class BSTValueEventSource
{
public:
    bool HasValue()
    {
        BSAutoLock<BSSpinLock> kLock(kLock_);
        return kOptional.HasValue();
    }
    __forceinline void SetValue(const Event& arValue)
    {
        BSAutoLock<BSSpinLock> kLock(kLock_);
        kOptional = arValue;
        BroadcastEvent();
    }
    void BroadcastEvent();
    void* pSinks;                  // +00
    BSTOptional<Event> kOptional;  // +08
    BSSpinLock kLock_;             // +20
};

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


template <class Event>
class BSTValueEventSink
{
public:
    bool HasValueAndValueIs(const bool& arValue) const;
    char pad00[0x18];
};

struct ManualCountdownTimer
{
    void Start(float afDuration)
    {
        bRunning = true;
        fRemaining = afDuration;
        fDuration = afDuration;
    }
    float fRemaining;   // +00
    float fDuration;    // +04
    bool bRunning;      // +08
};


class HUDNotificationsModel
{
public:
    void UpdateQuestVignette_QuestAdded();
private:
    void UpdateDisplayTimers(unsigned int auiDisplayTime, unsigned int auiCooldownTime);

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

void HUDNotificationsModel::UpdateQuestVignette_QuestAdded()
{
    if (!CurrentNotification.HasValue()) {
        HUDNotificationDisplayEvent newData;
        newData.sText = pNotifications[0].sText;
        newData.sTitle = pNotifications[0].sTitle;
        CurrentNotification.SetValue(newData);
        CurrentQuestVaultBoy.SetValue(pNotifications[0].pVaultBoy->sVaultBoySwf);
        UIUtils::PlayMenuSound(pNotifications[0].sSound.QString());
        SyncedEventTimer.Start(uNotificationSyncedXPStartDelayMS_uValue_str * 0.001f);
    }
    else if (SyncedEventTimer.bRunning && SyncedEventTimer.fRemaining > 0.0f) {
        SyncedEventTimer.fRemaining -= appTimer_fRealTimeDelta;
        if (SyncedEventTimer.fRemaining < 0.0f)
            SyncedEventTimer.fRemaining = 0.0f;
    }
    else if (SyncedEventTimer.bRunning && SyncedEventTimer.fRemaining == 0.0f) {
        if (pNotifications[0].ObjectivesA.size != 0) {
            DisplayTimer.bRunning = false;
            if (CanShowNextObjective.HasValueAndValueIs(true)) {
                CurrentObjective.SetValue(pNotifications[0].ObjectivesA[0]);
                pNotifications[0].ObjectivesA.Remove(0, 1);
            }
        }
        else {
            UpdateDisplayTimers(uLocationTextDisplayTime_uValue_str, uLocationTextDisplayTime_uValue_str);
        }
    }
}
}   // namespace ns_HUDNotificationsModel_UpdateQuestVignette_QuestAdded

// @f4 0x140a65ea0  game/interface/hud/HUDNotificationsModel.cpp:402
namespace ns_HUDNotificationsModel_UpdateQuestVignette_QuestFailed {
// src: PC_PDB_2019 0x140a65ea0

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

extern "C" unsigned int uDelayBetweenLastObjectiveAndQuestCompleteOrFailed_uValue_str;   // display time of a failed quest notification, in milliseconds
extern "C" unsigned int uQuestVignetteDisplayTime_Min_uValue_str;
extern "C" unsigned int uQuestVignetteDisplayTime_Max_uValue_str;
extern "C" float appTimer_fRealTimeDelta;         // frame time

namespace nsHUDTypes
{
    class ObjectiveData
    {
    public:
        char pad00[0x10];
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }
    void Remove(uint32_t auiIndex, uint32_t auiCount);
};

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
    bool QHasValue() const;
    void SetValue(HUDNotificationDisplayData& arValue);
    char pad00[0x28];
};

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


template <class Event>
class BSTValueEventSink
{
public:
    bool HasValueAndValueIs(const bool& arValue)
    {
        BSAutoLock<BSSpinLock> kLock(kLock_);
        bool bResult = false;
        if (bHasValue)
            bResult = kValue == arValue;
        return bResult;
    }
    char pad00[8];
    bool kValue;         // +08
    bool bHasValue;      // +09
    char pad0a[2];
    BSSpinLock kLock_;   // +0C
    char pad14[4];
};

struct ManualCountdownTimer
{
    void Start(float afDuration)
    {
        bRunning = true;
        fRemaining = afDuration;
        fDuration = afDuration;
    }
    bool IsCounting() const { return bRunning && fRemaining > 0.0f; }
    bool IsDone() const { return bRunning && fRemaining == 0.0f; }
    void Tick(float afDelta)
    {
        fRemaining -= afDelta;
        if (fRemaining < 0.0f)
            fRemaining = 0.0f;
    }
    float fRemaining;   // +00
    float fDuration;    // +04
    bool bRunning;      // +08
};


class HUDNotificationsModel
{
public:
    void UpdateQuestVignette_QuestFailed();
private:
    void UpdateDisplayTimers(unsigned int auiDisplayTime, unsigned int auiCooldownTime);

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

void HUDNotificationsModel::UpdateQuestVignette_QuestFailed()
{
    if (pNotifications[0].ObjectivesA.size != 0) {
        DisplayTimer.bRunning = false;
        SyncedEventTimer.bRunning = false;
        if (CanShowNextObjective.HasValueAndValueIs(true)) {
            CurrentObjective.SetValue(pNotifications[0].ObjectivesA[0]);
            pNotifications[0].ObjectivesA.Remove(0, 1);
        }
        if (pNotifications[0].ObjectivesA.size == 0)
            SyncedEventTimer.Start(uDelayBetweenLastObjectiveAndQuestCompleteOrFailed_uValue_str * 0.001f);
    }
    else if (!SyncedEventTimer.bRunning) {
        SyncedEventTimer.fRemaining = 0.0f;
        SyncedEventTimer.bRunning = true;
    }
    else if (SyncedEventTimer.IsCounting()) {
        SyncedEventTimer.Tick(appTimer_fRealTimeDelta);
    }
    else if (SyncedEventTimer.IsDone()) {
        if (!CurrentNotification.QHasValue()) {
            HUDNotificationDisplayData newData;
            newData.sText = pNotifications[0].sText;
            newData.sTitle = pNotifications[0].sTitle;
            CurrentNotification.SetValue(newData);
            CurrentQuestVaultBoy.SetValue(pNotifications[0].pVaultBoy->sVaultBoySwf);
            UIUtils::PlayMenuSound(pNotifications[0].sSound.QString());
        }
        else {
            UpdateDisplayTimers(uQuestVignetteDisplayTime_Min_uValue_str, uQuestVignetteDisplayTime_Max_uValue_str);
        }
    }
}
}   // namespace ns_HUDNotificationsModel_UpdateQuestVignette_QuestFailed
