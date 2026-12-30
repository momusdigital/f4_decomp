// Functions of shared/tesforms/character/BGSSceneActionNPCResponseDialogue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "shared/BGSSceneAction.h"
#include "shared/TESCondition.h"
#include "BSExtraData.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSSoundOutput.h"
#include "types/BGSScenePhase.h"
#include "types/BGSKeyword.h"
#include "types/BGSDialogueBranch.h"
#include "types/ExtraDataList.h"
#include "types/TESTopic.h"
#include "types/TESTopicInfo.h"

// @f4 0x1402c2af0  shared/tesforms/character/BGSSceneActionNPCResponseDialogue.cpp:113
namespace ns_BGSSceneActionNPCResponseDialogue_StartAction {
class Actor;
class AIProcess;
class BGSScene;
class TESFile;
class TESObjectREFR;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    unsigned int GetRefCount() const { return refCount & 0x3ff; }

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};
class TESObjectREFR {
public:
    Actor* AsActor();

    bool IsDisabled() const { return static_cast<bool>((formFlags >> 11) & 1); }
    bool IsDeleted() const { return static_cast<bool>((formFlags >> 5) & 1); }

    bool IsDead(bool notEssential) const { return vtable->IsDead(this, notEssential); }
    bool SetDialoguewithPlayer(bool start, bool force, TESTopicInfo* info) {
        return vtable->SetDialoguewithPlayer(this, start, force, info);
    }

    void Speak(TESTopic* topic, BGSSoundOutput* soundOutput);

    struct VirtualFunctions {
        uintptr_t beforeDialogue[0x290 / sizeof(void*)];
        bool (*SetDialoguewithPlayer)(TESObjectREFR*, bool, bool, TESTopicInfo*);
        uintptr_t beforeIsDead[(0x600 - 0x298) / sizeof(void*)];
        bool (*IsDead)(const TESObjectREFR*, bool);
    };

    const VirtualFunctions* vtable;
    char formPrefix[8];
    unsigned int formFlags;
    char formIDAndFile[6];
    uint8_t formType;
    char formSuffix[5];
    BSHandleRefObject handleRef;
    char referenceData[0xd0];
    ExtraDataList* extraList;
};

struct SmartPtr {
    SmartPtr() : ptr(nullptr) {}
    TESObjectREFR* ptr;
};

class ResolvedReference {
public:
    explicit ResolvedReference(TESObjectREFR& reference) : reference(&reference) {}
    ~ResolvedReference() { reference->handleRef.DecRefCount(); }
    void Restore(const SmartPtr& owner) { reference = owner.ptr; }

private:
    TESObjectREFR* reference;
    ResolvedReference(const ResolvedReference&);
    ResolvedReference& operator=(const ResolvedReference&);
};

bool ResolveHandle(const unsigned int* handle, SmartPtr& ref);

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
public:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    explicit BSPointerHandle(unsigned int value) { handle.value = value; }

    unsigned int GetValue() const { return handle.value; }
    TESObjectREFR* AcquireReference() const {
        SmartPtr ref;
        ResolveHandle(&handle.value, ref);
        return ref.ptr;
    }

    SmartPtr ResolveReference() const {
        SmartPtr ref;
        ResolveHandle(&handle.value, ref);
        return ref;
    }

private:
    Handle handle;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* ref);
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;

class Actor : public TESObjectREFR {
public:
    BSPointerHandle<Actor> GetCommandingActor() const;
    BSPointerHandle<Actor> GetHandle() {
        if (!handleRef.GetRefCount())
            return BSPointerHandle<Actor>(BSUntypedPointerHandle_21_5_hNull);
        return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
    }

    char actorData[0x1f8];
    AIProcess* currentProcess;
    char dialogueData[0x74];
    BSPointerHandle<Actor> dialogueHeadTrackTarget;
};

inline Actor* TESObjectREFR::AsActor() {
    return formType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

class AIProcess {
public:
    void SetTalkingtoPC(bool talking);
    void SetSoundOutPutModel(BGSSoundOutput* soundOutput);
    void SetScriptHeadTrackTarget(Actor* speaker, TESObjectREFR* target);
    void ClearScriptHeadTrackTarget(Actor* speaker);
};

class TESQuest {
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int aliasID) const;
};

bool BGSScene_QPlayerDialogueScene(const BGSScene* scene);

class BGSScene {
public:
    bool SuppressesPlayerDialogue() const { return static_cast<bool>((sceneState >> 9) & 1); }
    bool HasPlayerDialogueFlag() const { return static_cast<bool>((sceneFlags >> 5) & 1); }

    char scenePrefix[0x28];
    unsigned int sceneState;
    char sceneData[0x7c];
    TESQuest* owningQuest;
    BGSScene* parentScene;
    unsigned int sceneFlags;
    char dialogueState[0x24];
    bool dialogueReady;
};

class MenuTopicManager {
public:
    bool GetSpeakerAsActor(Actor*& speaker);
    void SetSpeaker(TESObjectREFR* speaker);
    bool Initialize(TESObjectREFR* speaker, bool startDialogue, TESTopicInfo* info, bool force);

    char dialogueData[0x4c];
    bool inDialogue;
};

extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern Actor* TESObjectREFR_pPlayerRefr;
extern Actor* pPlayer_2;
extern BSPointerHandle<Actor> hPlayer_2;
void MenuTopicManager_StopCamera(MenuTopicManager* manager);
void MenuTopicManager_StartCamera(MenuTopicManager* manager);
BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* extras);

namespace BSRandom {
int Int(int low, int high);
}

