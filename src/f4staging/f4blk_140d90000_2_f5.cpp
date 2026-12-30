// src/f4staging/f4blk_140d90000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "NiPointer.h"
#include "Actor.h"
#include "BSExtraData.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140d92c60
#pragma push_macro("F4_SLOTS10")
namespace f4m_140d92c60 {
class BGSDialogueBranch;
class BGSNote;
class BGSSoundCategory;
class BGSSoundOutput;
class SubtitleManager;
class TESIdleForm;
class PlayerCharacter;

// BSPointerHandle<TESObjectREFR>: a by-value handle needs a nontrivial copy constructor. Each
// argument uses a fresh copy. Returned handles use a hidden pointer.
struct ActorHandle;
struct RefHandle {
    RefHandle() {}
    explicit RefHandle(unsigned int bits) : iBits(bits) {}
    RefHandle(const RefHandle& arHandle) : iBits(arHandle.iBits) {}
    RefHandle(const ActorHandle& arHandle);
    RefHandle& operator=(const RefHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }
    unsigned int iBits;
};
extern RefHandle DAT_1438cce04; // the null handle
// BSPointerHandle<Actor>, same shape
struct ActorHandle {
    ActorHandle() {}
    ActorHandle(const ActorHandle& arHandle) : iBits(arHandle.iBits) {}
    explicit ActorHandle(const RefHandle& arHandle) : iBits(arHandle.iBits) {}
    unsigned int iBits;
};
// the handle conversion BSPointerHandle<Actor> -> BSPointerHandle<TESObjectREFR>
inline RefHandle::RefHandle(const ActorHandle& arHandle) : iBits(arHandle.iBits) {}
// BSPointerHandleManagerInterface<Actor,HandleManager>::CreateHandle
extern ActorHandle FUN_1400229c0(Actor* apPtr);

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>: the handle table
struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer.operator->());
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

static inline NiPointer<TESObjectREFR> Resolve(const RefHandle& handle) {
    NiPointer<TESObjectREFR> ref;
    FUN_14000ac90(handle, ref);
    return ref;
}
class BSFixedStringCS {
public:
    void* pData;
};
extern unsigned int FUN_141b42a90(const BSFixedStringCS* self);      // BSFixedStringCS::QLength
extern const char* FUN_141b41fe0(const BSFixedString* self);         // BSFixedString::QString

class TESTopic : public TESForm {
public:
    char pad_0020[0x12];
    unsigned short usSubtype; // 0x32: DIALOGUE_DATA subtype
};
class TESTopicInfo : public TESForm {
public:
    TESTopic* pParentTopic;
    void* pResetGlobal;
    char objConditions[0x10];
    unsigned short iInfoIndex;
    unsigned char ucSubtitlePriority; // 0x42
};
class BGSScene : public TESForm {
public:
    void* pKeywordFormBase;
    unsigned int m_uFlags; // 0x28
};
class TESPackage : public TESForm {
public:
    unsigned int iPackFlags;
    unsigned char cPackageType; // 0x24
};
// The listing writes a float at +0xe0 of a running package of type 0x1c (past TESPackage's 0xc8 bytes: a subclass)
class TESPackageType1c : public TESPackage {
public:
    char pad_0028[0xe0 - 0x28];
    float fValue;
};

