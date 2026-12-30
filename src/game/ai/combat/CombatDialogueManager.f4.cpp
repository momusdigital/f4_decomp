// Functions of game/ai/combat/CombatDialogueManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "Setting.h"
#include "AIProcess.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSTSingletonSDM.h"
#include "NiPointer_NiTexture.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "shared/CombatBlackboardKey.h"
#include "types/CombatController.h"
#include "types/TESTopic.h"
#include "types/TESTopicInfo.h"
#include "types/CombatGroup.h"
#include "types/BGSSoundOutput.h"
#include "types/DialogueResponse.h"
#include "types/BSFixedStringCS.h"

// @f4 0x141022f20  game/ai/combat/CombatDialogueManager.cpp:192
namespace ns_CombatDialogueManager_StartDialogue_TESTopicInfo {
class Actor;
class CombatBlackboard;

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: PC_PDB_2019 0x140e2aaa0
    bool ProcessGreet(Actor* apSpeaker, TESTopic* apTopic, TESTopicInfo* apInfo, bool abArg4, bool abArg5,
        bool abArg6, bool abArg7);
};

extern float AITimer_fTimer;   // AITimer::fTimer

// A timer entry of the combat blackboard: the time it was started and the time it is due.  // src: PDB 1.10.155
class AITimer
{
public:
    AITimer(float fStartTimeValue, float fTargetTimeValue)
        : fStartTime(fStartTimeValue), fTargetTime(fTargetTimeValue) {}

    // src: reasoned name (the time since the start has reached the target)
    bool IsExpired() const { return AITimer_fTimer - fStartTime >= fTargetTime; }

    float fStartTime;  // 0x00
    float fTargetTime; // 0x04
};


struct CombatDialogueTopicData;

// The combat blackboard: a keyed store of per-actor combat state.  // src: PDB 1.10.155
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& key) const;

    template <class T>
    void Set(const CombatBlackboardKey<T>& key, const T& value);
};

// One entry of the combat dialogue topic tables.  // src: PDB 1.10.155
struct CombatDialogueTopicData
{
    const char* pName;                                    // 0x00
    CombatBlackboardKey<AITimer>* pTimerKey;              // 0x08
    SettingT<GameSettingCollection>* pTimeMinSetting;     // 0x10
    SettingT<GameSettingCollection>* pTimeMaxSetting;     // 0x18
    SettingT<GameSettingCollection>* pGlobalTimeSetting;  // 0x20
    SettingT<GameSettingCollection>* pDistanceMultSetting; // 0x28
    int eTimer;                                           // 0x30
    int eFailureTimer;                                    // 0x34
};


// src: reasoned name (holds a write lock for its scope; no lock when given none)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock)
    {
        if (pLock)
            pLock->LockForWrite();
    }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};



struct CombatManager
{
    char pad0[0x28];                     // 0x000
    CombatBlackboard* pCombatBlackboard; // 0x028
};

// src: reasoned layout (numbered stand-ins for the virtual functions in front of the two the dialogue code calls)
class Actor
{
public:
    virtual void Virtual00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void Virtual0a();
    virtual void Virtual0b();
    virtual void Virtual0c();
    virtual void Virtual0d();
    virtual void Virtual0e();
    virtual void Virtual0f();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void Virtual1a();
    virtual void Virtual1b();
    virtual void Virtual1c();
    virtual void Virtual1d();
    virtual void Virtual1e();
    virtual void Virtual1f();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void Virtual2a();
    virtual void Virtual2b();
    virtual void Virtual2c();
    virtual void Virtual2d();
    virtual void Virtual2e();
    virtual void Virtual2f();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Virtual32();
    virtual void Virtual33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void Virtual3a();
    virtual void Virtual3b();
    virtual void Virtual3c();
    virtual void Virtual3d();
    virtual void Virtual3e();
    virtual void Virtual3f();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Virtual4a();
    virtual void Virtual4b();
    virtual void Virtual4c();
    virtual void Virtual4d();
    virtual bool IsTalking() const;                          // 0x270  src: reasoned name
    virtual void Virtual4f();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void Virtual5a();
    virtual void Virtual5b();
    virtual void Virtual5c();
    virtual void Virtual5d();
    virtual void Virtual5e();
    virtual void Virtual5f();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue(bool abForce);          // 0x308  src: reasoned name