class CombatFormulas {
public:
    static float GetRandomBetween(float low, float high);
};

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void InitItem(BGSScene* scene);
    virtual void BGSSceneActionConversationBase_OnDelete();
    virtual void BGSSceneAction_ClearData();
    virtual void Copy(const BGSSceneAction& action);
    virtual bool BGSSceneAction_QIsLooping();
    virtual bool ShouldFaceTarget(BGSScene* scene);
    virtual void BGSSceneActionNPCResponseDialogue_GetActionType();
    virtual void BGSSceneAction_QActionCanEnd();
    virtual void BGSSceneAction_IsPackageActive();
    virtual void BGSSceneActionNPCResponseDialogue_LoadGame();
    virtual void BGSSceneActionNPCResponseDialogue_SaveGame();
    virtual void BGSSceneActionNPCResponseDialogue_Revert();
    virtual void InitLoadGame(BGSScene* scene, BGSLoadFormBuffer* buffer);
    virtual void ResetActionData(BGSScene* scene);
    virtual void BGSSceneAction_SetInput();
    virtual float GetActionPercentDone(const BGSScene* scene);
    virtual void StartAction(BGSScene* scene);
    virtual void EndAction(BGSScene* scene);

    unsigned int actorID;
    unsigned int actionID;
    unsigned int flags;
    struct {
        unsigned char running : 1;
    } state;

    bool SkipsStart() const { return static_cast<bool>((flags >> 14) & 1); }
    bool TracksPlayer() const { return static_cast<bool>((flags >> 17) & 1); }
    bool UpdatesSpeaker() const { return static_cast<bool>((~(flags >> 21)) & 1); }
};

class BGSSceneActionConversationBase : public BGSSceneAction {
public:
    char topicData[0x48];
    BGSSoundOutput* soundOutput;
    struct {
        BSTArrayHeapAllocator storage;
        BSTArrayBase base;

        unsigned int operator[](unsigned int index) const {
            return static_cast<const unsigned int*>(storage.data)[index];
        }
    } headTrackAliases;
    unsigned int headTrackIndex;
    float headTrackTime;
};

class BGSSceneActionNPCResponseDialogue : public BGSSceneActionConversationBase {
public:
    virtual void StartAction(BGSScene* scene);
    virtual void EndAction(BGSScene* scene);
    TESTopic* GetCurrentTopic(BGSScene* scene) const;

    TESTopic* currentTopic;
};

// src: exact symbol and dialogue action vtable
void BGSSceneActionNPCResponseDialogue::StartAction(BGSScene* apParentScene) {
    const bool skipStart = SkipsStart();
    state.running = true;
    if (skipStart)
        return;

    MenuTopicManager_StopCamera(BSTSingletonSDMBase_pinstanceS_MenuTopicManager);
    MenuTopicManager_StartCamera(BSTSingletonSDMBase_pinstanceS_MenuTopicManager);
    TESQuest* quest = apParentScene->owningQuest;
    const SmartPtr spref = quest->GetAliasedRef(actorID).ResolveReference();
    if (TESObjectREFR* speakerRef = spref.ptr) {
        ResolvedReference speakerLease(*speakerRef);
        Actor* actor = speakerRef->AsActor();
        if (!speakerRef->IsDead(true) && !speakerRef->IsDisabled() && !speakerRef->IsDeleted()) {
            if (actor) {
                if (actor->GetCommandingActor().GetValue() == BSUntypedPointerHandle_21_5_hNull) {
                    AIProcess* process = actor->currentProcess;
                    if (!actor->IsDead(true) && !actor->IsDisabled() && !actor->IsDeleted() &&
                        actor->currentProcess && actor != TESObjectREFR_pPlayerRefr) {
                        Actor* pact = nullptr;
                        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->GetSpeakerAsActor(pact);
                        const bool dialogueScene =
                            apParentScene->parentScene ? BGSScene_QPlayerDialogueScene(apParentScene->parentScene) : apParentScene->HasPlayerDialogueFlag();
                        if (dialogueScene && !apParentScene->SuppressesPlayerDialogue() && !BSTSingletonSDMBase_pinstanceS_MenuTopicManager->inDialogue) {
                            actor->SetDialoguewithPlayer(true, false, nullptr);
                        }
                        if (UpdatesSpeaker() && pact != actor) {
                            if (actor->currentProcess)
                                actor->currentProcess->SetTalkingtoPC(true);
                            BSTSingletonSDMBase_pinstanceS_MenuTopicManager->SetSpeaker(speakerRef);
                        }
                    } else {
                        EndAction(apParentScene);
                    }

                    if (soundOutput)
                        process->SetSoundOutPutModel(soundOutput);
                    if (TracksPlayer()) {
                        process->SetScriptHeadTrackTarget(actor, pPlayer_2);
                        actor->dialogueHeadTrackTarget = hPlayer_2;
                        if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager->inDialogue &&
                            (apParentScene->parentScene ? BGSScene_QPlayerDialogueScene(apParentScene->parentScene) : apParentScene->HasPlayerDialogueFlag()))
                            actor->SetDialoguewithPlayer(true, false, nullptr);
                        if (!ShouldFaceTarget(apParentScene))
                            apParentScene->dialogueReady = true;
                    } else {
                        if (headTrackAliases.base.size) {
                            headTrackIndex = BSRandom::Int(0, headTrackAliases.base.size);
                            const unsigned int alias = headTrackAliases[headTrackIndex];
                            if (TESObjectREFR* targetRef = quest->GetAliasedRef(alias).AcquireReference()) {
                                {
                                    ResolvedReference target(*targetRef);
                                    process->SetScriptHeadTrackTarget(actor, targetRef);
                                    Actor* targetActor = targetRef->AsActor();
                                    if (targetActor)
                                        actor->dialogueHeadTrackTarget = targetActor->GetHandle();
                                    headTrackTime = CombatFormulas::GetRandomBetween(2.0f, 10.0f);
                                    if (!ShouldFaceTarget(apParentScene))
                                        apParentScene->dialogueReady = true;
                                }
                                speakerLease.Restore(spref);
                            } else {
                                process->ClearScriptHeadTrackTarget(actor);
                                if (!ShouldFaceTarget(apParentScene))
                                    apParentScene->dialogueReady = false;
                            }
                        } else {
                            process->ClearScriptHeadTrackTarget(actor);
                            if (!ShouldFaceTarget(apParentScene))
                                apParentScene->dialogueReady = false;
                        }
                    }
                } else {
                    EndAction(apParentScene);
                }
            } else {
                MenuTopicManager* manager = BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
                if (!manager->inDialogue &&
                    (apParentScene->parentScene ? BGSScene_QPlayerDialogueScene(apParentScene->parentScene) : apParentScene->HasPlayerDialogueFlag()))
                    manager->Initialize(speakerRef, true, nullptr, false);
                currentTopic = GetCurrentTopic(apParentScene);
                if (currentTopic)
                    speakerRef->Speak(currentTopic, soundOutput);
                if (!GetSayToTopicInfoExtraData(speakerRef->extraList))
                    EndAction(apParentScene);
                if (UpdatesSpeaker())
                    BSTSingletonSDMBase_pinstanceS_MenuTopicManager->SetSpeaker(speakerRef);
            }
        } else {
            EndAction(apParentScene);
        }
    } else {
        EndAction(apParentScene);
    }
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_StartAction

