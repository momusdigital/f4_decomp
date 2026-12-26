// src/f4staging/f4blk_140a60000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140a65c20
namespace f4m_140a65c20 {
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

extern "C" unsigned int DAT_14376bee0;   // display time of a quest notification, in milliseconds
extern "C" unsigned int DAT_14376be38;
extern "C" float DAT_145b5b6d4;         // frame time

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

class HUDQuestVaultBoySwfName;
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

class CanDisplayNextHUDObjective;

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
        SyncedEventTimer.Start(DAT_14376bee0 * 0.001f);
    }
    else if (SyncedEventTimer.bRunning && SyncedEventTimer.fRemaining > 0.0f) {
        SyncedEventTimer.fRemaining -= DAT_145b5b6d4;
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
            UpdateDisplayTimers(DAT_14376be38, DAT_14376be38);
        }
    }
}
}   // namespace f4m_140a65c20

// @f4 0x140a65ea0
namespace f4m_140a65ea0 {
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

extern "C" unsigned int DAT_14376be20;   // display time of a failed quest notification, in milliseconds
extern "C" unsigned int DAT_14376be68;
extern "C" unsigned int DAT_14376be50;
extern "C" float DAT_145b5b6d4;         // frame time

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

class HUDNotificationDisplayEvent;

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

class HUDQuestVaultBoySwfName;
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

class CanDisplayNextHUDObjective;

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
            SyncedEventTimer.Start(DAT_14376be20 * 0.001f);
    }
    else if (!SyncedEventTimer.bRunning) {
        SyncedEventTimer.fRemaining = 0.0f;
        SyncedEventTimer.bRunning = true;
    }
    else if (SyncedEventTimer.IsCounting()) {
        SyncedEventTimer.Tick(DAT_145b5b6d4);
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
            UpdateDisplayTimers(DAT_14376be68, DAT_14376be50);
        }
    }
}
}   // namespace f4m_140a65ea0
