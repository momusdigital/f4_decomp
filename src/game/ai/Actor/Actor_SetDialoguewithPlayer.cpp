#include "Actor.h"
#include "AIProcess.h"
#include <intrin.h>
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSKeyword.h"
#include "types/BGSStoryTeller.h"
#include "enums/ACTOR_ACTION_TYPE.h"
#include "enums/DIALOGUE_SUBTYPE.h"
#include "enums/DIALOGUE_TYPE.h"
#include "enums/EffectArchetypes.h"

class NiAVObject;
class TESBoundObject : public TESForm {};
class PlayerCharacter : public Actor {};
template <class T> class NiPointer {
public:
  void release() {
    if (m_pObject) {
      m_pObject->DecRefCount();
      m_pObject = 0;
    }
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  void reset() {
    if (m_pObject) {
      NiPointer<T> previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
      previous.release();
    }
  }
  T *m_pObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

struct HandleEntry {
  unsigned int iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}

class BGSScene;
class CombatController;
class MenuTopicManager;
class MovementControllerNPC;
class TESFurniture;
class TESTopic;
class TESTopicInfo;
extern void AIProcess_ClearQueueofGreetings(AIProcess *self);
extern class TESObjectREFR *MenuTopicManager_GetActorIsInDialogue(MenuTopicManager *self);
extern void AIProcess_QueuePlayerActivation(AIProcess *self, bool abForceGreet, class TESTopicInfo *apTopicInfo);
extern bool TESFurniture_QMustExitToTalk(TESFurniture const *self);
extern bool Actor_IsInSittingSleepingState(Actor *self, bool abIncludeMount);
extern void AIProcess_SetTalkingtoPC(AIProcess *self, bool abTalking);
extern void CombatController_ShutdownCombat(CombatController *self);
extern class TESTopicInfo *TESObjectREFR_GetTopicInfoForPlayerGreeting(TESObjectREFR *self);
extern bool MenuTopicManager_Initialize(MenuTopicManager *self, class TESObjectREFR *apSpeaker, bool abForceGreet,
                          class TESTopicInfo *apGreetingInfo, bool abSkipSpeakGreeting);
// The archetype selector is a signed 32-bit argument with -1 for no exception.
extern void Actor_DispelAlteredStates(Actor *self, int aeException);
extern class TESTopicInfo *AIProcess_GetLastGreeting(AIProcess const *self);
extern void AIProcess_SetAwarePlayerTimer(AIProcess *self, float afTimer);
extern void AIProcess_SetLastGreeting(AIProcess *self, class TESTopicInfo *apInfo);
extern void AIProcess_ModAwarePlayerTimer(AIProcess *self, float afTimer);
extern bool Actor_IsOnMount(Actor const *self);
extern void Actor_ClearPath(Actor *self);
extern void Actor_InterruptCast(Actor *self, bool abRefund);
extern unsigned int PlayerCharacter_AttemptYield(PlayerCharacter *self, bool abArrestYield);
extern float AIProcess_GetAwarePlayerTimer(AIProcess const *self);
extern void AIProcess_ClearDialogHeadTrackTarget(AIProcess *self, class Actor *apForActor, bool abHoldDefault);
extern void AIProcess_SetDialogHeadTrackTarget(AIProcess *self, class Actor *apForActor, class TESObjectREFR *apRef);
extern void Actor_SetFaceToArchetypeExpression(Actor *self);
extern void DialogueMenuUtils_CloseMenu();
// The dialogue type and subtype arrive as 32-bit selectors.
extern class TESTopicInfo *BGSStoryTeller_GetRunningQuestTopicInfo(BGSStoryTeller *self, int aeType, int aeSubtype,
                                         class TESObjectREFR *apActor,
                                         class TESObjectREFR *apTarget, class TESTopic *apPrevTopic,
                                         class BGSDialogueBranch *apBranch,
                                         class BGSKeyword *apKeyword);
extern bool Actor_StartGreetingPlayer(Actor *self, class TESTopicInfo *apTopicInfo, bool abActivated);
extern bool AIProcess_CheckforNewPackage(AIProcess *self, class Actor *apActor, bool abFlag);
// The actor action is also passed as a 32-bit selector.
extern void BGSScene_EvaluateOutsideActorAction(BGSScene *self, class TESObjectREFR const *apRef, int aeAction,
                          bool abActionDone);
extern void TESForm_SetHasSpokenFlag(TESForm *self, bool abSpoke);

class TESPackage : public TESForm {
public:
  unsigned iPackFlags;
  char cPackType;
};
class TESFurniture : public TESBoundObject {};
class BGSScene : public TESForm {
public:
  void *sceneData;
  unsigned m_uFlags;
};
class TESQuest : public TESForm {
public:
  char questData[0xf6 - 0x20];
  unsigned char ucPriority;
};
class TESTopic : public TESForm {
public:
  char topicData[0x20];
  TESQuest *pOwnerQuest;
};
class TESTopicInfo : public TESForm {
public:
  TESTopic *pParentTopic;
};
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  void SetSprinting(bool);
  long refCount;
};

struct DialogueRefs {
  NiPointer<TESObjectREFR> spfurniture;
  NiPointer<Actor> spmount;
  DialogueRefs() { spfurniture.m_pObject = 0; }
  ~DialogueRefs() { spfurniture.release(); }
};
struct ControllerReference {
  MovementControllerNPC *p;
  explicit ControllerReference(MovementControllerNPC *const &source) : p(0) {
    if (source) {
      p = source;
      _InterlockedIncrement(&p->refCount);
    }
  }
  ~ControllerReference() {
    if (p) {
      const size_t count = _InterlockedDecrement(&p->refCount);
      if (!count)
        delete p;
    }
  }
};
// The dialogue calls dispatch through the primary actor table.
struct ActorMethods {
  void *formMethods[78];
  bool (*IsTalking)(Actor *);
  void *dialogueMethods[13];
  BGSScene *(*GetCurrentScene)(Actor *);
  void *sceneMethods[4];
  void (*StopCurrentDialogue)(Actor *, bool);
  void *modelMethods[42];
  NiAVObject *(*Get3D)(Actor *);
  void *movementMethods[108];
  void (*InitiateGetUpPackage)(Actor *);
};

static inline const ActorMethods &Methods(Actor *actor) {
  return **reinterpret_cast<ActorMethods **>(actor);
}
static inline bool IsGettingUp(const Actor *actor) {
  unsigned state = actor->nInteractingState;
  return state == 1 || state == 3;
}
static inline bool IsFlagSet(const Actor *actor, unsigned bit) {
  // The shared actor stores the 32-bit flag word as four aligned bytes.
  const unsigned flags = *reinterpret_cast<const unsigned *>(actor->m_uFlags);
  return static_cast<unsigned char>(flags >> bit) & 1;
}
// The handle results are returned through the caller's buffer in the second argument.
extern RefHandle *AIProcess_GetCurrentFurniture(const AIProcess *, RefHandle *);
// The mount accessor uses the same indirect return convention.
extern ActorHandle *Actor_GetMountHandle(const Actor *, ActorHandle *);
extern PlayerCharacter *pPlayer_2;
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern BGSStoryTeller *BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern const float fAICommentWaitingForPlayerInput_uValue_str, fAIInDialogueModewithPlayerTimer_uValue_str;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x72; }
  ~MemoryContext() { etMemContextS = previous; }
};