// @f4 0x1402c2fd0  shared/tesforms/character/BGSSceneActionNPCResponseDialogue.cpp:251
namespace ns_BGSSceneActionNPCResponseDialogue_EndAction {
class AIProcess;
class Actor;
class BGSScene;
class BGSSceneActionNPCResponseDialogue;
class TESFurniture;
class TESTopicInfo;
class ExtraDataList;
class MenuTopicManager;
class PlayerCharacter;
class TESObjectREFR;
class TESQuest;
class TESTopic;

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
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T> class NiPointer;
extern bool TESFurniture_QMustExitToTalk(TESFurniture const *self);
class AIProcess {
public:
  enum HEAD_TRACK_TYPE { DialogueTarget = 3 };
  ObjectHandle GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE) const;
  ObjectHandle AIProcess_GetCurrentFurniture() const;
  void ClearScriptHeadTrackTarget(Actor *apForActor);
  void SetSpeakingTopic(TESTopic *apTopic);
};
class TESQuest {
public:
  ObjectHandle GetAliasedRef(unsigned) const;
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
  void *speechState[2];
  void (*UpdateSayTo)(TESObjectREFR *, bool);
  void *sceneMethods[15];
  void (*StopCurrentDialogue)(TESObjectREFR *, bool);
  void *referenceMethods[94];
  bool (*IsDead)(const TESObjectREFR *, bool);
  void *actorMethods[56];
  void (*ExitFurniture)(Actor *);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xe0 - 0x30];
  TESFurniture *pObjectReference;
  char referenceTail[0x100 - 0xe8];
  ExtraDataList *spExtraList;
  RefMethods *methods() const {
    return *reinterpret_cast<RefMethods *const *>(this);
  }
  bool IsTalking() const { return methods()->IsTalking(this); }
  bool IsDead(bool abNotEssential) const {
    return methods()->IsDead(this, abNotEssential);
  }
  Actor *AsActor();
};
class Actor : public TESObjectREFR {
public:
  char actorHeader[0x130 - 0x108];
  unsigned stateFlags;
  char actorData[0x2d0 - 0x134];
  unsigned m_uFlags;
  char secondaryFlags[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char processData[0x37c - 0x308];
  ObjectHandle hScriptHeadTrackTarget;
  char visibilityData[0x484 - 0x380];
  unsigned nVisFlags;
};
inline Actor *TESObjectREFR::AsActor() {
  return formType == 65 ? static_cast<Actor *>(this) : 0;
}
class PlayerCharacter : public Actor {
public:
  char playerData[0xd3c - 0x488];
  int conversationState;
};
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
class HandleManager;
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
class TESTopic {
public:
  char header[0x32];
  unsigned short subtype;
};
extern bool BGSScene_QPlayerDialogueScene(BGSScene const *);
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
  bool AllowsTemplateCamera() const {
    if (pTemplateScene)
      return BGSScene_QPlayerDialogueScene(pTemplateScene);
    return (uiFlags >> 5) & 1;
  }
};
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern PlayerCharacter *pPlayer_2;
extern Actor *TESObjectREFR_pPlayerRefr;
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
class BGSSceneActionConversationBase : public BGSSceneAction {
public:
  char conversationData[0x68 - 0x20];
  struct HeadTargets : BSTArrayHeapAllocator, BSTArrayBase {
    unsigned operator[](unsigned i) const {
      return static_cast<unsigned *>(data)[i];
    }
  } iHeadTrackTargetA;
  unsigned iHeadTargetValue;
  float fHeadTrackChangeTimer;
  TESTopic *pCurrentTopic;
};
class BGSSceneActionNPCResponseDialogue
    : public BGSSceneActionConversationBase {
public:
  virtual void UpdateAction(BGSScene *);
  virtual void EndAction(BGSScene *);
  TESTopicInfo *GetCurrentTopicInfo(BGSScene *apParentScene) const;
};
class TESTopicInfo {
public:
  char infoData[0x20];
  TESTopic *pTopic;
};
class DialogueResponse {
public:
  char responseData[0x3a];
  bool bUseEmotionAnim;
};
class DialogueItem {
public:
  char itemData[0x18];
  TESTopicInfo *pTopicInfo;
  TESTopic *pTopic;
  DialogueResponse *GetCurrentResponse() const;
  bool QOnLastResponse() const;
  bool NextResponse();
};
class ModelLoader;
class PlayerCamera;
class ExtraSayToTopicInfo {
public:
  char extraData[0x51];
  bool bVoicePaused;
};
extern class ExtraSayToTopicInfo *ExtraDataList_GetSayToExtra(ExtraDataList const *self);
extern class DialogueItem *AIProcess_GetGreetingInfo(AIProcess *self);
extern bool Actor_CanHeadTrack(Actor *self, class TESObjectREFR const &arRef,
                          bool abCheckLineOfSight);
