#include "TESForm.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "types/BGSKeyword.h"
#include "types/BGSSoundOutput.h"
#include "types/DialogueItem.h"
#include "types/DialogueResponse.h"
#include "types/ExtraSayToTopicInfo.h"
class Actor;
class AIProcess;
class TESTopic;
class BGSScene;
class ExtraDataList;
class BSInputEnableLayer;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned iBits;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() { this->iBits = BSUntypedPointerHandle_21_5_hNull; }
  BSPointerHandle(const BSPointerHandle &other) { this->iBits = other.iBits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class TESQuest {
public:
  ObjectHandle GetAliasedRef(unsigned) const throw();
};

class AIProcess {
public:
  enum HEAD_TRACK_TYPE { Dialogue = 4 };
  ObjectHandle GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE) const throw();
  void ClearScriptHeadTrackTarget(Actor *) throw();
  DialogueItem *GetGreetingInfo() throw();
  void SetSpeakingTopic(TESTopic *) throw();
};
struct RefMethods {
  void *formMethods[81];
  void (*UpdateSoundCallBack)(TESObjectREFR *, bool);
  void *dialogueMethods[15];
  void (*StopCurrentDialogue)(TESObjectREFR *, bool);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xd0];
  ExtraDataList *spExtraList;
  RefMethods *methods() const {
    return *reinterpret_cast<RefMethods *const *>(this);
  }
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x300 - 0x108];
  AIProcess *pCurrentProcess;
  char dialogueState[0x37c - 0x308];
  ObjectHandle hDialogueItemTarget;
  bool CalculateIsFacingActor(TESObjectREFR *) const throw();
};
class PlayerCharacter : public Actor {
public:
  char playerData[0xe00 - 0x380];
  unsigned char controlFlags : 5;
  unsigned char bSceneActionActive : 1;
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(const ObjectHandle &h) throw();
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *p) {
    T *old = m_pObject;
    if (old != p) {
      if (p)
        p->IncRefCount();
      m_pObject = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  void reset() {
    if (m_pObject) {
      NiPointer<T> previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
    }
  }
  T *m_pObject;
};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T>
NiPointer<T>::NiPointer(const ObjectHandle &h) throw() : m_pObject(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}

class BGSScene {
public:
  char sceneData[0xa8];
  TESQuest *pParentQuest;
  char phases[0xe0 - 0xb0];
  bool bShouldNotRotateToTrack;
};
class MenuTopicManager {
public:
  char menuState[0x4c];
  bool bMenuOpen;
  char cameraState[4];
  bool bDoneFOV;
};
class BSInputEnableLayer {
public:
  ~BSInputEnableLayer() throw() {}
  unsigned DecRef() throw();
  static void operator delete(void *p) throw() {
    MemoryManager::Instance().Deallocate(p, false);
  }
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *release() {
    if (!ptr)
      return 0;
    T *old = ptr;
    ptr = 0;
    return old;
  }
  T *ptr;
};
extern ExtraSayToTopicInfo *ExtraDataList_GetSayToExtra(const ExtraDataList *) throw();
extern bool DialogueItem_NextResponse(DialogueItem *) throw();
extern PlayerCharacter *pPlayer_2;
extern PlayerCharacter *TESObjectREFR_pPlayerRefr;
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
class BGSSceneAction {
public:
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
  } iHeadTrackTargetA;
  float fCurrentLoopTimer;
  BGSKeyword *pAnimFaceArchType, *pSubtypeKeyword;
  BGSSoundOutput *pOutputModel;
  BSTSmartPointer<BSInputEnableLayer> pInputLayer;
  unsigned iHeadTargetValue;
  float fHeadTrackChangeTimer;
  virtual void EndAction(BGSScene *) throw();
};

// src: PC_PDB_2019 0x1405994c0
void BGSSceneActionDialogue::EndAction(BGSScene *apParentScene) throw() {
  if (!bActionComplete) {
    NiPointer<TESObjectREFR> spref(
        apParentScene->pParentQuest->GetAliasedRef(iActorID));
    if (spref.m_pObject) {
      Actor *actor = spref.m_pObject->cFormType == 65
                         ? static_cast<Actor *>(spref.m_pObject)
                         : 0;
      if (!actor) {
        ExtraSayToTopicInfo *extra =
            ExtraDataList_GetSayToExtra(spref.m_pObject->spExtraList);
        if (extra && extra->pTopic == pTopic) {
          extra->bVoiceDone = true;
          spref.m_pObject->methods()->UpdateSoundCallBack(spref.m_pObject,
                                                          false);
        }
      } else {
        if (spref.m_pObject == TESObjectREFR_pPlayerRefr) {
          if (TestFlag(20)) {
            BSInputEnableLayer *layer = pInputLayer.release();
            if (layer && layer->DecRef() == 0)
              delete layer;
          }
          pPlayer_2->bSceneActionActive = false;
          pPlayer_2->pCurrentProcess->ClearScriptHeadTrackTarget(
              pPlayer_2);
          if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen)
            BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bDoneFOV = false;
        }
        if (actor->pCurrentProcess) {
          if ((TestFlag(17) || iHeadTrackTargetA.size > 0u) &&
              QFaceHeadTrackTarget(apParentScene) && TestFlag(22)) {
            NiPointer<TESObjectREFR> sptarget(
                actor->pCurrentProcess->GetCurrentHeadTrackTarget(
                    AIProcess::Dialogue));
            if (sptarget.m_pObject &&
                !actor->CalculateIsFacingActor(sptarget.m_pObject))
              return;
          }
          if (!TestFlag(12)) {
            actor->pCurrentProcess->ClearScriptHeadTrackTarget(actor);
            actor->hDialogueItemTarget = ObjectHandle();
          }
          DialogueItem *item = actor->pCurrentProcess->GetGreetingInfo();
          if (item) {
            DialogueResponse *response = item->GetCurrentResponse();
            if (response && response->bEndonSceneEnd)
              actor->methods()->StopCurrentDialogue(actor, false);
            else if (item->QOnLastResponse() && item->pTopic == pTopic) {
              item->bCanSkip = true;
              DialogueItem_NextResponse(item);
            }
          }
          actor->pCurrentProcess->SetSpeakingTopic(0);
        }
      }
      if (!QFaceHeadTrackTarget(apParentScene))
        apParentScene->bShouldNotRotateToTrack = true;
    }
    if (!QIsLooping())
      bActionComplete = true;
    bActive = false;
    iFlags &= ~(1u << 14);
  }
}
