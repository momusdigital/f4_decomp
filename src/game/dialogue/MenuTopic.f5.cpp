// Functions of game/dialogue/MenuTopic in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSTSingletonSDM.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <float.h>
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiAVObject.h"
#include "BSHandleRefObject.h"
#include "types/DialogueItem.h"
#include "types/TESTopicInfo.h"
#include "types/PlayerCamera.h"
#include "types/MenuOpenCloseEvent.h"
#include "types/PositionPlayerEvent.h"
#include "types/BSInputEnableLayer.h"
#include "types/BGSScene.h"
#include "types/BSInputEnableManager.h"
#include "types/UI.h"
#include "enums/DETECTION_PRIORITY.h"
#include "enums/SCENE_ACTION_PLAYER_RESPONSE_TYPE.h"

// @f4 0x140ca32e0  game/dialogue/MenuTopic.cpp:409
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_MenuTopicManager_UpdateSpeaker {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    BSHandleRefObject *object = rEntry.spPointer;
    spSmartPointerOut = static_cast<TESObjectREFR *>(object);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    BSHandleRefObject *object = rEntry.spPointer;
    spSmartPointerOut = static_cast<TESObjectREFR *>(object);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = nullptr;
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

class BGSScene;
class DialogueResponse;
class TESIdleForm;

// Scene calls use the primary reference table immediately after the form slots.
template <class Base> class DialogueMethods : public Base {
public:
  virtual void unresolved_vfunc_74();
  virtual void unresolved_vfunc_75();
  virtual void unresolved_vfunc_76();
  virtual void unresolved_vfunc_77();
  virtual bool IsTalking() const;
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
  virtual BGSScene *GetCurrentScene() const;
  virtual void SetCurrentScene(BGSScene *apScene);
  virtual bool UpdateInDialogue(DialogueResponse *response, bool force);
  bool IsInScene(const BGSScene *scene) const { return GetCurrentScene() == scene; }
  Actor *AsActor() {
    return this->cFormType == 0x41 ? static_cast<Actor *>(static_cast<TESObjectREFR *>(this)) : 0;
  }
};

extern void AIProcess_SetTalkingtoPC(AIProcess *self, bool abTalking);
extern DialogueItem *AIProcess_GetGreetingInfo(AIProcess *self);
extern DialogueResponse *DialogueItem_GetCurrentResponse(const DialogueItem *self);
extern bool AIProcess_GetPickNewIdle(const AIProcess *self);
// The caller tests the low byte of the result before setting the idle flag.
extern bool AIProcess_GetSkipVoiceEndIdleStop(const AIProcess *self);
extern void AIProcess_SetPickNewIdle(AIProcess *self, bool abNew);
// The default action is passed as an integer in the third argument.
extern bool AIProcess_SetupSpecialIdle(AIProcess *self, Actor &arActor, int aeDefaultAction, TESIdleForm *apIdle,
                          bool abTestConditions, TESObjectREFR *apTargetOverride);

class DialogueResponse {
public:
  char pad[0x20];
  TESIdleForm* pSound;
};

class PlayerCharacter : public DialogueMethods<Actor> {
public:
  static PlayerCharacter *GetSingleton();
};
extern PlayerCharacter *pPlayer_2;
// The dialogue input is passed as the integer value four.
extern void PlayerCharacter_SetLastDialogueInput(PlayerCharacter *self, int aeInput);
extern bool Actor_Request360LOS(Actor *self, Actor *apTarget, int aePriority);

// This entry follows the parent scene recursively and tests its dialogue flag.
// It receives only the scene pointer.
extern bool BGSScene_QPlayerDialogueScene(const BGSScene *self);
extern bool BGSScene_DisplayPlayerSpeechChallenge(BGSScene *self);
extern void BGSScene_SetPlayerWalkAway(BGSScene *self, bool abFlag);
class BGSScene {
public:
  char pad00[0x28];
  unsigned sceneFlags;
  char pad2c[0xb0 - 0x2c];
  BGSScene *pParent;
  unsigned flags;
  __forceinline bool IsPlayerDialogue() const {
    if (pParent)
      return BGSScene_QPlayerDialogueScene(pParent);
    return (flags >> 5) & 1;
  }
  __forceinline bool IsInterruptible() const {
    if (pParent)
      return (pParent->flags >> 6) & 1;
    return (flags >> 6) & 1;
  }
  bool TestFlag(unsigned bit) const { return (sceneFlags >> bit) & 1; }
};

inline PlayerCharacter *PlayerCharacter::GetSingleton() { return pPlayer_2; }

class RefPtr : public NiPointer<TESObjectREFR> {
public:
  explicit RefPtr(RefHandle &h) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(h, *this); }
  explicit RefPtr(const RefHandle &h) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(h, *this); }
  DialogueMethods<TESObjectREFR> *operator->() const {
    return static_cast<DialogueMethods<TESObjectREFR> *>(m_pObject);
  }
};