extern bool ModelLoader_IsReferenceQueued(ModelLoader const *self,
                          class TESObjectREFR const *apRef);
extern void SendHUDMessage_ShowHUDMessage(char const *apcMessageA, char const *apcSoundA,
                          bool abThrottle, bool abWarning);
extern class TESTopicInfo *
BGSSceneActionNPCResponseDialogue_GetCurrentTopicInfo(BGSSceneActionNPCResponseDialogue const *self,
              class BGSScene *apParentScene);
extern bool AIProcess_ProcessGreet_TESTopic(AIProcess *self, class Actor *apActor,
                          class TESTopic *apGreetTopic,
                          class TESTopicInfo *apGreetTopicInfo, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack);
extern void MenuTopicManager_StartCamera(MenuTopicManager *self);
extern void MenuTopicManager_StopCamera(MenuTopicManager *self);
extern void BGSSceneActionConversationBase_ComputeCurrentHeadtrackTarget(BGSSceneActionConversationBase *self,
                          class BGSScene *apParentScene, class Actor *apActor);

// src: PC_PDB_2019 0x1402c2fd0
void BGSSceneActionNPCResponseDialogue::EndAction(BGSScene *apParentScene) {
  if (!QFaceHeadTrackTarget(apParentScene))
    apParentScene->bFaceTarget = false;
  NiPointer<TESObjectREFR> spref(
      apParentScene->pParentQuest->GetAliasedRef(iActorID));
  if (spref.ptr) {
    Actor *actor = spref.ptr->AsActor();
    if (!actor) {
      if (bActionComplete) {
        ExtraSayToTopicInfo *extra = ExtraDataList_GetSayToExtra(spref.ptr->spExtraList);
        if (extra) {
          extra->bVoicePaused = true;
          spref.ptr->methods()->UpdateSayTo(spref.ptr, false);
        }
      }
    } else if (actor->pCurrentProcess) {
      DialogueItem *greet = AIProcess_GetGreetingInfo(actor->pCurrentProcess);
      if (greet) {
        DialogueResponse *response = greet->GetCurrentResponse();
        if (response && response->bUseEmotionAnim)
          actor->methods()->StopCurrentDialogue(actor, false);
        else if (greet->QOnLastResponse()) {
          TESTopicInfo *info = greet->pTopicInfo;
          if (info == GetCurrentTopicInfo(apParentScene))
            greet->NextResponse();
        }
      }
      if (TestFlag(12)) {
        actor->pCurrentProcess->ClearScriptHeadTrackTarget(actor);
        actor->hScriptHeadTrackTarget = ObjectHandle();
      }
      actor->pCurrentProcess->SetSpeakingTopic(0);
    }
  }
  if (!TestFlag(13) && !QIsLooping())
    bActionComplete = true;
  bActive = false;
  iFlags &= ~0x6000u;
  MenuTopicManager_StopCamera(BSTSingletonSDMBase_pinstanceS_MenuTopicManager);
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_EndAction

// @f4 0x1402c31a0  shared/tesforms/character/BGSSceneActionNPCResponseDialogue.cpp:305
namespace ns_BGSSceneActionNPCResponseDialogue_UpdateAction {
class AIProcess;
class Actor;
class BGSScene;
class BGSSceneActionNPCResponseDialogue;
class TESFurniture;
class TESTopicInfo;
class ExtraDataList;
class MenuTopicManager;
class PlayerCharacter;
class TESObjectREFR;
class TESQuest;
class TESTopic;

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
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T> class NiPointer;
extern bool TESFurniture_QMustExitToTalk(TESFurniture const *self);
extern bool Actor_IsInSittingSleepingState(Actor *self, bool abIncludeMount);
extern bool Actor_IsTryingToEnterFurniture(Actor const *self);
class AIProcess {
public:
  enum HEAD_TRACK_TYPE { DialogueTarget = 3 };
  ObjectHandle GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE) const;
  ObjectHandle GetCurrentFurniture() const;
};
class TESQuest {
public:
  ObjectHandle GetAliasedRef(unsigned) const;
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
  void *speechState[2];
  void (*UpdateSayTo)(TESObjectREFR *, bool);
  void *sceneMethods[15];
  void (*StopCurrentDialogue)(TESObjectREFR *, bool);
  void *referenceMethods[94];
  bool (*IsDead)(const TESObjectREFR *, bool);
  void *actorMethods[56];
  void (*ExitFurniture)(Actor *);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xe0 - 0x30];
  TESFurniture *pObjectReference;
  char referenceTail[0x100 - 0xe8];
  ExtraDataList *spExtraList;
  RefMethods *methods() const {
    return *reinterpret_cast<RefMethods *const *>(this);
  }
  bool IsTalking() const { return methods()->IsTalking(this); }
  bool IsDead(bool abNotEssential) const {
    return methods()->IsDead(this, abNotEssential);
  }
  Actor *AsActor();
};
class Actor : public TESObjectREFR {
public:
  char actorHeader[0x130 - 0x108];
  unsigned stateFlags;
  char actorData[0x2d0 - 0x134];
  unsigned m_uFlags;
  char secondaryFlags[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char visibilityData[0x484 - 0x308];
  unsigned nVisFlags;
};
inline Actor *TESObjectREFR::AsActor() {
  return formType == 65 ? static_cast<Actor *>(this) : 0;
}
class PlayerCharacter : public Actor {
public:
  char playerData[0xd3c - 0x488];
  int conversationState;
};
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
class HandleManager;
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
class TESTopic {
public:
  char header[0x32];
  unsigned short subtype;
};
extern bool BGSScene_QPlayerDialogueScene(BGSScene const *);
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
  bool AllowsTemplateCamera() const {
    if (pTemplateScene)
      return BGSScene_QPlayerDialogueScene(pTemplateScene);
    return (uiFlags >> 5) & 1;
  }
};
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern PlayerCharacter *pPlayer_2;
extern Actor *TESObjectREFR_pPlayerRefr;
extern float appTimer_fDelta;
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
class BGSSceneActionConversationBase : public BGSSceneAction {
public:
  char conversationData[0x68 - 0x20];
  struct HeadTargets : BSTArrayHeapAllocator, BSTArrayBase {
    unsigned operator[](unsigned i) const {
      return static_cast<unsigned *>(data)[i];
    }
  } iHeadTrackTargetA;
  unsigned iHeadTargetValue;
  float fHeadTrackChangeTimer;
  TESTopic *pCurrentTopic;
};
class BGSSceneActionNPCResponseDialogue
    : public BGSSceneActionConversationBase {
public:
  virtual void UpdateAction(BGSScene *);
};
class TESTopicInfo {
public:
  char infoData[0x20];
  TESTopic *pTopic;
};
class DialogueItem {
public:
  char itemData[0x20];
  TESTopic *pTopic;
};
class ModelLoader;
class PlayerCamera;
class ExtraSayToTopicInfo;
extern ModelLoader *BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern const char *sSpeechChallengeFailed_uValue_str;
extern class ExtraSayToTopicInfo *ExtraDataList_GetSayToExtra(ExtraDataList const *self);
extern class DialogueItem *AIProcess_GetGreetingInfo(AIProcess *self);
extern void AIProcess_ModAwarePlayerTimer(AIProcess *self, float afTimer);
extern bool PlayerCamera_QCameraEquals(PlayerCamera const *self, unsigned int auiState);
extern bool Actor_CanHeadTrack(Actor *self, class TESObjectREFR const &arRef,
                          bool abCheckLineOfSight);
