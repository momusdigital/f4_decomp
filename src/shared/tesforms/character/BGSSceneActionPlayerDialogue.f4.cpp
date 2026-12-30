// Functions of shared/tesforms/character/BGSSceneActionPlayerDialogue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "ActorValue.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "shared/TESCondition.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"
#include "AIProcess.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "shared/BGSSceneAction.h"
#include "types/BGSScene.h"
#include "types/DialogueItem.h"
#include "types/BGSSoundOutput.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSScenePhase.h"
#include "types/BGSKeyword.h"
#include "types/BSInputEnableLayer.h"
#include "types/TESTopic.h"
#include "enums/CHARISMA_CHALLENGE_SUCCESS.h"
#include "enums/SCENE_ACTION_PLAYER_RESPONSE_TYPE.h"

// @f4 0x1402c4550  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:422
namespace ns_BGSSceneActionPlayerDialogue_SendHasSpeechChallenge {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};





// src: PC_PDB_2019 (CHARISMA_CHALLENGE_DIFFICULTY)
enum CHARISMA_CHALLENGE_DIFFICULTY
{
    CHARISMA_CHALLENGE_NONE = 0
};

// src: PC_PDB_2019 (SCENE_ACTION_PLAYER_RESPONSE_TYPE: the four player responses)
enum SCENE_ACTION_PLAYER_RESPONSE_TYPE
{
    SCENE_ACTION_PLAYER_RESPONSE_COUNT = 4
};

// src: PC_PDB_2019 (TESTopicInfo::GetChallengeLevel)
class TESTopicInfo
{
public:
    __declspec(noalias) CHARISMA_CHALLENGE_DIFFICULTY GetChallengeLevel() const throw();
};

// src: PC_PDB_2019 (MenuTopicManager: the speaker's handle at 0x14)
class MenuTopicManager
{
public:
    TESObjectREFR* GetActorIsInDialogue() throw();

    char cData[0x14];
    BSPointerHandle<TESObjectREFR> hSpeaker;   // 0x14: speaker
};

extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;   // the menu topic manager singleton

namespace TESObjectREFR_Events
{
    void SendOnSpeechChallengeAvailable(const NiPointer<TESObjectREFR>& arspActor) throw();
}

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();   // looks a reference up from its handle

// src: PC_PDB_2019 (BGSSceneActionPlayerDialogue, 232 bytes)
class BGSSceneActionPlayerDialogue
{
public:
    __declspec(noalias) TESTopicInfo* GetCurrentTopicInfo(BGSScene* apScene, TESObjectREFR* apSpeaker, SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const throw();
    void SendHasSpeechChallenge(BGSScene* apParentScene);
};

// Sends the speech challenge event when any of the player's responses is a challenge.
// src: PC_PDB_2019 0x1402c4550
void BGSSceneActionPlayerDialogue::SendHasSpeechChallenge(BGSScene* apParentScene)
{
    BSPointerHandle<TESObjectREFR> hSpeaker = BSTSingletonSDMBase_pinstanceS_MenuTopicManager->hSpeaker;
    NiPointer<TESObjectREFR> spspeaker;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hSpeaker, spspeaker);
    for (unsigned char i = 0; i < SCENE_ACTION_PLAYER_RESPONSE_COUNT; ++i)
    {
        TESTopicInfo* pInfo = GetCurrentTopicInfo(apParentScene, spspeaker, static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(i));
        if (pInfo && pInfo->GetChallengeLevel() != CHARISMA_CHALLENGE_NONE)
        {
            NiPointer<TESObjectREFR> spActor(BSTSingletonSDMBase_pinstanceS_MenuTopicManager->GetActorIsInDialogue());
            TESObjectREFR_Events::SendOnSpeechChallengeAvailable(spActor);
            break;
        }
    }
}
}   // namespace ns_BGSSceneActionPlayerDialogue_SendHasSpeechChallenge

// @f4 0x1402c4d80  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:369
namespace ns_BGSSceneActionPlayerDialogue_EndAction {
class TESObjectREFR;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
class ExtraDataList;
class Actor;
class TESTopic;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Refr0();
  char refData[0x100 - 0x30];
  ExtraDataList *spExtraList;
  Actor *AsActor() {
    return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0;
  }
};
struct RefMethods {
  void *formMethods[81];
  void (*UpdateSayTo)(TESObjectREFR *, bool);
  void *sceneMethods[15];
  void (*StopCurrentDialogue)(TESObjectREFR *, bool);
};
inline RefMethods *Methods(TESObjectREFR *apRef) {
  return *reinterpret_cast<RefMethods **>(apRef);
}
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x108];
  AIProcess *pCurrentProcess;
};
class PlayerCharacter : public Actor {
public:
  char playerData[0xe00 - 0x308];
  unsigned char playerFlags;
};
class ExtraSayToTopicInfo {
public:
  char data[0x51];
  bool bEndSceneAction;
};
class DialogueResponse {
public:
  char data[0x3a];
  bool bUseEmotion;
};
class MenuTopicManager {
public:
  char data[0x14];
  BSPointerHandle<TESObjectREFR> hSpeaker;
};
class TESQuest {
public:
  BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int aiAliasID) const throw();
};
class BGSScene {
public:
  char header[0xa8];
  TESQuest *pParentQuest;
  char state[0xe0 - 0xb0];
  bool bFaceTarget;
};
extern ExtraSayToTopicInfo *ExtraDataList_GetSayToExtra(ExtraDataList const *self) throw();
extern DialogueItem *AIProcess_GetGreetingInfo(AIProcess *self) throw();
extern DialogueResponse *DialogueItem_GetCurrentResponse(DialogueItem const *self) throw();
extern void AIProcess_SetSpeakingTopic(AIProcess *self, TESTopic *apTopic) throw();
extern void AIProcess_ClearScriptHeadTrackTarget(AIProcess *self, Actor *apForActor) throw();
extern void AIProcess_ClearDialogHeadTrackTarget(AIProcess *self, Actor *apForActor,
                          bool abHoldDefault) throw();
extern void AIProcess_SetDialogHeadTrackTarget(AIProcess *self, Actor *apForActor,
                          TESObjectREFR *apRef) throw();
