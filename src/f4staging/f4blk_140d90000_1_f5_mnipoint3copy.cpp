// src/f4staging/f4blk_140d90000_1_f5_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPointer.h"
#include "Setting.h"
#include "WEAPON_STATE.h"

// @f4 0x140d91410
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140d91410 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class Actor;
class AIProcess;
class BGSDialogueBranch;
class BGSScene;
class BGSSoundDescriptorForm;
class BGSKeyword;
class BGSSoundOutput;
class BSAudioManager;
class BGSLocation;
class DialogueItem;
class DialogueResponse;
class HandleManager;
class LipSynchAnim;
class MenuTopicManager;
class PlayerActor;
class PlayerCamera;
class TESTopic;
class TESTopicInfo;
class TESIdleForm;
class ViewCasterBase;

enum ACTOR_SOUND_HANDLE
{
    ACTOR_SOUND_HANDLE_0 = 0
};

enum DIALOGUE_TYPE
{
    DIALOGUE_TYPE_7 = 7
};

enum DIALOGUE_SUBTYPE
{
    DIALOGUE_SUBTYPE_75 = 0x75
};

namespace BSStringPool
{
    class Entry;
}

class BSFixedStringCS
{
public:
    BSStringPool::Entry* pData;   // 0x0
    unsigned int QLength() const;
};

class BSSoundHandle
{
public:
    void Clear() { iSoundID = 0xffffffff; bAssumeSuccess = false; eState = 0; }
    unsigned int iSoundID;        // 0x0
    bool bAssumeSuccess;          // 0x4
    unsigned char eState;         // 0x5
    unsigned char unknown006[2];
    unsigned __int64 GetDuration() const;
    bool IsReady() const;
};

template<class TReferencedType, class THandleType> class BSPointerHandle : public THandleType
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& rhs) : THandleType(rhs) {}
    BSPointerHandle& operator=(const BSPointerHandle& rhs) { this->iBits = rhs.iBits; return *this; }
};

// The handle manager's table entry: the entry's handle bits, then the object.
struct BSHandleEntry
{
    unsigned int iHandleEntryBits;
    BSHandleRefObject* pPointer;
};
extern BSHandleEntry DAT_1438cd030[];

template<class TReferencedType, class TManagerType> class BSPointerHandleManagerInterface
{
public:
    typedef TReferencedType ObjectType;
    typedef BSPointerHandle<TReferencedType, BSUntypedPointerHandle<21,5> > H;
    static bool GetSmartPointer(const BSPointerHandle<TReferencedType, BSUntypedPointerHandle<21,5> >& handle, NiPointer<TReferencedType>& spTarget);
};

// Q14: stand-in body of the out-of-line handle look-up (it only reads the handle and writes the pointer)
template<class TReferencedType, class TManagerType>
bool BSPointerHandleManagerInterface<TReferencedType, TManagerType>::GetSmartPointer(const BSPointerHandle<TReferencedType, BSUntypedPointerHandle<21,5> >& handle, NiPointer<TReferencedType>& spTarget)
{
    const unsigned int uiBits = handle.iBits;
    if (uiBits)
    {
        const unsigned int uiIndex = uiBits & 0x1fffff;
        const unsigned int uiAge = uiBits & 0x3e00000;
        BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
        spTarget = static_cast<TReferencedType*>(rEntry.pPointer);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != uiAge || (spTarget->m_uiRefCount >> 11) != uiIndex)
            spTarget = 0;
    }
    else
    {
        spTarget = 0;
    }
    return spTarget != 0;
}

class TESObjectREFR;