extern bool Actor_ShouldRotateToTrack(Actor *self);
extern bool Actor_CalculateIsFacingActor(Actor const *self, class TESObjectREFR *apTarget);
extern bool ModelLoader_IsReferenceQueued(ModelLoader const *self,
                          class TESObjectREFR const *apRef);
extern class TESTopicInfo *PlayerCharacter_GetChallengeTestInfo(PlayerCharacter const *self);
extern int TESTopicInfo_GetSuccessLevel(TESTopicInfo const *self);
extern void SendHUDMessage_ShowHUDMessage(char const *apcMessageA, char const *apcSoundA,
                          bool abThrottle, bool abWarning);
extern class TESTopicInfo *
BGSSceneActionNPCResponseDialogue_GetCurrentTopicInfo(BGSSceneActionNPCResponseDialogue const *self,
              class BGSScene *apParentScene);
extern bool AIProcess_ProcessGreet_TESTopic(AIProcess *self, class Actor *apActor,
                          class TESTopic *apGreetTopic,
                          class TESTopicInfo *apGreetTopicInfo, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack);
extern void MenuTopicManager_SetCanSkip(MenuTopicManager *self, bool abSkip);
extern void MenuTopicManager_StartCamera(MenuTopicManager *self);
extern void BGSScene_SetLastSpeakerID(BGSScene *self, unsigned int aiValue);
extern void BGSScene_SetLastTarget(BGSScene *self, class TESObjectREFR *apRef);
extern bool AIProcess_GetGreetingFlag(AIProcess const *self);
extern void BGSSceneActionConversationBase_ComputeCurrentHeadtrackTarget(BGSSceneActionConversationBase *self,
                          class BGSScene *apParentScene, class Actor *apActor);

