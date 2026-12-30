#include "f4_common.h"
#include "AITimer.h"
#include "Actor.h"
#include "ActorPackage.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSFaceGenAnimationData.h"
#include "types/BGSSoundOutput.h"
#include "types/BGSListForm.h"
#include "types/CachedValues.h"

class TESBoundObject;
class TESQuest;
class TESTopic;
class VoiceSound;
struct MiddleLowProcessData;
struct ObjectstoAcquire;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

// src: PC_PDB_2019 0x141b42850
class BSFixedStringCS : public BSFixedString
{
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& arString);
};

// src: PC_PDB_2019 0x14042d1b0, 0x140622bf0
class TESTopicInfo
{
public:
    bool QHasCustomOutputModel() const;
    BGSSoundOutput* GetSoundOutputModel() const;
};

// src: PC_PDB_2019 0x140e51fc0, 0x140e495d0
class DialogueResponse
{
public:
    BSFixedStringCS cText;
    uint64_t pAnimFaceArchType;
    uint64_t unk10;
    uint64_t strVoice_pData;
    uint64_t pSpeakerIdle;
    uint64_t pListenIdle;
    VoiceSound* pVoiceSound;
};

// src: PC_PDB_2019 0x140e51fc0
class DialogueItem
{
public:
    DialogueResponse* GetCurrentResponse() const; // src: PC_PDB_2019 0x140ca0c20

    BSTArray<DialogueResponse*, BSTArrayHeapAllocator> lResponses;
    TESTopicInfo* pInfo;
    TESTopic* pTopic;
    TESQuest* pQuest;
    TESObjectREFR* pSpeaker;
    unsigned int CurrentResponse;
    bool bEndResponse;
    bool bCanSkip;
    bool bSubtitle;
};

// src: PC_PDB_2019 0x140e51fc0
struct MiddleHighProcessData
{
    unsigned char unk000[0x3c8];
    BSFaceGenAnimationData* pFaceAnimationData;
};

// src: PC_PDB_2019 0x140e51fc0
struct HighProcessData
{
    unsigned char unk000[0x2e0];
    BSFixedStringCS strVoiceSubtitle;
    unsigned char unk2e8[0x3c4 - 0x2e8];
    ReferenceHandle hGreetActor;
    unsigned char unk3c8[0x438 - 0x3c8];
    DialogueItem* pGreetTopic;
};

// src: PC_PDB_2019 0x140e51fc0 (same layout as include/AIProcess.h; declared here for private ProcessResponse)
class AIProcess
{
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed;
    float fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer;
    float fDeathTime;
    float fTrackedDamage;
    TESBoundObject* pItemBeingUsed;
    AITimer fCombatDelayTimer;
    ReferenceHandle hFollowTarget;
    ReferenceHandle hTarget;
    ReferenceHandle hGenericLocation;
    ReferenceHandle hGenericSecondLocation;
    BGSListForm* pTargetFormList;
    unsigned int CurrentSpeakingTopicID;
    ReferenceHandle hPatrolLocation;
    ReferenceHandle hIdleTarget;
    short sFormListNumb;
    unsigned char ucLowProcessFlags;
    unsigned char ucProcessLevel;
    bool bSkippedTimeStampForPathing;
    bool bIgnoringCombat;
    bool bEndAlarmOnActor;
    bool bEscortingPlayer;
    bool bUpdateEditorDeadModel;
    bool bEditorDeadActive;
    bool InitializingPosition;

    void SetSpeakingTopic(TESTopic* apTopic); // src: PC_PDB_2019 0x140e2b7b0
    void PlayVoiceFile(DialogueResponse* apResponse, Actor* apActor, BGSSoundOutput* apSoundOutput, bool abSkip); // src: PC_PDB_2019 0x140e495d0

private:
    void ProcessResponse(DialogueItem* apVoice, Actor* apActor, Actor* apTarget);
};

ReferenceHandle* TESObjectREFR_GetHandle(TESObjectREFR* apReference, ReferenceHandle* apHandle); // src: PC_PDB_2019 TESObjectREFR::GetHandle
void PlaySoundFile(HighProcessData& arHigh, DialogueResponse* apResponse, Actor* apActor,
                   BSFaceGenAnimationData* apFaceAnimationData); // src: PC_PDB_2019 0x140e63220

// src: PC_PDB_2019 0x140e51fc0
void AIProcess::ProcessResponse(DialogueItem* apVoice, Actor* apActor, Actor* apTarget)
{
    if (!pHigh)
        return;

    // Q14: __restrict models the original build's interprocedural knowledge that
    // QHasCustomOutputModel does not modify apVoice->pInfo, so apVoice->pInfo is
    // CSE'd during coloring (pushing apActor to r14 and pSoundOutput to r15) and
    // rematerialized from [rbx+0x18] afterwards.
    DialogueItem* __restrict pVoice = apVoice;

    pHigh->pGreetTopic = pVoice;
    if (!pVoice)
        return;

    if (pVoice->GetCurrentResponse())
    {
        const BSFixedStringCS& strText = pVoice->GetCurrentResponse()->cText;
        if (HighProcessData* pVoiceHigh = pHigh)
            pVoiceHigh->strVoiceSubtitle = strText;
    }

    if (apTarget)
    {
        const bool bDisabled = (static_cast<unsigned char>(apTarget->iFormFlags >> 11) & 1) != 0;
        if (!bDisabled)
        {
            if (AIProcess* pTargetProcess = apTarget->pCurrentProcess)
            {
                ReferenceHandle handle;
                const ReferenceHandle& hSpeaker = *TESObjectREFR_GetHandle(apActor, &handle);
                if (HighProcessData* pTargetHigh = pTargetProcess->pHigh)
                    pTargetHigh->hGreetActor = hSpeaker;
            }
        }
    }

    DialogueResponse* pResponse = pVoice->GetCurrentResponse();
    if (!pResponse)
        return;

    if (pResponse->pVoiceSound)
    {
        PlaySoundFile(*pHigh, pResponse, apActor, pMiddleHigh->pFaceAnimationData);
    }
    else
    {
        unsigned int uiActorFlags;
        memcpy(&uiActorFlags, apActor->m_uFlags, sizeof(uiActorFlags));
        if ((static_cast<unsigned char>(uiActorFlags >> 7) & 1) != 0)
        {
            BGSSoundOutput* pSoundOutput = nullptr;
            if (pVoice->pInfo->QHasCustomOutputModel())
                pSoundOutput = pVoice->pInfo->GetSoundOutputModel();

            SetSpeakingTopic(pVoice->pTopic);
            PlayVoiceFile(pResponse, apActor, pSoundOutput, false);
        }
    }
}