// The smart pointer that looks its object up from a handle on construction.
template<class HandleManagerInterface> class BSPointerHandleSmartPointer : public NiPointer<typename HandleManagerInterface::ObjectType>
{
public:
    typedef typename HandleManagerInterface::H H;
    BSPointerHandleSmartPointer(const H& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    float GetDistanceSqFromPoint(const NiPoint3& point) const;
    char unknown030[0x110 - 0x30];
};

class DialogueResponse
{
public:
    BSFixedStringCS cText;                          // 0x0
    BGSKeyword* pAnimFaceArchType;                  // 0x8
    unsigned short uiPercent;                       // 0x10
    char unknown012[0x18 - 0x12];
    BSFixedString strVoice;                         // 0x18
    TESIdleForm* pSpeakerIdle;                      // 0x20
    TESIdleForm* pListenIdle;                       // 0x28
    BGSSoundDescriptorForm* pVoiceSound;            // 0x30
    bool bUseEmotion;                               // 0x38
    bool bSoundLip;                                 // 0x39
    bool bEndonSceneEnd;                            // 0x3a
    char unknown03b[0x40 - 0x3b];
};

class TESTopicInfo
{
public:
    char unknown000[0x44];
    unsigned short unknown44;                       // 0x44 (TOPIC_INFO_DATA flags)
    char unknown046[0x50 - 0x46];
    BGSScene* GetScene() const;
    bool GetDataBit(unsigned int uiBitNumber) const { return ((unknown44 >> uiBitNumber) & 1) != 0; }   // Q14: stand-in flag accessor
};

class DialogueItem
{
public:
    char unknown000[0x18];
    TESTopicInfo* pInfo;                            // 0x18
    char unknown020[0x38 - 0x20];
    unsigned int CurrentResponse;                   // 0x38
    bool bEndResponse;                              // 0x3c
    bool bCanSkip;                                  // 0x3d
    bool bSubtitle;                                 // 0x3e
    char unknown03f;
    DialogueResponse* GetCurrentResponse() const;
    bool QOnLastResponse() const;
};

class ActorMover
{
public:
    virtual ~ActorMover();
    Actor* pActor;                                  // 0x8
    bool IsPathing() const;
};

class BGSScene
{
public:
    char unknown000[0x28];
    unsigned int m_uFlags;                          // 0x28
    char unknown02c[0xb0 - 0x2c];
    BGSScene* pTemplateScene;                       // 0xb0
    unsigned int uiFlags;                           // 0xb8
    char unknown0bc[0xd8 - 0xbc];
    float fMaxREFDistanceCenter;                    // 0xd8
    char unknown0dc[0xe8 - 0xdc];
    float GetMaxDialogueDistanceRaw() const;
    BGSScene* QTemplateScene() { BGSScene* pTemplate = pTemplateScene; return pTemplate ? pTemplate : this; }   // Q14: stand-in accessor
    bool QFlag6() const { return ((uiFlags >> 6) & 1) != 0; }   // Q14: stand-in flag accessor
    bool QTemplateFlag6() const { return pTemplateScene ? pTemplateScene->QFlag6() : QFlag6(); }   // Q14: stand-in flag accessor through the template scene
    bool GetBit(unsigned int uiBitNumber) const { return ((m_uFlags >> uiBitNumber) & 1) != 0; }
    bool DisplayPlayerSpeechChallenge();
    void SetPlayerWalkAway(bool bWalkAway);
};

class MenuTopicManager
{
public:
    char unknown000[0x28];
    float fReLookTimer;                             // 0x28
    float fNotInMenuTimer;                          // 0x2c
    float fRestartMenuOnFocus;                      // 0x30
    float fMenuStart;                               // 0x34
    float fButtonShowTimer;                         // 0x38
    NiPoint3 CenterPoint;                           // 0x3c
    unsigned int uiNumRefsInScene;                  // 0x48
    bool bMenuOpen;                                 // 0x4c
    bool bShutMenu;                                 // 0x4d
    bool bCanSkip;                                  // 0x4e
    bool bShuttingDown;                             // 0x4f
    bool bMenuSlow;                                 // 0x50
    bool bDoneFOV;                                  // 0x51
    bool bLeaveMenuOpen;                            // 0x52
    bool bShowhelpbutton;                           // 0x53
    bool bNeedEnterDialogueAction;                  // 0x54
    bool bAllowInput;                               // 0x55
    bool b3rdPersonCameraReady;                     // 0x56
    bool bSpeechChallengeAlwaysSucceed;             // 0x57
    bool bSpeechChallengeAlwaysFail;                // 0x58
    bool overSceneActor;                            // 0x59
    bool bForceCameraRotationonStart;               // 0x5a
    char unknown05b[0x60 - 0x5b];
    void ComputeCenterPoint();
    NiPoint3 QCenterPoint() { return CenterPoint; }
    TESObjectREFR* GetActorIsInDialogue();
    void SetCanSkip(bool bCanSkip);
    void UpdateOutofDialogueMenuTimer();
    void SetOutofDialogueMenuTimer(float fTimer);
    bool Initialize(TESObjectREFR* apSpeaker, bool bFormal, TESTopicInfo* apInfo, bool bFormal2);
    void SpeakerShutMenu(TESObjectREFR* apSpeaker, BGSScene* apScene, bool bFormal);
};

class ViewCasterBase
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > QActivatePickRef() const;
};