struct ViewCasterData {
  RefHandle hActivatePickRef, hMagnetismRef, hTelekinesisPickRef, hDialoguePickRef;
  NiAVObject *pAVObject, *pShapeCastAVObject;
  unsigned uiCollisionGroup;
};
class ViewCasterBase {
public:
  ViewCasterData GetViewCasterData() const;
  RefHandle QActivatePickRef() const;
};
extern ViewCasterBase *BSTSingletonSDMBase_pinstanceS_ViewCaster;

class PipboyManager {
public:
  char pad[0x1a8];
  unsigned uiState;
  char pad1ac[0x1c6 - 0x1ac];
  bool bTransitionIn, bTransitionOut;
};
extern PipboyManager *BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern bool PipboyManager_QPipboyActive(const PipboyManager *self);

extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern bool PlayerCamera_QCameraEquals(const PlayerCamera *self, unsigned int auiState);
extern const BSFixedString &InterfaceStrings_QDialogueMenu();
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
static inline UI *GetUI() { return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; }
extern void DialogueMenuUtils_OpenMenu();
extern void DialogueMenuUtils_SetLookingAtSpeaker(bool aFlag);
extern void DialogueMenuUtils_ShowButtons();
extern void DialogueMenuUtils_HideButtons();

extern float appTimer_fDelta;
extern float fAIDelayShowDialogueMenuonFocus_uValue_str;
static bool bUpdate;
extern bool bDialogueUseFrustrumCheckNotPick_uValue_str;

class MenuTopicManager : public BSTSingletonSDM<MenuTopicManager, BSTSingletonSDMOpStaticBuffer>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<PositionPlayerEvent> {
public:
  RefHandle hSpeaker;
  RefHandle hLastSpeaker;
  // This routine never takes ownership of the input layer.
  BSInputEnableLayer *pInputLayer;
  float fReLookTimer;
  float fNotInMenuTimer;
  float fRestartMenuOnFocus;
  float fMenuStart;
  float fButtonShowTimer;
  NiPoint3 CenterPoint;
  unsigned uiNumRefsInScene;
  bool bMenuOpen;
  bool bShutMenu;
  bool bCanSkip;
  bool bShuttingDown;
  bool bMenuSlow;
  bool bDoneFOV;
  bool bLeaveMenuOpen;
  bool bShowhelpbutton;
  bool bNeedEnterDialogueAction;
  bool bAllowInput;
  bool b3rdPersonCameraReady;
  bool bSpeechChallengeAlwaysSucceed;
  bool bSpeechChallengeAlwaysFail;
  bool overSceneActor;
  bool bForceCameraRotationonStart;

  void UpdateSpeaker();
  void UpdateFocus(bool over);
  void SetSpeaker(TESObjectREFR *apRef);
  void SetCanSkip(bool abSkip);
  bool IsCraftingMenuOpen();
  bool Initialize(TESObjectREFR *apSpeaker, bool abForceGreet, TESTopicInfo *apGreetingInfo,
                     bool abSkipSpeakGreeting);
  void SpeakerShutMenu(TESObjectREFR *apRef, BGSScene *apCurrentScene, bool abShutMenu);
  Actor *GetSpeakerActor() {
    RefPtr spref(hSpeaker);
    return spref ? spref->AsActor() : 0;
  }
};
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

__forceinline void MenuTopicManager::UpdateFocus(bool over) {
  DialogueMenuUtils_SetLookingAtSpeaker(over);
  overSceneActor = over;
  BSTSingletonSDMBase_pinstanceS_MenuTopicManager->fRestartMenuOnFocus = FLT_MAX;
}

