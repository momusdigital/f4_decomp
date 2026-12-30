// Functions of shared/tesforms/character/BGSSceneActionDialogue in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "OBJ_REFR.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "BSSimpleList.h"
#include "MagicTarget.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "shared/TESCondition.h"
#include "AIProcess.h"
#include "shared/HandleManager.h"
#include "ActorState.h"
#include "ACTOR_CRITICAL_STAGE.h"
#include "ActorValueStorage.h"
#include "shared/BGSSceneAction.h"
#include "types/BGSKeyword.h"
#include "types/BGSSoundOutput.h"
#include "types/BSInputEnableLayer.h"
#include "types/BGSSoundCategory.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/ExtraDataList.h"
#include "types/ExtraSayToTopicInfo.h"
#include "types/ActorMover.h"
#include "types/BGSLocation.h"
#include "types/BGSScenePhase.h"
#include "types/TESTopic.h"
#include "types/TESObjectCELL.h"
#include "types/TESPackage.h"
#include "types/LOADED_REF_DATA.h"
#include "types/DIALOGUE_DATA.h"

// @f4 0x140598b30  shared/tesforms/character/BGSSceneActionDialogue.cpp:900
namespace ns_BGSSceneActionDialogue_QFaceHeadTrackTarget {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = rEntry.pObject;
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null reference handle

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetCurrentFurniture() const; // AIProcess::GetOccupiedFurniture
};

class Actor : public TESObjectREFR
{
public:
    // pCurrentProcess (offset 0x300) is not in the shared headers yet.
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
};

inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;
};

class BGSScene : public TESForm
{
public:
    // pParentQuest (offset 0xa8) is not in the shared headers yet.
    TESQuest* QParentQuest() const { return *reinterpret_cast<TESQuest* const*>(reinterpret_cast<const char*>(this) + 0xa8); }
};

// A scene action's actor alias and flags (layout as in the modding community's Skyrim BGSSceneAction).
class BGSSceneAction
{
public:
    enum FLAGS
    {
        FACE_TARGET = 0x8000
    };

    virtual ~BGSSceneAction();

    unsigned int uiActorID;
    unsigned short usStartPhase;
    unsigned short usEndPhase;
    unsigned int uiFlags;
};

class BGSSceneActionDialogue : public BGSSceneAction
{
public:
    virtual bool QFaceHeadTrackTarget(const BGSScene* apParentScene) const;
};

// Whether the speaker faces its head-track target: only with the face-target flag, and not while it sits or lies in
// furniture.
// src: PC_PDB_2019 0x140598b30
bool BGSSceneActionDialogue::QFaceHeadTrackTarget(const BGSScene* apParentScene) const
{
    bool bResult = false;
    if (uiFlags & FACE_TARGET)
        bResult = true;
    if (apParentScene)
    {
        NiPointer<TESObjectREFR> spref = GetReference(apParentScene->QParentQuest()->GetAliasedRef(uiActorID));
        if (spref)
        {
            Actor* pActor = AsActor(spref);
            if (pActor && pActor->QCurrentProcess() && !(pActor->QCurrentProcess()->GetCurrentFurniture() == BSUntypedPointerHandle_21_5_hNull))
                bResult = false;
        }
    }
    return bResult;
}
}   // namespace ns_BGSSceneActionDialogue_QFaceHeadTrackTarget