class PlayerCamera
{
private:
    bool QCameraEquals(unsigned int uiCamera) const;
    friend class Actor;
};

class BSAudioManager
{
public:
    char unknown000[0x20c];
    unsigned int unknown20c;                        // 0x20c
};

class AIProcess
{
public:
    char unknown000[0xdf];
    unsigned char ucProcessLevel;                   // 0xdf
    char unknown0e0[0xe8 - 0xe0];
    int QProcessLevel() const { return ucProcessLevel; }   // Q14: stand-in level accessor
    DialogueItem* GetGreetingInfo();
    void SetGreetingFlag(bool bFlag);
    void ClearLipAnim(Actor* apActor);
    void SetDialogHeadTrackTarget(Actor* apActor, TESObjectREFR* apTarget);
    const LipSynchAnim* GetLipAnim() const;
    bool GetLipFileFailed() const;
    float GetAwarePlayerTimer() const;
    void ModAwarePlayerTimer(float fTimer);
    const BSSoundHandle& GetSoundHandle(ACTOR_SOUND_HANDLE eHandle) const;
    bool GetGreetingFlag() const;
    bool ProcessGreet(Actor* apActor, TESTopic* apTopic, TESTopicInfo* apInfo, bool bFormal, bool bFormal2, bool bFormal3, bool bFormal4);
    bool ProcessGreet(Actor* apActor, DIALOGUE_TYPE eType, DIALOGUE_SUBTYPE eSubType, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool bFormal, bool bFormal2, bool bFormal3, bool bFormal4);
    void SetAwarePlayerTimer(float fTimer);
    void PlayQueuedGreeting(Actor* apActor);
    bool GetGreetingsQueued() const;
    bool GetPickNewIdle() const;
};

// Q14: stand-in for the engine's flag word with bit-number accessors
template<class T, class TOwner> class NiTFlags
{
public:
    bool GetBit(unsigned int uiBitNumber) const { return ((m_uFlags >> uiBitNumber) & 1) != 0; }
    void SetBit(bool bBit, unsigned int uiBitNumber) { if (bBit) m_uFlags |= (1u << uiBitNumber); else m_uFlags &= ~(1u << uiBitNumber); }
    T m_uFlags;
};

class Actor : public TESObjectREFR
{
public:
    // primary vtable slots 74..274 (slots before these are TESForm's), from the class layout
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual bool IsTalking() const;                 // slot 78 (0x270)
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual BGSScene* GetCurrentScene() const;      // slot 92 (0x2e0)
    virtual void SetCurrentScene(BGSScene* apScene); // slot 93 (0x2e8)
    virtual bool UpdateInDialogue(DialogueResponse* apResponse, bool bFormal); // slot 94 (0x2f0)
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void StopCurrentDialogue(bool bFormal); // slot 97 (0x308)
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7a0();
    virtual void unknown7a8();
    virtual void unknown7b0();
    virtual void unknown7b8();
    virtual void unknown7c0();
    virtual void unknown7c8();
    virtual void unknown7d0();
    virtual void unknown7d8();
    virtual void unknown7e0();
    virtual void unknown7e8();
    virtual void unknown7f0();
    virtual void unknown7f8();
    virtual void unknown800();
    virtual void unknown808();
    virtual void unknown810();
    virtual void unknown818();
    virtual void unknown820();
    virtual void unknown828();
    virtual void unknown830();
    virtual void unknown838();
    virtual void unknown840();
    virtual void unknown848();
    virtual void unknown850();
    virtual void unknown858();
    virtual void unknown860();
    virtual void unknown868();
    virtual void unknown870();
    virtual void unknown878();
    virtual void unknown880();
    virtual void unknown888();
    virtual void SetSpeakingDone(bool bDone);       // slot 274 (0x890)