// src: PC_PDB_2019 0x1402c31a0
void BGSSceneActionNPCResponseDialogue::UpdateAction(BGSScene *apParentScene) {
  NiPointer<TESObjectREFR> spref(
      apParentScene->pParentQuest->GetAliasedRef(iActorID));
  if (spref.ptr) {
    Actor *actor = spref.ptr->AsActor();
    if (!actor) {
      if (ExtraDataList_GetSayToExtra(spref.ptr->spExtraList))
        spref.ptr->methods()->UpdateSayTo(spref.ptr, true);
      else
        EndAction(apParentScene);
    } else {
      if (!TestFlag(14)) {
        bool canStart = true;
        if (actor->IsTalking() && actor->pCurrentProcess) {
          DialogueItem *greet = AIProcess_GetGreetingInfo(actor->pCurrentProcess);
          if (greet) {
            unsigned short subtype = greet->pTopic->subtype;
            if (subtype == 0x58 || subtype == 0x11 || subtype == 0x76)
              return;
          }
        }
        {
          ObjectHandle targetHandle =
              actor->pCurrentProcess
                  ? ObjectHandle(
                        actor->pCurrentProcess->GetCurrentHeadTrackTarget(
                            AIProcess::DialogueTarget))
                  : ObjectHandle();
          NiPointer<TESObjectREFR> sptarget(targetHandle);
          NiPointer<TESObjectREFR> spfurniture(
              actor->pCurrentProcess->GetCurrentFurniture());
          if (spfurniture.ptr &&
              TESFurniture_QMustExitToTalk(spfurniture.ptr->pObjectReference) &&
              (Actor_IsInSittingSleepingState(actor, false) || Actor_IsTryingToEnterFurniture(actor))) {
            if (!Actor_IsTryingToEnterFurniture(actor))
              actor->methods()->ExitFurniture(actor);
            canStart = false;
          } else if (apParentScene->AllowsTemplateCamera() &&
                     actor == TESObjectREFR_pPlayerRefr) {
            if (pPlayer_2->conversationState < 4) {
              canStart = false;
              AIProcess_ModAwarePlayerTimer(pPlayer_2->pCurrentProcess,
                            appTimer_fDelta * -1.0f);
            }
          } else if (sptarget.ptr &&
                     ((actor->nVisFlags & 7) == 7 ||
                      PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12)) &&
                     Actor_CanHeadTrack(actor, *sptarget.ptr, false) &&
                     QFaceHeadTrackTarget(apParentScene)) {
            if (Actor_ShouldRotateToTrack(actor))
              actor->m_uFlags |= 1u << 22;
            else
              actor->m_uFlags &= ~(1u << 22);
            if (TestFlag(22))
              canStart = Actor_CalculateIsFacingActor(actor, sptarget.ptr);
            else
              canStart = true;
          }
        }
        if (!canStart)
          return;
        AIProcess *process = actor->pCurrentProcess;
        if (!actor->IsTalking()) {
          if (ModelLoader_IsReferenceQueued(BSTSingletonSDMBase_pinstanceS_ModelLoader, actor))
            return;
          if (PlayerCharacter_GetChallengeTestInfo(pPlayer_2) &&
              !TESTopicInfo_GetSuccessLevel(PlayerCharacter_GetChallengeTestInfo(pPlayer_2)))
            SendHUDMessage_ShowHUDMessage(sSpeechChallengeFailed_uValue_str, 0, true, true);
          TESTopicInfo *info = BGSSceneActionNPCResponseDialogue_GetCurrentTopicInfo(this, apParentScene);
          if (info) {
            pCurrentTopic = info->pTopic;
            iFlags |= 1u << 14;
            if (process && AIProcess_ProcessGreet_TESTopic(process, actor, info->pTopic, info,
                                         false, false, false, false)) {
              MenuTopicManager_SetCanSkip(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, false);
              MenuTopicManager_StartCamera(BSTSingletonSDMBase_pinstanceS_MenuTopicManager);
              if (FlagClear(21)) {
                BGSScene_SetLastSpeakerID(apParentScene, iActorID);
                BGSScene_SetLastTarget(apParentScene, pPlayer_2);
              }
              return;
            }
          }
          EndAction(apParentScene);
        } else
          actor->methods()->StopCurrentDialogue(actor, false);
      } else {
        if (actor->IsDead(true) || actor->TestFormFlag(11) ||
            (!actor->IsTalking() && (!actor->pCurrentProcess ||
                                     !AIProcess_GetGreetingFlag(actor->pCurrentProcess)))) {
          EndAction(apParentScene);
        } else if (iHeadTrackTargetA.size > 1) {
          fHeadTrackChangeTimer -= appTimer_fDelta;
          if (!(fHeadTrackChangeTimer > 0))
            BGSSceneActionConversationBase_ComputeCurrentHeadtrackTarget(this, apParentScene, actor);
        }
      }
    }
  } else
    EndAction(apParentScene);
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_UpdateAction