extern void MenuTopicManager_StopCamera(MenuTopicManager *self) throw();
extern PlayerCharacter *pPlayer_2;
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
class BGSSceneAction {
public:
  virtual ~BGSSceneAction();
  virtual bool Load(class TESFile *);
  virtual void InitItem(BGSScene *);
  virtual void OnDelete();
  virtual void ClearData();
  virtual void Copy(BGSSceneAction *);
  virtual bool QIsLooping() const;
  virtual bool QFaceHeadTrackTarget(const BGSScene *) const;
  unsigned iActorID;
  unsigned short iStartPhase, iEndPhase;
  unsigned iFlags;
  unsigned char bActive : 1;
  unsigned char bActionComplete : 1;
  unsigned iUniqueID;
};
class BGSSceneActionConversationBase : public BGSSceneAction {
public:
  char conversationData[0x90 - 0x20];
};
class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase {
public:
  virtual void EndAction(BGSScene *apParentScene);
  unsigned iDialogueTarget;
  TESTopic *pNPCResponseTopicsA[4];
  void *pNPCResponseSubtypeKeywordsA[4];
  TESTopic *pTopic;
  int ePlayerInput;
};
// src: PC_PDB_2019 0x1402c4d80
void BGSSceneActionPlayerDialogue::EndAction(BGSScene *apParentScene) {
  if (!QFaceHeadTrackTarget(apParentScene))
    apParentScene->bFaceTarget = false;
  BSPointerHandleSmartPointer<TESObjectREFR> spref(
      apParentScene->pParentQuest->GetAliasedRef(iActorID));
  if (spref) {
    if (!spref->AsActor() && bActionComplete) {
      ExtraSayToTopicInfo *psayTo = ExtraDataList_GetSayToExtra(spref->spExtraList);
      if (psayTo) {
        psayTo->bEndSceneAction = true;
        Methods(spref)->UpdateSayTo(spref, false);
      }
    } else {
      Actor *pactor = spref->AsActor();
      if (pactor && pactor->pCurrentProcess) {
        DialogueItem *pitem = AIProcess_GetGreetingInfo(pactor->pCurrentProcess);
        if (pitem) {
          DialogueResponse *presponse = DialogueItem_GetCurrentResponse(pitem);
          if (presponse && presponse->bUseEmotion)
            Methods(pactor)->StopCurrentDialogue(pactor, false);
        }
      }
    }
  }
  pPlayer_2->playerFlags &= ~0x20;
  AIProcess_SetSpeakingTopic(pPlayer_2->pCurrentProcess, 0);
  AIProcess_ClearScriptHeadTrackTarget(pPlayer_2->pCurrentProcess, pPlayer_2);
  AIProcess_ClearDialogHeadTrackTarget(pPlayer_2->pCurrentProcess, pPlayer_2, false);
  BSPointerHandleSmartPointer<TESObjectREFR> spspeaker(BSTSingletonSDMBase_pinstanceS_MenuTopicManager->hSpeaker);
  if (spspeaker)
    AIProcess_SetDialogHeadTrackTarget(pPlayer_2->pCurrentProcess, pPlayer_2, spspeaker);
  if (!QIsLooping())
    bActionComplete = true;
  bActive = false;
  iFlags &= ~0x6004000u;
  ePlayerInput = 4;
  MenuTopicManager_StopCamera(BSTSingletonSDMBase_pinstanceS_MenuTopicManager);
}
}   // namespace ns_BGSSceneActionPlayerDialogue_EndAction

// @f4 0x1402c4f80  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:440
#pragma push_macro("VPAD")
#pragma push_macro("VPAD10")
namespace ns_BGSSceneActionPlayerDialogue_UpdateAction {
class BGSScene;
class ExtraSayToTopicInfo;
class ModelLoader;
class PlayerCamera;
class TESTopic;
class UI;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.operator->());
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}
inline NiPointer<TESObjectREFR> GetSmartPointer(const ObjectRefHandle &aHandle) {
    NiPointer<TESObjectREFR> spResult;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(aHandle, spResult);
    return spResult;
}

// The virtual slots identify the reference methods. Both handle calls receive an implicit result pointer.
#define VPAD(n) virtual void VirtualPad##n();
#define VPAD10(t) VPAD(t##0) VPAD(t##1) VPAD(t##2) VPAD(t##3) VPAD(t##4) VPAD(t##5) VPAD(t##6) VPAD(t##7) VPAD(t##8) VPAD(t##9)
struct RefrVirt {
    VPAD10(0) VPAD10(1) VPAD10(2) VPAD10(3) VPAD10(4) VPAD10(5) VPAD10(6)
    VPAD(70) VPAD(71) VPAD(72) VPAD(73) VPAD(74) VPAD(75) VPAD(76) VPAD(77)
    virtual bool IsTalking() const; // slot 78 (+0x270)
    VPAD(79) VPAD10(8) VPAD(90) VPAD(91)
    virtual BGSScene* GetCurrentScene() const; // slot 92 (+0x2e0)
    virtual void SetCurrentScene(BGSScene* apScene); // slot 93 (+0x2e8)
    VPAD(94) VPAD(95) VPAD(96)
    virtual void StopCurrentDialogue(bool abForce); // slot 97 (+0x308)
    VPAD(98) VPAD(99) VPAD10(10) VPAD10(11) VPAD10(12) VPAD10(13)
    virtual NiAVObject* Get3D() const; // slot 140 (+0x460)
    VPAD(141) VPAD(142) VPAD(143) VPAD(144) VPAD(145) VPAD(146) VPAD(147) VPAD(148) VPAD(149)
    VPAD10(15) VPAD10(16) VPAD10(17) VPAD10(18) VPAD(190) VPAD(191)
    virtual bool IsDead(bool abNotEssential) const; // slot 192 (+0x600)
    bool IsInScene(const BGSScene* apScene) const { return apScene == GetCurrentScene(); }
    ObjectRefHandle TESObjectREFR_GetHandle(); // TESObjectREFR::GetHandle
    ActorHandle Actor_GetActorHandle(); // Actor::GetActorHandle
};
#undef VPAD10
#undef VPAD
inline RefrVirt *V(const TESObjectREFR *apRef) {
    return reinterpret_cast<RefrVirt *>(const_cast<TESObjectREFR *>(apRef));
}
inline bool TestBit(unsigned int auiFlags, unsigned int auiBit) {
    return (auiFlags >> auiBit) & 1;
}
inline Actor *AsActor(TESObjectREFR *apRef) {
    return apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : 0;
}

inline ObjectRefHandle AsRefHandle(const ActorHandle &handle) {
    ObjectRefHandle ref;
    ref.iBits = handle.iBits;
    return ref;
}
inline const ActorValueInfo &Charisma() {
    return *ActorValue::QInstance().pCHARISMA;
}
class PlayerCharacter : public Actor {
  public:
    unsigned char pad_0490[0xe01 - 0x490];
    bool bUpdateAutoAimActor : 1; // 0xe01
    bool bAutoReload : 1;
    bool bUsingScopeWithOverlay : 1;
    bool bSteadyingWeapon : 1;
    bool bSpeechChallengeReward : 1;
};