    char pad0[0x300 - sizeof(void*)];    // 0x008
    AIProcess* pCurrentProcess;          // 0x300
    char pad1[0x328 - 0x308];            // 0x308
    CombatController* pCombatController; // 0x328
};


// The combat dialogue manager: its own lock guards the shared dialogue state.  // src: PDB 1.10.155
class CombatDialogueManager
{
public:
    bool StartDialogue(Actor* apSpeaker, TESObjectREFR* apTarget, int aiDialogueType, int aiDialogueTopic,
                       TESTopicInfo* apDialogue, float afOverrideTimer) const;

protected:
    // src: PC_PDB_2019 0x1410235c0
    bool StartPlayerDialogue(TESObjectREFR* apTarget, int aiDialogueTopic, TESTopicInfo* apInfo) const;
    // src: PC_PDB_2019 0x1410237c0
    bool CheckDialogueTimer(CombatController* apController, const CombatDialogueTopicData* apTopicData,
        float afOverrideTimer) const;
    // src: PC_PDB_2019 0x1410238f0
    void SetDialogueTimer(CombatController* apController, const CombatDialogueTopicData* apTopicData,
        bool abDialogueStarted, float afDuration) const;

public:

    char pad0[4];                  // 0x000
    mutable BSReadWriteLock Lock;  // 0x004
};

extern CombatDialogueTopicData CombatDialogueTopicDataArray[]; // CombatDialogueTopicDataArray
extern CombatDialogueTopicData DetectionDialogueTopicDataArray[]; // DetectionDialogueTopicDataArray
extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatManager;            // CombatManager::pinstanceS
extern Actor* TESObjectREFR_pPlayerRefr;                    // Actor::pPlayerRefr
extern const float real_bf800000;               // -1.0f

// Starts a combat dialogue line: picks the topic entry for the dialogue type, takes the group and manager locks,
// honours the dialogue timer and reports the result.
// src: PC_PDB_2019 0x141022f20
bool CombatDialogueManager::StartDialogue(Actor* apSpeaker, TESObjectREFR* apTarget,
                   int aiDialogueType, int aiDialogueTopic, TESTopicInfo* apDialogue, float afOverrideTimer) const
{
    int dialogueResult = 0;
    CombatDialogueTopicData* pTopicData = nullptr;

    switch (aiDialogueType)
    {
    case 3:
        if ((unsigned int)(aiDialogueTopic - 25) <= 20)
            pTopicData = &CombatDialogueTopicDataArray[aiDialogueTopic - 25];
        break;
    case 5:
        if ((unsigned int)(aiDialogueTopic - 63) <= 11)
            pTopicData = &DetectionDialogueTopicDataArray[aiDialogueTopic - 63];
        break;
    }

    CombatController* pCombatController = apSpeaker->pCombatController;
    BSAutoWriteLock groupLock(pCombatController != nullptr && pTopicData != nullptr
        && ((unsigned int)(pTopicData->eTimer - 2) <= 1 || (unsigned int)(pTopicData->eFailureTimer - 2) <= 1)
            ? &pCombatController->pCombatGroup->Lock : nullptr);
    BSAutoWriteLock managerLock(pTopicData != nullptr && pTopicData->pGlobalTimeSetting != nullptr ? &Lock : nullptr);

    if (apDialogue != nullptr)
    {
        if (groupLock.pLock == nullptr
            || CheckDialogueTimer(apSpeaker->pCombatController, pTopicData, afOverrideTimer))
        {
            if (managerLock.pLock != nullptr && pTopicData != nullptr && pTopicData->pGlobalTimeSetting != nullptr)
            {
                CombatBlackboard* pBlackboard = BSTSingletonSDMBase_pinstanceS_CombatManager->pCombatBlackboard;
                if (!pBlackboard->GetValue(*pTopicData->pTimerKey).IsExpired())
                    dialogueResult = 3;
            }

            if (dialogueResult != 3)
            {
                if (apSpeaker->IsTalking())
                    apSpeaker->StopCurrentDialogue(false);

                bool bStarted;
                if (apSpeaker == TESObjectREFR_pPlayerRefr)
                    bStarted = StartPlayerDialogue(apTarget, aiDialogueTopic, apDialogue);
                else
                    bStarted = apSpeaker->pCurrentProcess->ProcessGreet(apSpeaker, apDialogue->pParentTopic, apDialogue,
                                             false, false, false, false);

                dialogueResult = bStarted ? 7 : 6;
            }
        }
        else
        {
            dialogueResult = 2;
        }
    }

    bool bDialogueStarted = dialogueResult == 7;
    SetDialogueTimer(apSpeaker->pCombatController, pTopicData, bDialogueStarted, real_bf800000);

    if (dialogueResult == 7 && pTopicData != nullptr && pTopicData->pGlobalTimeSetting != nullptr)
    {
        SettingT<GameSettingCollection>* pGlobalSetting = pTopicData->pGlobalTimeSetting;
        CombatManager* pCombatManager = BSTSingletonSDMBase_pinstanceS_CombatManager;
        pCombatManager->pCombatBlackboard->Set(*pTopicData->pTimerKey, AITimer(AITimer_fTimer, pGlobalSetting->uValue.f));
    }

    return bDialogueStarted;
}
}   // namespace ns_CombatDialogueManager_StartDialogue_TESTopicInfo

