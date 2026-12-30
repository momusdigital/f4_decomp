// Functions of game/interface/menus/HUDTypes in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <new>
#include "shared/XPChangeData.h"
#include "shared/QUEST_DATA.h"
#include "types/BGSLocation.h"
#include "types/BGSQuestObjective.h"
#include "types/MapMarkerData.h"

// @f4 0x140b37bc0  game/interface/menus/HUDTypes.cpp:69
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_nsHUDTypes_NotificationInfo_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& aOther);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aOther);

    bool operator==(const BSFixedString& aOther) const { return pData == aOther.pData; }

    BSStringPool::Entry* pData;
};

class BSFixedStringCS {
public:
    BSFixedStringCS();
    BSFixedStringCS(const BSFixedStringCS& aOther);
    ~BSFixedStringCS();
    BSFixedStringCS& operator<<(const char* apText);

    BSStringPool::Entry* pData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U>
    unsigned int Add(U aItem);
};

// The value is kept only while bHasValue is set (field names are guesses).
template <class T>
struct BSTOptional {
    BSTOptional(const BSTOptional& aOther) : bHasValue(false) {
        if (aOther.bHasValue) {
            new (&Value) T(aOther.Value);
            bHasValue = true;
        }
    }

    T Value;
    bool bHasValue;
};


// The interface clock in milliseconds (name unknown; meaning reasoned from its use as a start time).
extern uint64_t appTimer_uiLastTime;

// Counts down from the moment it is built (field names are guesses).
class CountdownTimer {
public:
    CountdownTimer(unsigned int auiDuration) {
        uiStartTime = appTimer_uiLastTime;
        uiEndTime = appTimer_uiLastTime + auiDuration;
        bRunning = true;
    }

    uint64_t uiStartTime;
    uint64_t uiEndTime;
    bool bRunning;
};


// Partial declaration: only the fields up to the quest data, at their real offsets.
class TESGlobal;
class TESQuest {
public:
    uint64_t uiUnknown00;                      // TESForm, meaning unknown
    uint64_t uiUnknown08;                      // meaning unknown
    uint64_t uiUnknown10;                      // meaning unknown
    uint64_t uiUnknown18;                      // meaning unknown
    uint64_t uiUnknown20;                      // BGSStoryManagerTreeForm, meaning unknown
    uint64_t uiUnknown28;                      // TESFullName, meaning unknown
    uint64_t uiUnknown30;                      // TESFullName, meaning unknown
    BSTArray<void*> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    BSTArray<void*> FileOffsetA;
    BSTArray<void*> pAliasesA;
    uint64_t uiAliasedLocMap88;                // pAliasedLocMap, meaning unknown
    uint64_t uiAliasedLocMap90;                // pAliasedLocMap, meaning unknown
    uint64_t uiAliasedLocMap98;                // pAliasedLocMap, meaning unknown
    uint64_t uiAliasedLocMapA0;                // pAliasedLocMap, meaning unknown
    uint64_t uiAliasedLocMapA8;                // pAliasedLocMap, meaning unknown
    uint64_t uiAliasedLocMapB0;                // pAliasedLocMap, meaning unknown
    BSTArray<void*> hAliasedHandlesA;
    uint64_t uiAliasAccessLock;                // BSReadWriteLock, meaning unknown
    BGSLocation* pNonDormantLocation;                 // BGSLocation*
    TESGlobal* pQuestCompleteXPGlobal;              // TESGlobal*
    BSFixedString cSWFFile;
    QUEST_DATA data;
};


enum MARKER_TYPE : int;


struct HUDNotificationEvent {
    HUDNotificationEvent(const HUDNotificationEvent& aOther);

    BSFixedString MessageType;
    BSFixedStringCS MessageTitle;
    TESQuest* pQuest;
    BGSQuestObjective* pObjective;
    const MapMarkerData* pMarkerData;
    BSTOptional<XPChangeData> XPChange;
    bool SuppressNotification;
};

// Both are named nsHUDNotifications::IsObjectiveNotification in the symbols; the first tests the three quest
// message types, the second three other types. Neither is bound in the symbol map.
bool nsHUDNotifications_IsQuestNotification(const BSFixedString& aMessageType);
bool nsHUDNotifications_IsObjectiveNotification(const BSFixedString& aMessageType);

extern SettingT<GameSettingCollection> iObjectivesWaitTime;
extern SettingT<GameSettingCollection> iQuestWaitTime;
extern SettingT<GameSettingCollection> sHUDStarted;
extern SettingT<GameSettingCollection> sHUDCompleted;
extern SettingT<GameSettingCollection> sHUDFailed;
extern SettingT<GameSettingCollection> sDiscoveredText;

// The quest message types (real names unknown; meaning from the prefix each one gets).
extern BSFixedString HUDCRC32_HDT_QUEST_ADDED;   // quest started
extern BSFixedString HUDCRC32_HDT_QUEST_COMPLETED;   // quest completed
extern BSFixedString HUDCRC32_HDT_QUEST_FAILED;   // quest failed