    bool GetBit(unsigned int uiBitNumber) const { return m_uFlags.GetBit(uiBitNumber); }
    void SetBit(bool bBit, unsigned int uiBitNumber) { m_uFlags.SetBit(bBit, uiBitNumber); }
    int GetCurrentProcessLevel() const { return pCurrentProcess ? pCurrentProcess->QProcessLevel() : 4; }   // Q14: stand-in level accessor (no process counts as the lowest level)
    ActorMover* GetCurrentActorMover() const;
    BSSoundHandle PlayASound(const BGSSoundDescriptorForm& sound, bool bFormal);
    float SpeakSoundFunction(const char* pcSoundFile, BSSoundHandle& handle, BGSKeyword* apKeyword, int iLength, bool bFormal, BGSSoundOutput* apOutput, bool bFormal2, bool bFormal3, bool bFormal4);
    TESTopicInfo* GetForceGreetTopic();
    void ForceGreetPlayer(TESTopicInfo* apInfo);
    void PlayListenIdle(TESIdleForm* apIdle);

    char unknown110[0x134 - 0x110];
    unsigned int bReanimating : 1;                  // 0x134 (ActorState flags)
    unsigned int nWeaponState : 3;
    unsigned int nActorStateRest : 28;
    WEAPON_STATE GetWeaponState() const { return static_cast<WEAPON_STATE>(nWeaponState); }
    bool IsWeaponDrawn() const { return GetWeaponState() >= 3; }   // Q14: stand-in state accessor
    char unknown138[0x2d0 - 0x138];
    NiTFlags<unsigned int, Actor> m_uFlags;         // 0x2d0
    float fUpdateTargetTimer;                       // 0x2d4
    NiPoint3 EditorLocCoord;                        // 0x2d8
    NiPoint3 EditorLocRot;                          // 0x2e4
    TESForm* pEditorLocForm;                        // 0x2f0
    BGSLocation* pEditorLocation;                   // 0x2f8
    AIProcess* pCurrentProcess;                     // 0x300
    char unknown308[0x38c - 0x308];
    float fVoiceTimer;                              // 0x38c
    float fVoiceLengthTotal;                        // 0x390
    char unknown394[0x440 - 0x394];
    unsigned int uiMoreFlags;                       // 0x440
    char unknown444[0x490 - 0x444];
};

class PlayerActor : public Actor
{
public:
    char unknown490[0xe00 - 0x490];
    unsigned char unknownE00;                       // 0xe00
    char unknownE01[7];
};

namespace DialogueMenuUtils
{
    void CloseMenu();
}

extern Setting DAT_14372c580;
extern float DAT_142c4b198;
extern float DAT_142c48d60;
extern Setting DAT_14371b520;
extern float DAT_142c4b194;
extern float DAT_142c4b1f0;
extern float DAT_145b5b6d0;
extern Setting DAT_14371b550;
extern Setting DAT_14371b598;
extern float DAT_142c48d68;
extern Setting DAT_14371b658;
extern Setting DAT_14371b508;
extern Setting DAT_14372c028;
extern Setting DAT_14372c010;
extern Setting DAT_1437926e0;
extern Setting DAT_143792668;
extern MenuTopicManager* DAT_1458ceb30;
extern NiPointer<PlayerActor> DAT_145aa4388;
extern ViewCasterBase* DAT_1458e2b30;
extern PlayerCamera* DAT_1458ceb28;

BSAudioManager* FUN_141ac9a70();                    // BSAudioManager::QInstance
bool FUN_141ac81f0(const BSSoundHandle* handle);    // BSSoundHandle::IsValid
void FUN_140e3ce90(AIProcess* apProcess, float fTimer); // AIProcess::SetGreetingTimer
bool FUN_1402c21f0(BGSScene* apScene);              // BGSScene::QPlayerDialogueScene
float FUN_140e3ce70(AIProcess* apProcess);          // AIProcess::GetGreetingTimer