// @f4 0x140598c10  shared/tesforms/character/BGSSceneActionDialogue.cpp:219
namespace ns_BGSSceneActionDialogue_StartAction {
class Actor;
class BGSScene;
class BGSSceneActionDialogue;
class BSInputEnableManager;
class MenuTopicManager;
class PlayerCharacter;
class TESObjectREFR;
class TESQuest;
class ViewCasterBase;

extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() { this->value = BSUntypedPointerHandle_21_5_hNull; }
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class T> class NiPointer;
extern void AIProcess_SetAwarePlayerTimer(AIProcess *self, float afTimer);
extern void PlayerCharacter_StartDialogueRotation(PlayerCharacter *self, TESObjectREFR *apRef, bool abForce);
extern bool Actor_PerformAction_uint(Actor *self, unsigned int auiAction, TESObjectREFR *apTarget);
extern void Actor_InterruptAttack(Actor *self);
extern void Actor_InterruptCast(Actor *self, bool abRefund);
extern bool BSInputEnableManager_AllocateNewLayerImpl(BSInputEnableManager *self, void *arpNewLayer, void *arDebugNameFunctor);
extern void BSInputEnableManager_EnableUserEvent(BSInputEnableManager *self, unsigned int auiLayer, unsigned int auiUserEventFlags,
                          bool abEnable, int aeSenderID);
extern void AIProcess_SetScriptHeadTrackTarget(AIProcess *self, Actor *apForActor, TESObjectREFR *apRef);
extern void MenuTopicManager_SetCanSkip(MenuTopicManager *self, bool abSkip);
extern void AIProcess_SetSoundOutPutModel(AIProcess *self, BGSSoundOutput *apModel);
extern bool BGSScene_QPlayerDialogueScene(const BGSScene *self);
extern void Actor_SetSceneRotationHeadTrack(Actor *self, bool abSceneHeadTrackRotation);
extern int Actor_GetProcessLevel(Actor const *self);
extern TESObjectREFR *MenuTopicManager_GetActorIsInDialogue(MenuTopicManager *self);
extern void AIProcess_SetTalkingtoPC(AIProcess *self, bool abTalking);
extern void DialogueMenuUtils_HideButtons();
extern void MenuTopicManager_SetSpeaker(MenuTopicManager *self, TESObjectREFR *apRef);
extern int BSRandom_Int_2(int aMin, int aMax);
extern ActorHandle BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(Actor *apPtr);
extern float CombatFormulas_GetRandomBetween(float afMin, float afMax);
extern void AIProcess_ClearScriptHeadTrackTarget(AIProcess *self, Actor *apForActor);
extern void BGSScene_SetLastSpeakerID(BGSScene *self, unsigned int aiValue);
extern void BGSScene_SetLastTarget(BGSScene *self, TESObjectREFR *apRef);
extern void ExtraDataList_RemoveSayToInfoExtra(ExtraDataList *self);
extern void TESObjectREFR_Speak(TESObjectREFR *self, TESTopic *apTopic, BGSSoundOutput *apOutputModel);
extern float BSRandom_Float(float aMin, float aMax);

class TESQuest {
public:
  ObjectHandle GetAliasedRef(unsigned) const;
};
struct ViewCasterData {
  ObjectHandle hRef;
  char data[0x2c];
};
class ViewCasterBase {
public:
  ViewCasterData GetViewCasterData() const;
};
class TESForm {
public:
  bool TestFormFlag(unsigned bit) const { return (formFlags >> bit) & 1; }
  virtual ~TESForm();
  char formData[8];
  unsigned formFlags, formID;
  unsigned short inGameFlags;
  unsigned char formType;
  char tail[5];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void release() {
    if (!(_InterlockedDecrement(&refCount) & 1023))
      DeleteThis();
  }
};
struct RefMethods {
  void *formMethods[78];
  bool (*IsTalking)(const TESObjectREFR *);
  void *speechState[3];
  void (*SetDialogueWithPlayer)(Actor *, bool, bool, void *);
  void *speechMethods[9];
  BGSScene *(*GetCurrentScene)(const TESObjectREFR *);
  void *sceneMethods[4];
  void (*StopCurrentDialogue)(TESObjectREFR *, bool);
  void *referenceMethods[42];
  void *(*Get3D)(const TESObjectREFR *);
  void *nodeMethods[51];
  bool (*IsDead)(const TESObjectREFR *, bool);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x100 - 0x30];
  ExtraDataList *spExtraList;
  RefMethods *methods() const { return *reinterpret_cast<RefMethods *const *>(this); }
  bool IsTalking() const { return methods()->IsTalking(this); }
  bool IsDead(bool abNotEssential) const { return methods()->IsDead(this, abNotEssential); }
  BGSScene *GetCurrentScene() const { return methods()->GetCurrentScene(this); }
  Actor *AsActor();
};
class Actor : public TESObjectREFR {
public:
  char actorHeader[0x130 - 0x108];
  unsigned stateFlags;
  char actorData[0x2d0 - 0x134];
  unsigned m_uFlags;
  bool TestActorFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
  char secondaryFlags[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char processState[0x37c - 0x308];
  ObjectHandle hDialogueTarget;
  char timers[0x38c - 0x380];
  float fVoiceTimer;
  ActorHandle GetHandle() {
    if (!(refCount & 1023))
      return ActorHandle();
    return BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(this);
  }
};
inline Actor *TESObjectREFR::AsActor() { return formType == 65 ? static_cast<Actor *>(this) : 0; }
class PlayerCharacter : public Actor {};
template <class T> class NiPointer {
public:
  T *ptr;
  explicit NiPointer(const ObjectHandle &h);
  void Set(T *value) {
    T *old = ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out) {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
        out.Set(0);
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
template <class T> NiPointer<T>::NiPointer(const ObjectHandle &h) : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}
class BGSScene {
public:
  char header[40];
  unsigned m_uFlags;
  char sceneData[0xa8 - 44];
  TESQuest *pParentQuest;
  BGSScene *pTemplateScene;
  unsigned uiFlags;
  char state[0xe0 - 0xbc];
  bool bFaceTarget;
  bool TestSceneFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
  bool AllowsTemplateCamera() const {
    if (pTemplateScene)
      return BGSScene_QPlayerDialogueScene(pTemplateScene);
    return (uiFlags >> 5) & 1;
  }
  __forceinline bool UsesDialogueCamera() const { return AllowsTemplateCamera() && !TestSceneFlag(9); }
};
class MenuTopicManager {
public:
  char header[0x4c];
  bool bMenuOpen;
  char menuState[8];
  bool bCanSkipOverride;
};
extern const void *BSInputEnableManager_DebugNameFunctor_lambda_2633b694_vftable[];
class BSInputEnableManager {
public:
  template <class F> struct DebugNameFunctor {
    const void *const *vtable;
    const F *pFunctor;
  };
  template <class F> bool AllocateNewLayer(BSInputEnableLayer *&arpNewLayer, const F &aFunctor) {
    DebugNameFunctor<F> functor;
    functor.vtable = BSInputEnableManager_DebugNameFunctor_lambda_2633b694_vftable;
    functor.pFunctor = &aFunctor;
    return BSInputEnableManager_AllocateNewLayerImpl(this, &arpNewLayer, &functor);
  }
};
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern BSInputEnableManager *BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern ViewCasterBase *BSTSingletonSDMBase_pinstanceS_ViewCaster;
extern PlayerCharacter *pPlayer_2;
extern ObjectHandle hPlayer_2;
extern Actor *TESObjectREFR_pPlayerRefr;
extern float appTimer_fDelta;
extern float fAICommentWaitingForPlayerInput_uValue_str;
extern float fAISwitchHeadtrackTargetTimerMax_uValue_str;
extern float fAISwitchHeadtrackTargetTimerMin_uValue_str;
class BGSSceneAction {
public:
  bool FlagClear(unsigned bit) const { return ((~(iFlags >> bit)) & 1) != 0; }
  bool TestFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
  virtual ~BGSSceneAction();
  virtual bool Load(class TESFile *);
  virtual void InitItem(BGSScene *);
  virtual void OnDelete();
  virtual void ClearData();
  virtual void Copy(BGSSceneAction *);
  virtual bool QIsLooping() const;
  virtual bool QFaceHeadTrackTarget(const BGSScene *) const;
  virtual int GetActionType() const;
  virtual bool QActionCanEnd() const;
  virtual bool IsPackageActive(BGSScene *, class TESPackage *, Actor *) const;
  virtual void LoadGame(BGSScene *, class BGSLoadFormBuffer *);
  virtual void SaveGame(class BGSSaveFormBuffer *);
  virtual void Revert(class BGSLoadFormBuffer *);
  virtual void InitLoadGame(BGSScene *, class BGSLoadFormBuffer *);
  virtual void ResetActionData(BGSScene *);
  virtual void SetInput();
  virtual float GetActionPercentDone(const BGSScene *);
  virtual void StartAction(BGSScene *);
  virtual void EndAction(BGSScene *);
  unsigned iActorID;
  unsigned short iStartPhase, iEndPhase;
  unsigned iFlags;
  unsigned char bActive : 1;
  unsigned char bActionComplete : 1;
  unsigned iUniqueID;
};
class BGSSceneActionDialogue : public BGSSceneAction {
public:
  TESTopic *pTopic;
  float fMaxLoopTime, fMinLoopTime;
  struct HeadTargets : BSTArrayHeapAllocator, BSTArrayBase {
    unsigned operator[](unsigned i) const { return static_cast<unsigned *>(data)[i]; }
  } iHeadTrackTargetA;
  float fCurrentLoopTimer;
  BGSKeyword *pAnimFaceArchType, *pSubtypeKeyword;
  BGSSoundOutput *pOutputModel;
  BSInputEnableLayer *pInputLayer;
  unsigned iHeadTargetValue;
  float fHeadTrackChangeTimer;
  virtual void StartAction(BGSScene *);
};
struct SceneInputLayerName {
  BGSScene **scene;
  BGSSceneActionDialogue *action;
};
// src: PC_PDB_2019 0x140598c10
void BGSSceneActionDialogue::StartAction(BGSScene *apParentScene) {
  if (QIsLooping() && fCurrentLoopTimer > 0.0f) {
    fCurrentLoopTimer -= appTimer_fDelta;
    return;
  }
  bActive = true;
  iFlags &= ~(1 << 14);
  TESQuest *quest = apParentScene->pParentQuest;
  NiPointer<TESObjectREFR> spref(quest->GetAliasedRef(iActorID));
  if (spref.ptr) {
    if (spref.ptr != pPlayer_2 && spref.ptr->IsTalking())
      AIProcess_SetAwarePlayerTimer(pPlayer_2->pCurrentProcess, fAICommentWaitingForPlayerInput_uValue_str);
    Actor *actor = spref.ptr->AsActor();
    if (spref.ptr->IsDead(true) || spref.ptr->TestFormFlag(11) || spref.ptr->TestFormFlag(5) ||
        (actor && (actor->stateFlags & 0x1e0000) == 0x80000) || spref.ptr->GetCurrentScene() != apParentScene)
      EndAction(apParentScene);
    else {
      if (actor) {
        AIProcess *process = actor->pCurrentProcess;
        if (!(0.0f >= actor->fVoiceTimer) && actor->TestActorFlag(8) && actor->TestActorFlag(7))
          actor->fVoiceTimer = -1.0f;
        if (actor->IsDead(true) || actor->TestFormFlag(11) || actor->TestFormFlag(5) || !actor->pCurrentProcess)
          EndAction(apParentScene);
        else if (actor == TESObjectREFR_pPlayerRefr) {
          if (iHeadTrackTargetA.size > 0) {
            NiPointer<TESObjectREFR> sphead(quest->GetAliasedRef(iHeadTrackTargetA[iHeadTargetValue]));
            if (sphead.ptr) {
              PlayerCharacter_StartDialogueRotation(pPlayer_2, sphead.ptr, false);
              Actor_PerformAction_uint(pPlayer_2, 111, 0);
              Actor_InterruptAttack(pPlayer_2);
              Actor_InterruptCast(pPlayer_2, true);
              if (TestFlag(20) && !pInputLayer) {
                SceneInputLayerName name = {&apParentScene, this};
                BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->AllocateNewLayer(pInputLayer, name);
              }
              if (pInputLayer)
                BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, pInputLayer->uiLayerID, 3, false, 2);
            }
          }
        } else {
          if (FlagClear(21) && !BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bCanSkipOverride)
            MenuTopicManager_SetCanSkip(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, false);
          if (pOutputModel && process)
            AIProcess_SetSoundOutPutModel(process, pOutputModel);
          if (pTopic && pTopic->uiNumTopicInfos > 0 && apParentScene->UsesDialogueCamera()) {
            TESObjectREFR *target = 0;
            if (iHeadTrackTargetA.size > 0) {
              NiPointer<TESObjectREFR> sphead(quest->GetAliasedRef(iHeadTrackTargetA[iHeadTargetValue]));
              if (sphead.ptr) {
                AIProcess_SetScriptHeadTrackTarget(process, actor, sphead.ptr);
                target = sphead.ptr;
              }
              Actor_SetSceneRotationHeadTrack(actor, QFaceHeadTrackTarget(apParentScene));
            } else if (TestFlag(17)) {
              target = pPlayer_2;
              AIProcess_SetScriptHeadTrackTarget(process, actor, target);
            }
            if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen && FlagClear(21)) {
              if (actor != TESObjectREFR_pPlayerRefr)
                actor->methods()->SetDialogueWithPlayer(actor, true, false, 0);
            } else if (!Actor_GetProcessLevel(actor) && FlagClear(21) && actor != MenuTopicManager_GetActorIsInDialogue(BSTSingletonSDMBase_pinstanceS_MenuTopicManager) && target &&
                       target == TESObjectREFR_pPlayerRefr) {
              ViewCasterData currentVCData = BSTSingletonSDMBase_pinstanceS_ViewCaster->GetViewCasterData();
              NiPointer<TESObjectREFR> spcurrentpickref(currentVCData.hRef);
              if (spref.ptr->methods()->Get3D(spref.ptr) && spcurrentpickref.ptr == spref.ptr) {
                AIProcess_SetTalkingtoPC(actor->pCurrentProcess, true);
                DialogueMenuUtils_HideButtons();
                MenuTopicManager_SetCanSkip(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, false);
                BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bCanSkipOverride = false;
                MenuTopicManager_SetSpeaker(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, spref.ptr);
                PlayerCharacter_StartDialogueRotation(pPlayer_2, spref.ptr, false);
              }
            }
          }
        }
        if (TestFlag(17)) {
          AIProcess_SetScriptHeadTrackTarget(process, actor, pPlayer_2);
          actor->hDialogueTarget = hPlayer_2;
          if (!QFaceHeadTrackTarget(apParentScene))
            apParentScene->bFaceTarget = true;
        } else if (iHeadTrackTargetA.size) {
          iHeadTargetValue = BSRandom_Int_2(0, iHeadTrackTargetA.size);
          NiPointer<TESObjectREFR> sphead(quest->GetAliasedRef(iHeadTrackTargetA[iHeadTargetValue]));
          if (sphead.ptr) {
            AIProcess_SetScriptHeadTrackTarget(process, actor, sphead.ptr);
            Actor *headActor = sphead.ptr->AsActor();
            if (headActor)
              actor->hDialogueTarget.value = headActor->GetHandle().value;
            fHeadTrackChangeTimer = CombatFormulas_GetRandomBetween(fAISwitchHeadtrackTargetTimerMin_uValue_str, fAISwitchHeadtrackTargetTimerMax_uValue_str);
            Actor_SetSceneRotationHeadTrack(actor, QFaceHeadTrackTarget(apParentScene));
          } else
            AIProcess_ClearScriptHeadTrackTarget(process, actor);
          if (!QFaceHeadTrackTarget(apParentScene))
            apParentScene->bFaceTarget = true;
        } else {
          AIProcess_ClearScriptHeadTrackTarget(process, actor);
          if (!QFaceHeadTrackTarget(apParentScene))
            apParentScene->bFaceTarget = false;
        }
      } else {
        if (FlagClear(21)) {
          BGSScene_SetLastSpeakerID(apParentScene, iActorID);
          if (TestFlag(17))
            BGSScene_SetLastTarget(apParentScene, pPlayer_2);
          else if (iHeadTrackTargetA.size) {
            iHeadTargetValue = BSRandom_Int_2(0, iHeadTrackTargetA.size);
            NiPointer<TESObjectREFR> sphead(quest->GetAliasedRef(iHeadTrackTargetA[iHeadTargetValue]));
            BGSScene_SetLastTarget(apParentScene, sphead.ptr);
          } else
            BGSScene_SetLastTarget(apParentScene, 0);
        }
        spref.ptr->methods()->StopCurrentDialogue(spref.ptr, true);
        ExtraDataList_RemoveSayToInfoExtra(spref.ptr->spExtraList);
        TESObjectREFR_Speak(spref.ptr, pTopic, pOutputModel);
      }
      if (QIsLooping())
        fCurrentLoopTimer = BSRandom_Float(fMinLoopTime, fMaxLoopTime);
    }
  } else
    EndAction(apParentScene);
}
}   // namespace ns_BGSSceneActionDialogue_StartAction