class DialogueResponse {
public:
    BSFixedStringCS cText;
    void* pAnimFaceArchType;
    unsigned short uiPercent;
    BSFixedString strVoice;    // 0x18
    TESIdleForm* pSpeakerIdle; // 0x20
};
class DialogueItem;
extern void FUN_140ca0a90(DialogueItem* self); // ~DialogueItem
class DialogueItem {
public:
    ~DialogueItem() { FUN_140ca0a90(this); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    char lResponses[0x18];
    TESTopicInfo* pInfo; // 0x18
    TESTopic* pTopic;    // 0x20
    void* pQuest;
    char pad_0030[8];
    unsigned int CurrentResponse;
    bool bEndResponse; // 0x3c
    bool bCanSkip;
    bool bSubtitle; // 0x3e
};
extern DialogueResponse* FUN_140ca0c20(const DialogueItem* self); // GetCurrentResponse
extern bool FUN_140ca0bd0(DialogueItem* self);                    // NextResponse

class ExtraSayToTopicInfo : public BSExtraData {
public:
    char pad_0018[0x20];
    const BGSSoundOutput* pSoundOutput;  // 0x38
    const BGSSoundCategory* pCategory;   // 0x40
};
extern DialogueItem* FUN_140094080(ExtraDataList* self);              // GetExtraSayToTopicDialogueItem
extern void FUN_140094c80(ExtraDataList* self);                       // RemoveSayToInfoExtra
extern ExtraSayToTopicInfo* FUN_14008f5c0(const ExtraDataList* self); // GetSayToExtra

extern unsigned int DAT_143841aa8; // BSSoundHandle's invalid id
// Both GetSoundType tests read only the low byte of the result.
extern unsigned int FUN_141ac81f0(const BSSoundHandle* self);               // GetSoundType
extern bool FUN_141ac8630(const BSSoundHandle* self);               // IsReady
extern unsigned __int64 FUN_141ac8600(const BSSoundHandle* self);   // GetDuration
// The audio flags are read at 0x20c in the platform instance.
class BSAudio {
public:
    char pad_0000[0x20c];
    unsigned int uiFlags;
};
extern BSAudio& FUN_141ac9a70();

enum ACTOR_SOUND_HANDLE { kVoice = 0 };
enum COMMAND_REFUSAL_TYPE : int;
enum OBJECT_ACTION : int;
enum SCENE_ACTION_TYPE : int;
enum ContainerMenuMode : int;
enum ACTOR_ACTION_TYPE : int;
enum TOPIC_INFO_RESULT_SCRIPT : int;

// AIProcess members
extern const BSSoundHandle& FUN_140e3cb10(const AIProcess* self, ACTOR_SOUND_HANDLE aeType);          // GetSoundHandle
extern void FUN_140e3cb40(AIProcess* self, ACTOR_SOUND_HANDLE aeType, const BSSoundHandle& aSound);   // SetSoundHandle
extern void FUN_140e368f0(AIProcess* self, bool abFlag);                               // SetDoingSayTo
extern TESPackage* FUN_140e2a710(AIProcess* self);                                     // GetPackageThatIsRunning
extern void FUN_140e3a690(AIProcess* self);                                            // CleanUpGreetingInfo
extern void FUN_140e2b7b0(AIProcess* self, TESTopic* apTopic);                         // SetSpeakingTopic
extern void FUN_140e39110(AIProcess* self, bool abFailed);                             // SetPCapLineFailed
extern void FUN_140e3b320(AIProcess* self, bool abFlag);                               // SetGreetingFlag
extern bool FUN_140e3b300(const AIProcess* self);                                      // GetGreetingFlag
extern DialogueItem* FUN_140e3ab30(AIProcess* self);                                   // GetGreetingInfo
extern bool FUN_140e3b010(const AIProcess* self);                                      // GetCommandWorkShopState
extern bool FUN_140e39070(const AIProcess* self);                                      // IsDoingCommand
extern void FUN_140e39090(AIProcess* self, bool abLineFired);                          // SetPCapLineFired
enum COMMAND_TYPE : int;
enum DIALOGUE_TYPE { kCommand = 4 };
enum DIALOGUE_SUBTYPE : int;
extern bool FUN_140e3a4d0(AIProcess* self, Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apTarget,
                          BGSDialogueBranch* apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack); // ProcessGreet
extern bool FUN_140e2aaa0(AIProcess* self, Actor* apActor, TESTopic* apGreetTopic, TESTopicInfo* apGreetTopicInfo,
                          bool abForceSub, bool abStop, bool abQue, bool abSayCallBack); // ProcessGreet
extern void FUN_140e3c2b0(AIProcess* self, Actor* apActor);                            // ClearLipAnim
extern void FUN_140e3caf0(AIProcess* self, RefHandle ahRef);                           // SetLastGreeted
extern void FUN_140e454a0(AIProcess* self, Actor* apForActor, bool abHoldDefault);     // ClearActionHeadTrackTarget
extern void FUN_140e455d0(AIProcess* self, Actor* apForActor, bool abHoldDefault);     // ClearDialogHeadTrackTarget
extern void FUN_140e3aaf0(AIProcess* self);                                            // ClearQueueofGreetings
extern TESPackage* FUN_140e72bb0(AIProcess* self);                                     // GetRunOncePackage
extern void FUN_140e72bd0(AIProcess* self, TESPackage* apPack, Actor* apActor);        // SetRunOncePackage
extern void FUN_140e35e30(AIProcess* self, bool abValue);                              // SetSkipVoiceEndIdleStop
extern void FUN_140e39980(AIProcess* self, float afTimer);                             // SetHelloTimer
extern void FUN_140e3a170(AIProcess* self);                                            // ClearSubtitleItem
extern void FUN_140e78d60(AIProcess* self, Actor& arActor, float afOverTime);          // ResetFaceData
extern bool FUN_140e390f0(const AIProcess* self);                                      // IsPlayingPCap
extern const BSFixedStringCS& FUN_140e3a0f0(const AIProcess* self);                    // GetSubtitleItem

// TESObjectREFR members
extern void FUN_14047f6e0(TESObjectREFR* self, TESTopic* apTopic);                     // SetSayToTopic
extern COMMAND_REFUSAL_TYPE FUN_14040cf00(TESObjectREFR* self, Actor* apActor);                         // CalculateWouldDoFavor
extern void FUN_1403f91b0(TESObjectREFR* self, OBJECT_ACTION aeType);                            // SetAction
extern void FUN_1403f92b0(TESObjectREFR* self, TESObjectREFR* apRefIn);                // SetActionRef
extern bool FUN_1403ee470(TESObjectREFR* self, BSSoundHandle& arOutHandle, TESTopic* apTopic, Actor* apTarget,
                          const BGSSoundOutput* apOutputModel, const BGSSoundCategory* apCategory); // VoiceSoundFunction
extern void FUN_1403f7a40(TESObjectREFR* self, SCENE_ACTION_TYPE aeType);                            // SetCurrentSceneActionComplete
extern void FUN_140435400(const NiPointer<TESObjectREFR>& ahActor, const NiPointer<TESObjectREFR>& ahTarget,
                          int aiCommandValue); // TESObjectREFR_Events::SendCommandModeGiveCommand
extern void FUN_140434960(const NiPointer<TESObjectREFR>& ahObjectActivated,
                          const NiPointer<TESObjectREFR>& ahActionRef); // TESObjectREFR_Events::SendActivate
extern void FUN_141264f40(TESObjectREFR& arContainer, ContainerMenuMode aeMode, bool aContainerAnimatingOpen); // ContainerMenu::OpenContainerMenu
extern BGSScene* FUN_140623250(TESTopicInfo* self, TOPIC_INFO_RESULT_SCRIPT aeScript, RefHandle ahRef, bool abSkipSceneStart); // RunResult
extern BGSScene* FUN_14056ea70(const BGSNote* self);                                   // BGSNote::GetNoteScene
extern void FUN_14058e450(BGSScene* self, TESObjectREFR* apRef, SCENE_ACTION_TYPE aeType);           // SetCurrentActionComplete
extern void FUN_14058d890(BGSScene* self, const TESObjectREFR* apRef, ACTOR_ACTION_TYPE aeAction, bool abActionDone); // EvaluateOutsideActorAction

// Member calls: the listing loads the manager pointer before it evaluates ShowSubtitle's arguments
class SubtitleManager {
public:
    void HideSubtitle(TESObjectREFR* apSpeaker);
    void ShowSubtitle(TESObjectREFR* apSpeaker, const BSFixedStringCS& arSubtitleText, TESTopicInfo* apTopicInfo,
                      bool aSpokenToPlayer);
};
extern SubtitleManager* DAT_1458d0ae0;

class MenuTopicManager {
public:
    char pad_0000[0x18];
    RefHandle hLastSpeaker; // 0x18
    char pad_001c[0x30];
    bool bMenuOpen; // 0x4c
    bool bShutMenu;
    bool bCanSkip; // 0x4e
};
extern MenuTopicManager* DAT_1458ceb30;
extern void FUN_140ca3e90(MenuTopicManager* self, Actor* apActor); // SetLastSpeaker

class BSFaceGenManager {
public:
    char pad_0000[0x34a4];
    bool bFlag; // 0x34a4 (name not in the facts)
};
extern BSFaceGenManager* DAT_1458d0880;

extern const float DAT_14371b4e0; // hello timer value
extern const float DAT_142c4b1f0; // -1.0
extern const float DAT_142c4b194; // milliseconds to seconds
extern const float DAT_14371b1e0; // seconds per character
extern const float DAT_14372c5b8;

// NiTFlags<unsigned int,Actor>
struct ActorFlags {
    void Set(unsigned int auiMask) { m_Flags |= auiMask; }
    bool Test(unsigned int auiBit) const { return (m_Flags >> auiBit) & 1; }
    unsigned int m_Flags;
};

// Virtual slots (TESForm ends at slot 73)
// clang-format off
#define F4_SLOTS10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// clang-format on

class ActorSound : public Actor {
public:
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    F4_SLOTS10(slot8)
    virtual void slot90();
    virtual void slot91();
    virtual BGSScene* GetCurrentScene() const; // slot 92 (+0x2e0)
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
    F4_SLOTS10(slot10)
    F4_SLOTS10(slot11)
    F4_SLOTS10(slot12)
    F4_SLOTS10(slot13)
    F4_SLOTS10(slot14)
    F4_SLOTS10(slot15)
    F4_SLOTS10(slot16)
    F4_SLOTS10(slot17)
    F4_SLOTS10(slot18)
    F4_SLOTS10(slot19)
    F4_SLOTS10(slot20)
    F4_SLOTS10(slot21)
    F4_SLOTS10(slot22)
    F4_SLOTS10(slot23)
    F4_SLOTS10(slot24)
    virtual void slot250();
    virtual void slot251();
    virtual void slot252();
    virtual void slot253();
    virtual bool slot254() const; // +0x7f0
    virtual void slot255();
    virtual void slot256();
    virtual void slot257();
    virtual void slot258();
    virtual void slot259();
    F4_SLOTS10(slot26)
    virtual void slot270();
    virtual void slot271();
    virtual void slot272();
    virtual void slot273();
    virtual void slot274(bool abFlag); // +0x890
    virtual void UpdateSoundCallBack(bool abEndSceneAction);