// src: PC_PDB_2019 0x140ca32e0
void MenuTopicManager::UpdateSpeaker() {
  RefPtr spspeaker(hSpeaker);
  Actor *pactor = GetSpeakerActor();
  if (!spspeaker)
    return;
  if ((!pactor || pactor->pCurrentProcess) && spspeaker->GetCurrentScene() &&
      spspeaker->GetCurrentScene()->IsPlayerDialogue()) {
    BGSScene *pscene = spspeaker->GetCurrentScene();
    const ViewCasterData currentVCData = BSTSingletonSDMBase_pinstanceS_ViewCaster->GetViewCasterData();
    RefPtr spdialoguepickref(currentVCData.hDialoguePickRef);
    RefPtr spcurrentpickref(currentVCData.hActivatePickRef);
    if (fButtonShowTimer > 0.0f)
      fButtonShowTimer -= appTimer_fDelta;
    else
      fButtonShowTimer = 0.0f;
    fMenuStart += appTimer_fDelta;
    if (spcurrentpickref) {
      if (spcurrentpickref->GetCurrentScene() && spcurrentpickref->GetCurrentScene()->IsPlayerDialogue() &&
          !spcurrentpickref->IsInScene(spspeaker->GetCurrentScene())) {
        if ((!PlayerCharacter::GetSingleton()->GetCurrentScene() && spdialoguepickref) ||
            bUpdate ||
            (!spdialoguepickref && spcurrentpickref != spspeaker && spcurrentpickref->GetCurrentScene() &&
             (!spcurrentpickref->IsInScene(spspeaker->GetCurrentScene()) ||
              !PlayerCharacter::GetSingleton()->IsInScene(spspeaker->GetCurrentScene())))) {
          if (!spcurrentpickref->IsTalking()) {
            Actor *ppickactor = spcurrentpickref->AsActor();
            if (ppickactor && ppickactor->pCurrentProcess)
              AIProcess_SetTalkingtoPC(ppickactor->pCurrentProcess, true);
            SetSpeaker(spcurrentpickref);
            spspeaker = spcurrentpickref;
            PlayerCharacter_SetLastDialogueInput(pPlayer_2, SAPR_NONE);
            if (spcurrentpickref->GetCurrentScene() &&
                PlayerCharacter::GetSingleton()->GetCurrentScene() != spcurrentpickref->GetCurrentScene())
              PlayerCharacter::GetSingleton()->SetCurrentScene(spcurrentpickref->GetCurrentScene());
            bool waiting = PlayerCharacter::GetSingleton()->GetCurrentScene() &&
                           !BGSScene_DisplayPlayerSpeechChallenge(PlayerCharacter::GetSingleton()->GetCurrentScene());
            bUpdate = waiting;
            bShowhelpbutton = !waiting;
            bCanSkip = bShowhelpbutton;
          } else {
            SetCanSkip(true);
            bUpdate = false;
          }
        }
      } else if (spcurrentpickref->GetCurrentScene() &&
                 PlayerCharacter::GetSingleton()->GetCurrentScene() !=
                     spcurrentpickref->GetCurrentScene()) {
        PlayerCharacter::GetSingleton()->SetCurrentScene(spcurrentpickref->GetCurrentScene());
      }
    }
    if (spspeaker &&
        !((!bMenuOpen || PipboyManager_QPipboyActive(BSTSingletonSDMBase_pinstanceS_PipboyManager) || BSTSingletonSDMBase_pinstanceS_PipboyManager->bTransitionIn ||
           BSTSingletonSDMBase_pinstanceS_PipboyManager->bTransitionOut || BSTSingletonSDMBase_pinstanceS_PipboyManager->uiState != 0) &&
          spspeaker->AsActor())) {
      bool boveractor = false;
      bool bknockedout = false;
      RefPtr sppickRef(BSTSingletonSDMBase_pinstanceS_ViewCaster->QActivatePickRef());
      if (bNeedEnterDialogueAction && pactor) {
        bknockedout = bDialogueUseFrustrumCheckNotPick_uValue_str && (pactor->nVisFlags & 1);
        DialogueItem *pgreeting = AIProcess_GetGreetingInfo(pactor->pCurrentProcess);
        if (!pgreeting || !DialogueItem_GetCurrentResponse(pgreeting) || !DialogueItem_GetCurrentResponse(pgreeting)->pSound ||
            AIProcess_GetPickNewIdle(pactor->pCurrentProcess)) {
          if (!AIProcess_GetSkipVoiceEndIdleStop(pactor->pCurrentProcess))
            AIProcess_SetPickNewIdle(pactor->pCurrentProcess, true);
          AIProcess_SetupSpecialIdle(pactor->pCurrentProcess, *pactor, 0x59, 0, true, 0);
        }
        bNeedEnterDialogueAction = false;
      }
      spspeaker->UpdateInDialogue(nullptr, false);
      if (PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 0xc) || spdialoguepickref || bknockedout)
        if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager->IsCraftingMenuOpen())
          boveractor = true;
      if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->fNotInMenuTimer <= 0.0f &&
          PlayerCharacter::GetSingleton()->GetCurrentScene() &&
          !PlayerCharacter::GetSingleton()->GetCurrentScene()->TestFlag(9) &&
          !GetUI()->GetMenuOpen(InterfaceStrings_QDialogueMenu())) {
        if (bMenuOpen) {
          DialogueMenuUtils_OpenMenu();
        } else {
          Initialize(spspeaker, false, 0, false);
          bNeedEnterDialogueAction = false;
          bUpdate = true;
        }
      }
      if (boveractor != overSceneActor) {
        if (static_cast<int>(PlayerCharacter::GetSingleton()->nWeaponState) >= 3 && boveractor) {
          float &timer = BSTSingletonSDMBase_pinstanceS_MenuTopicManager->fRestartMenuOnFocus;
          if (timer == FLT_MAX) {
            timer = fAIDelayShowDialogueMenuonFocus_uValue_str;
          } else if (timer > 0.0f) {
            timer -= appTimer_fDelta;
          } else {
            UpdateFocus(boveractor);
          }
        } else {
          UpdateFocus(boveractor);
        }
      } else if (pscene && !PlayerCharacter::GetSingleton()->GetCurrentScene() && boveractor &&
                 pscene->IsInterruptible() && pscene->TestFlag(2) && !pscene->TestFlag(6)) {
        pscene->sceneFlags &= ~4u;
        PlayerCharacter::GetSingleton()->SetCurrentScene(pscene);
        bShowhelpbutton = true;
        bNeedEnterDialogueAction = true;
        BGSScene_SetPlayerWalkAway(pscene, false);
      }
      if (boveractor && !bNeedEnterDialogueAction && fButtonShowTimer <= 0.0f &&
          PlayerCharacter::GetSingleton()->GetCurrentScene() && bShowhelpbutton &&
          (PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 0xc) || !pactor ||
           Actor_Request360LOS(pPlayer_2, pactor, DETECTION_PRIORITY_NORMAL))) {
        if (!bAllowInput && BGSScene_DisplayPlayerSpeechChallenge(PlayerCharacter::GetSingleton()->GetCurrentScene())) {
          DialogueMenuUtils_ShowButtons();
          fMenuStart = 0.0f;
          bAllowInput = true;
        }
      } else {
        if (bAllowInput)
          DialogueMenuUtils_HideButtons();
        bAllowInput = false;
      }
    }
  } else if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen && !PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 0xc) &&
             PlayerCharacter::GetSingleton()->GetCurrentScene() &&
             !PlayerCharacter::GetSingleton()->GetCurrentScene()->IsPlayerDialogue()) {
    SpeakerShutMenu(spspeaker, spspeaker->GetCurrentScene(), true);
  }
}
}   // namespace ns_MenuTopicManager_UpdateSpeaker
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x140ca3c30  game/dialogue/MenuTopic.cpp:172
namespace ns_MenuTopicManager_SetSpeaker {
class AIProcess;
class Actor;
class PlayerCharacter;
class TESObjectREFR;
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& rhs) { iBits = rhs.iBits; return *this; }
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;