// Actor::SetDialoguewithPlayer receives the actor first. The shared class omits this virtual slot.
// src: PC_PDB_2019 0x140d70ba0
bool SetDialoguewithPlayer(Actor *self, bool abFlag, bool abForceGreet, TESTopicInfo *apTopicInfo) {
  MemoryContext context;
  if (abForceGreet)
    Methods(self).StopCurrentDialogue(self, false);
  bool arrest = IsFlagSet(self, 30) && self->pCurrentProcess &&
                self->pCurrentProcess->CurrentPackage.pPackage &&
                self->pCurrentProcess->CurrentPackage.pPackage->cPackType == 21;
  if (abFlag && self->pCurrentProcess)
    AIProcess_ClearQueueofGreetings(self->pCurrentProcess);
  if (!self->pCurrentProcess || (abForceGreet && MenuTopicManager_GetActorIsInDialogue(BSTSingletonSDMBase_pinstanceS_MenuTopicManager) && !arrest))
    return false;
  bool handled;
  {
    RefHandle furniture;
    const RefHandle &occupied = *AIProcess_GetCurrentFurniture(self->pCurrentProcess, &furniture);
    DialogueRefs refs;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(occupied, refs.spfurniture);
    if (!Methods(self).Get3D(self)) {
      handled = false;
      AIProcess_QueuePlayerActivation(self->pCurrentProcess, abForceGreet, apTopicInfo);
    } else if (refs.spfurniture.m_pObject &&
               TESFurniture_QMustExitToTalk(static_cast<TESFurniture *>(
                   refs.spfurniture.m_pObject->data.pObjectReference)) &&
               (Actor_IsInSittingSleepingState(self, false) || IsGettingUp(self))) {
      if (!IsGettingUp(self))
        Methods(self).InitiateGetUpPackage(self);
      AIProcess_QueuePlayerActivation(self->pCurrentProcess, abForceGreet, apTopicInfo);
      handled = false;
    } else {
      TESTopicInfo *greeting = 0;
      bool started = true;
      if (abFlag) {
        AIProcess_SetTalkingtoPC(self->pCurrentProcess, true);
        if (self->pCombatController)
          CombatController_ShutdownCombat(self->pCombatController);
        if (abForceGreet) {
          greeting = apTopicInfo;
          if (!greeting)
            greeting = TESObjectREFR_GetTopicInfoForPlayerGreeting(self);
          started = MenuTopicManager_Initialize(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, self, true, greeting, false);
          Actor_DispelAlteredStates(self, EffectArchetypes::ARCHETYPE_NONE);
        } else {
          TESTopicInfo *last = AIProcess_GetLastGreeting(self->pCurrentProcess);
          greeting = TESObjectREFR_GetTopicInfoForPlayerGreeting(self);
          AIProcess_SetAwarePlayerTimer(pPlayer_2->pCurrentProcess, fAICommentWaitingForPlayerInput_uValue_str);
          started = MenuTopicManager_Initialize(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, self, false, last, true);
        }
      }
      if (abFlag && started) {
        if (greeting)
          AIProcess_SetLastGreeting(self->pCurrentProcess, greeting);
        AIProcess_ModAwarePlayerTimer(self->pCurrentProcess, fAIInDialogueModewithPlayerTimer_uValue_str);
        if (Actor_IsOnMount(self)) {
          ActorHandle mount;
          const ActorHandle &ride = *Actor_GetMountHandle(self, &mount);
          refs.spmount.m_pObject = 0;
          BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ride, refs.spmount);
          Actor_ClearPath(refs.spmount.m_pObject);
          refs.spmount.release();
        }
        if (abForceGreet) {
          Actor_InterruptCast(pPlayer_2, true);
          if (arrest)
            PlayerCharacter_AttemptYield(pPlayer_2, true);
        }
        ControllerReference controller(self->spMovementController.pPtr);
        if (controller.p)
          controller.p->SetSprinting(false);
      } else {
        float timer = AIProcess_GetAwarePlayerTimer(self->pCurrentProcess);
        AIProcess_ModAwarePlayerTimer(self->pCurrentProcess, timer - AIProcess_GetAwarePlayerTimer(self->pCurrentProcess));
        AIProcess_SetTalkingtoPC(self->pCurrentProcess, false);
        if (!abFlag)
          AIProcess_ClearDialogHeadTrackTarget(self->pCurrentProcess, self, true);
        else
          AIProcess_SetDialogHeadTrackTarget(self->pCurrentProcess, self, pPlayer_2);
        if (self->pSpeakingAnimArchType) {
          Actor_SetFaceToArchetypeExpression(self);
          self->pSpeakingAnimArchType = 0;
        }
        if (!started && !Methods(self).IsTalking(self)) {
          DialogueMenuUtils_CloseMenu();
          if (!greeting) {
            TESTopicInfo *candidate =
                BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, DT_MISCELLANEOUS, DST_MISC_GREETING, self, pPlayer_2, 0, 0, 0);
            greeting = BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, DT_MISCELLANEOUS, DST_MISC_HELLO, self, pPlayer_2, 0, 0, 0);
            if (candidate) {
              TESTopicInfo *response =
                  BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, DT_MISCELLANEOUS, DST_MISC_GREETING, pPlayer_2, self, 0, 0, 0);
              if (!response || response->pParentTopic->pOwnerQuest->ucPriority <=
                                   candidate->pParentTopic->pOwnerQuest->ucPriority)
                greeting = candidate;
            }
          }
          Actor_StartGreetingPlayer(self, greeting, false);
        } else
          AIProcess_CheckforNewPackage(self->pCurrentProcess, self, true);
        if (!Methods(self).IsTalking(self)) {
          BGSScene *scene = Methods(self).GetCurrentScene(self);
          if (scene && (static_cast<unsigned char>(scene->m_uFlags >> 2) & 1))
            BGSScene_EvaluateOutsideActorAction(scene, self, ACTOR_ACTION_PLAYER_DIALOGUE, true);
        }
      }
      handled = true;
    }
  }
  if (handled)
    TESForm_SetHasSpokenFlag(self, true);
  return handled;
}