    // Actor::GetHeadingTarget (a member: the listing passes this in rcx and the result slot in rdx)
    RefHandle FUN_140d98de0();

    RefHandle& DialogueTarget() { return reinterpret_cast<RefHandle&>(hDialogueItemTarget); }
    ActorFlags& Flags() { return *reinterpret_cast<ActorFlags*>(m_uFlags); }
};
extern void FUN_140d8a3b0(Actor* self, bool abFlag, bool abWorkShopCommandMode);       // SetCommandState
extern void FUN_140d81f50(Actor* self, TESObjectREFR* apRef, COMMAND_TYPE aeType);              // InitiateFavorPackage
extern bool FUN_140d93cd0(Actor* self, TESIdleForm* apResponseSpeakerIdle, const char* arSoundFile); // PlayTalkIdle
extern Actor* DAT_1459d6fd0; // the player as an Actor

class PlayerCharacter : public Actor {
public:
    char pad_0490[0xa40 - 0x490];
    BGSNote* pCurrHolotape; // 0xa40
    char pad_0a48[0xd28 - 0xa48];
    TESObjectREFR* pCommandTarget;   // 0xd28
    TESObjectREFR* pWalkThroughDoor; // 0xd30
    COMMAND_TYPE eCurrentCommand;             // 0xd38
    char pad_0d3c[0xe02 - 0xd3c];
    bool bIdleChatter : 1; // 0xe02
    bool bSwitchingPerspectives : 1;
    bool bOnElevator : 1;
    bool bSayCommandResponse : 1;