// @f4 0x1405997e0  shared/tesforms/character/BGSSceneActionDialogue.cpp:529
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_BGSSceneActionDialogue_UpdateAction {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
class TESObjectREFR;
class Actor;
class BGSScene;
class TESTopic;
class TESTopicInfo;
class DialogueItem;
class TESQuest;
class TESFile;
class TESFurniture;
class ModelLoader;
class BGSStoryTeller;
class MenuTopicManager;
class PlayerCharacter;

enum DIALOGUE_TYPE {};
enum DIALOGUE_SUBTYPE {};
enum SCENE_ACTION_TYPE {};

class BSSoundHandle
{
public:
    BSSoundHandle() : uiSoundID(0xFFFFFFFF), bAssumeSuccess(false), cState(0) {}
    unsigned int uiSoundID;
    bool bAssumeSuccess;
    unsigned char cState;
    unsigned char pad06[2];
};


template <class T0, class T1> class BSPointerHandleManagerInterface;

class TESTopicInfo : public TESForm
{
public:
    TESTopic* pParentTopic;
    BGSScene* GetScene() const;
    BGSSoundOutput* GetSoundOutputModel() const;
};

class DialogueItem
{
public:
    uint8_t unknown000[0x18];
    TESTopicInfo* pInfo;
    TESTopic* pTopic;
    bool FirstResponse();
};

class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(unsigned int aliasID) const;
};

