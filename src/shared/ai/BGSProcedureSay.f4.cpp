// Functions of shared/ai/BGSProcedureSay in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "AIProcess.h"
#include "shared/BGSPackageDataList.h"
#include "types/ExtraDataList.h"
#include "types/TESTopic.h"
#include "types/TESTopicInfo.h"
#include "types/BGSPackageFlagOverrides.h"
#include "enums/TOPIC_INFO_RESULT_SCRIPT.h"

// @f4 0x1406fdd00  shared/ai/BGSProcedureSay.cpp:74
namespace ns_BGSProcedureSay_Process {
class Actor;
class BGSPackageDataTopic;
class BGSProcessContext;
class DialogueItem;
class IPackageData;
class PlayerCharacter;
class TESObjectREFR;
extern class TESTopic *ExtraDataList_GetExtraSayToTopic(ExtraDataList *self);
extern class DialogueItem *ExtraDataList_GetExtraSayToTopicDialogueItem(ExtraDataList *self);
extern class IPackageData *
BGSProcedureBase_ParameterArray_GetParam_2(void *self, unsigned int aiIndex,
              class BGSPackageDataList &aPackageDataList);
extern TESTopicInfo *BGSPackageDataTopic_GetTopicInfo(BGSPackageDataTopic *self,
                                   TESObjectREFR *speaker,
                                   TESObjectREFR *target,
                                   bool &dispositionFailure);
extern void AIProcess_ClearLipAnim(AIProcess *self, class Actor *apActor);
extern void AIProcess_ClearGreetingInfoData(AIProcess *self);
extern int Actor_GetCurrentProcessType(Actor const *self);
extern void AIProcess_ClearScriptHeadTrackTarget(AIProcess *self, class Actor *apForActor);
extern void AIProcess_SetActionHeadTrackTarget(AIProcess *self, class Actor *apForActor,
                          class TESObjectREFR *apRef);
extern bool PlayerCharacter_IsSleepingorResting(PlayerCharacter *self);
extern int Actor_GetProcessLevel(Actor const *self);
extern bool Actor_GetEssential(Actor const *self, bool abIncludeProtected);
extern bool AIProcess_ProcessGreet_TESTopic(AIProcess *self, class Actor *apActor,
                          class TESTopic *apGreetTopic,
                          class TESTopicInfo *apGreetTopicInfo, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack);
extern bool TESTopic_InitDialogueItem(TESTopic *self, class DialogueItem &arOutItem,
                          class TESObjectREFR *apSpeaker,
                          class TESObjectREFR *apTarget,
                          class TESTopicInfo *apInfo,
                          class TESTopic *apPreviousTopic,
                          void *apConversationList);
extern bool DialogueItem_FirstResponse(DialogueItem *self);
extern void DialogueItem_RunResult(DialogueItem *self, int aeScript, bool abMenuWaiting);
extern void BGSProcessContext_SetNodeSucceeded(BGSProcessContext *self);

extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern PlayerCharacter *pPlayer_2;

template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() { this->handle = BSUntypedPointerHandle_21_5_hNull; }
  BSPointerHandle(const BSPointerHandle &other) { this->handle = other.handle; }
  template <class U> BSPointerHandle(const BSPointerHandle<U, Base> &other) {
    this->handle = other.handle;
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle &aHandle, void *spSmartPointerOut);
extern ActorHandle BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(Actor *apPtr);
struct RefOps {
  void (*formOperations[0x61])();
  void (*StopCurrentDialogue)(TESObjectREFR *, bool);
  void (*referenceOperations[0x5e])();
  bool (*IsDead)(const TESObjectREFR *, bool);
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void DecRefCount() {
    long count = _InterlockedDecrement(&refCount);
    if ((count & 0x3ff) == 0)
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  RefOps *ops;
  char formData[0x12];
  unsigned char formType;
  char formTail[5];
  BSHandleRefObject handleRef;
  char referenceData[0xd0];
  ExtraDataList *extraList;
};
class Actor : public TESObjectREFR {
public:
  char statePrefix[0x28];
  unsigned movementFlags;
  char actorData[0x1cc];
  AIProcess *pCurrentProcess;
  char combatData[0x74];
  RefHandle hDialogueItemTarget;
  void SetDialogueItemTarget(RefHandle target) { hDialogueItemTarget = target; }
  ActorHandle GetActorHandle();
  ActorHandle GetHandle() {
    if (!(handleRef.refCount & 0x3ff))
      return ActorHandle();
    return BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(this);
  }
};
struct TargetContext {
  TargetContext(Actor *speaker, void *owner) : actor(speaker), package(owner) {}
  Actor *actor;
  void *package;
};
class IAITarget {
public:
  virtual void DestroyTarget();
  virtual void CopyTarget();
  virtual void LoadTarget();
  virtual void SaveTarget();
  virtual RefHandle GetTarget(const TargetContext &);
};
class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
  bool QBool() const { return ((flags >> 1) & 1) != 0; }
};
class TargetData : public IAITarget, public IPackageData {};
class BGSPackageDataTopic : public IPackageData {};
class TESQuest;
class DialogueItem {
public:
  char responses[0x18];
  TESTopicInfo *pInfo;
  TESTopic *pTopic;
  TESQuest* pQuest;
  TESObjectREFR *pSpeaker;
  unsigned CurrentResponse;
  bool bEndResponse, bCanSkip, bSubtitle;
  DialogueItem();
  ~DialogueItem();
};
struct BGSProcessParams {
  Actor *actor;
  TESQuest* package;
  BGSPackageDataList *packageData;
};
struct BGSProcedureSayExecState {
  void *vtable;
  bool started;
};
class BGSProcessContext {
public:
  BGSProcessParams &rParams;
  BGSProcedureSayExecState &rExecState;
  BGSPackageDataList &GetPackageData() const { return *rParams.packageData; }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->handleRef.DecRefCount();
  }
};
class BGSProcedureBase {
public:
  virtual void Process(BGSProcessContext &arContext) const = 0;
  char Parameters[32];
  unsigned uiFlags;
  BGSPackageFlagOverrides* pFlagOverrides;
  IPackageData *Param(BGSProcessContext &context, unsigned index) const {
    return BGSProcedureBase_ParameterArray_GetParam_2(const_cast<char *>(Parameters), index,
                         context.GetPackageData());
  }
  bool BoolParam(BGSProcessContext &context, unsigned index,
                 bool fallback) const {
    IPackageData *data = Param(context, index);
    return data ? data->QBool() : fallback;
  }
};
class BGSProcedureSay : public BGSProcedureBase {
public:
  virtual void Process(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406fdd00
void BGSProcedureSay::Process(BGSProcessContext &arContext) const {
  Actor *actor = arContext.rParams.actor;
  AIProcess *process = actor->pCurrentProcess;
  if (!process)
    return;
  BGSProcedureSayExecState &state = arContext.rExecState;
  if (state.started) {
    if (!ExtraDataList_GetExtraSayToTopic(actor->extraList) && !ExtraDataList_GetExtraSayToTopicDialogueItem(actor->extraList))
      BGSProcessContext_SetNodeSucceeded(&arContext);
  } else {
    BGSPackageDataTopic *data =
        static_cast<BGSPackageDataTopic *>(Param(arContext, 0));
    if (!data)
      return;
    NiPointer<TESObjectREFR> sptarget;
    BGSPackageDataList &packageData = arContext.GetPackageData();
    TESObjectREFR *resolved = 0;
    IAITarget *targetData = static_cast<TargetData *>(
        BGSProcedureBase_ParameterArray_GetParam_2(const_cast<char *>(Parameters), 1, packageData));
    TargetContext targContext(actor, arContext.rParams.package);
    Actor *targetActor;
    if (targetData) {
      BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(targetData->GetTarget(targContext), &resolved);
      sptarget.ptr = resolved;
    }
    if (sptarget.ptr)
      targetActor = sptarget.ptr->formType == 0x41
                        ? static_cast<Actor *>(sptarget.ptr)
                        : 0;
    else
      targetActor = 0;
    bool bdispositionFailure;
    TESTopicInfo *info =
        BGSPackageDataTopic_GetTopicInfo(data, actor, sptarget.ptr, bdispositionFailure);
    if (!info)
      return;
    TESTopic *topic = info->pParentTopic;
    bool wait = BoolParam(arContext, 2, true);
    bool track = BoolParam(arContext, 3, true);
    bool forceSub = BoolParam(arContext, 4, false);
    state.started = true;
    actor->ops->StopCurrentDialogue(actor, false);
    if (!actor->ops->IsDead(actor, true)) {
      AIProcess_ClearLipAnim(process, actor);
      AIProcess_ClearGreetingInfoData(process);
      if (Actor_GetCurrentProcessType(actor) == 0) {
        if (targetActor && track) {
          AIProcess *targetProcess = targetActor->pCurrentProcess;
          AIProcess_ClearScriptHeadTrackTarget(targetProcess, targetActor);
          AIProcess_SetActionHeadTrackTarget(targetProcess, targetActor, actor);
          targetActor->SetDialogueItemTarget(actor->GetHandle());
        }
        AIProcess_ClearScriptHeadTrackTarget(process, actor);
        if (sptarget.ptr)
          AIProcess_SetActionHeadTrackTarget(process, actor, sptarget.ptr);
      }
      if (!PlayerCharacter_IsSleepingorResting(pPlayer_2) && Actor_GetProcessLevel(actor) == 0 &&
          !(Actor_GetEssential(actor, true) &&
            (actor->movementFlags & 0x1e0000) == 0xe0000)) {
        if (targetActor)
          actor->SetDialogueItemTarget(targetActor->GetActorHandle());
        AIProcess_ProcessGreet_TESTopic(process, actor, topic, info, forceSub, false, true, true);
      } else {
        DialogueItem voice;
        if (TESTopic_InitDialogueItem(topic, voice, actor, sptarget.ptr, info, 0, 0)) {
          DialogueItem_FirstResponse(&voice);
          DialogueItem_RunResult(&voice, TIRS_BEGIN, false);
          DialogueItem_RunResult(&voice, TIRS_END, false);
        }
      }
    }
    if (!wait)
      BGSProcessContext_SetNodeSucceeded(&arContext);
  }
}
}   // namespace ns_BGSProcedureSay_Process

// @f4 0x1406fea70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureSay_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ParameterArray
{
    ParameterArray() { bPointerMode = false; }

    UnkArray ParametersA;
    bool bPointerMode;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray unk08;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedureSay : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureSay();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureSay_IProcedure_Create()
{
    return new BGSProcedureSay();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureSay_IProcedure_Create