// src: PC_PDB_2019 0x140d91410
bool Actor::UpdateInDialogue(DialogueResponse* apResponse, bool __formal)
{
    bool bResult = false;   // Q14: returned at the end, set when the speech line is accepted (the PDB lists no such local)
    BSSoundHandle phan;
    if (!pCurrentProcess)
    {
        DAT_1458ceb30->SpeakerShutMenu(this, 0, true);
    }
    else
    {
    float fVoiceScale = DAT_14372c580.Float();
    bool bItemCanSkip = false;
    bool bUsePercent = true;
    DialogueItem* pItem = pCurrentProcess->GetGreetingInfo();
    if (pItem && pItem->GetCurrentResponse() && pCurrentProcess)
    {
        DialogueItem* pItem2 = pCurrentProcess->GetGreetingInfo();
        if (pItem2)
        {
            DialogueResponse* pResponse2 = pItem2->GetCurrentResponse();
            if (pResponse2 && pResponse2->uiPercent)
            {
                bUsePercent = false;
                fVoiceScale = (float)pResponse2->uiPercent * DAT_142c4b198;
            }
        }
    }

    if (fVoiceTimer > 0.0f)
    {
        if (fVoiceTimer < fVoiceLengthTotal - fVoiceLengthTotal * fVoiceScale)
        {
            if (!bUsePercent || (pItem && pItem->QOnLastResponse()))
            {
                if (pItem)
                    pItem->bCanSkip = true;
                bItemCanSkip = true;
            }
        }
    }

    if (GetCurrentActorMover()->IsPathing())
        DAT_1458ceb30->ComputeCenterPoint();

    bool bMoreFlagsBit7 = ((uiMoreFlags >> 7) & 1) != 0;   // Q14: materialised flag bit for the challenge test (the PDB lists no such local)
    if (!bMoreFlagsBit7 && !DAT_145aa4388->IsTalking() && !DAT_1458ceb30->bCanSkip)
    {
        bool bAudioFlagBit = ((FUN_141ac9a70()->unknown20c >> 5) & 1) != 0;   // Q14: materialised audio flag bit (the PDB lists no such local)
        if (!bAudioFlagBit)
        {
            if (this != DAT_1458ceb30->GetActorIsInDialogue())
                goto challenge_done;
            if (pItem)
            {
                if (pItem->pInfo->GetDataBit(6))
                    goto challenge_done;
                if (!pItem->bCanSkip && !bItemCanSkip)
                    goto challenge_done;
            }
        }

        if (DAT_1458ceb30->bCanSkip)
            goto challenge_done;
        bool bAudioFlagBitAgain = ((FUN_141ac9a70()->unknown20c >> 5) & 1) != 0;   // Q14: materialised audio flag bit (the PDB lists no such local)
        if (!bAudioFlagBitAgain && pItem && !pItem->bCanSkip && bUsePercent)
            goto challenge_done;
        if (pItem && pItem->pInfo && pItem->pInfo->GetScene())
            goto challenge_done;

        BGSScene* pScene = DAT_145aa4388->GetCurrentScene();
        if (!bUsePercent && pScene)
            pScene->uiFlags |= 0x400;
        if (pScene)
        {
            if (pScene->DisplayPlayerSpeechChallenge())
            {
                DAT_1458ceb30->SetCanSkip(true);
                if (pItem)
                    pItem->bCanSkip = true;
            }
            else
                pScene->uiFlags &= 0xfffffbff;
        }

    challenge_done:
        ;
    }

    bool bPlaySpeech = true;   // Q14: cleared once a voice sound is playing, so the speech line is skipped (the PDB lists no such local)
    phan.Clear();
    if (apResponse && pCurrentProcess)
    {
        pCurrentProcess->SetGreetingFlag(false);
        pCurrentProcess->ClearLipAnim(this);
        pCurrentProcess->SetDialogHeadTrackTarget(this, DAT_145aa4388);

        if (!pCurrentProcess->GetLipAnim() && !pCurrentProcess->GetLipFileFailed())
        {
            if (pCurrentProcess->GetAwarePlayerTimer() > DAT_142c48d60)
                pCurrentProcess->ModAwarePlayerTimer(DAT_14371b520.Float() - pCurrentProcess->GetAwarePlayerTimer());
            else
                pCurrentProcess->ModAwarePlayerTimer(DAT_14371b520.Float());

            if (apResponse->pVoiceSound)
            {
                BSSoundHandle handle = PlayASound(*apResponse->pVoiceSound, true);
                unsigned __int64 uiDuration = handle.GetDuration();
                float fSeconds = (float)uiDuration * DAT_142c4b194;
                bPlaySpeech = false;
                fVoiceTimer = fSeconds;
                fVoiceLengthTotal = fSeconds;
                SetBit(false, 7);
                SetSpeakingDone(false);
            }

            SetBit(apResponse->bUseEmotion, 29);
        }

        if (bPlaySpeech && GetBit(7) && GetBit(8))
        {
            bool bSoundLipValue = apResponse->bSoundLip;   // Q14: the speech call's arguments named as locals, in the order the game loads them (the PDB lists no such locals)
            BGSKeyword* pArchType = apResponse->pAnimFaceArchType;
            bool bLipEnabled = DAT_1437926e0.uValue.b;
            const char* pcVoiceText = apResponse->strVoice.QString();
            unsigned int uiTextLength = apResponse->cText.QLength();
            float fSpeakResult = SpeakSoundFunction(pcVoiceText, phan, pArchType, (int)uiTextLength, true, 0, bLipEnabled, bSoundLipValue, false);
            BSSoundHandle handle = pCurrentProcess->GetSoundHandle(ACTOR_SOUND_HANDLE_0);
            if (!bLipEnabled || pCurrentProcess->GetLipAnim() || pCurrentProcess->GetLipFileFailed() || fSpeakResult == DAT_142c4b1f0 || (FUN_141ac81f0(&handle) && handle.IsReady()))
            {
                SetBit(false, 8);
                bResult = true;
            }
        }
    }
    else
    {
        if (GetBit(12) && !DAT_1458ceb30->bMenuOpen)
        {
            if (pCurrentProcess->GetGreetingFlag())
            {
                pCurrentProcess->ProcessGreet(this, 0, 0, false, false, false, false);
                goto greeting_done;
            }
            float fGreetingTimer = FUN_140e3ce70(pCurrentProcess);
            FUN_140e3ce90(pCurrentProcess, fGreetingTimer - DAT_145b5b6d0);
            if (fGreetingTimer <= 0.0f)
                ForceGreetPlayer(GetForceGreetTopic());
        }
        else if (fVoiceTimer <= 0.0f && GetBit(8))
        {
        }
        else
        {
            goto greeting_done;
        }
        pCurrentProcess->ModAwarePlayerTimer(DAT_145b5b6d0 * DAT_142c4b1f0);

    greeting_done:
        ;
    }

    BGSScene* pScene = GetCurrentScene();
    if (pScene)
    {
        bool bInDialogue;
        if (pScene->pTemplateScene)
            bInDialogue = FUN_1402c21f0(pScene->pTemplateScene);
        else
            bInDialogue = ((pScene->uiFlags >> 5) & 1) != 0;

        if (bInDialogue)
        {
            float fNearDistance = DAT_14371b598.Float();   // Q14: near distance, read before the scene call (the PDB lists no such local)
            float fMaxDistance = DAT_14371b550.Float() + GetCurrentScene()->fMaxREFDistanceCenter;
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sppickRef(DAT_1458e2b30->QActivatePickRef());

            BGSScene* pDistanceScene = GetCurrentScene()->QTemplateScene();
            float fMaxRaw = pDistanceScene->GetMaxDialogueDistanceRaw();
            if (fMaxRaw == 0.0f)
                fMaxRaw = DAT_14371b550.Float();
            if (fMaxRaw > 0.0f)
            {
                pDistanceScene = GetCurrentScene()->QTemplateScene();
                fMaxRaw = pDistanceScene->GetMaxDialogueDistanceRaw();
                if (fMaxRaw == 0.0f)
                    fMaxRaw = DAT_14371b550.Float();
                fMaxDistance = fMaxRaw + GetCurrentScene()->fMaxREFDistanceCenter;
            }

            if ((DAT_145aa4388->unknownE00 & 0x20) != 0 && DAT_145aa4388->GetDistanceSqFromPoint(DAT_1458ceb30->QCenterPoint()) < fNearDistance * fNearDistance && sppickRef == this && !DAT_1458ceb28->QCameraEquals(0xc))
                DAT_1458ceb30->bMenuSlow = true;
            else
                DAT_1458ceb30->bMenuSlow = false;

            if (DAT_1458ceb30->fNotInMenuTimer > 0.0f)
            {
                if (GetCurrentScene())
                {
                    if (!GetCurrentScene()->QTemplateFlag6())
                        DAT_1458ceb30->UpdateOutofDialogueMenuTimer();

                    if (DAT_1458ceb30->fNotInMenuTimer <= 0.0f)
                    {
                        StopCurrentDialogue(true);
                        GetCurrentScene()->SetPlayerWalkAway(true);
                        goto menu_done;
                    }
                    else if (sppickRef == this)
                    {
                        if (DAT_145aa4388->GetDistanceSqFromPoint(DAT_1458ceb30->QCenterPoint()) <= fMaxDistance * fMaxDistance)
                        {
                            bool bWeaponDrawn = DAT_145aa4388->IsWeaponDrawn();   // Q14: the drawn test kept as a value for both restart-timer tests
                            if (bWeaponDrawn && DAT_1458ceb30->fRestartMenuOnFocus == DAT_142c48d68)
                            {
                                DAT_1458ceb30->fRestartMenuOnFocus = DAT_14371b658.Float();
                            }
                            else if (bWeaponDrawn && DAT_1458ceb30->fRestartMenuOnFocus > 0.0f)
                            {
                                DAT_1458ceb30->fRestartMenuOnFocus -= DAT_145b5b6d0;
                            }
                            else
                            {
                                pCurrentProcess->ProcessGreet(this, DIALOGUE_TYPE_7, DIALOGUE_SUBTYPE_75, DAT_145aa4388, 0, false, false, false, false);
                                DAT_145aa4388->pCurrentProcess->SetAwarePlayerTimer(DAT_14371b508.Float());
                                DAT_1458ceb30->Initialize(this, false, 0, false);
                                DAT_1458ceb30->bShowhelpbutton = true;
                            }
                            goto menu_done;
                        }
                    }

                    DAT_1458ceb30->bShowhelpbutton = false;
                    DAT_1458ceb30->bAllowInput = false;
                    DAT_1458ceb30->fRestartMenuOnFocus = FLT_MAX;

                menu_done:
                    ;
                }
            }

            if (!GetCurrentScene()->GetBit(9))
            {
                if (DAT_145aa4388->GetDistanceSqFromPoint(DAT_1458ceb30->QCenterPoint()) > fMaxDistance * fMaxDistance)
                {
                    if (!DAT_143792668.uValue.b)
                    {
                        if (!GetCurrentScene()->QTemplateFlag6())
                        {
                            GetCurrentScene()->SetPlayerWalkAway(true);
                            goto dialogue_done;
                        }
                    }
                    if (DAT_1458ceb30->fNotInMenuTimer <= 0.0f)
                    {
                        DialogueMenuUtils::CloseMenu();
                        DAT_1458ceb30->SetOutofDialogueMenuTimer(DAT_1458ceb28->QCameraEquals(0xc) ? DAT_14372c028.Float() : DAT_14372c010.Float());
                    }
                    goto dialogue_done;
                }
            }

            MenuTopicManager* pMenu = DAT_1458ceb30;   // Q14: the menu manager read once for the shut test and the shut call
            if (GetCurrentProcessLevel() == 0 && !pMenu->bShutMenu)
            {
                AIProcess* pPlayerProcess = DAT_145aa4388->pCurrentProcess;   // Q14: the player's process read into its own local
                if (pPlayerProcess->GetAwarePlayerTimer() < 0.0f)
                {
                    if (pCurrentProcess)
                        pCurrentProcess->ProcessGreet(this, DIALOGUE_TYPE_7, DIALOGUE_SUBTYPE_75, DAT_145aa4388, 0, false, false, false, false);
                    DAT_145aa4388->pCurrentProcess->SetAwarePlayerTimer(DAT_14371b508.Float());
                }
            }
            else
            {
                pMenu->SpeakerShutMenu(this, DAT_145aa4388->GetCurrentScene(), true);
                AIProcess* pProcess = pCurrentProcess;   // Q14: the process read once for the test, the first read and the update
                if (pProcess)
                    pProcess->ModAwarePlayerTimer(pProcess->GetAwarePlayerTimer() - pCurrentProcess->GetAwarePlayerTimer());
            }

        dialogue_done:
            ;
        }
        else
        {
            if (DAT_145aa4388->GetCurrentScene())
                DAT_145aa4388->GetCurrentScene()->SetPlayerWalkAway(true);
        }
    }
    else
    {
        BGSScene* pPlayerScene = DAT_145aa4388->GetCurrentScene();
        if (pPlayerScene)
        {
            SetCurrentScene(DAT_145aa4388->GetCurrentScene());
        }
        else if (!DAT_1458ceb30->bLeaveMenuOpen)
        {
            DAT_1458ceb30->SpeakerShutMenu(this, 0, true);
        }
    }

    if (pCurrentProcess && pCurrentProcess->GetGreetingsQueued())
    {
        pCurrentProcess->PlayQueuedGreeting(this);
    }
    else if (!IsTalking() && DAT_145aa4388->IsTalking())
    {
        if (pCurrentProcess && pCurrentProcess->GetPickNewIdle())
            PlayListenIdle(0);
    }

    if (GetCurrentScene() && GetCurrentScene()->GetBit(9))
        DAT_1458ceb30->SpeakerShutMenu(this, 0, true);
    }
    return bResult;
}
}   // namespace f4m_140d91410
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