// @f4 0x1402c3700  shared/tesforms/character/BGSSceneActionNPCResponseDialogue.cpp:458
namespace ns_BGSSceneActionNPCResponseDialogue_InitLoadGame {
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
// src: PC_PDB_2019 0x1402c3700
void BGSSceneActionNPCResponseDialogue::InitLoadGame(BGSScene* apParentScene, BGSLoadFormBuffer*)
{
    if (bActive && !bActionComplete) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(apParentScene->pParentQuest->GetAliasedRef(iActorID));
        if (spref) {
            Actor::DialogueConversationCallBack(reinterpret_cast<void*>(static_cast<uintptr_t>(spref->iFormID)), true);
        }
    }
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_InitLoadGame

// @f4 0x1402c3790  shared/tesforms/character/BGSSceneActionNPCResponseDialogue.cpp:63
namespace ns_BGSSceneActionNPCResponseDialogue_GetCurrentTopic {
class BGSScene;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};


// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};

// src: PC_PDB_2019 (BGSScene: its TESForm base is at 0)
// src: reasoned layout (the parent quest at a8)
class BGSScene : public TESForm
{
public:
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t PhasesA_pBuffer;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t ActorsA_pBuffer;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t ActorFlagsA_pBuffer;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t ActorProgressionFlagsA_pBuffer;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t ActionsA_pBuffer;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    TESQuest* pParentQuest;     // a8
};

// src: PC_PDB_2019 (DIALOGUE_TYPE)
enum DIALOGUE_TYPE
{
    DIALOGUE_TYPE_TOPIC = 0
};

// src: PC_PDB_2019 (DIALOGUE_SUBTYPE)
enum DIALOGUE_SUBTYPE
{
    DIALOGUE_SUBTYPE_CUSTOM = 0,
    DIALOGUE_SUBTYPE_SCENE = 2
};


// src: PC_PDB_2019 (BGSStoryTeller)
class BGSStoryTeller
{
public:
    // src: PC_PDB_2019 0x1407fa8e0
    TESTopicInfo* GetRunningQuestTopicInfo(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apSpeaker,
        TESObjectREFR* apTarget, TESTopic* apTopic, BGSDialogueBranch* apBranch, BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 (PlayerCharacter)
// src: reasoned layout (the player's chosen scene response at d3c; 4 while none is chosen)
class PlayerCharacter : public TESObjectREFR
{
public:
    int GetSceneResponse() const
    {
        return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0xd3c);
    }
};

extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;              // BGSStoryTeller::pinstanceS
// The player, held through its smart pointer.
// Q14: declared as the smart pointer and read through it; as a plain PlayerCharacter* global the player is kept in
// rdx rather than rax, the response index moves to other registers and the story teller's arguments are set up in
// another order.
extern NiPointer<PlayerCharacter> pPlayer_2;
extern const unsigned int BGSSceneActionConversationBase_pResponseUsesSubtypeFlagA[];         // per response: the action flag that answers with a keyword

// src: PC_PDB_2019 (BGSSceneActionConversationBase)
// src: reasoned layout (one topic and one subtype keyword per player response)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    TESTopic* pResponseTopicA[4];           // 20
    BGSKeyword* pResponseKeywordA[4];       // 40
};

// src: PC_PDB_2019 (BGSSceneActionNPCResponseDialogue; 0x90 bytes)
class BGSSceneActionNPCResponseDialogue : public BGSSceneActionConversationBase
{
public:
    TESTopic* GetCurrentTopic(BGSScene* apParentScene) const;
};

// src: PC_PDB_2019 0x1402c3790
TESTopic* BGSSceneActionNPCResponseDialogue::GetCurrentTopic(BGSScene* apParentScene) const
{
    TESTopic* pTopic = 0;
    // Look up the reference that fills the speaker's alias in the scene's quest.
    // Q14: the lookup goes through LookupRefByHandle into a second holder; one holder handed straight to
    // GetSmartPointer is zeroed before the alias getter runs and saves the registers differently.
    BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(apParentScene->pParentQuest->GetAliasedRef(iActorID)));
    // The response the player chose; 4 means none yet.
    int iResponse = pPlayer_2->GetSceneResponse();
    if (iResponse != 4) {
        if (iFlags & BGSSceneActionConversationBase_pResponseUsesSubtypeFlagA[iResponse]) {
            // This response answers with the topic of a running quest's info, picked by its subtype keyword when
            // there is one.
            BGSKeyword* pKeyword = pResponseKeywordA[iResponse];
            pTopic = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->GetRunningQuestTopicInfo(DIALOGUE_TYPE_TOPIC,
                pKeyword ? DIALOGUE_SUBTYPE_CUSTOM : DIALOGUE_SUBTYPE_SCENE, spref, pPlayer_2, 0, 0,
                pKeyword)->pParentTopic;
        } else {
            // Otherwise the response's own topic.
            pTopic = pResponseTopicA[iResponse];
        }
    }
    return pTopic;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_GetCurrentTopic

// @f4 0x1402c3880  shared/tesforms/character/BGSSceneActionNPCResponseDialogue.cpp:88
namespace ns_BGSSceneActionNPCResponseDialogue_GetCurrentTopicInfo {
class BGSScene;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};


// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};

// src: PC_PDB_2019 (BGSScene: its TESForm base is at 0)
// src: reasoned layout (the parent quest at a8)
class BGSScene : public TESForm
{
public:
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t PhasesA_pBuffer;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t ActorsA_pBuffer;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t ActorFlagsA_pBuffer;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t ActorProgressionFlagsA_pBuffer;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t ActionsA_pBuffer;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    TESQuest* pParentQuest;     // a8
};


// src: PC_PDB_2019 (DIALOGUE_TYPE)
enum DIALOGUE_TYPE
{
    DIALOGUE_TYPE_TOPIC = 0
};

// src: PC_PDB_2019 (DIALOGUE_SUBTYPE)
enum DIALOGUE_SUBTYPE
{
    DIALOGUE_SUBTYPE_CUSTOM = 0,
    DIALOGUE_SUBTYPE_SCENE = 2
};

// src: PC_PDB_2019 (BGSStoryTeller)
class BGSStoryTeller
{
public:
    // src: PC_PDB_2019 0x1407fa8e0
    TESTopicInfo* GetRunningQuestTopicInfo(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apSpeaker,
        TESObjectREFR* apTarget, TESTopic* apTopic, BGSDialogueBranch* apBranch, BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 (PlayerCharacter)
// src: reasoned layout (the player's chosen scene response at d3c; 4 while none is chosen)
class PlayerCharacter : public TESObjectREFR
{
public:
    int GetSceneResponse() const
    {
        return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0xd3c);
    }
};

extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;              // BGSStoryTeller::pinstanceS
// The player, held through its smart pointer.
// Q14: declared as the smart pointer and read through it; as a plain PlayerCharacter* global the player is kept in
// rdx rather than r8 and the story teller's arguments are set up in another order.
extern NiPointer<PlayerCharacter> pPlayer_2;
extern const unsigned int BGSSceneActionConversationBase_pResponseUsesSubtypeFlagA[];         // per response: the action flag that answers with a keyword

// src: PC_PDB_2019 (BGSSceneActionConversationBase)
// src: reasoned layout (one topic and one subtype keyword per player response)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    TESTopic* pResponseTopicA[4];           // 20
    BGSKeyword* pResponseKeywordA[4];       // 40
};

// src: PC_PDB_2019 (BGSSceneActionNPCResponseDialogue; 0x90 bytes)
class BGSSceneActionNPCResponseDialogue : public BGSSceneActionConversationBase
{
public:
    TESTopicInfo* GetCurrentTopicInfo(BGSScene* apParentScene) const;
};

// src: PC_PDB_2019 0x1402c3880
TESTopicInfo* BGSSceneActionNPCResponseDialogue::GetCurrentTopicInfo(BGSScene* apParentScene) const
{
    TESTopicInfo* pInfo = 0;
    // Look up the reference that fills the speaker's alias in the scene's quest.
    // Q14: the lookup goes through LookupRefByHandle into a second holder; one holder handed straight to
    // GetSmartPointer is zeroed before the alias getter runs and saves the registers differently.
    BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(apParentScene->pParentQuest->GetAliasedRef(iActorID)));
    // The response the player chose; 4 means none yet.
    int iResponse = pPlayer_2->GetSceneResponse();
    if (iResponse != 4) {
        if (iFlags & BGSSceneActionConversationBase_pResponseUsesSubtypeFlagA[iResponse]) {
            // This response answers with a running quest topic, picked by its subtype keyword when there is one.
            BGSKeyword* pKeyword = pResponseKeywordA[iResponse];
            pInfo = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->GetRunningQuestTopicInfo(DIALOGUE_TYPE_TOPIC,
                pKeyword ? DIALOGUE_SUBTYPE_CUSTOM : DIALOGUE_SUBTYPE_SCENE, spref, pPlayer_2, 0, 0, pKeyword);
        } else {
            // Otherwise the response's own topic gives the info that matches the speaker and the player.
            TESTopic* pTopic = pResponseTopicA[iResponse];
            if (pTopic)
                pInfo = pTopic->GetMatchingInfo(spref, pPlayer_2);
        }
    }
    return pInfo;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_GetCurrentTopicInfo

// @f4 0x1402c3970  shared/tesforms/character/BGSSceneActionNPCResponseDialogue.cpp:475
namespace ns_BGSSceneActionNPCResponseDialogue_GetActionPercentDone {
class BGSScene;
class DialogueResponse;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};


// src: PC_PDB_2019 (ExtraSayToTopicInfo)
// src: reasoned layout (the time spoken so far at 48, the length of the line at 4c, done flag at 51)
class ExtraSayToTopicInfo
{
public:
    uint64_t unk00[0x48 / 8];
    float fElapsed;             // 48
    float fDuration;            // 4c
    bool bUnk50;                // 50
    bool bDone;                 // 51
};

// src: PC_PDB_2019 (DialogueItem)
class DialogueItem
{
public:
    bool HasNextResponse() const;                       // src: PC_PDB_2019 0x140ca0c00
    DialogueResponse* GetCurrentResponse() const;       // src: PC_PDB_2019 0x140ca0c20
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    ExtraSayToTopicInfo* GetSayToExtra() const;         // src: PC_PDB_2019 0x14008f5c0
    DialogueItem* GetExtraSayToTopicDialogueItem();     // src: PC_PDB_2019 0x140094080
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: modding-community layout (the extra data list at 100)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t PhasesA_pBuffer[(0x100 - 0x30) / 8];
    ExtraDataList* pExtraList;  // 100
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    DialogueItem* GetGreetingInfo();                    // src: PC_PDB_2019 0x140e3ab30
};

// src: RTTI (Actor)
// src: modding-community layout (the current process at 300)
class Actor : public TESObjectREFR
{
public:
    float GetPercentVoiceDone();                        // src: PC_PDB_2019 0x140d7a4e0