class TESQuest {
  public:
    ObjectRefHandle GetAliasedRef(unsigned int aiAliasID) const;
};
struct DIALOGUE_DATA {
    char cFlags;
    char type;
    unsigned short iSubtype;
};
class TESTopic : public TESForm {
  public:
    char pad_0020[0x10];
    DIALOGUE_DATA m_Data; // 0x30
};
class TESTopicInfo : public TESForm {
  public:
    TESTopic *pParentTopic; // 0x20
};
class DialogueItem {
  public:
    char pad_0000[0x20];
    TESTopic *pTopic; // 0x20
};
struct ViewCasterData {
    ObjectRefHandle hActivatePickRef;    // 0x0
    ObjectRefHandle hMagnetismRef;       // 0x4
    ObjectRefHandle hTelekinesisPickRef; // 0x8
    ObjectRefHandle hDialoguePickRef;    // 0xc
    NiAVObject *pAVObject;               // 0x10
    NiAVObject *pShapeCastAVObject;      // 0x18
    unsigned int uiCollisionGroup;       // 0x20
};
class ViewCasterBase {
  public:
    ViewCasterData GetViewCasterData() const;
};
class BGSScene {
  public:
    char pad_0000[0x28];
    unsigned int m_uFlags; // 0x28 (NiTFlags<unsigned int,BGSScene>)
    char pad_002c[0xa8 - 0x2c];
    TESQuest *pParentQuest;   // 0xa8
    BGSScene *pTemplateScene; // 0xb0
    unsigned int uiFlags;     // 0xb8
    // A template scene supplies its own flags.
    __forceinline bool GetPreventPlayerExitDialogue() const {
        if (pTemplateScene)
            return (pTemplateScene->uiFlags >> 6) & 1;
        return (uiFlags >> 6) & 1;
    }
};
class MenuTopicManager {
  public:
    char pad_0000[0x14];
    ObjectRefHandle hSpeaker;     // 0x14
    ObjectRefHandle hLastSpeaker; // 0x18
    BSInputEnableLayer* pInputLayer;            // 0x20
    float fReLookTimer;           // 0x28
    float fNotInMenuTimer;        // 0x2c
    char pad_0030[0x4c - 0x30];
    bool bMenuOpen;                     // 0x4c
    bool bShutMenu;                     // 0x4d
    bool bCanSkip;                      // 0x4e
    bool bShuttingDown;                 // 0x4f
    bool bMenuSlow;                     // 0x50
    bool bDoneFOV;                      // 0x51
    bool bLeaveMenuOpen;                // 0x52
    bool bShowhelpbutton;               // 0x53
    bool bNeedEnterDialogueAction;      // 0x54
    bool bAllowInput;                   // 0x55
    bool b3rdPersonCameraReady;         // 0x56
    bool bSpeechChallengeAlwaysSucceed; // 0x57
    bool bSpeechChallengeAlwaysFail;    // 0x58
    ObjectRefHandle QSpeaker() const { return hSpeaker; }
};
// The player's dialogue target, read by value (Actor::hDialogueItemTarget)
inline ObjectRefHandle QDialogueItemTarget(const Actor *apActor) {
    return apActor->hDialogueItemTarget;
}

extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern ModelLoader *BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern bool bchallengesent;
extern ViewCasterBase *BSTSingletonSDMBase_pinstanceS_ViewCaster;
extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCharacter *pPlayer_2;
extern float appTimer_fDelta;
extern float real_bf800000; // -1.0f: the listing reads this global, not a pooled literal
extern float fAIPercentVoicePlayListenIdle_uValue_str; // 70.0: read before the call, so not a literal
extern const char *sSpeechChallengeFailed_uValue_str;
inline UI *GetUI() {
    return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
}
inline PlayerCharacter *GetPlayer() {
    return pPlayer_2;
}

extern void MenuTopicManager_SetSpeaker(MenuTopicManager *self, TESObjectREFR *apRef); // MenuTopicManager::SetSpeaker
extern void AIProcess_ModAwarePlayerTimer(AIProcess *self, float afTimer);               // AIProcess::ModAwarePlayerTimer
extern void MenuTopicManager_StartCamera(MenuTopicManager *self);                       // MenuTopicManager::StopCamera
extern void MenuTopicManager_StopCamera(MenuTopicManager *self);           // MenuTopicManager::StopCamera (second address)
extern TESObjectREFR *MenuTopicManager_GetActorIsInDialogue(MenuTopicManager *self); // MenuTopicManager::GetActorIsInDialogue
extern const BSFixedString &InterfaceStrings_QDialogueMenu();                 // InterfaceStrings::QDialogueMenu
extern bool UI_GetMenuOpen_BSFixedString(UI *self, const BSFixedString &aMenuName); // UI::GetMenuOpen
extern void DialogueMenuUtils_OpenMenu();                                         // DialogueMenuUtils::OpenMenu
extern bool MenuTopicManager_Initialize(MenuTopicManager *self, TESObjectREFR *apSpeaker, bool abForceGreet,
                          TESTopicInfo *apGreetingInfo,
                          bool abSkipSpeakGreeting); // MenuTopicManager::Initialize
extern void BGSSceneActionPlayerDialogue_SendHasSpeechChallenge(class BGSSceneActionPlayerDialogue *self,
                          BGSScene *apParentScene);                  // SendHasSpeechChallenge
extern void AIProcess_SetSoundOutPutModel(AIProcess *self, BGSSoundOutput *apModel); // AIProcess::SetSoundOutPutModel
extern TESTopicInfo *BGSSceneActionPlayerDialogue_GetCurrentTopicInfo(const class BGSSceneActionPlayerDialogue *self, BGSScene *apParentScene,
                                   TESObjectREFR *apTarget,
                                   int aeType);              // GetCurrentTopicInfo
extern int TESTopicInfo_GetChallengeLevel(const TESTopicInfo *self);          // TESTopicInfo::GetChallengeLevel
extern int TESTopicInfo_GetSuccessLevel(const TESTopicInfo *self);          // TESTopicInfo::GetSuccessLevel
extern void TESTopicInfo_SetSuccessLevel(TESTopicInfo *self, int aueLevel); // TESTopicInfo::SetSuccessLevel
extern float AiFormulas_GetSpeechChallengeChance(float afCharisma, int aeChallengeLevel,
                           TESObjectREFR *apRefTarget);                 // AiFormulas::GetSpeechChallengeChance
extern unsigned int BSRandom_UnsignedInt_uint(unsigned int aMax);                   // BSRandom::UnsignedInt
extern void PlayerCharacter_SetChallengeTestInfo(PlayerCharacter *self, TESTopicInfo *apInfo); // PlayerCharacter::SetChallengeTestInfo
extern void BGSScene_SetLastSpeakerID(BGSScene *self, unsigned int aiValue);        // BGSScene::SetLastSpeakerID
extern void BGSScene_SetLastTarget(BGSScene *self, TESObjectREFR *apRef);        // BGSScene::SetLastTarget
extern bool ModelLoader_IsReferenceQueued(const ModelLoader *self, const TESObjectREFR *apRef); // ModelLoader::IsReferenceQueued
// The call passes the address of the returned handle, so use a reference for the trivial handle type.
extern void AIProcess_SetDialogueTarget(AIProcess *self, const ActorHandle &hActor);
extern bool AIProcess_ProcessGreet_TESTopic(AIProcess *self, Actor *apActor, TESTopic *apGreetTopic, TESTopicInfo *apGreetTopicInfo,
                          bool abForceSub, bool abStop, bool abQue, bool abSayCallBack); // AIProcess::ProcessGreet
extern BGSScene *TESTopicInfo_GetScene(const TESTopicInfo *self);                                // TESTopicInfo::GetScene
extern void MenuTopicManager_SetCanSkip(MenuTopicManager *self, bool abSkip);  // MenuTopicManager::SetCanSkip
extern DialogueItem *AIProcess_GetGreetingInfo(AIProcess *self);             // AIProcess::GetGreetingInfo
extern TESTopicInfo *PlayerCharacter_GetChallengeTestInfo(const PlayerCharacter *self); // PlayerCharacter::GetChallengeTestInfo
extern void SendHUDMessage_ShowHUDMessage(const char *apcMessageA, const char *apcSoundA, bool abThrottle,
                          bool abWarning);                                  // ShowHUDMessage
