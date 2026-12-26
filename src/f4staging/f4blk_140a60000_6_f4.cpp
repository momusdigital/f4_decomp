// src/f4staging/f4blk_140a60000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140a66380
namespace f4m_140a66380 {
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

struct XPChangeData
{
    char pad00[0x14];
};

namespace UIUtils
{
    void PlayMenuSound(const char* apSoundName);
}

extern "C" unsigned int DAT_14376bee0;   // display time of a notification, in milliseconds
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
        char pad40[0x58 - 0x40];
        XPChangeData kXPData;                           // +58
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

class BSIMusicType
{
public:
    virtual ~BSIMusicType();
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

BGSMusicType* FUN_14082fd60();   // the battle music type

namespace BSMusicManager
{
    const BSIMusicType* QCurrentMusic();
}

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
            const BSIMusicType* pBattleMusic = FUN_14082fd60();
            if (BSMusicManager::QCurrentMusic() != pBattleMusic)
                UIUtils::PlayMenuSound(pNotifications[0].sSound.QString());
            UIUtils::PlayMenuSound("UIDiscoverLocation");
            SetSyncedXPUpdate(rInfo.kXPData, DAT_14376bee0);
        }
    }
    else {
        UpdateDisplayTimers(DAT_14376be38, DAT_14376be38);
    }
}
}   // namespace f4m_140a66380

// @f4 0x140a66d70
namespace f4m_140a66d70 {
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

struct ExperienceMeterDisplayData {
    uint32_t XPAmount;       // +0x00
    float ProgressPercent;   // +0x04
    bool ShowLevelUp;        // +0x08
    bool SyncedXP;           // +0x09
};

struct XPChangeData {
    uint32_t PlayerLevel;            // +0x00
    float InitialExperiencePoints;   // +0x04
    float ExperiencePointsAdded;     // +0x08
    bool SyncedXP;                   // +0x0c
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

extern uint32_t DAT_14376be80;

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
    ExperienceDisplayCooldownTimer.Start(static_cast<float>(DAT_14376be80) * 0.001f);
}
}   // namespace f4m_140a66d70