    TESObjectREFR* GetCommandTarget() const { return pCommandTarget; }
    BGSNote* GetCurrentHolotape() const { return pCurrHolotape; }
    static PlayerCharacter* GetSingleton();
};
extern PlayerCharacter* DAT_145aa4388;
inline PlayerCharacter* PlayerCharacter::GetSingleton() { return DAT_145aa4388; }

struct PlayerCommand {
    const PlayerCharacter& player;
    COMMAND_TYPE GetType() const { return player.eCurrentCommand; }
    bool ShouldRespond() const { return player.bSayCommandResponse; }
};

extern void FUN_140ea6970(PlayerCharacter* self);                   // ResetPlayerGreetFlag
extern void FUN_140eb3c60(void* context, bool done);                    // SpeakDoneCallback
extern Actor* FUN_140eb5ce0(PlayerCharacter* self);                  // GetActorDoingPlayerCommand
extern void FUN_140eb5da0(PlayerCharacter* self, Actor* apActor);    // SetActorDoingPlayerCommand
extern const BGSScene* FUN_140eb99b0(const PlayerCharacter* self);   // QHoloTapeScene

static inline ExtraDataList* GetExtraList(const TESObjectREFR* apRef) { return apRef->spExtraList.pPtr; }
// BSPointerHandle<Actor> of a live actor (no handle while its handle count is zero)
static inline ActorHandle GetHandle(Actor* apActor)
{
    if (!(apActor->m_uiRefCount & 0x3ff))
        return ActorHandle(DAT_1438cce04);
    return FUN_1400229c0(apActor);
}
static inline ActorHandle GetSpeakerHandle(Actor* actor)
{
    if (!(actor->m_uiRefCount & 0x3ff))
        return ActorHandle(DAT_1438cce04);
    const ActorHandle h = FUN_1400229c0(actor);
    return h;
}
// NiTFlags-style bit read
static inline bool TestBit(unsigned int auiFlags, unsigned int auiBit) { return (auiFlags >> auiBit) & 1; }

// Actor::UpdateSoundCallBack uses virtual calls at slots 92, 254 and 274.
// ActorSound supplies those slots while keeping the shared Actor layout.
// src: PC_PDB_2019 0x140d92c60
void ActorSound::UpdateSoundCallBack(bool abEndSceneAction)
{
    BSSoundHandle handle = FUN_140e3cb10(pCurrentProcess, kVoice);
    if (cSoundCallBackSet == 0 && FUN_140094080(GetExtraList(this))) {
        FUN_14047f6e0(this, 0);
        delete FUN_140094080(GetExtraList(this));
        FUN_140094c80(GetExtraList(this));
        if (!Flags().Test(28))
            fVoiceTimer = 1.0f;
        FUN_140e368f0(pCurrentProcess, false);
        Flags().Set(0x180);
        RefHandle htarget(hDialogueItemTarget.iBits);
        NiPointer<TESObjectREFR> spactortarget;
        FUN_14000ac90(htarget, spactortarget);
        if (spactortarget == DAT_145aa4388)
            FUN_140ea6970(DAT_145aa4388);
        if (pCurrentProcess) {
            TESPackage* ppackage = FUN_140e2a710(pCurrentProcess);
            if (ppackage && ppackage->cPackageType == 0x1c && Flags().Test(28)) {
                if (Flags().Test(7))
                    static_cast<TESPackageType1c*>(ppackage)->fValue = 0.3f;
                else
                    static_cast<TESPackageType1c*>(ppackage)->fValue = 20.0f;
            }
        }
        Flags().Set(0x100);
        DAT_1458d0ae0->HideSubtitle(this);
        FUN_140e3a690(pCurrentProcess);
        cSoundCallBackSet = -1;
        FUN_140e2b7b0(pCurrentProcess, 0);
        DialogueTarget() = DAT_1438cce04;
        FUN_140e39110(pCurrentProcess, false);
    } else if (cSoundCallBackSet == 1) {
        Flags().Set(0x180);
        FUN_140e39110(pCurrentProcess, false);
        FUN_140e3b320(pCurrentProcess, false);
        bool bdone = false;
        DialogueItem* pitem = FUN_140e3ab30(pCurrentProcess);
        if (this == DAT_1459d6fd0) {
            FUN_140eb3c60(0, true);
            Actor* pcommanded = FUN_140eb5ce0(DAT_145aa4388);
            if (pcommanded) {
                if (pcommanded->pCurrentProcess && pitem && pitem->pTopic->usSubtype == 0xb) {
                    FUN_140d8a3b0(pcommanded, false, false);
                } else if (pitem && pitem->pTopic->usSubtype >= 4 && pitem->pTopic->usSubtype <= 0x10) {
                    NiPointer<TESObjectREFR> spactor(pcommanded);
                    NiPointer<TESObjectREFR> target(PlayerCharacter::GetSingleton()->GetCommandTarget());
                    const PlayerCommand command = { *PlayerCharacter::GetSingleton() };
                    COMMAND_TYPE ecommand = command.GetType();
                    if (command.ShouldRespond()) {
                        if (!FUN_140e3b010(pcommanded->pCurrentProcess)) {
                            if (!slot254())
                                FUN_140e3a4d0(pcommanded->pCurrentProcess, pcommanded, kCommand, DIALOGUE_SUBTYPE(0x15), DAT_145aa4388, 0, false, false,
                                              true, false);
                            FUN_140eb5da0(DAT_145aa4388, 0);
                        } else {
                            PlayerCharacter::GetSingleton()->bSayCommandResponse = false;
                            FUN_140e3a4d0(pcommanded->pCurrentProcess, pcommanded, kCommand, DIALOGUE_SUBTYPE(0x12), DAT_145aa4388, 0, false, false, true,
                                          false);
                        }
                    }
                    FUN_140435400(spactor, target, ecommand);
                    if (target) {
                        if (TestBit(target->sInGameFormFlags, 4)) {
                            FUN_140e3a4d0(pcommanded->pCurrentProcess, pcommanded, kCommand, DIALOGUE_SUBTYPE(0x14), DAT_145aa4388, 0, false, false, true,
                                          false);
                            FUN_140e39090(pcommanded->pCurrentProcess, false);
                        } else if (FUN_14040cf00(target, pcommanded) == 0) {
                            FUN_140d81f50(pcommanded, target, ecommand);
                        }
                    }
                    if (target == pcommanded) {
                        FUN_140434960(NiPointer<TESObjectREFR>(target), NiPointer<TESObjectREFR>(pcommanded));
                        FUN_1403f91b0(this, OBJECT_ACTION(2));
                        FUN_1403f92b0(this, pcommanded);
                    }
                    if (FUN_140e39070(pcommanded->pCurrentProcess))
                        FUN_140e3a4d0(pcommanded->pCurrentProcess, pcommanded, kCommand, DIALOGUE_SUBTYPE(0x13), DAT_145aa4388, 0, false, false, true,
                                      false);
                }
            }
        }
        RefHandle htarget(hDialogueItemTarget.iBits);
        NiPointer<TESObjectREFR> spactortarget;
        FUN_14000ac90(htarget, spactortarget);
        if (!pitem) {
            pitem = FUN_140094080(GetExtraList(this));
            if (pitem && FUN_140ca0c20(pitem)) {
                ExtraSayToTopicInfo* psayto = FUN_14008f5c0(GetExtraList(this));
                const BGSSoundOutput* poutput = 0;
                const BGSSoundCategory* pcategory = 0;
                if (psayto) {
                    poutput = psayto->pSoundOutput;
                    pcategory = psayto->pCategory;
                }
                FUN_1403ee470(this, handle, 0, this, poutput, pcategory);
                FUN_140e3cb40(pCurrentProcess, kVoice, handle);
                cSoundCallBackSet = 3;
            }
        } else {
            unsigned short usubtype = pitem->pTopic->usSubtype;
            if (usubtype == 0x75)
                bdone = true;
            else if (usubtype == 0x17)
                FUN_141264f40(*this, ContainerMenuMode(3), false);
            FUN_140ca0bd0(pitem);
            if (FUN_140ca0c20(pitem)) {
                cSoundCallBackSet = -1;
                DAT_1458d0ae0->HideSubtitle(this);
                FUN_140e3c2b0(pCurrentProcess, this);
                FUN_140e2aaa0(pCurrentProcess, this, 0, 0, false, false, false, false);
                return;
            }
        }
        if (cSoundCallBackSet != 3 && (!pitem || !FUN_140ca0c20(pitem) || pitem->bEndResponse)) {
            if (this == DAT_1459d6fd0) {
                if (FUN_140eb99b0(DAT_145aa4388)) {
                    BGSScene* pscene = FUN_14056ea70(PlayerCharacter::GetSingleton()->GetCurrentHolotape());
                    if (abEndSceneAction)
                        FUN_14058e450(pscene, DAT_145aa4388, SCENE_ACTION_TYPE(6));
                } else if (abEndSceneAction) {
                    FUN_1403f7a40(DAT_145aa4388, SCENE_ACTION_TYPE(6));
                }
            }
            NiPointer<TESObjectREFR> spHeadingTarget = Resolve(FUN_140d98de0());
            if (spHeadingTarget) {
                Actor* pactor = spHeadingTarget->cFormType == 0x41 ? static_cast<Actor*>(spHeadingTarget.operator->()) : 0;
                if (pactor && pactor->pCurrentProcess && pactor != DAT_145aa4388) {
                    FUN_140e3caf0(pactor->pCurrentProcess, DAT_1438cce04);
                    FUN_140e454a0(pactor->pCurrentProcess, pactor, true);
                }
            }
            if (!DAT_1458ceb30->bMenuOpen) {
                BGSScene* pscene = GetCurrentScene();
                if (pscene && TestBit(pscene->m_uFlags, 2)) {
                    FUN_14058d890(pscene, this, ACTOR_ACTION_TYPE(2), true);
                    FUN_140e3aaf0(pCurrentProcess);
                }
                if (FUN_140e72bb0(pCurrentProcess) && FUN_140e72bb0(pCurrentProcess)->cPackageType == 1)
                    FUN_140e72bd0(pCurrentProcess, 0, this);
            }
            ActorHandle hme = GetHandle(this);
            if (DAT_1458ceb30->hLastSpeaker.iBits == hme.iBits)
                FUN_140ca3e90(DAT_1458ceb30, 0);
            bool bholddefault = true;
            if (this == DAT_1459d6fd0)
                bholddefault = false;
            FUN_140e454a0(pCurrentProcess, this, bholddefault);
            FUN_140e455d0(pCurrentProcess, this, bholddefault);
            if (spactortarget == DAT_145aa4388)
                FUN_140ea6970(DAT_145aa4388);
            FUN_140e3a690(pCurrentProcess);
            FUN_140e35e30(pCurrentProcess, false);
            if (uiMoreFlags & 1)
                FUN_140e39980(pCurrentProcess, DAT_14371b4e0);
            uiMoreFlags &= ~1u;
            FUN_14047f6e0(this, 0);
            if (!GetCurrentScene())
                FUN_140e2b7b0(pCurrentProcess, 0);
            bdone = true;
        }
        DAT_1458d0ae0->HideSubtitle(this);
        FUN_140e3c2b0(pCurrentProcess, this);
        fVoiceTimer = -1.0f;
        if (bdone) {
            cSoundCallBackSet = -1;
            return;
        }
    } else if (cSoundCallBackSet == 2) {
        bool bgreet = false;
        bool bdone = false;
        FUN_140e39110(pCurrentProcess, false);
        DialogueItem* pitem = FUN_140e3ab30(pCurrentProcess);
        if (pitem) {
            FUN_140ca0bd0(pitem);
            if (!pitem->bEndResponse && FUN_140ca0c20(pitem)) {
                if (!pitem->bEndResponse)
                    bgreet = true;
            } else {
                if (pitem->pTopic->usSubtype == 0x75)
                    bdone = true;
                FUN_140e3a690(pCurrentProcess);
                FUN_14047f6e0(this, 0);
                if (uiMoreFlags & 1)
                    FUN_140e39980(pCurrentProcess, DAT_14371b4e0);
                uiMoreFlags &= ~1u;
                FUN_140e35e30(pCurrentProcess, false);
            }
        }
        slot274(true);
        Flags().Set(0x180);
        if (this == DAT_1459d6fd0)
            FUN_140eb3c60(0, true);
        FUN_140e3c2b0(pCurrentProcess, this);
        DAT_1458d0ae0->HideSubtitle(this);
        FUN_140e3a170(pCurrentProcess);
        fVoiceTimer = -1.0f;
        if (!GetCurrentScene())
            FUN_140e2b7b0(pCurrentProcess, 0);
        cSoundCallBackSet = -1;
        if (bgreet) {
            FUN_140e2aaa0(pCurrentProcess, this, 0, 0, false, false, false, false);
        } else if (bdone) {
            cSoundCallBackSet = -1;
            return;
        }
    }
    if (cSoundCallBackSet == 3) {
        if (!TestBit(FUN_141ac9a70().uiFlags, 5) && static_cast<unsigned char>(FUN_141ac81f0(&handle)) &&
            (!FUN_141ac8630(&handle) || (fVoiceTimer != DAT_142c4b1f0 && Flags().Test(28)))) {
            if (static_cast<unsigned char>(FUN_141ac81f0(&handle)))
                return;
            if (Flags().Test(8) && Flags().Test(7) && (!TestBit(uiMoreFlags, 3) || !DAT_1458ceb30->bCanSkip))
                return;
        }
        if (DAT_143841aa8 == handle.iSoundID)
            return;
        if (static_cast<unsigned char>(FUN_141ac81f0(&handle)) && !TestBit(FUN_141ac9a70().uiFlags, 5)) {
            fVoiceTimer = (float)FUN_141ac8600(&handle) * DAT_142c4b194;
            if (fVoiceLengthTotal > 0.0f)
                fVoiceTimer = fVoiceLengthTotal + fVoiceTimer;
        }
        DialogueItem* pgreet = FUN_140e3ab30(pCurrentProcess);
        if (pgreet && pgreet->pInfo)
            FUN_140623250(pgreet->pInfo, TOPIC_INFO_RESULT_SCRIPT(0), GetSpeakerHandle(this), false);
        if (!FUN_141ac8600(&handle)) {
            unsigned __int64 ulength = 20;
            if (pgreet && FUN_140ca0c20(pgreet) && FUN_141b42a90(&FUN_140ca0c20(pgreet)->cText) > 20)
                ulength = FUN_141b42a90(&FUN_140ca0c20(pgreet)->cText);
            fVoiceTimer = (float)ulength * DAT_14371b1e0;
        }
        cSoundCallBackSet = 4;
        fVoiceLengthTotal = fVoiceTimer;
        if (FUN_140e3b300(pCurrentProcess)) {
            if (!DAT_1458d0880->bFlag)
                FUN_140e78d60(pCurrentProcess, *this, 0.0f);
            if (!FUN_140e390f0(pCurrentProcess) && pgreet) {
                DialogueResponse* presponse = FUN_140ca0c20(pgreet);
                if (presponse)
                    FUN_140d93cd0(this, presponse->pSpeakerIdle, FUN_141b41fe0(&presponse->strVoice));
            }
            if (pgreet && FUN_140ca0c20(pgreet)) {
                unsigned __int64 ulength = FUN_141b42a90(&FUN_140ca0c20(pgreet)->cText);
                if (this != DAT_1459d6fd0 || !(fVoiceLengthTotal > DAT_14372c5b8) ||
                    (float)ulength * DAT_14371b1e0 * DAT_14372c5b8 > fVoiceLengthTotal) {
                    TESTopic* ptopic = pgreet->pTopic;
                    TESTopicInfo* pinfo = pgreet->pInfo;
                    unsigned int usubtype = ptopic ? ptopic->usSubtype : 0x7d;
                    if (pinfo && !(usubtype >= 0x71 && usubtype <= 0x74)) {
                        SubtitleManager* psubtitles = DAT_1458d0ae0;
                        psubtitles->ShowSubtitle(this, FUN_140e3a0f0(pCurrentProcess), pinfo, pinfo->ucSubtitlePriority == 3);
                    }
                    pgreet->bSubtitle = true;
                }
            }
        }
        cSoundCallBackSet = -1;
    }
}
}   // namespace f4m_140d92c60
#pragma pop_macro("F4_SLOTS10")