extern bool PlayerCamera_QCameraEquals(const PlayerCamera *self, unsigned int auiState); // PlayerCamera::QCameraEquals
extern bool Actor_CanHeadTrack(Actor *self, const TESObjectREFR &arRef, bool abCheckLineOfSight); // Actor::CanHeadTrack
extern bool Actor_CalculateIsFacingActor(const Actor *self, TESObjectREFR *apTarget); // Actor::CalculateIsFacingActor
extern void ExtraDataList_RemoveSayToInfoExtra(ExtraDataList *self);                        // ExtraDataList::RemoveSayToInfoExtra
extern void TESObjectREFR_Speak(TESObjectREFR *self, TESTopic *apTopic,
                          BGSSoundOutput *apOutputModel);             // TESObjectREFR::Speak
extern ExtraSayToTopicInfo *ExtraDataList_GetSayToExtra(const ExtraDataList *self); // ExtraDataList::GetSayToExtra
extern bool AIProcess_GetGreetingFlag(const AIProcess *self);                     // AIProcess::GetGreetingFlag
extern float Actor_GetPercentVoiceDone(Actor *self);                              // Actor::GetPercentVoiceDone
extern bool AIProcess_SetupSpecialIdle(AIProcess *self, Actor &arActor, int aeDefaultAction, class TESIdleForm *apIdle,
                          bool abTestConditions,
                          TESObjectREFR *apTargetOverride);                        // AIProcess::SetupSpecialIdle
extern void Actor_PlayListenIdle(Actor *self, class TESIdleForm *apResponseListenerIdle); // Actor::PlayListenIdle
extern void PlayerCharacter_SetLastDialogueInput(PlayerCharacter *self, int aeInput); // PlayerCharacter::SetLastDialogueInput
extern bool BGSScene_DisplayPlayerSpeechChallenge(BGSScene *self);                     // BGSScene::DisplayPlayerSpeechChallenge
extern void BGSScene_SetPlayerWalkAway(BGSScene *self, bool abFlag);        // BGSScene::SetPlayerWalkAway
extern void BGSScene_StartWalkAway(BGSScene *self);                     // BGSScene::StartWalkAway