// src: PDB 1.10.155 (class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the
// bodies as the game's own copies of the 21 / 5 instance have them
template <class TUntypedHandle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance (the const overload the target calls): the
// handle's entry gives the object, kept only while the entry is in use, of the handle's age, and still names
// that entry
template <class THandledObject, class THandleManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<THandledObject, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<THandledObject>& spSmartPointerOut)
    {
        if (ahHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = ahHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = ahHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<THandledObject*>(rentry.spPointer.operator->());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    static BSPointerHandle<THandledObject, BSUntypedPointerHandle<21, 5> > CreateHandle(THandledObject* apObject);
};

template <class T0>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer() {}
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle)
    {
        T0::GetSmartPointer(handle, *this);
    }
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectRefSmartPtr;

class AIProcess
{
public:
    enum HEAD_TRACK_TYPE {};
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE type) const;
    DialogueItem* GetGreetingInfo();
    bool ProcessGreet(Actor* actor, TESTopic* topic, TESTopicInfo* topicInfo, bool a4, bool a5, bool a6, bool a7);
    void SetTalkingtoPC(bool talking);
    bool GetGreetingFlag() const;
    bool GetSkippingRestofGreeting() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentFurniture() const;
};

class ActorState
{
public:
    virtual ~ActorState();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn();
    virtual void SetWeaponState();
    virtual void DoSetSitSleepState();
    virtual unsigned int DoGetSitSleepState();
    uint32_t unknown008Bits;
    uint8_t unknown00c[4];
};

struct TESObjectRefMiddleGap
{
    uint8_t unknown030[0x88];
};
struct ActorMiddleGap
{
    uint8_t unknown138[0x198];
};