struct ReferenceMethods {
    void* formAndReferenceMethods[92];
    BGSScene* (*GetCurrentScene)(const TESObjectREFR*);
    void* sceneAndModelMethods[47];
    void* (*Get3D)(const TESObjectREFR*);
    void* modelMethod;
    bool (*Is3rdPersonVisible)(const TESObjectREFR*);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    const ReferenceMethods* methods() const { return *reinterpret_cast<const ReferenceMethods* const*>(this); }
    Actor* AsActor();
    ObjectHandle GetHandle();
};
class AIProcess {
public:
    void SetTalkingtoPC(bool);
    void ClearDialogHeadTrackTarget(Actor*, bool);
};
class Actor : public TESObjectREFR {
public:
    char actorComponents[0x2d0];
    AIProcess* pCurrentProcess;
};
inline Actor* TESObjectREFR::AsActor() {
    return cFormType == 0x41 ? static_cast<Actor*>(this) : 0;
}
class PlayerCharacter : public Actor {};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *m_pObject;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectHandle&, NiPointer<TESObjectREFR>&);
extern PlayerCharacter* pPlayer_2;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern const void* BSInputEnableManager_DebugNameFunctor_lambda_0183a108_vftable[];
extern bool PlayerCamera_QCameraEquals(const PlayerCamera*, unsigned);
extern bool Actor_Request360LOS(Actor*, Actor*, int);
extern bool BGSScene_DisplayPlayerSpeechChallenge(BGSScene*);
extern void DialogueMenuUtils_ShowButtons();
extern bool BSInputEnableManager_AllocateNewLayerImpl(BSInputEnableManager*, BSInputEnableLayer*&, const void*);
extern void BSInputEnableManager_EnableUserEvent(BSInputEnableManager*, unsigned, unsigned, bool, int);
extern bool PlayerCamera_GetDialogueCameraEnteredFrom1stP(PlayerCamera*);
extern void PlayerCharacter_StartDialogueRotation(PlayerCharacter*, TESObjectREFR*, bool);