    uint64_t unk108[(0x300 - 0x108) / 8];
    AIProcess* pCurrentProcess; // 300
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};

// src: PC_PDB_2019 (BGSScene: its TESForm base is at 0)
// src: reasoned layout (the parent quest at a8)
class BGSScene : public TESForm
{
public:
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t PhasesA_pBuffer;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t ActorsA_pBuffer;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t ActorFlagsA_pBuffer;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t ActorProgressionFlagsA_pBuffer;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t ActionsA_pBuffer;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    TESQuest* pParentQuest;     // a8
};

extern const float real_42c80000;                   // 1.0, a finished action

// src: PC_PDB_2019 (BGSSceneAction; 0x20 bytes)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();

    // src: reasoned name (tests one bit of the action flags)
    bool IsFlagSet(unsigned int auiBit) const { return (iFlags >> auiBit) & 1; }

    unsigned int iActorID;          // 08
    unsigned short iStartPhase;     // 0c
    unsigned short iEndPhase;       // 0e
    unsigned int iFlags;            // 10
    bool bActive : 1;               // 14
    bool bActionComplete : 1;       // 14
    unsigned int iUniqueID : 30;    // 18
};

class TESTopic;

// src: PC_PDB_2019 (BGSSceneActionConversationBase)
// src: reasoned layout (one topic and one subtype keyword per player response)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    TESTopic* pResponseTopicA[4];           // 20
    BGSKeyword* pResponseKeywordA[4];       // 40
};

// src: PC_PDB_2019 (BGSSceneActionNPCResponseDialogue; 0x90 bytes)
class BGSSceneActionNPCResponseDialogue : public BGSSceneActionConversationBase
{
public:
    virtual float GetActionPercentDone(const BGSScene* apParentScene);
};

// src: PC_PDB_2019 0x1402c3970
float BGSSceneActionNPCResponseDialogue::GetActionPercentDone(const BGSScene* apParentScene)
{
    float fPercent = 0.0f;
    if (IsFlagSet(14)) {
        // Look up the reference that fills the speaker's alias in the scene's quest.
        // Q14: the lookup goes through LookupRefByHandle into a second holder; one holder handed straight to
        // GetSmartPointer is zeroed before the alias getter runs and keeps the pointer on the stack (335 bytes).
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(apParentScene->pParentQuest->GetAliasedRef(iActorID)));
        if (spref) {
            Actor* pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
            if (pActor) {
                // An actor: the line it is greeting with, else the topic it was told to say.
                DialogueItem* pItem = pActor->pCurrentProcess->GetGreetingInfo();
                if (!pItem)
                    pItem = pActor->pExtraList->GetExtraSayToTopicDialogueItem();
                if (!pItem)
                    fPercent = real_42c80000;
                else if (!pItem->HasNextResponse())
                    fPercent = pActor->GetPercentVoiceDone();
            } else {
                // Any other speaker: the share of the current line still to go, from its say-to-topic data.
                ExtraSayToTopicInfo* pSayTo = spref->pExtraList->GetSayToExtra();
                if (pSayTo && !pSayTo->bDone) {
                    DialogueItem* pItem = spref->pExtraList->GetExtraSayToTopicDialogueItem();
                    if (pItem && !pItem->GetCurrentResponse() && pSayTo->fDuration > 0.0f)
                        fPercent = real_42c80000 - pSayTo->fElapsed / pSayTo->fDuration * real_42c80000;
                    else
                        fPercent = real_42c80000;
                } else {
                    fPercent = real_42c80000;
                }
            }
        }
    }
    return fPercent;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_GetActionPercentDone