class BGSSceneAction {
  public:
    bool TestFlag(unsigned int auiBit) const { return (iFlags >> auiBit) & 1; }
    virtual ~BGSSceneAction();
    virtual bool Load(class TESFile *apFile);
    virtual void InitItem(BGSScene *apParentScene);
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy(BGSSceneAction *apCopy);
    virtual bool IsPackageActive(BGSScene *, class TESPackage *, Actor *) const;
    virtual bool QFaceHeadTrackTarget(const BGSScene *) const;
    virtual void unresolved_vfunc_8();
    virtual bool QActionCanEnd() const;
    virtual void unresolved_vfunc_10();
    virtual void LoadGame(BGSScene *, class BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void SaveGame(class BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void Revert(class BGSLoadFormBuffer *);
    virtual void InitLoadGame(BGSScene *, class BGSLoadFormBuffer *);
    virtual void ResetActionData(BGSScene *apParentScene);
    virtual void SetInput();
    virtual float GetActionPercentDone(const BGSScene *);
    virtual void StartAction(BGSScene *);
    virtual void EndAction(BGSScene *);
    virtual void UpdateAction(BGSScene *);
    unsigned int iActorID;      // 0x8
    unsigned short iStartPhase; // 0xc
    unsigned short iEndPhase;   // 0xe
    unsigned int iFlags;        // 0x10
    bool bActive : 1;           // 0x14
    bool bActionComplete : 1;
    unsigned int iUniqueID : 30; // 0x18
};
class BGSSceneActionConversationBase : public BGSSceneAction {
  public:
    TESTopic *pResponseTopicsA[4];                  // 0x20
    class BGSKeyword *pResponseSubtypeKeywordsA[4]; // 0x40
    BGSSoundOutput *pOutputModel;                   // 0x60
    char iHeadTrackTargetA[0x18];                   // 0x68 BSTArray<unsigned int,BSTArrayHeapAllocator>
    unsigned int iHeadTargetValue;                  // 0x80
    float fHeadTrackChangeTimer;                    // 0x84
    TESTopic *pCurrentTopic;                        // 0x88
};
class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase {
  public:
    virtual void UpdateAction(BGSScene *apParentScene);
    unsigned int iDialogueTarget;                      // 0x90
    TESTopic *pNPCResponseTopicsA[4];                  // 0x98
    class BGSKeyword *pNPCResponseSubtypeKeywordsA[4]; // 0xb8
    TESTopic *pTopic;                                  // 0xd8
    int ePlayerInput;                                  // 0xe0
};

inline bool VoicePercentAbove(Actor *apActor, float afPercent) {
    return Actor_GetPercentVoiceDone(apActor) > afPercent;
}
// The listener idle for the player's response (DEFAULT_OBJECT 0x55-0x58); a plain listen idle when it does not
// start.
static __forceinline void PlayResponseIdle(Actor *apActor, int aeIdle) {
    if (!AIProcess_SetupSpecialIdle(apActor->pCurrentProcess, *apActor, aeIdle, 0, true, 0))
        Actor_PlayListenIdle(apActor, 0);
}

// src: PC_PDB_2019 0x1402c4f80
void BGSSceneActionPlayerDialogue::UpdateAction(BGSScene *apParentScene) {
    TESQuest *pquest = apParentScene->pParentQuest;
    NiPointer<TESObjectREFR> spref = GetSmartPointer(pquest->GetAliasedRef(iActorID));
    if (spref) {
        Actor *pactor = AsActor(spref);
        NiPointer<TESObjectREFR> spspeaker = GetSmartPointer(BSTSingletonSDMBase_pinstanceS_MenuTopicManager->QSpeaker());
        if (spspeaker && V(spspeaker)->GetCurrentScene() == apParentScene) {
            if (spspeaker != spref) {
                MenuTopicManager_SetSpeaker(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, spref);
                spspeaker = spref;
            }
            Actor *pspeakerActor = AsActor(spspeaker);
            if (!TestFlag(25)) {
                if (ePlayerInput == 4) {
                    if (!V(spspeaker)->IsTalking()) {
                        AIProcess_ModAwarePlayerTimer(pPlayer_2->pCurrentProcess, real_bf800000 * appTimer_fDelta);
                        if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bCanSkip)
                            MenuTopicManager_StartCamera(BSTSingletonSDMBase_pinstanceS_MenuTopicManager);
                    }
                    NiPointer<TESObjectREFR> sphead = GetSmartPointer(pquest->GetAliasedRef(iDialogueTarget));
                    NiPointer<TESObjectREFR> spitem = GetSmartPointer(QDialogueItemTarget(pPlayer_2));
                    if (!sphead)
                        sphead = MenuTopicManager_GetActorIsInDialogue(BSTSingletonSDMBase_pinstanceS_MenuTopicManager) ? MenuTopicManager_GetActorIsInDialogue(BSTSingletonSDMBase_pinstanceS_MenuTopicManager) : spitem.operator->();
                    if (sphead && V(sphead)->Get3D()) {
                        if (!UI_GetMenuOpen_BSFixedString(GetUI(), InterfaceStrings_QDialogueMenu())) {
                            if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->fNotInMenuTimer <= 0.0f ||
                                apParentScene->GetPreventPlayerExitDialogue()) {
                                ViewCasterData currentVCData = BSTSingletonSDMBase_pinstanceS_ViewCaster->GetViewCasterData();
                                NiPointer<TESObjectREFR> spcurrentpickref =
                                    GetSmartPointer(currentVCData.hActivatePickRef);
                                if (spref->pLoadedData && spcurrentpickref == spref) {
                                    if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen)
                                        DialogueMenuUtils_OpenMenu();
                                    else
                                        MenuTopicManager_Initialize(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, sphead, true, 0, false);
                                }
                            }
                        }
                        if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bAllowInput && !bchallengesent) {
                            bchallengesent = true;
                            BGSSceneActionPlayerDialogue_SendHasSpeechChallenge(this, apParentScene);
                        } else if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bCanSkip) {
                            BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bShowhelpbutton = true;
                        }
                    }
                } else if (!V(pPlayer_2)->IsTalking()) {
                    if (pOutputModel)
                        AIProcess_SetSoundOutPutModel(pPlayer_2->pCurrentProcess, pOutputModel);
                    TESTopicInfo *pinfo;
                    if (pactor && pactor == TESObjectREFR_pPlayerRefr)
                        pinfo = BGSSceneActionPlayerDialogue_GetCurrentTopicInfo(this, apParentScene, spspeaker, SAPR_NONE);
                    else
                        pinfo = BGSSceneActionPlayerDialogue_GetCurrentTopicInfo(this, apParentScene, spref, SAPR_NONE);
                    if (pinfo) {
                        if (TESTopicInfo_GetChallengeLevel(pinfo)) {
                            if (TESTopicInfo_GetSuccessLevel(pinfo) == -1) {
                                if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bSpeechChallengeAlwaysSucceed)
                                    TESTopicInfo_SetSuccessLevel(pinfo, CC_SUCCESS_SUCCEED);
                                else if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bSpeechChallengeAlwaysFail)
                                    TESTopicInfo_SetSuccessLevel(pinfo, CC_SUCCESS_FAIL);
                                else {
                                    float fchance = AiFormulas_GetSpeechChallengeChance(GetPlayer()->GetActorValue(Charisma()),
                                                                  TESTopicInfo_GetChallengeLevel(pinfo), spspeaker);
                                    if (BSRandom_UnsignedInt_uint(0xffffffff) % 100 < (unsigned int)fchance)
                                        TESTopicInfo_SetSuccessLevel(pinfo, CC_SUCCESS_SUCCEED);
                                    else
                                        TESTopicInfo_SetSuccessLevel(pinfo, CC_SUCCESS_FAIL);
                                }
                                PlayerCharacter_SetChallengeTestInfo(pPlayer_2, pinfo);
                            } else {
                                PlayerCharacter_SetChallengeTestInfo(pPlayer_2, pinfo);
                                pPlayer_2->bSpeechChallengeReward = true;
                            }
                        } else {
                            PlayerCharacter_SetChallengeTestInfo(pPlayer_2, 0);
                        }
                        pTopic = pinfo->pParentTopic;
                    }
                    AIProcess *pprocess = pPlayer_2->pCurrentProcess;
                    if (!QActionCanEnd()) {
                        BGSScene_SetLastSpeakerID(apParentScene, 0xfffffffe);
                        BGSScene_SetLastTarget(apParentScene, spspeaker);
                    }
                    if (!ModelLoader_IsReferenceQueued(BSTSingletonSDMBase_pinstanceS_ModelLoader, pPlayer_2) && pTopic) {
                        NiPointer<TESObjectREFR> sphead = GetSmartPointer(pquest->GetAliasedRef(iDialogueTarget));
                        if (sphead) {
                            if (AsActor(sphead))
                                AIProcess_SetDialogueTarget(pprocess, V(AsActor(sphead))->Actor_GetActorHandle());
                            PlayerCharacter *player = pPlayer_2;
                            player->hDialogueItemTarget = V(sphead)->TESObjectREFR_GetHandle();
                        }
                        if (pinfo && pprocess &&
                            AIProcess_ProcessGreet_TESTopic(pprocess, pPlayer_2, pTopic, pinfo, false, false, false, false)) {
                            pCurrentTopic = pinfo->pParentTopic;
                            iFlags |= 0x2000000;
                            if (TESTopicInfo_GetScene(pinfo) == apParentScene) {
                                iFlags |= 0x2000;
                                apParentScene->m_uFlags |= 0x400;
                            }
                            apParentScene->uiFlags &= ~0x400;
                            MenuTopicManager_SetCanSkip(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, false);
                        } else {
                            EndAction(apParentScene);
                        }
                    }
                }
            } else if (!TestFlag(14)) {
                if (pactor && V(pactor)->IsTalking()) {
                    DialogueItem *pgreeting = AIProcess_GetGreetingInfo(pactor->pCurrentProcess);
                    if (pgreeting) {
                        unsigned short usSubtype = pgreeting->pTopic->m_Data.iSubtype;
                        if (usSubtype == 0x11 || usSubtype == 0x76 || usSubtype == 0x58)
                            return;
                    }
                }
                if (TestBit(pPlayer_2->uiMoreFlags, 1) || !V(pPlayer_2)->IsTalking()) {
                    if (PlayerCharacter_GetChallengeTestInfo(pPlayer_2) && !TESTopicInfo_GetSuccessLevel(PlayerCharacter_GetChallengeTestInfo(pPlayer_2)))
                        SendHUDMessage_ShowHUDMessage(sSpeechChallengeFailed_uValue_str, 0, true, true);
                    TESTopicInfo *pinfo = BGSSceneActionPlayerDialogue_GetCurrentTopicInfo(this, apParentScene, pPlayer_2, SAPR_NONE);
                    if (pinfo) {
                        pCurrentTopic = pTopic = pinfo->pParentTopic;
                        if (pactor) {
                            AIProcess *pprocess = pactor->pCurrentProcess;
                            V(pactor)->StopCurrentDialogue(false);
                            apParentScene->uiFlags |= 0x400;
                            if ((PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12) || (pactor->nVisFlags & 7) == 7) &&
                                Actor_CanHeadTrack(pspeakerActor, *pPlayer_2, false) && TestFlag(22))
                                Actor_CalculateIsFacingActor(pactor, pPlayer_2);
                            if (!ModelLoader_IsReferenceQueued(BSTSingletonSDMBase_pinstanceS_ModelLoader, pactor) && pTopic && pprocess) {
                                AIProcess_SetDialogueTarget(pprocess, V(pPlayer_2)->Actor_GetActorHandle());
                                const ObjectRefHandle &h = AsRefHandle(V(pPlayer_2)->Actor_GetActorHandle());
                                pactor->hDialogueItemTarget = h;
                                if (pOutputModel)
                                    AIProcess_SetSoundOutPutModel(pprocess, pOutputModel);
                                if (!QActionCanEnd()) {
                                    BGSScene_SetLastSpeakerID(apParentScene, iActorID);
                                    BGSScene_SetLastTarget(apParentScene, pPlayer_2);
                                }
                                if (AIProcess_ProcessGreet_TESTopic(pprocess, pactor, pTopic, pinfo, false, false, false, false)) {
                                    MenuTopicManager_StopCamera(BSTSingletonSDMBase_pinstanceS_MenuTopicManager);
                                    MenuTopicManager_StartCamera(BSTSingletonSDMBase_pinstanceS_MenuTopicManager);
                                    iFlags |= 0x4000;
                                    if (TESTopicInfo_GetScene(pinfo) == apParentScene) {
                                        iFlags |= 0x2000;
                                        apParentScene->m_uFlags |= 0x400;
                                    }
                                } else {
                                    EndAction(apParentScene);
                                }
                            }
                        } else {
                            ExtraDataList_RemoveSayToInfoExtra(spspeaker->spExtraList.pPtr);
                            TESObjectREFR_Speak(spspeaker, pTopic, pOutputModel);
                            if (!QActionCanEnd()) {
                                BGSScene_SetLastSpeakerID(apParentScene, iActorID);
                                BGSScene_SetLastTarget(apParentScene, pPlayer_2);
                            }
                            MenuTopicManager_SetCanSkip(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, false);
                            if (ExtraDataList_GetSayToExtra(spspeaker->spExtraList.pPtr)) {
                                iFlags |= 0x4000;
                            } else {
                                EndAction(apParentScene);
                            }
                        }
                    } else {
                        EndAction(apParentScene);
                    }
                }
            } else {
                if (pactor &&
                    (V(pactor)->IsDead(true) || TestBit(pactor->iFormFlags, 11) ||
                     !((V(pactor)->IsTalking() || V(pPlayer_2)->IsTalking() || pactor->pCurrentProcess) &&
                       AIProcess_GetGreetingFlag(pactor->pCurrentProcess)))) {
                    EndAction(apParentScene);
                } else if (pTopic && pspeakerActor && !TestFlag(26) &&
                           VoicePercentAbove(pPlayer_2, fAIPercentVoicePlayListenIdle_uValue_str)) {
                    switch (ePlayerInput) {
                    case 0:
                        PlayResponseIdle(pspeakerActor, 0x55);
                        break;
                    case 1:
                        PlayResponseIdle(pspeakerActor, 0x56);
                        break;
                    case 2:
                        PlayResponseIdle(pspeakerActor, 0x58);
                        break;
                    case 3:
                        PlayResponseIdle(pspeakerActor, 0x57);
                        break;
                    }
                    iFlags |= 0x4000000;
                }
            }
        } else if (spref == spspeaker || (spspeaker && V(spspeaker)->GetCurrentScene() &&
                                          V(pPlayer_2)->IsInScene(V(spspeaker)->GetCurrentScene()))) {
            if (!apParentScene->GetPreventPlayerExitDialogue()) {
                BGSScene_SetPlayerWalkAway(apParentScene, true);
                BGSScene_StartWalkAway(apParentScene);
            }
        } else {
            ViewCasterData currentVCData = BSTSingletonSDMBase_pinstanceS_ViewCaster->GetViewCasterData();
            NiPointer<TESObjectREFR> spcurrentpickref = GetSmartPointer(currentVCData.hActivatePickRef);
            if (V(spref)->Get3D() && spcurrentpickref == spref) {
                MenuTopicManager_SetSpeaker(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, spref);
                PlayerCharacter_SetLastDialogueInput(pPlayer_2, SAPR_NONE);
                if (V(spref)->GetCurrentScene() &&
                    V(pPlayer_2)->GetCurrentScene() != V(spref)->GetCurrentScene()) {
                    V(pPlayer_2)->SetCurrentScene(V(spref)->GetCurrentScene());
                    if (V(pPlayer_2)->GetCurrentScene())
                        BGSScene_DisplayPlayerSpeechChallenge(V(pPlayer_2)->GetCurrentScene());
                }
            } else if (V(pPlayer_2)->GetCurrentScene() == apParentScene &&
                       apParentScene->GetPreventPlayerExitDialogue()) {
                V(pPlayer_2)->SetCurrentScene(0);
            }
        }
    }
}
}   // namespace ns_BGSSceneActionPlayerDialogue_UpdateAction
#pragma pop_macro("VPAD")
#pragma pop_macro("VPAD10")

