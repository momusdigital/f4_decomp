// src/f4staging/f4blk_141020000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "AIProcess.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSTSingletonSDM.h"
#include "NiPointer_NiTexture.h"
#include "TESForm.h"

// @f4 0x1410235c0
namespace f4m_1410235c0 {
class BGSSoundOutput;
class DialogueItem;
class DialogueResponse;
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

class BSFixedStringCS : public BSFixedString
{
public:
    unsigned int QLength() const;
};

class DialogueResponse
{
public:
    BSFixedStringCS cText;          // 0x00
    BGSKeyword* pAnimFaceArchType;  // 0x08
    unsigned short uiPercent;       // 0x10
    BSFixedString strVoice;         // 0x18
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
float FUN_140d7a1c0(Actor* apActor);
void FUN_140d94090(Actor* apActor, DIALOGUE_SUBTYPE aeSubtype, bool abFlag);
float FUN_140d92090(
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
const BSSoundHandle& FUN_140e3cb10(AIProcess* apProcess, ACTOR_SOUND_HANDLE aeHandle);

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

    if ((aiDialogueTopic == 25 || aiDialogueTopic == 26) && !(FUN_140d7a1c0(pPlayer.m_pObject) > 0.0f))
    {
        FUN_140d94090(pPlayer.m_pObject, DST_MISC_OUT_OFF_BREATH_SOUND, false);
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
                BSSoundHandle pSoundHandlePointer = FUN_140e3cb10(pProcess, ACTOR_SOUND_HANDLE_DIALOGUE);

                // Q14: explicit locals preserve the original evaluation order of SpeakSoundFunction arguments
                BGSKeyword* pKeyword = pResponse->pAnimFaceArchType;
                const char* pSound = pResponse->strVoice.QString();
                Actor* pActor = pPlayer.m_pObject;
                BGSSoundOutput* pOutput = apTopicInfo->GetSoundOutputModel();
                int iLength = static_cast<int>(pResponse->cText.QLength());

                FUN_140d92090(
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
}   // namespace f4m_1410235c0