// @f4 0x1410235c0  game/ai/combat/CombatDialogueManager.cpp:305
namespace ns_CombatDialogueManager_StartPlayerDialogue {
class DialogueItem;
class PlayerCharacter;
class TESQuest;
class TESTopic;
class TESTopicInfo;

template <>
class NiPointer<PlayerCharacter>
{
public:
    PlayerCharacter* m_pObject;
};

enum ACTOR_SOUND_HANDLE
{
    ACTOR_SOUND_HANDLE_DIALOGUE = 0
};

enum DIALOGUE_SUBTYPE
{
    DST_MISC_OUT_OFF_BREATH_SOUND = 110
};

enum TOPIC_INFO_RESULT_SCRIPT
{
    TIRS_BEGIN = 0
};




class DialogueItem
{
public:
    DialogueItem();
    ~DialogueItem();
    DialogueResponse* GetCurrentResponse() const;
    void RunResult(TOPIC_INFO_RESULT_SCRIPT aeResult, bool abFlag);

    BSTArray<DialogueResponse*, BSTArrayHeapAllocator> lResponses;  // 0x00
    TESTopicInfo* pInfo;                                            // 0x18
    TESTopic* pTopic;                                               // 0x20
    TESQuest* pQuest;                                               // 0x28
    TESObjectREFR* pSpeaker;                                        // 0x30
    unsigned int CurrentResponse;                                   // 0x38
    bool bEndResponse;                                              // 0x3c
    bool bCanSkip;                                                  // 0x3d
    bool bSubtitle;                                                 // 0x3e
};

class TESTopic
{
public:
    bool InitDialogueItem(
        DialogueItem& arItem,
        TESObjectREFR* apSpeaker,
        TESObjectREFR* apTarget,
        TESTopicInfo* apInfo,
        TESTopic* apTopic,
        BSSimpleList<DialogueItem*>* apList);
};

class TESTopicInfo : public TESForm
{
public:
    BGSSoundOutput* GetSoundOutputModel() const;

    TESTopic* pParentTopic;  // 0x20
};

class PlayerCharacter : public Actor
{
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void StopCurrentDialogue(bool abEndScene);

private:
    char pad_0490[0x96d];  // 0x490..0xdfd

public:
    unsigned char bForceQuestTargetRepath : 1;  // 0xdfd bit 0
    unsigned char bSpeaking : 1;                // 0xdfd bit 1
};

extern NiPointer<PlayerCharacter> pPlayer;

// Out-of-line Actor / AIProcess methods not yet declared in Actor.h / AIProcess.h
float Actor_GetStaminaPercentage(Actor* apActor);
void Actor_HeavyBreath(Actor* apActor, DIALOGUE_SUBTYPE aeSubtype, bool abFlag);
float Actor_SpeakSoundFunction(
    Actor* apActor,
    const char* apSound,
    BSSoundHandle& arHandle,
    BGSKeyword* apKeyword,
    int aiLength,
    bool abFlag,
    BGSSoundOutput* apOutput,
    bool abForceSubtitle,
    bool abUnk2,
    bool abUnk3);
const BSSoundHandle& AIProcess_GetSoundHandle(AIProcess* apProcess, ACTOR_SOUND_HANDLE aeHandle);

class CombatDialogueManager : public BSTSingletonSDM<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    BSReadWriteLock Lock;  // 0x04

protected:
    bool StartPlayerDialogue(TESObjectREFR* apTarget, int aiDialogueTopic, TESTopicInfo* apTopicInfo) const;
};