class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject, public TESObjectRefMiddleGap
{
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    uint8_t SetWeaponMagicDrawn[8];
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual bool IsTalking() const;
    virtual void unknown278();
    virtual void unknown280();
    virtual void UpdateSoundCallBack(bool flag);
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
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void StopCurrentDialogue(bool flag);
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
    virtual bool IsDead(bool flag) const;
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CreateRefHandle()
    {
        if ((m_uiRefCount & 0x3ff) == 0)
        {
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h;
            h.iBits = BSUntypedPointerHandle_21_5_hNull;
            return h;
        }
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }
    bool VoiceSoundFunction(BSSoundHandle& handle, TESTopic* topic, Actor* actor, const BGSSoundOutput* outputModel, const BGSSoundCategory* category);
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public ActorMiddleGap
{
public:
    uint32_t m_uFlags;
    float fUpdateTargetTimer;
    uint8_t unknown2d8[0x28];
    AIProcess* pCurrentProcess;
    uint8_t unknown308[0x17c];
    uint32_t unknown484;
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
    virtual void InitiateGetUpPackage();
    bool IsInSittingSleepingState(bool flag);
    bool IsTryingToEnterFurniture() const;
    bool CanHeadTrack(const TESObjectREFR& target, bool flag);
    bool ShouldRotateToTrack();
    bool CalculateIsFacingActor(TESObjectREFR* target) const;
};

class TESFurniture
{
public:
    bool QMustExitToTalk();
};

class TESTopic : public TESForm
{
public:
    uint8_t DoGetEulerAngles[0x10];
    DIALOGUE_DATA m_Data;
    uint8_t unknown034[0x2c];
    uint32_t uiNumTopicInfos;
    TESTopicInfo* GetMatchingInfo(TESObjectREFR* actor, TESObjectREFR* target) const;
    DialogueItem* CreateDialogueItem(TESObjectREFR* actor, TESObjectREFR* target, TESTopicInfo* info, TESTopic* topic, BSSimpleList<DialogueItem*>* list);
};

class BGSScene : public TESForm
{
public:
    uint8_t DoGetEulerAngles[8];
    uint32_t m_uFlags;
    uint8_t unknown02c[0x7c];
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    uint32_t uiFlags;
    bool QAllowDialogueCamera() const;
    void SetLastSpeakerID(unsigned int speakerID);
    void SetLastTarget(TESObjectREFR* target);
};

class ModelLoader
{
public:
    bool IsReferenceQueued(const TESObjectREFR* refr) const;
};

class BGSStoryTeller
{
public:
    TESTopicInfo* GetRunningQuestTopicInfo(DIALOGUE_TYPE type, DIALOGUE_SUBTYPE subtype, TESObjectREFR* actor, TESObjectREFR* target, TESTopic* topic, BGSDialogueBranch* branch, BGSKeyword* keyword);
};

class MenuTopicManager
{
public:
    uint8_t unknown000[0x14];
    uint32_t hSpeaker_iBits;
    uint8_t DoGetLocation[0x34];
    uint8_t bMenuOpen;
    void SetSpeaker(TESObjectREFR* speaker);
};

class PlayerCharacter : public TESObjectREFR
{
public:
    void StartDialogueRotation(TESObjectREFR* target, bool flag);
    bool UpdateDialogueMenuFOV(bool flag);
    void UpdateDialogueRotation();
};

class BGSSceneActionDialogue;
class PlayerCamera
{
    friend class BGSSceneActionDialogue;
private:
    bool QCameraEquals(unsigned int camera) const;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern PlayerCharacter* pPlayer_2;
extern BGSKeyword* LinkedRefBroadcastSpeaker_DO_pForm;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern float appTimer_fDelta;

void TESObjectREFR_SetSayToTopic(TESObjectREFR* refr, TESTopic* topic);  // TESObjectREFR::SetSayToTopic
void TESObjectREFR_SetSayToTopicInfo(TESObjectREFR* refr, DialogueItem* item, const BGSSoundOutput* outputModel, const BGSSoundCategory* category);  // TESObjectREFR::SetSayToTopicInfo
bool BGSScene_QPlayerDialogueScene(BGSScene* scene);  // BGSScene::QPlayerDialogueScene
bool Actor_IsPathing(Actor* actor);  // Actor::IsPathing

void SetDwordBitAt43CMask400000(unsigned int* value, bool flag);  // Actor::SetSceneRotationHeadTrack

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void InitItem(BGSScene* scene);
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy(BGSSceneAction* action);
    virtual bool QIsLooping() const;
    virtual bool QFaceHeadTrackTarget(const BGSScene* scene) const;
    virtual SCENE_ACTION_TYPE GetActionType() const;
    virtual bool QActionCanEnd() const;
    virtual bool IsPackageActive(BGSScene* scene, TESPackage* package, Actor* actor) const;
    virtual void LoadGame(BGSScene* scene, BGSLoadFormBuffer* buffer);
    virtual void SaveGame(BGSLoadFormBuffer* buffer);
    virtual void Revert(BGSLoadFormBuffer* buffer);
    virtual void InitLoadGame(BGSScene* scene, BGSLoadFormBuffer* buffer);
    virtual void ResetActionData(BGSScene* scene);
    virtual void SetInput();
    virtual float GetActionPercentDone(const BGSScene* scene);
    virtual void StartAction(BGSScene* scene);
    virtual void EndAction(BGSScene* scene);
    virtual void CleanUpActionActor(BGSScene* scene);
    virtual void UpdateAction(BGSScene* apParentScene);
    unsigned int iActorID;
    uint8_t unknown00c[4];
    unsigned int iFlags;
    uint8_t unknown014;
    uint8_t unknown015[0xb];
};

class BGSSceneActionDialogue : public BGSSceneAction
{
public:
    virtual bool QIsLooping() const;
    virtual bool QFaceHeadTrackTarget(const BGSScene* scene) const;
    virtual void StartAction(BGSScene* scene);
    virtual void EndAction(BGSScene* scene);
    virtual void UpdateAction(BGSScene* apParentScene);
    void ComputeCurrentHeadtrackTarget(BGSScene* scene, Actor* actor);
    TESTopic* pTopic;
    float fMaxLoopTime;
    float fMinLoopTime;
    BSTArray<unsigned int, BSTArrayHeapAllocator> iHeadTrackTargetA;
    float fCurrentLoopTimer;
    uint8_t bMenuOpen[4];
    BGSKeyword* pAnimFaceArchType;
    BGSKeyword* pSubtypeKeyword;
    BGSSoundOutput* pOutputModel;
    uint8_t DoGetMovementLength[8];
    unsigned int iHeadTargetValue;
    float fHeadTrackChangeTimer;
};

// src: PC_PDB_2019 0x1405997e0
void BGSSceneActionDialogue::UpdateAction(BGSScene* apParentScene)
{
    TESQuest* pQuest = apParentScene->pParentQuest;
    TESObjectRefSmartPtr spref(pQuest->GetAliasedRef(iActorID));
    if (spref)
    {
        Actor* actor = spref->cFormType == 0x41 ? static_cast<Actor*>((TESObjectREFR*)spref) : 0;

        if (!actor)
        {
            if (spref->spExtraList->GetSayToExtra())
            {
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle = spref->CreateRefHandle();
                if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->hSpeaker_iBits != handle.iBits)
                    spref->UpdateSoundCallBack(true);
            }
            else
            {
                EndAction(apParentScene);
            }
        }
        else if (((uint8_t)(iFlags >> 14) & 1) == 0)
        {
            TESObjectRefSmartPtr sptarget(actor->pCurrentProcess ? actor->pCurrentProcess->GetCurrentHeadTrackTarget(static_cast<AIProcess::HEAD_TRACK_TYPE>(4)) : actor->pCurrentProcess->GetCurrentHeadTrackTarget(static_cast<AIProcess::HEAD_TRACK_TYPE>(3)));

            bool bSkipDialogue = false;
            if (actor->IsTalking() && actor->pCurrentProcess)
            {
                DialogueItem* greeting = actor->pCurrentProcess->GetGreetingInfo();
                if (greeting)
                {
                    uint16_t topicType = greeting->pTopic->m_Data.iSubtype;
                    if (topicType == 0x58 || topicType == 0x11 || topicType == 0x76)
                        bSkipDialogue = true;
                }
                if (!bSkipDialogue)
                    actor->StopCurrentDialogue(false);
            }

            if (!bSkipDialogue)
            {
                bool bProceed;
                {
                    TESObjectRefSmartPtr spfurniture(actor->pCurrentProcess->GetCurrentFurniture());
                    if (spfurniture && reinterpret_cast<TESFurniture*>(spfurniture->data.pObjectReference)->QMustExitToTalk() && (actor->IsInSittingSleepingState(false) || actor->IsTryingToEnterFurniture()))
                    {
                        if (!actor->IsTryingToEnterFurniture())
                            actor->InitiateGetUpPackage();
                        bProceed = false;
                    }
                    else if (sptarget && ((actor->unknown484 & 7) == 7 || BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(12)) && actor->CanHeadTrack(*sptarget, false) && QFaceHeadTrackTarget(apParentScene) && actor->DoGetSitSleepState() == 0)
                    {
                        if (actor->ShouldRotateToTrack())
                            actor->m_uFlags |= 0x400000;
                        else
                            actor->m_uFlags &= 0xffbfffff;
                        if (((uint8_t)(iFlags >> 22) & 1) != 0)
                            bProceed = actor->CalculateIsFacingActor(sptarget);
                        else
                            bProceed = true;
                    }
                    else
                    {
                        bProceed = true;
                    }
                }

                if (bProceed && !actor->IsTalking())
                {
                    AIProcess* pProcess = actor->pCurrentProcess;
                    if (!BSTSingletonSDMBase_pinstanceS_ModelLoader->IsReferenceQueued(actor))
                    {
                        TESTopic* topic = pTopic;
                        TESTopicInfo* topicInfo = 0;
                        if (((uint8_t)(iFlags >> 10) & 1) != 0)
                        {
                            topicInfo = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->GetRunningQuestTopicInfo(static_cast<DIALOGUE_TYPE>(0), pSubtypeKeyword ? static_cast<DIALOGUE_SUBTYPE>(0) : static_cast<DIALOGUE_SUBTYPE>(2), actor, pPlayer_2, 0, 0, pSubtypeKeyword);
                            if (topicInfo)
                                topic = topicInfo->pParentTopic;
                        }
                        else if (topic && topic->uiNumTopicInfos > 0)
                        {
                            topicInfo = topic->GetMatchingInfo(actor, sptarget);
                        }

                        if (topicInfo && pProcess && pProcess->ProcessGreet(actor, topic, topicInfo, false, false, false, false))
                        {
                            SetDwordBitAt43CMask400000(reinterpret_cast<unsigned int*>(actor), false);

                            BGSKeyword* pKeyword = LinkedRefBroadcastSpeaker_DO_pForm;
                            if (pKeyword)
                            {
                                TESObjectREFR* linkedRef = actor->GetLinkedRef(pKeyword);
                                DialogueItem* greeting = actor->pCurrentProcess->GetGreetingInfo();
                                TESObjectREFR* firstLinkedRef = linkedRef;
                                while (linkedRef && greeting && greeting->pInfo)
                                {
                                    DialogueItem* dialogueItem = topic->CreateDialogueItem(actor, sptarget, greeting->pInfo, 0, 0);
                                    if (dialogueItem)
                                    {
                                        TESObjectREFR_SetSayToTopic(linkedRef, topic);
                                        TESObjectREFR_SetSayToTopicInfo(linkedRef, dialogueItem, greeting->pInfo->GetSoundOutputModel(), 0);
                                        dialogueItem->FirstResponse();
                                        BSSoundHandle handle;
                                        Actor* voiceTarget = 0;
                                        if (sptarget)
                                            voiceTarget = (sptarget->cFormType == 0x41) ? static_cast<Actor*>((TESObjectREFR*)sptarget) : 0;
                                        linkedRef->VoiceSoundFunction(handle, topic, voiceTarget, greeting->pInfo->GetSoundOutputModel(), 0);
                                    }
                                    linkedRef = linkedRef->GetLinkedRef(pKeyword);
                                    if (linkedRef == firstLinkedRef || !linkedRef)
                                        break;
                                }
                            }

                            if (topicInfo->GetScene() == apParentScene)
                            {
                                iFlags |= 0x2000;
                                apParentScene->m_uFlags |= 0x400;
                            }
                            iFlags |= 0x4000;
                            if ((((unsigned char)~(unsigned char)(iFlags >> 21)) & 1) != 0)
                            {
                                bool allowCamera = apParentScene->QAllowDialogueCamera();
                                if (!allowCamera)
                                {
                                    if (apParentScene->pTemplateScene)
                                        allowCamera = BGSScene_QPlayerDialogueScene(apParentScene->pTemplateScene);
                                    else
                                        allowCamera = ((uint8_t)(apParentScene->uiFlags >> 5) & 1) != 0;
                                }
                                if (allowCamera)
                                {
                                    apParentScene->SetLastSpeakerID(iActorID);
                                    apParentScene->SetLastTarget(sptarget);
                                }
                            }
                        }
                        else if (actor == TESObjectREFR_pPlayerRefr && ((spref) == pPlayer_2 || iHeadTrackTargetA.size >= 1))
                        {
                            TESObjectRefSmartPtr spdialogHeadTarget(actor->pCurrentProcess->GetCurrentHeadTrackTarget(static_cast<AIProcess::HEAD_TRACK_TYPE>(4)));
                            if (!spdialogHeadTarget)
                            {
                                EndAction(apParentScene);
                            }
                            else
                            {
                                Actor* headActor = spdialogHeadTarget->cFormType == 0x41 ? static_cast<Actor*>((TESObjectREFR*)spdialogHeadTarget) : 0;
                                if (headActor && !Actor_IsPathing(headActor))
                                {
                                    if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen != 0)
                                    {
                                        if (headActor->pCurrentProcess)
                                            headActor->pCurrentProcess->SetTalkingtoPC(true);
                                        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->SetSpeaker(headActor);
                                        pPlayer_2->StartDialogueRotation(headActor, false);
                                    }
                                    if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(12) || pPlayer_2->UpdateDialogueMenuFOV(false))
                                    {
                                        if (!QIsLooping())
                                            unknown014 |= 2;
                                    }
                                }
                            }
                        }
                        else
                        {
                            EndAction(apParentScene);
                        }
                    }
                }
            }
        }
        else
        {
            if (actor->IsDead(true) || ((uint8_t)(actor->iFormFlags >> 11) & 1) != 0 || (!actor->IsTalking() && (!actor->pCurrentProcess || !actor->pCurrentProcess->GetGreetingFlag() || actor->pCurrentProcess->GetSkippingRestofGreeting())))
            {
                EndAction(apParentScene);
            }
            else
            {
                if (actor == TESObjectREFR_pPlayerRefr)
                {
                    if (iHeadTrackTargetA.size > 0)
                    {
                        TESObjectRefSmartPtr sphead(pQuest->GetAliasedRef(static_cast<unsigned int*>(iHeadTrackTargetA.data)[iHeadTargetValue]));
                        if (sphead)
                        {
                            pPlayer_2->UpdateDialogueRotation();
                            pPlayer_2->UpdateDialogueMenuFOV(false);
                        }
                    }
                }
                else if (iHeadTrackTargetA.size > 1)
                {
                    fHeadTrackChangeTimer -= appTimer_fDelta;
                    if (!(fHeadTrackChangeTimer > 0.0f))
                        ComputeCurrentHeadtrackTarget(apParentScene, actor);
                }
            }
        }
        if (QIsLooping() && (!actor || !actor->IsTalking()))
            StartAction(apParentScene);
    }
    else
    {
        if (iActorID & 1) { if (iFlags & 1) EndAction(apParentScene); else EndAction(apParentScene); }
        else EndAction(apParentScene);
    }
}
}   // namespace ns_BGSSceneActionDialogue_UpdateAction
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x14059a060  shared/tesforms/character/BGSSceneActionDialogue.cpp:500
namespace ns_BGSSceneActionDialogue_ComputeCurrentHeadtrackTarget {
class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A uiUnknown00; // meaning unknown
    NiPoint3A uiUnknown10; // meaning unknown
    TESBoundObject* uiUnknown20; // meaning unknown
};