extern BSFixedString strNewQuestSound;   // strNewQuestSound
extern BSFixedString strCompleteQuestSound;   // strCompleteQuestSound
extern BSFixedString strUpdateQuestSound;   // strUpdateQuestSound
extern BSFixedString strMarkerSoundTown;   // strMarkerSoundTown
extern BSFixedString strMarkerSoundCity;   // strMarkerSoundCity
extern BSFixedString strMarkerSoundDungeon;   // strMarkerSoundDungeon
extern BSFixedString strMarkerSoundSanctuary;   // strMarkerSoundSanctuary
extern BSFixedString strMarkerSoundBoS;   // strMarkerSoundBoS
extern BSFixedString strMarkerSoundInstitute;   // strMarkerSoundInstitute
extern BSFixedString strMarkerSoundMinutemen;   // strMarkerSoundMinutemen
extern BSFixedString strMarkerSoundRailroad;   // strMarkerSoundRailroad
extern BSFixedString strMarkerSoundGeneric;   // strMarkerSoundGeneric
extern BSFixedString strMUSQuestComplete_BoS;   // strMUSQuestComplete_BoS
extern BSFixedString strMUSQuestComplete_Inst;   // strMUSQuestComplete_Inst
extern BSFixedString strMUSQuestComplete_MQ;   // strMUSQuestComplete_MQ
extern BSFixedString strMUSQuestComplete_MM;   // strMUSQuestComplete_MM
extern BSFixedString strMUSQuestComplete_RR;   // strMUSQuestComplete_RR

namespace nsHUDTypes {

class ObjectiveData;

class NotificationInfo {
public:
    NotificationInfo(const HUDNotificationEvent& arEvent);

    BSFixedStringCS Title;
    BSFixedStringCS Prefix;
    BSFixedString strSoundName;
    BSTArray<ObjectiveData> ObjectivesA;
    BSFixedString MessageType;
    TESQuest* pQuest;
    CountdownTimer WaitTime;
    BSTOptional<XPChangeData> XPChange;
};

// src: PC_PDB_2019 0x140b37bc0
NotificationInfo::NotificationInfo(const HUDNotificationEvent& arEvent)
    : Title(arEvent.MessageTitle),
      MessageType(arEvent.MessageType),
      pQuest(arEvent.pQuest),
      WaitTime(nsHUDNotifications_IsQuestNotification(MessageType) ? iQuestWaitTime.uValue.u : iObjectivesWaitTime.uValue.u),
      XPChange(arEvent.XPChange)
{
    if (MessageType == HUDCRC32_HDT_QUEST_ADDED) {
        Prefix << sHUDStarted.uValue.str;
        strSoundName = strNewQuestSound;
    } else if (MessageType == HUDCRC32_HDT_QUEST_COMPLETED) {
        Prefix << sHUDCompleted.uValue.str;
        switch (arEvent.pQuest->data.ucQuestType) {
        case 1:
            strSoundName = strMUSQuestComplete_MQ;
            break;
        case 2:
            strSoundName = strMUSQuestComplete_BoS;
            break;
        case 3:
            strSoundName = strMUSQuestComplete_Inst;
            break;
        case 4:
            strSoundName = strMUSQuestComplete_MM;
            break;
        case 5:
            strSoundName = strMUSQuestComplete_RR;
            break;
        default:
            strSoundName = strCompleteQuestSound;
            break;
        }
    } else if (MessageType == HUDCRC32_HDT_QUEST_FAILED) {
        Prefix << sHUDFailed.uValue.str;
        strSoundName = strUpdateQuestSound;
    } else if (nsHUDNotifications_IsObjectiveNotification(MessageType)) {
        ObjectivesA.Add(arEvent);
    } else {
        Prefix << sDiscoveredText.uValue.str;
        switch (arEvent.pMarkerData->GetMarkerType()) {
        case 0:
        case 6:
        case 14:
            strSoundName = strMarkerSoundDungeon;
            break;
        case 1:
        case 2:
            strSoundName = strMarkerSoundCity;
            break;
        case 10:
        case 13:
        case 29:
        case 49:
        case 66: case 67: case 68: case 69: case 70: case 71: case 72: case 73:
        case 74: case 75: case 76: case 77: case 78: case 79: case 80:
            strSoundName = strMarkerSoundTown;
            break;
        case 12:
            strSoundName = strMarkerSoundSanctuary;
            break;
        case 16:
        case 50:
        case 59:
            strSoundName = strMarkerSoundBoS;
            break;
        case 34:
        case 48:
            strSoundName = strMarkerSoundInstitute;
            break;
        case 53:
        case 57:
            strSoundName = strMarkerSoundMinutemen;
            break;
        case 60:
            strSoundName = strMarkerSoundRailroad;
            break;
        default:
            strSoundName = strMarkerSoundGeneric;
            break;
        }
    }
}

}
}   // namespace ns_nsHUDTypes_NotificationInfo_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