// @f4 0x1402c5e10  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:882
namespace ns_BGSSceneActionPlayerDialogue_InitLoadGame {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
public:
    static void DialogueConversationCallBack(void* apData, bool abStarted);
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle is cleared and the pointer points at nothing.
// src: PC_PDB_2019 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// A quest; its aliases name the references that fill them.  src: f4decomp_symbols.json (TESQuest::GetAliasedRef)
class TESQuest : public TESForm {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(unsigned int auiAliasID) const;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};


// A scene of a quest.  src: PC_PDB_2019 BGSScene (layout)
class BGSScene : public TESForm, public IKeywordFormBase {
public:
    uint32_t m_uFlags;
    Unknown_Array<BGSScenePhase*> PhasesA;
    Unknown_Array<unsigned int> ActorsA;
    Unknown_Array<unsigned int> ActorFlagsA;
    Unknown_Array<unsigned int> ActorProgressionFlagsA;
    Unknown_Array<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    unsigned int uiFlags;
    TESCondition RepeatConditions;
    unsigned int iSpeakerID;
    unsigned int iCurrentActivePhase;
    unsigned int iStartPhase;
    float fRandomSceneTimer;
    float fMaxREFDistanceCenter;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRef;
    bool bShouldNotRotateToTrack;
};



// The shared part of the scene actions that run a conversation.  src: PC_PDB_2019 BGSSceneActionConversationBase
class BGSSceneActionConversationBase : public BGSSceneAction {
public:
    TESTopic* pResponseTopicsA[4];
    BGSKeyword* pResponseSubtypeKeywordsA[4];
    BGSSoundOutput* pOutputModel;
    Unknown_Array<unsigned int> iHeadTrackTargetA;
    unsigned int iHeadTargetValue;
    float fHeadTrackChangeTimer;
    TESTopic* pCurrentTopic;
};

// How the player answers in a player dialogue action.  src: PC_PDB_2019 SCENE_ACTION_PLAYER_RESPONSE_TYPE
enum SCENE_ACTION_PLAYER_RESPONSE_TYPE {
};

// A scene action in which the player speaks.  src: PC_PDB_2019 BGSSceneActionPlayerDialogue
class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase {
public:
    virtual void InitLoadGame(BGSScene* apParentScene, BGSLoadFormBuffer*);