class BSTSmartPointerIntrusiveRefCount;
template<class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;          // +B8
    OBJ_REFR data;                       // +C0
    LOADED_REF_DATA* pLoadedData;        // +F0
    BGSInventoryList* pInventoryList;    // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;           // +108
    unsigned char eModelState;           // +10A
    bool bPredestroyed;                  // +10B
};




template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    NiPointer<T> get() const;
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T*);
    static BSPointerHandle<T> GetHandle(T* apObject)
    {
        if (apObject && !(apObject->uiRefCount & 0x3ff)) {
            BSPointerHandle<T> handle;
            handle.uiHandle = BSUntypedPointerHandle_21_5_hNull;
            return handle;
        }
        return CreateHandle(apObject);
    }

    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};
template<class T, class H>
NiPointer<T> BSPointerHandle<T, H>::get() const
{
    NiPointer<T> result;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, result);
    return result;
}

class TESQuest {
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int aliasID) const;
};
class BGSSceneAction;
template <class T, class Owner>
struct NiTFlags { T uiFlags; };

class BGSScene : public TESForm, public IKeywordFormBase {
public:
    NiTFlags<unsigned int, BGSScene> m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
    void SetLastTarget(TESObjectREFR*);
};

class Actor;
class AIProcess {
public:
    void SetScriptHeadTrackTarget(Actor*, TESObjectREFR*);
};
class MovementControllerNPC;
class TESPackage;
class CombatController;
class TESFaction;
template<class A, class B> struct BSTTuple;
struct Modifiers;
class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class IPostAnimationChannelUpdateFunctor {
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSource<ActorCPMEvent> {
public:
    NiTFlags<unsigned int, Actor> m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord, EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    BSTSmartPointer<MovementControllerNPC> spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    ActorValueStorage AVStorage;
    BGSDialogueBranch* pExclusiveBranch;
    ACTOR_CRITICAL_STAGE eCriticalStage;
    BSPointerHandle<TESObjectREFR> hDialogueItemTarget;
};

class TESTopic;
class BSInputEnableLayer;
class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile*);
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void Copy(BGSSceneAction*);
    virtual bool UnknownVirtual30() const;
    virtual bool QFaceHeadTrackTarget(const BGSScene*) const;
    virtual bool UnknownVirtual40() const;
    virtual bool UnknownVirtual48() const;

    unsigned int uiActorID; // inferred
    unsigned short usStartPhase, usEndPhase; // inferred
    unsigned int uiFlags; // inferred
    unsigned char uiUnknown14; // meaning unknown
    unsigned int uiUnknown18; // meaning unknown
};
class BGSSceneActionDialogue : public BGSSceneAction {
public:
    TESTopic* pTopic;
    float fMaxLoopTime, fMinLoopTime;
    BSTArray<unsigned int> iHeadTrackTargetA;
    float fCurrentLoopTimer;
    BGSKeyword* pAnimFaceArchType;
    BGSKeyword* pSubtypeKeyword;
    BGSSoundOutput* pOutputModel;
    BSTSmartPointer<BSInputEnableLayer> pInputLayer;
    unsigned int iHeadTargetValue;
    float fHeadTrackChangeTimer;