class MenuTopicManager {
public:
    void* eventSinks[2];
    unsigned singletonState;
    ObjectHandle hSpeaker, hLastSpeaker;
    BSInputEnableLayer* pInputLayer;
    float fReLookTimer, fNotInMenuTimer, fRestartMenuOnFocus, fMenuStart, fButtonShowTimer;
    NiPoint3 CenterPoint;
    unsigned uiNumRefsInScene;
    bool bMenuOpen, bShutMenu, bCanSkip, bShuttingDown, bMenuSlow, bDoneFOV, bLeaveMenuOpen, bShowhelpbutton;
    bool bNeedEnterDialogueAction, bAllowInput;
    void ComputeCenterPoint();
    void SetSpeaker(TESObjectREFR* apRef);
    NiPointer<TESObjectREFR> GetSpeakerReference() {
        NiPointer<TESObjectREFR> speaker;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hSpeaker, speaker);
        return speaker;
    }
};
inline Actor* AsSpeakerActor(const NiPointer<TESObjectREFR>& speaker) {
    return speaker.m_pObject ? speaker.m_pObject->AsActor() : 0;
}
struct SpeakerLayerName { TESObjectREFR*& speaker; };
// Q14: The input manager uses this vtable for the speaker name callback.
struct __declspec(novtable) SpeakerDebugNameFunctor {
    explicit SpeakerDebugNameFunctor(const SpeakerLayerName& name) : vtable(BSInputEnableManager_DebugNameFunctor_lambda_0183a108_vftable), callback(&name) {}
    const void* const* vtable;
    const SpeakerLayerName* callback;
};

// src: PC_PDB_2019 0x140ca3c30
void MenuTopicManager::SetSpeaker(TESObjectREFR* apRef) {
    if (apRef && apRef->AsActor() && !apRef->methods()->Get3D(apRef)) return;
    Actor* previous;
    if ((previous = AsSpeakerActor(GetSpeakerReference())) != 0) {
        if (previous->pCurrentProcess) {
            previous->pCurrentProcess->SetTalkingtoPC(false);
            previous->pCurrentProcess->ClearDialogHeadTrackTarget(previous, false);
        }
    }
    if (apRef) {
        fNotInMenuTimer = 0.0f;
        hSpeaker = apRef->GetHandle();
        if (!bNeedEnterDialogueAction && fButtonShowTimer <= 0.0f &&
            pPlayer_2->methods()->GetCurrentScene(pPlayer_2) && bShowhelpbutton &&
            (PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12) || !previous || Actor_Request360LOS(pPlayer_2, previous, DETECTION_PRIORITY_NORMAL)) &&
            !bAllowInput && BGSScene_DisplayPlayerSpeechChallenge(pPlayer_2->methods()->GetCurrentScene(pPlayer_2))) {
            DialogueMenuUtils_ShowButtons();
            bAllowInput = true;
        }
        if (!pInputLayer) {
            SpeakerLayerName name = { apRef };
            SpeakerDebugNameFunctor functor(name);
            BSInputEnableManager_AllocateNewLayerImpl(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, pInputLayer, &functor);
        }
        if (pInputLayer) BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, pInputLayer->uiLayerID, 3, false, 2);
        if (pPlayer_2->methods()->Is3rdPersonVisible(pPlayer_2) && !PlayerCamera_GetDialogueCameraEnteredFrom1stP(BSTSingletonSDMBase_pinstanceS_PlayerCamera))
            PlayerCharacter_StartDialogueRotation(pPlayer_2, 0, false);
        ComputeCenterPoint();
    } else if (fNotInMenuTimer >= 0.0f) {
        hSpeaker.iBits = BSUntypedPointerHandle_21_5_hNull;
    }
}
}   // namespace ns_MenuTopicManager_SetSpeaker