    unsigned int iDialogueTarget;
    TESTopic* pNPCResponseTopicsA[4];
    BGSKeyword* pNPCResponseSubtypeKeywordsA[4];
    TESTopic* pTopic;
    SCENE_ACTION_PLAYER_RESPONSE_TYPE ePlayerInput;
};

// Restarts the conversation callback of the speaking actor of an action still running.
// src: PC_PDB_2019 0x1402c5e10
void BGSSceneActionPlayerDialogue::InitLoadGame(BGSScene* apParentScene, BGSLoadFormBuffer*)
{
    if (bActive && !bActionComplete) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(apParentScene->pParentQuest->GetAliasedRef(iActorID));
        if (spref) {
            Actor::DialogueConversationCallBack(reinterpret_cast<void*>(static_cast<uintptr_t>(spref->iFormID)), true);
        }
    }
}
}   // namespace ns_BGSSceneActionPlayerDialogue_InitLoadGame

// @f4 0x1402c6170  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:803
namespace ns_BGSSceneActionPlayerDialogue_GetCurrentTopicInfo {
// src: PC_PDB_2019 0x1402c6170 (function name, the parameters apParentScene, apTarget and aeType and the local spref)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method, typedef and template argument names and the layouts
// of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class BGSDialogueBranch;
class BGSKeyword;
class BGSSoundOutput;
class HandleManager;
class PlayerCharacter;
class TESTopicInfo;
class TESQuest;

// src: PDB 1.10.155 (enumeration, the enumerators)
enum SCENE_ACTION_PLAYER_RESPONSE_TYPE
{
    SAPR_POSITIVE = 0,
    SAPR_NEGATIVE = 1,
    SAPR_NEUTRAL = 2,
    SAPR_QUESTION = 3,
    SAPR_COUNT = 4,
    SAPR_NONE = 4
};

// src: PDB 1.10.155 (enumeration, the enumerator)
enum DIALOGUE_TYPE
{
    DT_PLAYERDIALOGUE = 0
};

// src: PDB 1.10.155 (enumeration, the enumerators)
enum DIALOGUE_SUBTYPE
{
    DST_PLAYERDIALOGUE_CUSTOM = 0,
    DST_PLAYERDIALOGUE_PLAYER_RUMOR = 2
};

// src: PDB 1.10.155 (class template, member, the constructor, the destructor, the conversion, the dereference, the assignment
// of a pointer and getPtr)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pReleased = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pReleased) pReleased->DecRefCount();
        }
        return *this;
    }

    T* getPtr() const { return m_pObject; }

protected:
    T* m_pObject;
};

// src: PDB 1.10.155 (class, base, the constants, the destructor, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    enum Constants
    {
        REFCOUNT_BITS = 10,
        REFCOUNT_MASK = 0x3ff,
        VALIDITY_BIT = 1,
        HANDLE_INDEX_MASK = 0x1fffff
    };

    virtual ~BSHandleRefObject();

    void IncRefCount();
    void DecRefCount();
    unsigned int QHandleEntryIndex() const;
};

// src: PDB 1.10.155 (the handle reference count's increment; no shared-map copy)
inline void BSHandleRefObject::IncRefCount()
{
    _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
}

// src: PDB 1.10.155 (the decrement, which deletes the object when no reference is left; no shared-map copy)
inline void BSHandleRefObject::DecRefCount()
{
    if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & REFCOUNT_MASK) == 0) DeleteThis();
}

// src: PDB 1.10.155 (the handle entry index kept above the count and the validity bit; no shared-map copy)
inline unsigned int BSHandleRefObject::QHandleEntryIndex() const
{
    return m_uiRefCount >> (REFCOUNT_BITS + VALIDITY_BIT);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PDB 1.10.155 (class template, the constants, member, QAge, QIndex and IsBitwiseNull; the handle manager's interface reads
// the protected members, so the debug data's labels imply its friend line)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum HandleBitfieldConstants
    {
        H_ARRAY_BITS = IndexBits,
        H_AGE_BITS = AgeBits,
        H_AGE_OFFSET = IndexBits,
        H_ARRAY_MASK = (1 << IndexBits) - 1,
        H_AGE_MASK = ((1 << AgeBits) - 1) << IndexBits
    };

protected:
    template <class T, class Manager>
    friend class BSPointerHandleManagerInterface;

    unsigned int QAge() const { return iBits & H_AGE_MASK; }
    unsigned int QIndex() const { return iBits & H_ARRAY_MASK; }
    bool IsBitwiseNull() const { return !iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template, base, the copy constructor)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
};

// src: PDB 1.10.155 (class template, the nested class Entry with its constants, members, IsValid with its parameter aiAge, QAge
// and IsInUse)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        enum EntryBitfieldConstants
        {
            FREE_LIST_MASK = 0x1fffff,
            AGE_INC = 0x200000,
            IN_USE_BIT = 0x4000000
        };

        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & Handle::H_AGE_MASK; }
        unsigned int IsInUse() const { return iHandleEntryBits & IN_USE_BIT; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PDB 1.10.155 (class, base)
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle manager's table of
// entries: a class template's static the shared map does not name, so it is read through its address.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 0x14000ac90 (GetSmartPointer, the parameters aHandle and spSmartPointerOut); src: PDB 1.10.155
// (class template, the typedefs ObjectType, H and EntryType)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T> H;
    typedef typename Manager::Entry EntryType;

    static bool GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ac90 (the TESObjectREFR instance)
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut)
{
    if (!aHandle.IsBitwiseNull())
    {
        const unsigned int uiIndex = aHandle.QIndex();
        const unsigned int uiAge = aHandle.QAge();

        EntryType& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];

        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());

        // the entry must still be in use, of the handle's age, and the object must still name this entry
        if (!rEntry.IsValid(uiAge) ||
            spSmartPointerOut->QHandleEntryIndex() != uiIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }

    return spSmartPointerOut != 0;
}

// src: PDB 1.10.155 (class template, base, the typedefs ObjectType and H, the constructor from a handle)
template <class HandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename HandleManagerInterface::ObjectType>
{
public:
    typedef typename HandleManagerInterface::ObjectType ObjectType;
    typedef typename HandleManagerInterface::H H;

    BSPointerHandleSmartPointer(const H& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (class, the first two bases, the destructor)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
protected:
    virtual ~TESObjectREFR();

public:
    uint8_t unknown030[0xe0];
};

// src: PDB 1.10.155 (class, the first base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PC_PDB_2019 0x140eb8a10 (ClearRumorInfos); src: PDB 1.10.155 (class, base; the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    void ClearRumorInfos();

    uint8_t unknown490[0x980];
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;

// src: PC_PDB_2019 0x1405dcf60 (GetAliasedRef, its parameter aiAliasID); src: PDB 1.10.155 (class; the size, 0x2f0)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(unsigned int aiAliasID) const;

    uint8_t unknown000[0x2f0];
};

// src: PC_PDB_2019 0x14061a7a0 (GetMatchingInfo, its parameters apSpeaker and apTarget); src: PDB 1.10.155 (class; the size, 0x78)
class TESTopic
{
public:
    TESTopicInfo* GetMatchingInfo(TESObjectREFR* apSpeaker, TESObjectREFR* apTarget) const;

    uint8_t unknown000[0x78];
};

class BGSScene;