    void ComputeCurrentHeadtrackTarget(BGSScene* apParentScene, Actor* apActor);
};

extern SettingT<GameSettingCollection> fAISwitchHeadtrackTargetTimerMin, fAISwitchHeadtrackTargetTimerMax;
namespace BSRandom { int Int(int, int); }
class CombatFormulas {
public:
    static float GetRandomBetween(float, float);
};

// src: PC_PDB_2019 0x14059a060
void BGSSceneActionDialogue::ComputeCurrentHeadtrackTarget(BGSScene* apParentScene, Actor* apActor)
{
    if (!iHeadTrackTargetA.size)
        return;

    unsigned int index = BSRandom::Int(0, iHeadTrackTargetA.size);
    TESQuest* quest = apParentScene->pParentQuest;
    while (index == iHeadTargetValue)
        index = BSRandom::Int(0, iHeadTrackTargetA.size);
    iHeadTargetValue = index;
    fHeadTrackChangeTimer = CombatFormulas::GetRandomBetween(
        fAISwitchHeadtrackTargetTimerMin.uValue.f, fAISwitchHeadtrackTargetTimerMax.uValue.f);

    NiPointer<TESObjectREFR> sphead = quest->GetAliasedRef(iHeadTrackTargetA[iHeadTargetValue]).get();
    TESObjectREFR* target = sphead;
    if (target) {
        apActor->pCurrentProcess->SetScriptHeadTrackTarget(apActor, target);
        Actor* actorTarget = target->cFormType == 0x41 ? static_cast<Actor*>(target) : 0;
        if (actorTarget)
            apActor->hDialogueItemTarget.uiHandle = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(actorTarget).uiHandle;
    } else {
        fHeadTrackChangeTimer = 0.0f;
    }
    if (!UnknownVirtual48())
        apParentScene->SetLastTarget(target);
}
}   // namespace ns_BGSSceneActionDialogue_ComputeCurrentHeadtrackTarget