// src: PC_PDB_2019 0x1410235c0
bool CombatDialogueManager::StartPlayerDialogue(
    TESObjectREFR* apTarget,
    int aiDialogueTopic,
    TESTopicInfo* apTopicInfo) const
{
    bool bStarted = false;

    if ((aiDialogueTopic == 25 || aiDialogueTopic == 26) && !(Actor_GetStaminaPercentage(pPlayer.m_pObject) > 0.0f))
    {
        Actor_HeavyBreath(pPlayer.m_pObject, DST_MISC_OUT_OFF_BREATH_SOUND, false);
        bStarted = true;
    }
    else
    {
        TESTopic* pTopic = apTopicInfo->pParentTopic;
        DialogueItem voice;

        if (pTopic->InitDialogueItem(voice, pPlayer.m_pObject, apTarget, apTopicInfo, pTopic, 0))
        {
            DialogueResponse* pResponse = voice.GetCurrentResponse();

            if (pResponse)
            {
                pPlayer.m_pObject->StopCurrentDialogue(false);
                pPlayer.m_pObject->bSpeaking = 1;

                // Q14: naming pProcess keeps the second pPlayer reload in rax instead of coalescing with rcx
                AIProcess* pProcess = pPlayer.m_pObject->pCurrentProcess;
                BSSoundHandle pSoundHandlePointer = AIProcess_GetSoundHandle(pProcess, ACTOR_SOUND_HANDLE_DIALOGUE);

                // Q14: explicit locals preserve the original evaluation order of SpeakSoundFunction arguments
                BGSKeyword* pKeyword = pResponse->pAnimFaceArchType;
                const char* pSound = pResponse->strVoice.QString();
                Actor* pActor = pPlayer.m_pObject;
                BGSSoundOutput* pOutput = apTopicInfo->GetSoundOutputModel();
                int iLength = static_cast<int>(pResponse->cText.QLength());

                Actor_SpeakSoundFunction(
                    pActor,
                    pSound,
                    pSoundHandlePointer,
                    pKeyword,
                    iLength,
                    false,
                    pOutput,
                    false,
                    false,
                    false);

                voice.RunResult(TIRS_BEGIN, false);
                bStarted = true;
            }
        }
    }

    return bStarted;
}
}   // namespace ns_CombatDialogueManager_StartPlayerDialogue

// @f4 0x142ab8b40  game/ai/combat/CombatDialogueManager.cpp:63
namespace ns_init_bDebugCombatDialogue {
// src: PC_PDB_2019 0x142ab8b40: bDebugCombatDialogue. One definition, two functions: its dynamic initializer 0x142ab8b40 and its atexit
// destructor 0x142bea3d0.
SettingT<INISettingCollection> bDebugCombatDialogue("bDebugCombatDialogue:Combat", false);
}   // namespace ns_init_bDebugCombatDialogue

// @f4 0x142ab8ba0  game/ai/combat/CombatDialogueManager.cpp:62
namespace ns_init_bDisableCombatDialogue {
// src: PC_PDB_2019 0x142ab8ba0: bDisableCombatDialogue. One definition, two functions: its dynamic initializer 0x142ab8ba0 and its atexit
// destructor 0x142bea410.
SettingT<INISettingCollection> bDisableCombatDialogue("bDisableCombatDialogue:Combat", false);
}   // namespace ns_init_bDisableCombatDialogue

// @f4 0x142bea3d0
namespace ns_atexit_bDebugCombatDialogue {
// src: PC_PDB_2019 0x142ab8b40: bDebugCombatDialogue. One definition, two functions: its dynamic initializer 0x142ab8b40 and its atexit
// destructor 0x142bea3d0.
SettingT<INISettingCollection> bDebugCombatDialogue("bDebugCombatDialogue:Combat", false);
}   // namespace ns_atexit_bDebugCombatDialogue

// @f4 0x142bea410
// src: PC_PDB_2019 0x142ab8ba0: bDisableCombatDialogue. One definition, two functions: its dynamic initializer 0x142ab8ba0 and its atexit
// destructor 0x142bea410.
SettingT<INISettingCollection> bDisableCombatDialogue("bDisableCombatDialogue:Combat", false);