// src: PDB 1.10.155 (class; the member at its offset, the size, 0xe8)
class BGSScene
{
public:
    uint8_t unknown000[0xa8];
    TESQuest* pParentQuest;   // a8
    uint8_t unknown0b0[0x38];
};

// src: PC_PDB_2019 0x1407fa8e0 (GetRunningQuestTopicInfo, its parameters aeType, aeSubtype, apActor, apTarget, apPrevTopic,
// apBranch and apKeyword); src: PDB 1.10.155 (class; the size, 0x108)
class BGSStoryTeller
{
public:
    TESTopicInfo* GetRunningQuestTopicInfo(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apActor,
                                           TESObjectREFR* apTarget, TESTopic* apPrevTopic, BGSDialogueBranch* apBranch,
                                           BGSKeyword* apKeyword);

    uint8_t unknown000[0x108];
};

// The singleton's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr (src: PDB 1.10.155),
// which the game reads where the code calls QInstance().
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;   // BGSStoryTeller's pinstanceS (src: PDB 1.10.155)


// BGSSceneActionConversationBase::pResponseUsesSubtypeFlagA (src: PDB 1.10.155), the subtype flag table: a static member
// the shared map does not name, so it is read through its address inside the two accessors that read it.
extern unsigned int BGSSceneActionConversationBase_pResponseUsesSubtypeFlagA[8];

// src: PDB 1.10.155 (class, base, the static member, members, the destructor, QResponseTopic, QResponseSubtypeKeyword and
// QResponseUsesSubtype with its parameter aeType; the size, 0x90)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    static unsigned int pResponseUsesSubtypeFlagA[8];

    TESTopic* QResponseTopic(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;
    BGSKeyword* QResponseSubtypeKeyword(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;
    bool QResponseUsesSubtype(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;

    TESTopic* pResponseTopicsA[4];             // 20
    BGSKeyword* pResponseSubtypeKeywordsA[4];  // 40
    uint8_t unknown060[0x30];
};

// src: PDB 1.10.155 (class, base, the members, the destructor, QNPCResponseTopic, QNPCResponseSubtypeKeyword and
// QNPCResponseUsesSubtype with its parameter aeType, GetCurrentTopicInfo; the size, 0xe8)
class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase
{
public:
    TESTopic* QNPCResponseTopic(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;
    BGSKeyword* QNPCResponseSubtypeKeyword(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;
    bool QNPCResponseUsesSubtype(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;
    TESTopicInfo* GetCurrentTopicInfo(BGSScene* apParentScene, TESObjectREFR* apTarget,
                                      SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;

    unsigned int iDialogueTarget;                  // 90
    uint8_t unknown094[0x4];
    TESTopic* pNPCResponseTopicsA[4];              // 98
    BGSKeyword* pNPCResponseSubtypeKeywordsA[4];   // b8
    TESTopic* pTopic;                              // d8
    SCENE_ACTION_PLAYER_RESPONSE_TYPE ePlayerInput;   // e0
    uint8_t unknown0e4[0x4];
};

TESTopic* BGSSceneActionConversationBase::QResponseTopic(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const
{
    return pResponseTopicsA[aeType];
}

BGSKeyword* BGSSceneActionConversationBase::QResponseSubtypeKeyword(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const
{
    return pResponseSubtypeKeywordsA[aeType];
}

bool BGSSceneActionConversationBase::QResponseUsesSubtype(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const
{
    return (iFlags & BGSSceneActionConversationBase_pResponseUsesSubtypeFlagA[aeType]) != 0;
}

TESTopic* BGSSceneActionPlayerDialogue::QNPCResponseTopic(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const
{
    return pNPCResponseTopicsA[aeType];
}

BGSKeyword* BGSSceneActionPlayerDialogue::QNPCResponseSubtypeKeyword(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const
{
    return pNPCResponseSubtypeKeywordsA[aeType];
}

bool BGSSceneActionPlayerDialogue::QNPCResponseUsesSubtype(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const
{
    return (iFlags & BGSSceneActionConversationBase_pResponseUsesSubtypeFlagA[aeType + SAPR_COUNT]) != 0;
}

// src: PC_PDB_2019 0x1402c6170
TESTopicInfo* BGSSceneActionPlayerDialogue::GetCurrentTopicInfo(BGSScene* apParentScene, TESObjectREFR* apTarget,
                                                                SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const
{
    TESTopicInfo* pTopicInfo = 0;   // Q14: the topic info found, kept for the bytes (the PDB lists no such local)
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(
        apParentScene->pParentQuest->GetAliasedRef(iActorID));

    if (aeType == SAPR_NONE)
        aeType = ePlayerInput;

    if (aeType != SAPR_NONE)
    {
        if (apTarget != pPlayer_2)
        {
            if (QResponseUsesSubtype(aeType))
            {
                BGSKeyword* pKeyword = QResponseSubtypeKeyword(aeType);
                DIALOGUE_SUBTYPE eSubtype = pKeyword ? DST_PLAYERDIALOGUE_CUSTOM : DST_PLAYERDIALOGUE_PLAYER_RUMOR;

                pTopicInfo = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->GetRunningQuestTopicInfo(
                    DT_PLAYERDIALOGUE, eSubtype, pPlayer_2, apTarget, 0, 0, pKeyword);
                if (!pTopicInfo && eSubtype == DST_PLAYERDIALOGUE_PLAYER_RUMOR)
                {
                    pPlayer_2->ClearRumorInfos();
                    pTopicInfo = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->GetRunningQuestTopicInfo(
                        DT_PLAYERDIALOGUE, eSubtype, pPlayer_2, apTarget, 0, 0, QResponseSubtypeKeyword(aeType));
                }
            }
            else
            {
                TESTopic* pTopic = QResponseTopic(aeType);
                if (pTopic)
                    pTopicInfo = pTopic->GetMatchingInfo(pPlayer_2, spref);
            }
        }
        else if (spref)
        {
            if (QNPCResponseUsesSubtype(aeType))
            {
                BGSKeyword* pKeyword = QNPCResponseSubtypeKeyword(aeType);
                DIALOGUE_SUBTYPE eSubtype = pKeyword ? DST_PLAYERDIALOGUE_CUSTOM : DST_PLAYERDIALOGUE_PLAYER_RUMOR;

                pTopicInfo = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->GetRunningQuestTopicInfo(
                    DT_PLAYERDIALOGUE, eSubtype, spref, pPlayer_2, 0, 0, pKeyword);
                if (!pTopicInfo && eSubtype == DST_PLAYERDIALOGUE_PLAYER_RUMOR)
                {
                    pPlayer_2->ClearRumorInfos();
                    pTopicInfo = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->GetRunningQuestTopicInfo(
                        DT_PLAYERDIALOGUE, eSubtype, spref, pPlayer_2, 0, 0, QNPCResponseSubtypeKeyword(aeType));
                }
            }
            else
            {
                TESTopic* pTopic = QNPCResponseTopic(aeType);
                if (pTopic)
                    pTopicInfo = pTopic->GetMatchingInfo(spref, pPlayer_2);
            }
        }
    }

    return pTopicInfo;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_GetCurrentTopicInfo