// @f4 0x14059a380  shared/tesforms/character/BGSSceneActionDialogue.cpp:774
namespace ns_BGSSceneActionDialogue_InitLoadGame {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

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

// A scene action in which an actor answers the player.  src: PC_PDB_2019 BGSSceneActionNPCResponseDialogue
class BGSSceneActionNPCResponseDialogue : public BGSSceneActionConversationBase {
public:
    virtual void InitLoadGame(BGSScene* apParentScene, BGSLoadFormBuffer*);
};

// Restarts the conversation callback of the speaking actor of an action still running.
// src: PC_PDB_2019 0x14059a380
void BGSSceneActionNPCResponseDialogue::InitLoadGame(BGSScene* apParentScene, BGSLoadFormBuffer*)
{
    if (bActive && !bActionComplete) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(apParentScene->pParentQuest->GetAliasedRef(iActorID));
        if (spref) {
            Actor::DialogueConversationCallBack(reinterpret_cast<void*>(static_cast<uintptr_t>(spref->iFormID)), true);
        }
    }
}
}   // namespace ns_BGSSceneActionDialogue_InitLoadGame

// @f4 0x14059a410  shared/tesforms/character/BGSSceneActionDialogue.cpp:793
namespace ns_BGSSceneActionDialogue_GetActionPercentDone {
class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; }; // member name inferred

class TESForm {
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};


template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class BSTSmartPointerIntrusiveRefCount;
template<class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;          // +B8
    OBJ_REFR data;                       // +C0
    LOADED_REF_DATA* pLoadedData;        // +F0
    BGSInventoryList* pInventoryList;    // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;           // +108
    unsigned char eModelState;           // +10A
    bool bPredestroyed;                  // +10B
};



template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class HandleManager;
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    NiPointer<T> get() const;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (static_cast<unsigned int>(arspObject->m_uiRefCount) >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

template <class T, class Handle>
NiPointer<T> BSPointerHandle<T, Handle>::get() const
{
    NiPointer<T> spObject;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spObject);
    return spObject;
}

class TESQuest {
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int aliasID) const;
};
class BGSScenePhase;
class BGSSceneAction;
template <class T, class Owner>
struct NiTFlags { T m_uiFlags; };

class BGSScene : public TESForm, public IKeywordFormBase {
public:
    NiTFlags<unsigned int, BGSScene> m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
};

class DialogueResponse;
class DialogueItem {
public:
    bool HasNextResponse() const;
    DialogueResponse* GetCurrentResponse() const;
};
class AIProcess {
public:
    DialogueItem* GetGreetingInfo();
};
class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class IPostAnimationChannelUpdateFunctor {
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;
class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSource<ActorCPMEvent> {
public:
    NiTFlags<unsigned int, Actor> m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord, EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    float GetPercentVoiceDone();
};

class TESTopic;
class BGSSoundOutput;
class BGSSoundCategory;
class ExtraSayToTopicInfo : public BSExtraData {
public:
    TESTopic* pTopic; // inferred
    DialogueItem* pDialogueItem; // inferred
    uint64_t uiUnknown28; // meaning unknown
    unsigned int uiUnknown30; // meaning unknown
    unsigned short uiUnknown34; // meaning unknown
    const BGSSoundOutput* pOutput; // inferred
    const BGSSoundCategory* pCategory; // inferred
    float fVoiceTimer, fVoiceLengthTotal; // inferred from Actor::GetPercentVoiceDone
    unsigned char uiUnknown50; // meaning unknown
    unsigned char uiUnknown51; // meaning unknown
};
class ExtraDataList {
public:
    ExtraSayToTopicInfo* GetSayToExtra() const;
    DialogueItem* GetExtraSayToTopicDialogueItem();
};
class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    unsigned int uiActorID; // inferred
    unsigned short usStartPhase, usEndPhase; // inferred
    unsigned int uiFlags; // inferred
    unsigned char uiUnknown14; // meaning unknown
};
class BGSSceneActionDialogue : public BGSSceneAction {
public:
    virtual float GetActionPercentDone(const BGSScene* apParentScene);
};

// src: PC_PDB_2019 0x14059a410
float BGSSceneActionDialogue::GetActionPercentDone(const BGSScene* apParentScene)
{
    float percent = 0.0f;
    bool trackVoice = ((uiFlags >> 14) & 1) != 0;
    if (trackVoice) {
        NiPointer<TESObjectREFR> spref = apParentScene->pParentQuest->GetAliasedRef(uiActorID).get();
        if (spref) {
            Actor* actor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
            if (actor) {
                DialogueItem* item = actor->pCurrentProcess->GetGreetingInfo();
                if (!item)
                    item = actor->spExtraList->GetExtraSayToTopicDialogueItem();
                if (!item)
                    percent = 100.0f;
                else if (!item->HasNextResponse())
                    percent = actor->GetPercentVoiceDone();
            } else {
                ExtraSayToTopicInfo* extra = spref->spExtraList->GetSayToExtra();
                DialogueItem* item = extra && !extra->uiUnknown51
                    ? spref->spExtraList->GetExtraSayToTopicDialogueItem() : 0;
                if (item && !item->GetCurrentResponse() && extra->fVoiceLengthTotal > 0.0f)
                    percent = 100.0f - extra->fVoiceTimer / extra->fVoiceLengthTotal * 100.0f;
                else
                    percent = 100.0f;
            }
        }
    } else if (uiUnknown14 & 2) {
        percent = 100.0f;
    }
    return percent;
}
}   // namespace ns_BGSSceneActionDialogue_GetActionPercentDone
