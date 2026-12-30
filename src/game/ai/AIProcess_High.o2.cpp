// Functions of game/ai/AIProcess_High in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "NiPoint2.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <string.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include "Actor.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <atomic>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <new>
#include "BSTSmallArrayHeapAllocator_16.h"
#include <windows.h>
#include "BSFaceGenAnimationData.h"
#include "NiRefObject.h"
#include "shared/ArrayCount.h"
#include "shared/BGSDefaultObjectManager.h"
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/Collector.h"
#include "shared/Container.h"
#include "shared/CountedList.h"
#include "shared/Cursor.h"
#include "shared/EntryManager.h"
#include "shared/FlagValue.h"
#include "shared/Form.h"
#include "shared/HandleOwner.h"
#include "shared/HashMap.h"
#include "shared/InitializedOwner.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/NodeQueue.h"
#include "shared/OwnedObject.h"
#include "shared/Page.h"
#include "shared/Pointer.h"
#include "shared/PointerList.h"
#include "shared/PointerPair.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/Position.h"
#include "shared/QueueNode.h"
#include "shared/RefObject.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/SortedRange.h"
#include "shared/TableEntry.h"
#include "NiPointer.h"
#include "IKeywordFormBase.h"
#include "NiAVObject.h"
#include "AIProcess.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/HandleManager.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/BSTArrayIterator.h"
#include "BSTArray_inst.h"
#include "shared/SubgraphHandle.h"
#include "types/ActorKnowledge.h"
#include "types/TESObjectCELL.h"
#include "types/MiddleLowProcessData.h"
#include "types/BGSDialogueBranch.h"
#include "types/MiddleHighProcessData.h"
#include "types/TESTopic.h"
#include "types/TESTopicInfo.h"
#include "types/BSShaderProperty.h"
#include "shared/IAIWorldLocation.h"
#include "types/HighProcessData.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/TESAIForm.h"
#include "types/TESFaction.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BGSListForm.h"
#include "types/NiRTTI.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/NiTriStrips.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiStream.h"
#include "types/TBO_InstanceData.h"
#include "types/LipSynchAnim.h"
#include "enums/BSContainer.h"
#include "enums/DIALOGUE_SUBTYPE.h"
#include "enums/DIALOGUE_TYPE.h"
#include "enums/FALLOUT_BEHAVIORS.h"
#include "enums/INTERACTION_EXIT.h"
#include "enums/IO_TASK_PRIORITY.h"
#include "types/BGSHeadPart.h"

// @f4 0x140e5ca00  game/ai/AIProcess_High.cpp:11139
extern "C" void  AIProcess_ProcessGuardStartTravelToLocation(void* self, void* arg2);
extern "C" float fWarningTimer_uValue_str;
extern "C" float real_3dcccccd;

// src: reasoned name
struct Out
{
    uint8_t m_auGap00[0x10];
    union
    {
        uint64_t m_uField10;  // 0x10
        struct
        {
            uint32_t m_uLo;
            float    m_fField14;  // 0x14
        };
    };
};

// src: reasoned name
void AIProcess_ProcessGuardInit(void* self, void* apActor, Out* out)
{
    AIProcess_ProcessGuardStartTravelToLocation(self, apActor);
    struct Zero { uint64_t m_v; };
    Zero zero = Zero();
    out->m_uField10 = zero.m_v;
    out->m_fField14 = fWarningTimer_uValue_str - real_3dcccccd;
}

// @f4 0x140e5d4b0  game/ai/AIProcess_High.cpp:14707
namespace ns_AIProcess_ProcessMountHorse_High {
extern "C" long _InterlockedDecrement(volatile long* addend);

extern unsigned __int64 tes_2;  // src: PDB 1.10.155 -- tes

struct Actor;
class AIProcess;

// TBO_InstanceData  // src: PDB 1.10.155
struct TBO_InstanceData
{
    void** __vftable;
    volatile long refCount;  // BSIntrusiveRefCounted
};

// BSTSmartPointer<TBO_InstanceData>  // src: PDB 1.10.155
struct TBOInstancePtr
{
    TBO_InstanceData* pPtr;
};

// BGSObjectInstanceT<TESObjectARMO>  // src: PDB 1.10.155
struct BGSObjectInstanceT
{
    void* pad0;
    TBOInstancePtr spInstanceData;
};

// The head of the object returned by GetCurrentShield.  // src: PDB 1.10.155
struct ShieldResult
{
    TESForm* pObject;
};

// An entry of the loaded-subgraph array (0x20 bytes each).  // src: PDB 1.10.155
struct SubgraphEntry
{
    unsigned char data[0x20];
};

// MiddleHighProcessData  // src: PDB 1.10.155
struct MiddleHighProcessData
{
    char pad0[0xd0];
    NiPoint3 ActorMountPosition;  // 0xd0
    char pad1[0x2b8 - 0xd0 - sizeof(NiPoint3)];
    SubgraphEntry* SubGraphHandleA_pBuffer;  // 0x2b8
};

// IKeywordFormBase  // src: PDB 1.10.155
struct IKeywordFormBase
{
    void** __vftable;
};

// Weapon state bitfield at offset 0x134.  // src: PDB 1.10.155
struct WeaponStateBits
{
    unsigned int unused0 : 1;
    unsigned int nWeaponState : 3;
    unsigned int unused1 : 28;
};

// Actor  // src: PDB 1.10.155
struct Actor
{
    void** __vftable;  // 0x00
    char pad0[0x1a - 0x08];
    unsigned char cFormType;  // 0x1a
    char pad1[0x50 - 0x1b];
    IKeywordFormBase keywordForm;  // 0x50
    char pad2[0xb8 - 0x58];
    TESObjectCELL* pParentCell;  // 0xb8
    char pad3[0x134 - 0xc0];
    WeaponStateBits weaponBits;  // 0x134
};

// AIProcess  // src: PDB 1.10.155
class AIProcess
{
public:
    MiddleLowProcessData* pMiddleLow;                 // 0x00
    MiddleHighProcessData* pMiddleHigh;  // 0x08

    void ProcessMountHorse_High(Actor* apActor, Actor* apTarget);
};

int TES_GetCellPriority(unsigned __int64 tes, void* cell, void* unused);                       // TES::GetCellPriority  // src: PDB 1.10.155
void* InteractionUtils_GetPassengerMountKeyword();                                                                    // InteractionUtils::GetPassengerMountKeyword  // src: PDB 1.10.155
bool PassengerInteraction_ActorsGettingOnOrOff(Actor* apTarget);                                                      // PassengerInteraction::ActorsGettingOnOrOff  // src: PDB 1.10.155
void Actor_HideShield(Actor* apActor, bool hide);                                            // Actor::HideShield  // src: PDB 1.10.155
void Actor_InitiateMountPackage(Actor* apActor, Actor* apTarget);                                      // Actor::InitiateMountPackage  // src: PDB 1.10.155
ShieldResult* Actor_GetCurrentShield(Actor* apActor, BGSObjectInstanceT* out);                    // Actor::GetCurrentShield  // src: PDB 1.10.155
bool Actor_Mount(Actor* apActor, Actor* apTarget, bool instant);                        // Actor::Mount  // src: PDB 1.10.155
void AIProcess_AddToProcedureIndexRunning(AIProcess* apProc, Actor* apActor, unsigned int auIndex);              // AIProcess::AddToProcedureIndexRunning  // src: PDB 1.10.155
bool BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(Actor* apActor, const void* apSubgraphs, int* apriority);              // BGSAnimationSystemUtils::IsAnimationSubGraphLoaded  // src: PDB 1.10.155

typedef void (__fastcall* DrawWeaponFn)(Actor*, bool);
typedef void (__fastcall* SetPositionFn)(Actor*, NiPoint3*, bool);
typedef bool (__fastcall* HasKeywordFn)(IKeywordFormBase*, const void*, void*);

// AIProcess::ProcessMountHorse_High  // src: PDB 1.10.155
void AIProcess::ProcessMountHorse_High(Actor* apActor, Actor* apTarget)
{
    if (apTarget == nullptr)
        return;
    if (apActor == nullptr)
        return;

    Actor* pHorse = apTarget->cFormType == 65 ? apTarget : nullptr;
    if (pHorse == nullptr)
        return;

    void* parentCell = apActor->pParentCell;
    int epriority = TES_GetCellPriority(tes_2, parentCell, nullptr);

    int weaponState = (int)apActor->weaponBits.nWeaponState;
    if (weaponState >= 3)
    {
        ((DrawWeaponFn)apActor->__vftable[0x648 / 8])(apActor, false);
        return;
    }
    if (weaponState != 0)
        return;

    if (!BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(apActor, (const void*)((char*)this->pMiddleHigh->SubGraphHandleA_pBuffer + 0xc0), &epriority))
        return;

    const void* keyword = InteractionUtils_GetPassengerMountKeyword();
    if (((HasKeywordFn)pHorse->keywordForm.__vftable[1])(&pHorse->keywordForm, keyword, nullptr)
        && PassengerInteraction_ActorsGettingOnOrOff(pHorse))
        return;

    BGSObjectInstanceT shield;
    ShieldResult* shieldData = Actor_GetCurrentShield(apActor, &shield);
    TBO_InstanceData* inst = shield.spInstanceData.pPtr;
    TESForm* shieldObject = shieldData->pObject;
    if (inst != nullptr && _InterlockedDecrement(&inst->refCount) == 0)
        ((void (__fastcall*)(TBO_InstanceData*, int))inst->__vftable[0])(inst, 1);
    if (shieldObject != nullptr)
        Actor_HideShield(apActor, true);

    ((SetPositionFn)apActor->__vftable[0x650 / 8])(apActor, &this->pMiddleHigh->ActorMountPosition, true);

    if (Actor_Mount(apActor, pHorse, false))
        AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
    else
        Actor_InitiateMountPackage(apActor, pHorse);
}
}   // namespace ns_AIProcess_ProcessMountHorse_High

// @f4 0x140e5d640  game/ai/AIProcess_High.cpp:14776
namespace ns_AIProcess_ProcessDismountHorse_High {
struct RefObject
{
    struct Table
    {
        void* slot0;
        void (*DeleteThis)(RefObject* object);
    };
    const Table* vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct Actor
{
    uint8_t unk00[0x20];
    RefObject refBase;
    uint8_t unk30[0x104];
    uint32_t flags;
};

struct Manager;
struct Key;

extern Key* TESObjectREFR_pPlayerRefr;

bool Actor_GetMount(Key* key, Actor** entity);
bool Actor_IsDismountable(Actor* entity);
void Actor_Dismount(Key* key, int32_t flag);
void AIProcess_AddToProcedureIndexRunning(Manager* manager, Key* key, int32_t flag);

struct EntityRef
{
    Actor* entity;

    void Release()
    {
        if (entity)
        {
            RefObject* base = &entity->refBase;
            if ((_InterlockedDecrement(&base->refCount) & 0x3ff) == 0)
            {
                base->vtable->DeleteThis(base);
            }
        }
    }
};

// Detaches the key from the manager unless its entity exists, differs from the default key and is not flagged.
void AIProcess_ProcessDismountHorse_High(Manager* manager, Key* apActor)
{
    EntityRef spmount;
    spmount.entity = 0;
    if (!Actor_GetMount(apActor, &spmount.entity) || apActor == TESObjectREFR_pPlayerRefr || Actor_IsDismountable(spmount.entity))
    {
        Actor_Dismount(apActor, INTERACTION_EXIT_NORMAL);
        AIProcess_AddToProcedureIndexRunning(manager, apActor, 1);
        if (spmount.entity)
        {
            spmount.entity->flags &= ~0x20u;
        }
    }
    spmount.Release();
}
}   // namespace ns_AIProcess_ProcessDismountHorse_High

// @f4 0x140e5e6f0  game/ai/AIProcess_High.cpp:15433
namespace ns_AIProcess_ProcessWarning_High {
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  ~BSFixedString() throw();
};
class TESIdleForm;
class TESObjectREFR;
class AIProcess;
class Actor;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  explicit BSPointerHandle(unsigned v) { this->value = v; }
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
class TESForm {
public:
  virtual ~TESForm();
  char formIdentity[0x12];
  unsigned char formType;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  Handle GetHandle() throw();
};
class ActorState {
public:
  void **vtable;
  unsigned flags;
  unsigned GetSitSleepState() {
    return reinterpret_cast<unsigned (*)(ActorState *)>(vtable[36])(this);
  }
};
class Actor : public TESObjectREFR {
public:
  char referenceData[0x128 - 0x30];
  ActorState state;
  char animationData[0x2d0 - 0x138];
  unsigned boolBits;
  char processState[0x300 - 0x2d4];
  AIProcess *currentProcess;
  char actorData[0x43c - 0x308];
  unsigned moreFlags;
  bool IsTrespassing() const { return (moreFlags >> 12) & 1; }
  bool IsAnimationBlocked() const { return (boolBits >> 31) & 1; }
  void FaceTarget(TESObjectREFR *target) {
    reinterpret_cast<void (*)(Actor *, TESObjectREFR *)>(
        (*reinterpret_cast<void ***>(this))[97])(this, target);
  }
};
class TESBoundObject {
public:
  struct Methods {
    void *formMethods[51];
    TESObjectREFR *(*GetReference)(TESBoundObject *);
  } *methods;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  NiPointer &operator=(const NiPointer &rhs) {
    if (ptr != rhs.ptr) {
      T *old = ptr;
      if (rhs.ptr)
        _InterlockedIncrement(&rhs.ptr->refCount);
      ptr = rhs.ptr;
      if (old)
        old->release();
    }
    return *this;
  }
};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.value = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
class HighProcessData {
public:
  char state[0x3e4];
  float idleTimer;
  char idleSettings[0x410 - 0x3e8];
  TESIdleForm* currentIdle;
  char fileData[8];
  BSFixedString dynamicIdleFilename;
  unsigned idleTarget;
  char idleState[0x571 - 0x42c];
  bool bPlayIdle, bIdleStarted;
};
class AIProcess {
  void ProcessWarning_High(Actor *) throw();

public:
  void *pMiddleLow, *pMiddleHigh;
  HighProcessData *pHigh;
  char packageState[0xa8 - 0x18];
  TESBoundObject *pItemBeingUsed;
  char targetState[0xbc - 0xb0];
  Handle hTarget;
};
class TESPackage {
public:
  char formState[0x24];
  unsigned char type;
};
class TrespassPackage : public TESPackage {
public:
  char warningData[0xc8 - 0x25];
  float warningTimer;
};
struct DialogueState {
  char state[0x40];
  unsigned mode;
};
class BGSSynchronizedAnimationManager {
public:
  bool IsReferenceInSynchronizedScene(Handle) const throw();
};
extern BGSSynchronizedAnimationManager *BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern DialogueState *BSTSingletonSDMBase_pinstanceS_VATS;
extern Actor *pPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull, Main_iSceneIsComplex;
extern float fAIIdleWaitTimeComplexScene_uValue_str, fAIIdleWaitTime_uValue_str, fAITrespassWarningTimer_uValue_str;
extern __declspec(thread) void *Script_pCrimeVictim;
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

extern class TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *self) throw();
extern bool AIProcess_SetTargetForPackage(AIProcess *self, class Actor *apActor) throw();
extern bool Actor_IsKnockedOut(Actor const *self) throw();
extern bool Actor_IsKnockedDown(Actor const *self) throw();
extern class BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();
extern bool BGSAnimationSystemUtils_RunActionOnActorGetFile(class Actor &arActor,
                          class TESActionData &arActionData,
                          class BSFixedString &arDynamicAnimationFilename,
                          bool abAllowActiveButReleasedRoots) throw();
extern bool AIProcess_ProcessGreet_DIALOGUE_TYPE(AIProcess *self, class Actor *apActor, int aeType,
                          int aeSubtype, class TESObjectREFR *apTarget,
                          class BGSDialogueBranch *apBranch, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack) throw();
extern void TrespassPackage_ModWarning(TrespassPackage *self, int ainumb) throw();
extern void AIProcess_AddToProcedureIndexRunning(AIProcess *self, class Actor *apActor,
                          int ainumb) throw();

__forceinline bool CanPlayWarningIdle(AIProcess *process, Actor *actor) {
  if (!process->pHigh || (actor == pPlayer_2 && BSTSingletonSDMBase_pinstanceS_VATS->mode == 1))
    return false;
  BGSSynchronizedAnimationManager *manager = BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
  if (manager->IsReferenceInSynchronizedScene(actor->GetHandle()))
    return false;
  switch (actor->state.GetSitSleepState()) {
  case 0:
  case 3:
  case 7:
    break;
  default:
    return false;
  }
  return (actor->state.flags & 0x1e0000) != 0xc0000 &&
         !actor->IsAnimationBlocked() && !Actor_IsKnockedOut(actor) &&
         !Actor_IsKnockedDown(actor);
}

__forceinline void PlayWarningIdle(AIProcess *process, Actor *actor) {
  const Handle invalid(BSUntypedPointerHandle_21_5_hNull);
  RefPointer idleTarget;
  RefManager::GetSmartPointer(invalid, idleTarget);
  {
    RefPointer packageTarget;
    RefManager::GetSmartPointer(process->hTarget, packageTarget);
    idleTarget = packageTarget;
  }
  TESObjectREFR *target = process->pItemBeingUsed
                              ? process->pItemBeingUsed->methods->GetReference(
                                    process->pItemBeingUsed)
                              : idleTarget.ptr;
  if (process->pHigh->bPlayIdle) {
    BGSDefaultObjectManager &defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    TESActionData action(ActionInput::Normal, actor, defaults.objects[93],
                         target, ActionInput::Data(0));
    if (BGSAnimationSystemUtils_RunActionOnActorGetFile(*actor, action, process->pHigh->dynamicIdleFilename,
                      false) &&
        (action.pSequence || action.pAnimObjIdle)) {
      process->pHigh->bIdleStarted = false;
      process->pHigh->bPlayIdle = false;
      float timer = Main_iSceneIsComplex ? fAIIdleWaitTimeComplexScene_uValue_str : fAIIdleWaitTime_uValue_str;
      if (process->pHigh)
        process->pHigh->idleTimer = timer;
      process->pHigh->currentIdle = 0;
      process->pHigh->idleTarget = BSUntypedPointerHandle_21_5_hNull;
    } else {
      process->pHigh->bPlayIdle = true;
    }
  }
}

// src: PC_PDB_2019 0x140e5e6f0
void AIProcess::ProcessWarning_High(Actor *apActor) throw() {
  TESPackage *package = AIProcess_GetPackageThatIsRunning_2(this);
  RefPointer sptarget;
  RefManager::GetSmartPointer(hTarget, sptarget);
  if (!sptarget.ptr) {
    AIProcess_SetTargetForPackage(this, apActor);
    RefManager::GetSmartPointer(hTarget, sptarget);
    if (!sptarget.ptr)
      return;
  }
  Actor *target =
      sptarget.ptr->formType == 0x41 ? static_cast<Actor *>(sptarget.ptr) : 0;
  if (!target)
    return;
  if (package && package->type == 0x17) {
    TrespassPackage *trespass = static_cast<TrespassPackage *>(package);
    if (target->IsTrespassing()) {
      if (trespass->warningTimer <= 0.0f) {
        Script_pCrimeVictim = 0;
        apActor->FaceTarget(0);
        if (CanPlayWarningIdle(this, apActor))
          PlayWarningIdle(this, apActor);
        AIProcess_ProcessGreet_DIALOGUE_TYPE(this, apActor, DT_COMBAT, DST_COMBAT_GUARD_TRESPASS, pPlayer_2, 0, false, false,
                      false, false);
        trespass->warningTimer += fAITrespassWarningTimer_uValue_str;
        TrespassPackage_ModWarning(trespass, 1);
        AIProcess_AddToProcedureIndexRunning(this, apActor, -1);
      }
      return;
    }
  } else {
    apActor->FaceTarget(0);
    int subtype = 0x31;
    if (package && package->type == 0x22)
      subtype = 0x2e;
    AIProcess_ProcessGreet_DIALOGUE_TYPE(apActor->currentProcess, apActor, 3, subtype, target, 0,
                  false, false, true, false);
  }
  AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
}
}   // namespace ns_AIProcess_ProcessWarning_High

// @f4 0x140e601b0  game/ai/AIProcess_High.cpp:17003
namespace ns_AIProcess_ProcessSleepOneHour_High {
class AIProcess;
extern "C" float real_bf800000;

struct Interface {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual int unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual bool unk250(void* arg, int zero, float value, bool flag);
};

struct Actor {
    uint8_t unk000[0x128];
    Interface target;
};

Interface* AIProcess_GetPackageThatIsRunning_2(void* owner, Actor* context);
void AIProcess_SetProcedureIndexRunning(void* owner, int zero);
void AIProcess_SetCurrentActionComplete(void* owner, bool flag);

bool AIProcess_ProcessSleepOneHour_High(AIProcess* owner, Actor* apActor)
{
    Interface* obj = AIProcess_GetPackageThatIsRunning_2(owner, apActor);
    if (obj == 0)
        return false;
    if (obj->unk250(apActor, 0, real_bf800000, false) || apActor->target.unk120() == 7)
    {
        AIProcess_SetCurrentActionComplete(owner, true);
        return false;
    }
    AIProcess_SetProcedureIndexRunning(owner, 0);
    return false;
}
}   // namespace ns_AIProcess_ProcessSleepOneHour_High

// @f4 0x140e60240  game/ai/AIProcess_High.cpp:16660
namespace ns_AIProcess_ProcessPickPocket_High {
// src: reasoned layout from this function: the second argument (flags at +0x130)
struct Actor {
    uint8_t unk000[0x130];
    uint32_t flags;   // 130
};

bool AIProcess_ProcessActivate_High(void* owner, Actor* subject, void* extra);   // the guarded work

// src: the function's name is not known. Sets flag 0x40000000 around AIProcess_ProcessActivate_High and clears it again when that succeeds.
void AIProcess_ProcessPickPocket_High(AIProcess* owner, Actor* apActor)
{
    apActor->flags |= 0x40000000;
    if (AIProcess_ProcessActivate_High(owner, apActor, 0)) {
        apActor->flags &= ~0x40000000u;
    }
}
}   // namespace ns_AIProcess_ProcessPickPocket_High

// @f4 0x140e60280  game/ai/AIProcess_High.cpp:16669
namespace ns_AIProcess_ProcessKill_High {
// AIProcess::ProcessKill_High  // src: PDB 1.10.155

struct TESObjectREFR;

struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: PDB 1.10.155
    unsigned int m_uiRefCount;  // src: PDB 1.10.155

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR  // src: PDB 1.10.155
{
    bool(__fastcall** vtable)(TESObjectREFR*, bool);
    unsigned char pad0[0x12];
    unsigned char cFormType;  // src: PDB 1.10.155
    unsigned char formTail[5];
    BSHandleRefObject BSHandleRefObject;  // src: PDB 1.10.155

    bool IsDead(bool aCheck)  // src: PDB 1.10.155
    {
        return ((bool(__fastcall*)(TESObjectREFR*, bool))vtable[0x600 / 8])(this, aCheck);
    }
};

struct BSPointerHandleSmartPointer  // src: PDB 1.10.155
{
    TESObjectREFR* m_pObject;
};


extern "C" {
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* apHandle, BSPointerHandleSmartPointer* spOut);  // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
void AIProcess_EnterCombat(AIProcess* apThis, Actor* apActor, Actor* apTarget, void* apUnused);  // AIProcess::EnterCombat  // src: PDB 1.10.155
void AIProcess_ProcessActivate_High(AIProcess* apThis, Actor* apActor, void* apUnused);  // AIProcess::ProcessActivate_High  // src: PDB 1.10.155
}

void AIProcess_ProcessKill_High(AIProcess* this_, Actor* apActor)
{
    BSPointerHandleSmartPointer sptarget;  // src: PDB 1.10.155
    sptarget.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&this_->hTarget, &sptarget);

    TESObjectREFR* m_pObject = sptarget.m_pObject;
    if (m_pObject != nullptr)
    {
        if (m_pObject->IsDead(false))
        {
            AIProcess_ProcessActivate_High(this_, apActor, nullptr);
        }
        else
        {
            Actor* target = m_pObject->cFormType == 0x41 ? reinterpret_cast<Actor*>(m_pObject) : nullptr;
            AIProcess_EnterCombat(this_, apActor, target, nullptr);
        }
        m_pObject->BSHandleRefObject.DecRefHandle();
    }
}
}   // namespace ns_AIProcess_ProcessKill_High

// @f4 0x140e60330  game/ai/AIProcess_High.cpp:16827
namespace ns_AIProcess_ProcessSteal_High {
// src: reasoned layout from this function: the second argument (flags at +0x130)
struct Actor {
    uint8_t unk000[0x130];
    uint32_t flags;   // 130
};

bool AIProcess_ProcessActivate_High(void* owner, Actor* subject, void* extra);   // the guarded work

// src: the function's name is not known. Sets flag 0x40000000 around AIProcess_ProcessActivate_High and clears it again when that succeeds.
void AIProcess_ProcessSteal_High(AIProcess* owner, Actor* apActor)
{
    apActor->flags |= 0x40000000;
    if (AIProcess_ProcessActivate_High(owner, apActor, 0)) {
        apActor->flags &= ~0x40000000u;
    }
}
}   // namespace ns_AIProcess_ProcessSteal_High

// @f4 0x140e610f0  game/ai/AIProcess.h:1380
namespace ns_AIProcess_High_lambda_953a2414_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int AIProcess_High_lambda_953a2414_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_High_lambda_953a2414_operator_call

// @f4 0x140e61120  game/ai/AIProcess.h:1395
namespace ns_AIProcess_High_lambda_a0e9cc4b_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int AIProcess_High_lambda_a0e9cc4b_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_High_lambda_a0e9cc4b_operator_call

// @f4 0x140e61140  game/ai/AIProcess_High.cpp:6827
namespace ns_AIProcessPriv_FindDoorsToSendYellAlarm {
struct TESObjectREFR;
struct TESBoundObject;

struct TESObjectREFR
{
	char pad00[0x10];
	unsigned int iFormFlags;
	char pad14[0xcc];
	TESBoundObject* data_pObjectReference;
};

struct TESBoundObject
{
	char pad00[0x1a];
	unsigned char cFormType;
};

unsigned __int64 TESObjectREFR_GetTeleport(TESObjectREFR*, unsigned __int64, unsigned int);
void BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add(unsigned __int64, void*);

unsigned char AIProcessPriv_FindDoorsToSendYellAlarm(TESObjectREFR* apRef, __int64 aiFilterData)
{
	if (apRef)
	{
	unsigned int u102 = apRef->iFormFlags;
	if (!((unsigned char)(u102 >> 5) & 1))
	{
	if (!((unsigned char)(u102 >> 0xe) & 1))
	{
	if (apRef->data_pObjectReference->cFormType == 0x20)
	{
	unsigned __int64 teleport = TESObjectREFR_GetTeleport(apRef, aiFilterData, u102 >> 0xe);
	if (teleport)
	{
	BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add(aiFilterData, &apRef);
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_AIProcessPriv_FindDoorsToSendYellAlarm

// @f4 0x140e613c0  game/ai/AIProcess_High.cpp:8687
namespace ns_PendingHeadTrackQueue_InitSDM {
extern uint8_t PendingTrackStaticDataA[0x400];   // the cleared buffer
extern uint32_t uiCurrentNumPending;          // its count

// src: the function's name is not known. Clears the 0x400-byte buffer PendingTrackStaticDataA and its count uiCurrentNumPending.
void PendingHeadTrackQueue_InitSDM()
{
    memset(PendingTrackStaticDataA, 0, 0x400);
    uiCurrentNumPending = 0;
}
}   // namespace ns_PendingHeadTrackQueue_InitSDM

// @f4 0x140e613f0  game/ai/AIProcess_High.cpp:8693
namespace ns_PendingHeadTrackQueue_KillSDM {
extern uint8_t PendingTrackStaticDataA[0x400];   // the cleared buffer
extern uint32_t uiCurrentNumPending;          // its count

// src: the function's name is not known. Clears the 0x400-byte buffer PendingTrackStaticDataA and its count uiCurrentNumPending.
void PendingHeadTrackQueue_KillSDM()
{
    memset(PendingTrackStaticDataA, 0, 0x400);
    uiCurrentNumPending = 0;
}
}   // namespace ns_PendingHeadTrackQueue_KillSDM

// @f4 0x140e61420  game/ai/AIProcess_High.cpp:8737
namespace ns_PendingHeadTrackQueue_Update {

struct ActorFlags
{
    unsigned int Flags;
};

struct Actor
{
    char pad00[0x10];
    unsigned int iFormFlags;
    char pad14[0x2bc];
    ActorFlags m_uFlags;
    char pad2d4[0x2c];
    AIProcess* pCurrentProcess;
};

struct PendingTrack
{
    Actor* pActor;
    MiddleHighProcessData* pData;
    NiPoint3 TargetLocation;

    PendingTrack& operator=(const PendingTrack& rhs)
    {
        pActor = rhs.pActor;
        pData = rhs.pData;
        TargetLocation.x = rhs.TargetLocation.x;
        TargetLocation.y = rhs.TargetLocation.y;
        TargetLocation.z = rhs.TargetLocation.z;
        return *this;
    }
};

extern float PendingTimeRemainingA[];
extern unsigned int uiCurrentNumPending;
extern BSSpinLock PendingLock;
extern PendingTrack PendingTrackStaticDataA[];

// src: PC_PDB_2019 0x140e61420
namespace PendingHeadTrackQueue
{
    void Update(float afTime)
    {
        PendingLock.Lock();
        for (unsigned int i = 0; i < uiCurrentNumPending; )
        {
            float remaining = PendingTimeRemainingA[i] - afTime;
            if (!(remaining >= 0.0f))
            {
                MiddleHighProcessData* pData = PendingTrackStaticDataA[i].pData;
                Actor* pActor = PendingTrackStaticDataA[i].pActor;
                if (pData->bLookAt
                    && ((unsigned char)(pActor->m_uFlags.Flags >> 9) & 1) == 0
                    && ((unsigned char)(pActor->iFormFlags >> 21) & 1) == 0
                    && ((unsigned char)(pActor->m_uFlags.Flags >> 1) & 1) != 0
                    && pActor->pCurrentProcess != nullptr)
                {
                    pData->LookAtLocation = PendingTrackStaticDataA[i].TargetLocation;
                }
                if (uiCurrentNumPending > 1)
                {
                    PendingTimeRemainingA[i] = PendingTimeRemainingA[uiCurrentNumPending - 1];
                    PendingTrackStaticDataA[i] = PendingTrackStaticDataA[uiCurrentNumPending - 1];
                }
                --uiCurrentNumPending;
            }
            else
            {
                PendingTimeRemainingA[i] = remaining;
                ++i;
            }
        }
        PendingLock.Unlock();
    }
}
}   // namespace ns_PendingHeadTrackQueue_Update

// @f4 0x140e615a0  game/ai/AIProcess_High.cpp:8698
void PendingHeadTrackQueue_DoLookAt(uint64_t apData, uint64_t apActor, uint64_t arTarget)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(apData + 0x4aa);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(apActor + 0x2d0);
    if ((static_cast<uint8_t>((value2 >> 9)) & 1) != 0) {
        return;
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(apActor + 0x10);
    if ((static_cast<uint8_t>((value3 >> 0x15)) & 1) != 0) {
        return;
    }
    if ((static_cast<uint8_t>((value2 >> 1)) & 1) == 0) {
        return;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(apActor + 0x300);
    if (value4 == 0) {
        return;
    }
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arTarget);
    *reinterpret_cast<uint32_t*>(apData + 0x408) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arTarget + 0x4);
    *reinterpret_cast<uint32_t*>(apData + 0x40c) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arTarget + 0x8);
    *reinterpret_cast<uint32_t*>(apData + 0x410) = value9;
    return;
}

// @f4 0x140e61600  game/ai/AIProcess_High.cpp:8719
namespace ns_PendingHeadTrackQueue_AddPending {

struct PendingTrackStaticData {
	Actor* pActor;
	MiddleHighProcessData* pData;
	NiPoint3 TargetLocation;
};

extern unsigned int uiCurrentNumPending;
extern BSSpinLock PendingLock;
extern float PendingTimeRemainingA[32];
extern PendingTrackStaticData PendingTrackStaticDataA[32];

namespace PendingHeadTrackQueue {
bool CheckPendingAndUpdateTarget(MiddleHighProcessData* apData, const NiPoint3& arTargetLocation);

// src: PC_PDB_2019 0x140e61600
void AddPending(float afTime, Actor* apActor, MiddleHighProcessData* apData, const NiPoint3& arTargetLocation)
{
	PendingLock.Lock();
	if (uiCurrentNumPending == 32) {
		if (apData->bLookAt) {
			unsigned int uiFlags = *(unsigned int*)apActor->m_uFlags;
			if (!(bool)((uiFlags >> 9) & 1) && !(bool)((apActor->iFormFlags >> 21) & 1) && (bool)((uiFlags >> 1) & 1) && apActor->pCurrentProcess)
				apData->LookAtLocation = arTargetLocation;
		}
	} else if (!CheckPendingAndUpdateTarget(apData, arTargetLocation)) {
		PendingTimeRemainingA[uiCurrentNumPending] = afTime;
		PendingTrackStaticDataA[uiCurrentNumPending].pActor = apActor;
		PendingTrackStaticDataA[uiCurrentNumPending].pData = apData;
		PendingTrackStaticDataA[uiCurrentNumPending].TargetLocation = arTargetLocation;
		++uiCurrentNumPending;
	}
	PendingLock.Unlock();
}
}
}   // namespace ns_PendingHeadTrackQueue_AddPending

// @f4 0x140e61740  game/ai/AIProcess_High.cpp:8753
namespace ns_PendingHeadTrackQueue_RemovePending {
// addr: 0x140e61740
// src: PC_PDB_2019 0x140e61740
// src: reasoned from the global count, the entry array and the order array

struct MiddleHighProcessData;

struct HeadTrackPoint {
    float x;
    float y;
    float z;
    HeadTrackPoint& operator=(const HeadTrackPoint& a)
    {
        x = a.x;
        y = a.y;
        z = a.z;
        return *this;
    }
};

struct PendingHeadTrackEntry {
    void* ptr00;
    MiddleHighProcessData* data;
    HeadTrackPoint point;
};

extern uint32_t uiCurrentNumPending;
extern PendingHeadTrackEntry PendingTrackStaticDataA[32];
extern uint32_t PendingTimeRemainingA[32];

void PendingHeadTrackQueue_RemovePending(MiddleHighProcessData* apData)
{
    uint32_t count = uiCurrentNumPending;
    uint32_t i = 0;
    if (count == 0)
        return;
    do {
        if (PendingTrackStaticDataA[i].data == apData) {
            if (count > 1) {
                PendingTimeRemainingA[i] = PendingTimeRemainingA[count - 1];
                PendingHeadTrackEntry& last = PendingTrackStaticDataA[count - 1];
                PendingTrackStaticDataA[i] = last;
            }
            --count;
            i = count;
        }
        ++i;
    } while (i < count);
    uiCurrentNumPending = count;
}
}   // namespace ns_PendingHeadTrackQueue_RemovePending

// @f4 0x140e61800  game/ai/AIProcess_High.cpp:410
namespace ns_SaveGame_AvoidArea {
extern void PathingStreamSaveGame_ctor(void* saveStream, void* stream);
extern void PathingStreamSaveGame_dtor(void* saveStream);
extern void BSPathingAvoidNode_Write(void* source, void* saveStream);
extern void BGSSaveGameBuffer_ExpandBuffer(void* stream, uint32_t newSize);
extern void BGSSaveGameBuffer_SaveFormID_TESForm(void* stream, void* handle, int flags);

// Write stream carrying a byte buffer: data at +8, byte capacity at +0x10,
// current byte count at +0x14.  src: reasoned name.
struct WriteStream
{
    void* vtable;       // +0x00
    char* data;         // +0x08
    uint32_t capacity;  // +0x10
    uint32_t size;      // +0x14
};

// The path object being saved: a float at +0x24 and a trailing handle.
// src: reasoned name.
struct PathSource
{
    char reserved[0x24]; // +0x00
    float value;         // +0x24
    void* handle;        // +0x28
};

// The temporary save-game stream wrapper.  src: reasoned name.
struct SaveStream
{
    void* vtable; // +0x00
    void* stream; // +0x08
};

void SaveGame_AvoidArea(PathSource* arArea, WriteStream* apSaveGameBuffer)
{
    SaveStream writeStream;
    PathingStreamSaveGame_ctor(&writeStream, apSaveGameBuffer);
    BSPathingAvoidNode_Write(arArea, &writeStream);

    uint32_t newSize = apSaveGameBuffer->size + 4;
    float value = arArea->value;
    if (newSize > apSaveGameBuffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);

    *(float*)(apSaveGameBuffer->data + apSaveGameBuffer->size) = value;
    apSaveGameBuffer->size = newSize;

    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, arArea->handle, 0);
    PathingStreamSaveGame_dtor(&writeStream);
}
}   // namespace ns_SaveGame_AvoidArea

// @f4 0x140e61930  game/ai/AIProcess_High.cpp:431
namespace ns_ClearAvoidAreas {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Node {
    uint8_t unk00[0x30];
    Node* next;
};

struct List {
    Node* head;
};

extern "C" void ClearAvoidAreas(List* arpAvoidAreas)
{
    Node* node = arpAvoidAreas->head;
    if (node != nullptr) {
        do {
            Node* cur = node;
            node = node->next;
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, cur, false);
        } while (node != nullptr);
        arpAvoidAreas->head = node;
    } else {
        arpAvoidAreas->head = nullptr;
    }
}
}   // namespace ns_ClearAvoidAreas

// @f4 0x140e61af0  game/ai/AIProcess_High.cpp:456
namespace ns_LoadGame_DetectionEvent {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* src, uint32_t size, uint32_t align);
extern "C" void AITimeStamp_LoadGame(void* dest, void* src);
extern "C" void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void* dest, void* src);

extern "C" void LoadGame_DetectionEvent(void* arEvt, void* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, arEvt, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, reinterpret_cast<uint8_t*>(arEvt) + 4, 12, 4);
    AITimeStamp_LoadGame(reinterpret_cast<uint8_t*>(arEvt) + 0x10, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, reinterpret_cast<uint8_t*>(arEvt) + 0x14);
}
}   // namespace ns_LoadGame_DetectionEvent

// @f4 0x140e62370  game/ai/AIProcess_High.cpp:510
namespace ns_SaveGame_ReanimateData {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    __forceinline void DecRefHandle() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

struct TESObjectREFR {
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[5];
    BSHandleRefObject handleRef;
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t& handle, TESObjectREFR*& out);


__forceinline TESObjectREFR* LookupRef(uint32_t handle) {
    TESObjectREFR* out = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, out);
    return out;
}

struct PackageTarget {
    void BGSSaveGameBuffer_SaveFormID_TESForm(void* object, void* extra);
};

struct TargetPair {
    void SaveGame_ReanimateData(PackageTarget* target);

    uint32_t handle;
    uint32_t unk04;
    void* fallback;
};

// Feeds the referenced object, then the fallback, to the target.
void TargetPair::SaveGame_ReanimateData(PackageTarget* apSaveGameBuffer) {
    TESObjectREFR* ref = LookupRef(handle);
    apSaveGameBuffer->BGSSaveGameBuffer_SaveFormID_TESForm(ref, 0);
    if (ref) {
        ref->handleRef.DecRefHandle();
    }
    apSaveGameBuffer->BGSSaveGameBuffer_SaveFormID_TESForm(fallback, 0);
}
}   // namespace ns_SaveGame_ReanimateData

// @f4 0x140e62400  game/ai/AIProcess_High.cpp:518
namespace ns_LoadGame_ReanimateData {
uint64_t BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(uint64_t, uint64_t);
uint64_t BGSLoadGameBuffer_LoadFormID(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char MagicItem_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

uint64_t LoadGame_ReanimateData(uint64_t arData, uint64_t apLoadGameBuffer)
{
    uint32_t outputValue1;
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, arData);
    outputValue1 = 0;
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value4 = outputValue1;
    const uint64_t callResult3 = TESForm_GetFormByNumericID(value4);
    const uint64_t callResult4 = RTDynamicCast(callResult3, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(MagicItem_RTTI_Type_Descriptor), 0);
    *reinterpret_cast<uint64_t*>(arData + 0x8) = callResult4;
    return callResult4;
}
}   // namespace ns_LoadGame_ReanimateData

// @f4 0x140e62550  game/ai/AIProcess_High.cpp:586
namespace ns_LoadGame_QueuedDialogType {


struct Reader;

void BGSLoadGameBuffer_LoadDataEndian(Reader* reader, void* destination, uint32_t size, uint32_t align);
void BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form ID from the reader and resolves it.
inline TESForm* ReadForm(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

struct TopicLoadData
{
    uint32_t        unk00;
    uint32_t        unk04;
    TESTopic*       topic;
    TESTopicInfo*   info;
    TESObjectREFR*  reference;
};

void LoadGame_QueuedDialogType(TopicLoadData* arData, Reader* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &arData->unk00, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &arData->unk04, 4, 4);

    arData->topic = dynamic_cast<TESTopic*>(ReadForm(apLoadGameBuffer));
    arData->info = dynamic_cast<TESTopicInfo*>(ReadForm(apLoadGameBuffer));
    arData->reference = dynamic_cast<TESObjectREFR*>(ReadForm(apLoadGameBuffer));
}
}   // namespace ns_LoadGame_QueuedDialogType

// @f4 0x140e62660  game/ai/AIProcess_High.cpp:597
namespace ns_SaveGame_QueuedDialogType {
uint64_t BGSSaveGameBuffer_SaveDataEndian(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);
uint64_t BGSSaveGameBuffer_SaveFormID_TESForm(uint64_t, uint64_t, uint32_t);

uint64_t SaveGame_QueuedDialogType(uint64_t arData, uint64_t apSaveGameBuffer)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, arData, 4, 4, 0);
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, arData + 0x4, 4, 4, 0);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arData + 0x8);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, value3, 0);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arData + 0x10);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, value5, 0);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arData + 0x18);
    return BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, value7, 0);
}
}   // namespace ns_SaveGame_QueuedDialogType

// @f4 0x140e627d0  game/ai/AIProcess_High.cpp:1219
namespace ns_FindActorEyeObject {
// Returns the extra-data list at +0xe0.  src: reasoned name
extern "C" void* Actor_GetNPC(void* aSelf);

// Finds the first entry with the given type.  src: reasoned name
extern "C" void* TESNPC_GetHeadPart_2(void* aList, int aType);

// Finds or creates the named child node.  src: reasoned name
extern "C" void* BSUtilities_GetObjectByName(void* aOwner, void* aName, bool aLookup, bool aCreate);

// The engine's global player object.  src: reasoned name
extern "C" void* pPlayer_2;

// The virtual table of a reference-counted object.  src: reasoned name
struct RefObjectVtbl
{
    void* m_pad000;                    // +0x00
    void (*m_pDestroy)(void* aSelf);   // +0x08
};

// A reference-counted object.  src: reasoned name
struct RefObject
{
    RefObjectVtbl* m_pVtbl;  // +0x00
    long m_iRefs;            // +0x08
};

// A smart pointer to a reference-counted object.  src: reasoned name
struct RefPtr
{
    RefObject* m_pObject;  // +0x00
};

// The part of a reference's virtual table this routine reaches.  src: reasoned name
struct SelfVtbl
{
    char pad000[0x460];
    void* (*m_pfn460)(void* aSelf);  // +0x460
};

// The part of the global player's virtual table this routine reaches.  src: reasoned name
struct GlobalVtbl
{
    char pad000[0x590];
    void* (*m_pfn590)(void* aSelf);  // +0x590
};

// The reference object.  src: reasoned name
struct Self
{
    SelfVtbl* m_pVtbl;   // +0x00
    char pad008[0xd8];
    void* m_pFieldE0;    // +0xe0
};

// Resolves the scene-graph node for the reference's extra data.
// src: reasoned name
void FindActorEyeObject(Self* self, RefPtr* arNode)
{
    if (self == NULL)
        return;

    void* list = Actor_GetNPC(self);
    void* found = TESNPC_GetHeadPart_2(list, BGSHeadPart::HeadPartEyes);
    if (found == NULL)
        return;

    void* owner;
    if (self == pPlayer_2)
        owner = ((GlobalVtbl*)((Self*)pPlayer_2)->m_pVtbl)->m_pfn590(pPlayer_2);
    else
        owner = self->m_pVtbl->m_pfn460(self);

    bool flag = true;
    RefObject* result = (RefObject*)BSUtilities_GetObjectByName(owner, (void*)((char*)found + 0x170), flag, flag);

    RefObject* old = arNode->m_pObject;
    if (old != result)
    {
        if (result != NULL)
            _InterlockedIncrement(&result->m_iRefs);
        arNode->m_pObject = result;
        if (old != NULL)
        {
            long refs = _InterlockedDecrement(&old->m_iRefs);
            if (refs == 0)
                old->m_pVtbl->m_pDestroy(old);
        }
    }
}
}   // namespace ns_FindActorEyeObject

// @f4 0x140e62880  game/ai/AIProcess_High.cpp:1229
namespace ns_FindActorEyeGeometry {
struct PlayerCharacter {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual void s145();
    virtual void s146();
    virtual void s147();
    virtual void s148();
    virtual void s149();
    virtual void s150();
    virtual void s151();
    virtual void s152();
    virtual void s153();
    virtual void s154();
    virtual void s155();
    virtual void s156();
    virtual void s157();
    virtual void s158();
    virtual void s159();
    virtual void s160();
    virtual void s161();
    virtual void s162();
    virtual void s163();
    virtual void s164();
    virtual void s165();
    virtual void s166();
    virtual void s167();
    virtual void s168();
    virtual void s169();
    virtual void s170();
    virtual void s171();
    virtual void s172();
    virtual void s173();
    virtual void s174();
    virtual void s175();
    virtual void s176();
    virtual void s177();
    virtual __int64 s178();
};
struct TESObjectREFR {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual __int64 s140();
};
struct NiObject {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual __int64 s8();
};
struct NiRefObject {
    virtual void s0();
    virtual void s1();
};
struct vc4 {
    virtual void s0();
    virtual void s1();
};

extern unsigned char pPlayer_2[];
__int64 TESNPC_GetHeadPart_2(__int64, unsigned int);
__int64 Actor_GetNPC();
__int64 BSUtilities_GetObjectByName(__int64, __int64, bool, bool);

void FindActorEyeGeometry(__int64 apActor, __int64 arGeo)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 nPC;
    __int64 headPart;
    __int64 v1036;
    __int64 v1037;
    __int64 v1043;
    __int64 v1053;
    __int64 objectByName;
    __int64 v1083;
    __int64 v1088;
    __int64 v1097;
    __int64 v1115;
    __int64 t13;
    __int64 t19;
    __int64 t23;
    int t25;
    __int64 t29;
    int t31;
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (__int64)((__int64)(arGeo));
    v1007 = (__int64)((__int64)(apActor));
    if ((__int64)(apActor) != (__int64)0) {
        nPC = (__int64)Actor_GetNPC();
        headPart = (__int64)TESNPC_GetHeadPart_2((__int64)(nPC), (unsigned int)((unsigned int)(v1005) + (unsigned int)2));
        v1036 = (__int64)(headPart);
        if (headPart != (__int64)0) {
            v1037 = (__int64)((__int64)(*(__int64*)pPlayer_2));
            if (v1007 == v1037) {
                (*(__int64*)((char*)(v1037)));
                v1043 = (__int64)((PlayerCharacter*)(v1037))->s178();
            } else {
                (*(__int64*)((char*)(v1007)));
                v1053 = (__int64)(v1007);
                v1043 = (__int64)((TESObjectREFR*)(v1053))->s140();
            }
            objectByName = (__int64)BSUtilities_GetObjectByName((__int64)(v1043), (__int64)(v1036 + (__int64)368), true, true);
            if (objectByName != (__int64)0) {
                t13 = (__int64)((__int64)&*(int*)((char*)(objectByName) + 8));
                _InterlockedIncrement((long*)(t13));
                (*(__int64*)((char*)(objectByName)));
                v1083 = (__int64)(objectByName);
                v1005 = (__int64)(objectByName);
                v1088 = (__int64)((NiObject*)(v1083))->s8();
                goto LocalL;
            }
        }
    }
    v1088 = (__int64)(v1005);
    LocalL:;
    v1097 = (__int64)(*(__int64*)((char*)(v1006)));
    if (v1097 != v1088) {
        if (v1088 != (__int64)0) {
            t19 = (__int64)((__int64)&*(int*)((char*)(v1088) + 8));
            _InterlockedIncrement((long*)(t19));
        }
        *(__int64*)((char*)(v1006)) = (__int64)(v1088);
        if (v1097 != (__int64)0) {
            t23 = (__int64)((__int64)&*(int*)((char*)(v1097) + 8));
            t25 = (int)_InterlockedDecrement((long*)(t23));
            if (t25 == (int)0) {
                (*(__int64*)((char*)(v1097)));
                ((NiRefObject*)(v1097))->s1();
            }
        }
    }
    if (v1005 != (__int64)0) {
        t29 = (__int64)((__int64)&*(int*)((char*)(v1005) + 8));
        t31 = (int)_InterlockedDecrement((long*)(t29));
        if (t31 == (int)0) {
            (*(__int64*)((char*)(v1005)));
            v1115 = (__int64)(v1005);
            ((vc4*)(v1115))->s1();
        }
    }
    return;
}
}   // namespace ns_FindActorEyeGeometry

// @f4 0x140e62960  game/ai/AIProcess_High.cpp:1236
namespace ns_SetupEyeTrackingTarget {
class NiNode;





class NiAVObject : public NiRefObject
{
public:
    virtual void Unused10() throw();   // placeholder: slot not used here
    virtual void Unused18() throw();   // placeholder: slot not used here
    virtual NiNode* IsNode() throw();  // +0x20

    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    NiNode* m_pkParent;     // +0x28
};

class NiNode : public NiAVObject
{
};

class BSGeometry : public NiAVObject
{
public:
    uint64_t uiUnknown30;    // meaning unknown
    uint64_t uiUnknown38;    // meaning unknown
    uint64_t uiUnknown40;    // meaning unknown
    uint64_t uiUnknown48;    // meaning unknown
    uint64_t uiUnknown50;    // meaning unknown
    uint64_t uiUnknown58;    // meaning unknown
    uint64_t uiUnknown60;    // meaning unknown
    uint64_t uiUnknown68;    // meaning unknown
    uint64_t uiUnknown70;    // meaning unknown
    uint64_t uiUnknown78;    // meaning unknown
    uint64_t uiUnknown80;    // meaning unknown
    uint64_t uiUnknown88;    // meaning unknown
    uint64_t uiUnknown90;    // meaning unknown
    uint64_t uiUnknown98;    // meaning unknown
    uint64_t uiUnknownA0;    // meaning unknown
    uint64_t uiUnknownA8;    // meaning unknown
    uint64_t uiUnknownB0;    // meaning unknown
    uint64_t uiUnknownB8;    // meaning unknown
    uint64_t uiUnknownC0;    // meaning unknown
    uint64_t uiUnknownC8;    // meaning unknown
    uint64_t uiUnknownD0;    // meaning unknown
    uint64_t uiUnknownD8;    // meaning unknown
    uint64_t uiUnknownE0;    // meaning unknown
    uint64_t uiUnknownE8;    // meaning unknown
    uint64_t uiUnknownF0;    // meaning unknown
    uint64_t uiUnknownF8;    // meaning unknown
    uint64_t uiUnknown100;    // meaning unknown
    uint64_t uiUnknown108;    // meaning unknown
    uint64_t uiUnknown110;    // meaning unknown
    uint64_t uiUnknown118;    // meaning unknown
    uint64_t uiUnknown120;    // meaning unknown
    uint64_t uiUnknown128;    // meaning unknown
    uint64_t uiUnknown130;    // meaning unknown
    BSShaderProperty* pShaderProperty;   // +0x138 (name guessed)
};

class BSFaceGenAnimationData : public NiRefObject
{
};

class TESShout;
class TESObjectREFR;

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph,
        bool abTestChildren) throw();
};

namespace EyeTrackingService
{
    unsigned int AddEyeTarget(const NiPointer<BSGeometry>& arspGeometry, const NiPointer<NiNode>& arspHead,
        const NiPointer<NiAVObject>& arspTarget, const NiPointer<BSFaceGenAnimationData>& arspFaceGenData) throw();
}

extern unsigned int EyeTrackingService_uiInvalidEyeHandleC;   // invalid eye target handle
extern BSFixedString strLookupHead;  // strLookupHead
extern NiPoint2 PlayerEyeSwapUV;       // PlayerEyeSwapUV
extern NiPoint2 NiPoint2_ZERO;
void FindActorEyeGeometry(const Actor* apActor, NiPointer<BSGeometry>& arspGeometry) throw();   // FindActorEyeGeometry

namespace
{
// src: PC_PDB_2019 0x140e62960
void SetupEyeTrackingTarget(HighProcessData& arData, const Actor* apActor, NiAVObject* apTarget,
    BSFaceGenAnimationData* apFaceAnimData) throw()
{
    if (arData.uiEyeTrackHandle != EyeTrackingService_uiInvalidEyeHandleC)
        return;

    NiPointer<BSGeometry> spgeo;
    FindActorEyeGeometry(apActor, spgeo);
    if (!spgeo)
        return;

    NiAVObject* pRoot = spgeo->m_pkParent->m_pkParent;
    NiAVObject* pHead = BSUtilities::GetObjectByName(pRoot, strLookupHead, true, true);
    if (!pHead)
        return;

    void** vt = *(void***)pHead;
    NiNode* pHeadNode = ((NiNode* (*)(NiAVObject*))vt[4])(pHead);
    if (pHeadNode)
    {
        NiPointer<BSFaceGenAnimationData> spfacegen(apFaceAnimData);
        arData.uiEyeTrackHandle = EyeTrackingService::AddEyeTarget(spgeo, pHeadNode, apTarget, spfacegen);
        if (spgeo->pShaderProperty)
        {
            spgeo->pShaderProperty->SetTexCoordOffset(PlayerEyeSwapUV);
            PlayerEyeSwapUV = NiPoint2_ZERO;
        }
    }
}
}
}   // namespace ns_SetupEyeTrackingTarget

// @f4 0x140e62e30  game/ai/AIProcess_High.cpp:1327
namespace ns_SetHeadTrackTargetUtil {
struct Reference;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* handle, Reference* reference);
void OnNewHeadTrackTarget(void* self, void* a, void* b, void* c);

struct Reference
{
    uint8_t unk00[0x28];
    uint32_t handleBits;
};

struct Object
{
    uint8_t unk00[0x234];
    uint32_t handles[6];
    uint8_t hasRef[6];
};

void SetHeadTrackTargetUtil(Object* arData, void* arMHData, void* apForActor, int index, Reference* apRef, void* apFaceAnimData)
{
    uint32_t handle;
    if (apRef && (apRef->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, apRef);
        handle = resolved;
    }

    arData->handles[index] = handle;
    arData->hasRef[index] = apRef != 0;

    if (apRef)
        OnNewHeadTrackTarget(arData, arMHData, apForActor, apFaceAnimData);
}
}   // namespace ns_SetHeadTrackTargetUtil

// @f4 0x140e62ec0  game/ai/AIProcess_High.cpp:1336
namespace ns_SetHeadTrackTargetActorsOnly {
struct Object;

struct Object
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0xd];
    int m28; // +0x28
};

struct StackObj58
{
    int m0; // +0x0
};

extern int BSUntypedPointerHandle_21_5_hNull;
void* BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void*, void*, void*, int);
void* OnNewHeadTrackTarget(void*, void*, void*, void*);

void SetHeadTrackTargetActorsOnly(void* arData, void* arMHData, void* apForActor, int apArg4, Object* apRef, void* apFaceAnimData)
{
    StackObj58 tmp;
    void* result;
    void* result2;
    unsigned char value;
    if (apRef != 0)
    {
        if ((apRef->m1a == 0x41 ? apRef : 0) == 0)
        {
            goto L_38;
        }
        value = 1;
    }
    else
    {
        L_38: ;
        value = 0;
    }
    ((unsigned char*)arData)[(__int64)apArg4 + 588] = value;
    int value3;
    if (apRef != 0 && (apRef->m28 & 0x3ff) == 0)
    {
        value3 = BSUntypedPointerHandle_21_5_hNull;
    }
    else
    {
        result = BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&tmp, apRef, apForActor, apArg4);
        value3 = tmp.m0;
    }
    ((int*)arData)[(__int64)apArg4 + 141] = value3;
    if (value != 0)
    {
        result2 = OnNewHeadTrackTarget(arData, arMHData, apForActor, apFaceAnimData);
    }
}
}   // namespace ns_SetHeadTrackTargetActorsOnly

// @f4 0x140e62f90  game/ai/AIProcess_High.cpp:1353
namespace ns_ClearHeadTrackTarget_OptionalDefaultHold {
struct Object;
struct Object2;
struct NiRefObject;

struct Object
{
    uint8_t pad0[0x234];
    int m234; // +0x234
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct StackObj50
{
    void* m0; // +0x0
};


extern int BSUntypedPointerHandle_21_5_hNull;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*, void*, int);
void* OnNewHeadTrackTarget(void*, void*, void*, void*);
void* SetHeadTrackTargetUtil(void*, void*, void*, int, void*, void*);

void ClearHeadTrackTarget_OptionalDefaultHold(void* apArg1, void* arMHData, void* apForActor, int aeType, unsigned char abHoldDefault, void* apFaceAnimData)
{
    StackObj50 tmp;
    Object* sub = (Object*)((uint8_t*)apArg1 + (__int64)aeType * 4);
    tmp.m0 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&sub->m234, &tmp, apForActor, aeType);
    sub->m234 = BSUntypedPointerHandle_21_5_hNull;
    ((unsigned char*)apArg1)[(__int64)aeType + 588] = 0;
    Object2* value8;
    if (abHoldDefault != 0 && tmp.m0 != 0)
    {
        void* value3 = tmp.m0;
        SetHeadTrackTargetUtil(apArg1, arMHData, apForActor, AIProcess::HEAD_TRACK_TYPE_DEFAULT, tmp.m0, apFaceAnimData);
        value8 = (Object2*)value3;
    }
    else
    {
        void* value5 = tmp.m0;
        OnNewHeadTrackTarget(apArg1, arMHData, apForActor, apFaceAnimData);
        value8 = (Object2*)value5;
    }
    if (value8 != 0)
    {
        NiRefObject* sub2 = (NiRefObject*)&value8->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub2->m_uiRefCount, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub2->DeleteThis();
        }
    }
}
}   // namespace ns_ClearHeadTrackTarget_OptionalDefaultHold

// @f4 0x140e63150  game/ai/AIProcess_High.cpp:1587
namespace ns_GetLipAnim_Util {
// The flagged object.  src: reasoned name
struct Obj
{
    char pad000[0x0c];
    unsigned int m_u0c;  // 0x0c
    char pad010[0x10];
    void* m_p20;         // 0x20
};

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x4a0];
    volatile Obj* m_p4a0;  // 0x4a0
};

// Returns the object's payload when its state is valid.
// src: reasoned name
void* GetLipAnim_Util(Self* arData)
{
    if (arData->m_p4a0 != NULL)
    {
        unsigned int masked = arData->m_p4a0->m_u0c & 0x70000000;
        if ((masked + 0xD0000000u) & 0xEFFFFFFFu)
            return NULL;
        if (arData->m_p4a0 != NULL)
            return arData->m_p4a0->m_p20;
    }
    return NULL;
}
}   // namespace ns_GetLipAnim_Util

// @f4 0x140e63190  game/ai/AIProcess_High.cpp:1592
bool GetWaitingforLipFile(int64_t arData)
{
  bool result = false;

  if (*(int64_t *)(arData + 0x4a0) != 0) {
    uint32_t flags = *(uint32_t *)(*(int64_t *)(arData + 0x4a0) + 0xc) & 0x70000000;
    result = flags == 0x10000000 || flags == 0x20000000;
  }
  return result;
}

// @f4 0x140e631c0  game/ai/AIProcess_High.cpp:1597
namespace ns_GetNonMorphFaceManagementHandleIfNecessary {
void NonMorphFaceManagement_RequestInstanceHandle(__int64, int, __int64, __int64);

void GetNonMorphFaceManagementHandleIfNecessary(__int64 arData, __int64 arActor)
{
    ;
    __int64 v1002;
    unsigned int v1003;
    unsigned int v1004;
    unsigned int v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned char t3;
    ;
    if ((__int64)*(__int64*)((char*)((__int64)(arData))) == (__int64)0) {
        v1002 = (__int64)(*(__int64*)((char*)((__int64)(arActor)) + 1048));
        v1003 = (unsigned int)(*(int*)((char*)(((__int64)(*(__int64*)((char*)((__int64)(arActor)) + 1048)))) + 1600));
        if (v1003 == (unsigned int)0) {
            v1004 = (unsigned int)(*(int*)((char*)(v1002) + 416));
            v1005 = (unsigned int)(v1004 >> (int)1);
            t3 = (unsigned char)((unsigned char)(v1005) & (unsigned char)1);
            if (t3 != (unsigned char)0) {
                std::atomic_signal_fence(std::memory_order_seq_cst); v1003 = (unsigned int)((int)43);
            }
            std::atomic_signal_fence(std::memory_order_seq_cst); if (v1003 == (unsigned int)0) goto LocalL;
        }
        if ((int)*(int*)((char*)(v1002) + 1600) != (int)0) {
            v1006 = (__int64)(*(__int64*)((char*)(v1002) + 1584));
            v1007 = (__int64)((__int64)72 + (arActor));
            NonMorphFaceManagement_RequestInstanceHandle((__int64)(arData), (int)((int)(v1003)), (__int64)(v1006), (__int64)(v1007));
            return;
        }
    }
    LocalL:;
    return;
}
}   // namespace ns_GetNonMorphFaceManagementHandleIfNecessary

// @f4 0x140e63220  game/ai/AIProcess_High.cpp:1615
namespace ns_PlaySoundFile {
class TESIdleForm;
class DialogueItem {
public:
  char responseState[32];
  TESTopic *pTopic;
};
class DialogueResponse {
public:
  char emotionData[24];
  BSFixedString strVoice;
  TESIdleForm *pSpeakerIdle, *pListenIdle;
  BGSSoundDescriptorForm *pVoiceSound;
  bool bUseEmotion, bSoundLip, bEndonSceneEnd;
};
struct LipEntry {
  unsigned NameID[3];
  volatile unsigned Ctrl;
  void *pStream;
  LipEntry *pNext;
  LipSynchAnim *Data;
};
struct LipQueue {
  LipEntry *queueEntries[3];
};
extern void BSResource_EntryQueue_Push_LipSynchAnim(LipQueue *, LipEntry *);
struct ReleaseQueue {
  LipQueue Buckets[2];
  volatile unsigned uiStep;
  void Push(LipEntry *p, unsigned delay) {
    delay += uiStep;
    delay &= 1;
    BSResource_EntryQueue_Push_LipSynchAnim(&Buckets[delay], p);
  }
};
struct LipDatabase {
  char cache[0x2700];
  ReleaseQueue releaseQueue;
};
extern LipDatabase *BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(LipEntry *);

extern void BSResource_Replicate_LipSynchAnim(LipEntry **, LipEntry *const *);
struct LipHandle {
  LipEntry *entry;
  LipHandle() : entry(0) {}
  bool operator!=(const LipHandle &other) const { return entry != other.entry; }
  LipHandle(const LipHandle &rhs) : entry(0) {
    BSResource_Replicate_LipSynchAnim(&entry, &rhs.entry);
  }
  static void Release(LipEntry *p) {
    if (p) {
      LipDatabase *db = BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(p))
        db->releaseQueue.Push(p, 1);
    }
  }
  ~LipHandle() { Release(entry); }
  bool Pending() const {
    if (!entry)
      return false;
    unsigned state = entry->Ctrl & 0x70000000;
    return state == 0x10000000 || state == 0x20000000;
  }
  bool Loaded() const {
    if (!entry)
      return false;
    unsigned state = entry->Ctrl & 0x70000000;
    return state == 0x30000000 || state == 0x40000000;
  }
};
struct HighProcessData {
  void *NonMorphChannelsInstance;
  char trackingState[0x26c - 8];
  unsigned uiEyeTrackHandle;
  char soundState[0x3cc - 0x270];
  BSSoundHandle SoundHandle[2];
  char dialogueState[0x438 - 0x3dc];
  DialogueItem *pGreetTopic;
  char resources[0x4a0 - 0x440];
  LipHandle hLipSynchAnim;
  char lipState[0x56c - 0x4a8];
  bool bProcessGreetSayTo;
  char greetState[3];
  bool bGreetingFlag;
};
extern LipSynchAnim const *GetLipAnim_Util(HighProcessData &);
extern bool bBackgroundLoadLipFiles_uValue_str;
extern const char *BSFixedString_QString(const BSFixedString *);
extern void Actor_LoadLipFile(Actor *, const char *, bool);
extern void EyeTrackingService_TrackTargetFor(unsigned, float);
extern bool AIProcess_StopCurrentIdle(AIProcess *, Actor &, bool, bool);
class SpeakingActor : public Actor {
public:
  BSSoundHandle Actor_PlayASound(const BGSSoundDescriptorForm &, bool);
};
extern bool Actor_PlayTalkIdle(Actor *, TESIdleForm *, const char *);
extern void BSFaceGenAnimationData_SetLipSynchAnimResource(BSFaceGenAnimationData *, LipHandle &);
extern void GetNonMorphFaceManagementHandleIfNecessary(HighProcessData &, Actor &);
extern void NonMorphFaceManagement_SpeakSound(void **, const LipHandle &, BSSoundHandle);
extern void TESObjectREFR_SetSayToTopic(TESObjectREFR *, TESTopic *);
extern void TESObjectREFR_SetSayToTopicInfo(TESObjectREFR *, DialogueItem *,
                          const class BGSSoundOutput *,
                          const class BGSSoundCategory *);
// src: PC_PDB_2019 0x140e63220
void PlaySoundFile(HighProcessData &arData, DialogueResponse *apResponse,
                   Actor *apActor, BSFaceGenAnimationData *apFaceAnimData) throw() {
  if (!apResponse || !apActor)
    return;
  if (apResponse->bSoundLip && !arData.hLipSynchAnim.Pending() &&
      !GetLipAnim_Util(arData)) {
    bool queue = bBackgroundLoadLipFiles_uValue_str;
    Actor_LoadLipFile(apActor, BSFixedString_QString(&apResponse->strVoice), queue);
    arData.bGreetingFlag = true;
  }
  if (apResponse->bSoundLip &&
      !(arData.hLipSynchAnim.Loaded() && arData.hLipSynchAnim.entry &&
        arData.hLipSynchAnim.entry->Data) &&
      arData.hLipSynchAnim.Pending())
    return;
  *reinterpret_cast<unsigned *>(apActor->m_uFlags) &= ~128u;
  EyeTrackingService_TrackTargetFor(arData.uiEyeTrackHandle, 3.5f);
  AIProcess_StopCurrentIdle(apActor->pCurrentProcess, *apActor, false, true);
  BSSoundHandle hhandle = static_cast<SpeakingActor *>(apActor)->Actor_PlayASound(
      *apResponse->pVoiceSound, true);
  arData.SoundHandle[0] = hhandle;
  Actor_PlayTalkIdle(apActor, apResponse->pSpeakerIdle,
                BSFixedString_QString(&apResponse->strVoice));
  if (arData.hLipSynchAnim != LipHandle()) {
    if (apFaceAnimData) {
      LipHandle hanim(arData.hLipSynchAnim);
      BSFaceGenAnimationData_SetLipSynchAnimResource(apFaceAnimData, hanim);
      apFaceAnimData->hCurrentSound = hhandle;
    } else {
      GetNonMorphFaceManagementHandleIfNecessary(arData, *apActor);
      if (arData.NonMorphChannelsInstance) {
        LipHandle hanim(arData.hLipSynchAnim);
        NonMorphFaceManagement_SpeakSound(&arData.NonMorphChannelsInstance, hanim, hhandle);
      }
    }
  }
  arData.bGreetingFlag = true;
  apActor->cSoundCallBackSet = 3;
  if (arData.bProcessGreetSayTo) {
    TESObjectREFR_SetSayToTopic(apActor, arData.pGreetTopic->pTopic);
    TESObjectREFR_SetSayToTopicInfo(apActor, arData.pGreetTopic, 0, 0);
    arData.bProcessGreetSayTo = false;
  }
}
}   // namespace ns_PlaySoundFile

// @f4 0x140e634a0  game/ai/AIProcess_High.cpp:1733
namespace ns_AIProcessUtils_UpdateCanDoGreetingIdleChatter {
extern long AIProcessUtils_GreetingIdleChatterTicket_NumQueriesAllowed;
extern unsigned char AIProcessUtils_GreetingIdleChatterTicket_bDeniedAnyRequests;
extern unsigned char AIProcessUtils_GreetingIdleChatterTicket_bGrantingTickets;

struct HighProcessData
{
    unsigned char pad00[0x598];
    unsigned char bCanDoGreetingIdleChatter;
};

class AIProcessUtils
{
public:
    static bool UpdateCanDoGreetingIdleChatter(HighProcessData* apHigh);
};

// src: PC_PDB_2019 0x140e634a0
bool AIProcessUtils::UpdateCanDoGreetingIdleChatter(HighProcessData* apHigh)
{
    bool result;

    result = false;
    if (apHigh)
    {
        if (apHigh->bCanDoGreetingIdleChatter)
        {
            if (_InterlockedExchangeAdd(&AIProcessUtils_GreetingIdleChatterTicket_NumQueriesAllowed, 1) + 1 == 1)
            {
                apHigh->bCanDoGreetingIdleChatter = 0;
                result = true;
            }
            else
            {
                AIProcessUtils_GreetingIdleChatterTicket_bDeniedAnyRequests = 1;
                _InterlockedDecrement(&AIProcessUtils_GreetingIdleChatterTicket_NumQueriesAllowed);
            }
        }
        else if (AIProcessUtils_GreetingIdleChatterTicket_bGrantingTickets)
        {
            if (_InterlockedExchangeAdd(&AIProcessUtils_GreetingIdleChatterTicket_NumQueriesAllowed, 1) + 1 == 1)
            {
                apHigh->bCanDoGreetingIdleChatter = 0;
                result = true;
            }
            else
            {
                apHigh->bCanDoGreetingIdleChatter = 1;
                AIProcessUtils_GreetingIdleChatterTicket_bDeniedAnyRequests = 1;
                _InterlockedDecrement(&AIProcessUtils_GreetingIdleChatterTicket_NumQueriesAllowed);
            }
        }
    }
    return result;
}
}   // namespace ns_AIProcessUtils_UpdateCanDoGreetingIdleChatter

// @f4 0x140e63520  game/ai/AIProcess_High.cpp:2966
namespace ns_RequestWeaponSubGraph_BSAnimationGraphManager {

struct ScrapPtrArray : BSScrapArrayAllocator {
    BSTArrayBase entries;
};

struct Owner;

void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void MiddleHighUtil_AddActorWeaponsToTargetKeywords(Owner* self, ScrapPtrArray* found) throw();
bool BGSAnimationSystemUtils_RequestAnimationSubGraph_BSAnimationGraphManager_SubgraphIdentifier(Owner* self, void* a, const uint32_t* mode, ScrapPtrArray* found, void* b, void* c, void* d) throw();

bool RequestWeaponSubGraph_BSAnimationGraphManager(Owner* arActorC, void* arAnimationGraphManagerC, void* arePriorityC, void* arSubGraphHandle, void* arSubGraphID)
{
    ScrapPtrArray keywordBaseA;
    keywordBaseA.heap = 0;
    keywordBaseA.data = 0;
    keywordBaseA.capacity = 0;
    BSTArrayBase_ctor(&keywordBaseA.entries);
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&keywordBaseA);
        BSTArrayBase_InitialReserve(&keywordBaseA.entries, allocate, 2, 8);
    }
    MiddleHighUtil_AddActorWeaponsToTargetKeywords(arActorC, &keywordBaseA);
    uint32_t mode = 1;
    bool result = BGSAnimationSystemUtils_RequestAnimationSubGraph_BSAnimationGraphManager_SubgraphIdentifier(arActorC, arAnimationGraphManagerC, &mode, &keywordBaseA, arePriorityC, arSubGraphHandle, arSubGraphID);
    if (keywordBaseA.data)
    {
        keywordBaseA.Deallocate();
        keywordBaseA.entries.size = 0;
    }
    BSTArrayBase_dtor(&keywordBaseA.entries);
    return result;
}
}   // namespace ns_RequestWeaponSubGraph_BSAnimationGraphManager

// @f4 0x140e63620  game/ai/AIProcess_High.cpp:2981
namespace ns_RequestWeaponSubGraph_AIProcess_High {
struct IO_TASK_PRIORITY;
struct SubGraphHandleArray;
struct SubgraphIdArray;

// src: PDB 1.10.155
struct BSAnimationGraphManager
{
    void* _vftable;          // +0
    volatile long refCount;  // +8
};

// src: PDB 1.10.155
struct AnimGraphManagerPtr
{
    BSAnimationGraphManager* pPtr;  // +0
};

// IAnimationGraphManagerHolder interface subobject.  src: PDB 1.10.155
struct IAnimationGraphManagerHolder
{
    void* _vftable;  // +0
};

// The holder interface subobject sits at offset 0x48.  src: PDB 1.10.155
struct Actor
{
    char pad[0x48];
    IAnimationGraphManagerHolder holder;  // +0x48
};

bool RequestWeaponSubGraph_BSAnimationGraphManager(const Actor* arActorC, const BSAnimationGraphManager* arManagerC,
                   const IO_TASK_PRIORITY* arePriorityC,
                   SubGraphHandleArray* arSubGraphHandle, SubgraphIdArray* arSubGraphID);

// RequestWeaponSubGraph  src: PDB 1.10.155
bool RequestWeaponSubGraph_AIProcess_High(const Actor* arActorC, const IO_TASK_PRIORITY* arePriorityC,
                   SubGraphHandleArray* arSubGraphHandle, SubgraphIdArray* arSubGraphID)
{
    AnimGraphManagerPtr spmanager;
    spmanager.pPtr = nullptr;

    void** table = (void**)arActorC->holder._vftable;
    bool succeeded = ((bool (*)(const IAnimationGraphManagerHolder*, AnimGraphManagerPtr*))table[4])(
                         &arActorC->holder, &spmanager)
                  && RequestWeaponSubGraph_BSAnimationGraphManager(arActorC, spmanager.pPtr, arePriorityC, arSubGraphHandle, arSubGraphID);

    BSAnimationGraphManager* pPtr = spmanager.pPtr;
    if (pPtr != nullptr && _InterlockedDecrement(&pPtr->refCount) == 0)
    {
        void** releaseTable = (void**)pPtr->_vftable;
        ((void (*)(BSAnimationGraphManager*, int))releaseTable[0])(pPtr, 1);
    }
    return succeeded;
}
}   // namespace ns_RequestWeaponSubGraph_AIProcess_High

// @f4 0x140e636c0  game/ai/AIProcess_High.cpp:2993
namespace ns_RequestDefaultSubGraph_BSAnimationGraphManager {
struct QueryContext;
struct QueryKey;
struct QueryFilter;
struct QueryVisitor;
struct QueryOptions;

struct ResultArray
{
    void* allocator;
    void* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    ResultArray();
    void Release();
};

void BSTArrayBase_ctor(uint32_t* count);
void BSTArrayBase_dtor(uint32_t* count);
void BSScrapArrayAllocator_Deallocate(ResultArray* results);
bool BGSAnimationSystemUtils_RequestAnimationSubGraph_BSAnimationGraphManager_SubgraphIdentifier(QueryContext* context, const QueryKey* key,
                   uint32_t* resultCount, ResultArray* results,
                   const QueryFilter* filter, QueryVisitor* visitor,
                   const QueryOptions* options);

inline ResultArray::ResultArray() : allocator(0), entries(0), capacity(0)
{
    BSTArrayBase_ctor(&count);
}

inline void ResultArray::Release()
{
    if (entries)
    {
        BSScrapArrayAllocator_Deallocate(this);
        count = 0;
    }
    BSTArrayBase_dtor(&count);
}

bool RequestDefaultSubGraph_BSAnimationGraphManager(QueryContext* arActorC, const QueryKey* arAnimationGraphManagerC,
                   const QueryFilter* arePriorityC, QueryVisitor* arSubGraphHandle,
                   const QueryOptions* arSubGraphID)
{
    ResultArray keywordBaseA;
    uint32_t resultCount = 0;
    const bool found = BGSAnimationSystemUtils_RequestAnimationSubGraph_BSAnimationGraphManager_SubgraphIdentifier(arActorC, arAnimationGraphManagerC, &resultCount, &keywordBaseA,
                                     arePriorityC, arSubGraphHandle, arSubGraphID);
    keywordBaseA.Release();
    return found;
}
}   // namespace ns_RequestDefaultSubGraph_BSAnimationGraphManager

// @f4 0x140e63780  game/ai/AIProcess_High.cpp:3006
namespace ns_RequestDefaultSubGraph_AIProcess_High {
char RequestDefaultSubGraph_BSAnimationGraphManager(int64_t, uint64_t *, uint64_t, uint64_t, uint64_t);

inline void decref_18(int * v1, uint64_t * home_8)
{
    if (_InterlockedDecrement((long *)&*v1) == 0) {
        (*(void (**)(uint64_t *, uint64_t))*home_8)(home_8,1);
    }
}

bool RequestDefaultSubGraph_AIProcess_High(int64_t arActorC,uint64_t arePriorityC,uint64_t arSubGraphHandle,uint64_t arSubGraphID)
{
    int *v1;
    char v2;
    bool v3;
    uint64_t *spmanager;

    spmanager = (uint64_t *)0x0;
    v2 = (*(char (**)(int64_t, uint64_t * *))(*(int64_t *)(arActorC + 0x48) + 0x20))(arActorC + 0x48,&spmanager);
    if (v2 != '\0') {
        v2 = RequestDefaultSubGraph_BSAnimationGraphManager(arActorC,spmanager,arePriorityC,arSubGraphHandle,arSubGraphID);
        if (v2 != '\0') {
            v3 = 1;
            goto LAB;
        }
    }
    v3 = 0;
LAB:
    if (spmanager != (uint64_t *)0x0) {
        v1 = (int *)(spmanager + 1);
        decref_18(v1, spmanager);
    }
    return v3;
}
}   // namespace ns_RequestDefaultSubGraph_AIProcess_High

// @f4 0x140e63990  game/ai/AIProcess_High.cpp:3186
namespace ns_IsSubgraphFinishedLoading {
struct IsSubgraphFinishedLoading_List {
    uint8_t base[0x18];
    uint32_t count;
};

struct IsSubgraphFinishedLoading_Owner {
    uint8_t base[0xb8];
    void* source;
};

uint32_t TES_GetCellPriority(void* manager, void* source, int flags);
bool BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(IsSubgraphFinishedLoading_Owner* owner, IsSubgraphFinishedLoading_List* list, uint32_t* value);

extern void* tes_2;

// Looks up a value for the owner's source and hands it, with the list, to the next stage; false when the list is empty.
bool IsSubgraphFinishedLoading(IsSubgraphFinishedLoading_Owner* owner, IsSubgraphFinishedLoading_List* arLoadingSubgraphC)
{
    uint32_t value = TES_GetCellPriority(tes_2, owner->source, 0);
    if (arLoadingSubgraphC->count && BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(owner, arLoadingSubgraphC, &value)) {
        return true;
    }
    return false;
}
}   // namespace ns_IsSubgraphFinishedLoading

// @f4 0x140e63a00  game/ai/AIProcess_High.cpp:3242
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
namespace ns_SendAnimObjectEnterEvents {
#define BSSCRAPARRAY_SPECIAL_MEMBERS

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* apAllocator) throw();   // BSScrapArrayAllocator::Deallocate; Q14: nothrow
bool BSTArrayBase_InitialReserve(BSTArrayBase* apThis, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCount, uint32_t auiItemSize) throw();   // BSTArrayBase::InitialReserve; Q14: nothrow
void BSTArrayBase_ctor(BSTArrayBase* apThis) throw();   // BSTArrayBase::BSTArrayBase; Q14: nothrow
void BSTArrayBase_dtor(BSTArrayBase* apThis) throw();   // BSTArrayBase::~BSTArrayBase; Q14: nothrow
void BSFixedString_dtor(BSFixedString* apThis) throw();   // BSFixedString::~BSFixedString; Q14: nothrow

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }
    __forceinline ~BSScrapArray()
    {
        if (data)
        {
            T* p = (T*)data;
            uint32_t uiSize = size;
            for (uint32_t i = 0; i < uiSize; ++i, ++p)
                p->~T();
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void Reserve(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        BSTArrayBase_InitialReserve(this, kFunctor, auiCount, sizeof(T));
    }
    T* begin() const { return size == 0 ? 0 : (T*)data; }
    T* end() const { return size == 0 ? 0 : data + size; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

class ClipGeneratorData;
class BoundAnimationData;


template <class T>
class NiPointer
{
public:
    T* get() const { return pObject; }
    T* pObject;
};

template <class M>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {};

struct EnterEventFunctor
{
    Actor& rActor;
};

void ClipGeneratorData_ForEachEvent_lambda_2b9d4475(ClipGeneratorData* apThis, EnterEventFunctor& arFunctor) throw();    // ClipGeneratorData::ForEachEvent<lambda>; Q14: nothrow
void BoundAnimationData_ForEachEvent_lambda_2b9d4475(BoundAnimationData* apThis, EnterEventFunctor& arFunctor) throw();   // BoundAnimationData::ForEachEvent<lambda>; Q14: nothrow

namespace AnimationSystemUtils {
struct UtilsClipData
{
    ~UtilsClipData() throw();
    ClipGeneratorData* pClipGenerator;    // 00
    BoundAnimationData* pBoundAnimation;  // 08
    uint64_t unk10;
    uint64_t unk18;
};
}

namespace InteractionUtils {
struct InteractionData
{
    ~InteractionData() { BSFixedString_dtor(&kName); }
    BSScrapArray<AnimationSystemUtils::UtilsClipData> kClipsA;   // 00
    uint64_t unk20;
    BSFixedString kName;   // 28
    uint64_t unk30;
};
bool CollectActionIdlesAndInteractionData(const TESObjectREFR& arRef, const TESObjectREFR* apFurniture, uint32_t auiAction, bool abFlag, BSScrapArray<InteractionData>& arDataA) throw();   // Q14: nothrow
}

// src: PC_PDB_2019 0x140e63a00
void SendAnimObjectEnterEvents(Actor& arActor, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& arspFurniture)
{
    BSScrapArray<InteractionUtils::InteractionData> actionIdlesA;
    actionIdlesA.Reserve(9);
    InteractionUtils::CollectActionIdlesAndInteractionData((const TESObjectREFR&)arActor, arspFurniture.get(), 0x8a, false, actionIdlesA);
    if (actionIdlesA.size)
    {
        BSScrapArray<AnimationSystemUtils::UtilsClipData>& kClipsA = actionIdlesA[0].kClipsA;
        AnimationSystemUtils::UtilsClipData* p = kClipsA.begin();
        AnimationSystemUtils::UtilsClipData* pEnd = kClipsA.size == 0 ? 0 : p + kClipsA.size;
        if (p != pEnd)
        {
            EnterEventFunctor kFunctor = { arActor };
            do
            {
                if (p->pClipGenerator)
                    ClipGeneratorData_ForEachEvent_lambda_2b9d4475(p->pClipGenerator, kFunctor);
                if (p->pBoundAnimation)
                    BoundAnimationData_ForEachEvent_lambda_2b9d4475(p->pBoundAnimation, kFunctor);
                ++p;
            } while (p != pEnd);
        }
    }
}
}   // namespace ns_SendAnimObjectEnterEvents
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")

// @f4 0x140e63ba0  game/ai/AIProcess_High.cpp:3251
namespace ns_AIProcess_High_lambda_a10c58fc_operator_call {
extern "C" void ClipGeneratorData_ForEachEvent_lambda_2b9d4475(void* self, void* out);
extern "C" void BoundAnimationData_ForEachEvent_lambda_2b9d4475(void* self, void* out);

struct AIProcess_High_lambda_a10c58fc_operator_call_Struct {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" int AIProcess_High_lambda_a10c58fc_operator_call(AIProcess_High_lambda_a10c58fc_operator_call_Struct* self, AIProcess_High_lambda_a10c58fc_operator_call_Struct* arData)
{
    uint64_t value = self->unk00;
    void* p = reinterpret_cast<void*>(arData->unk00);
    if (p != nullptr) {
        ClipGeneratorData_ForEachEvent_lambda_2b9d4475(p, &value);
    }
    void* q = reinterpret_cast<void*>(arData->unk08);
    if (q != nullptr) {
        BoundAnimationData_ForEachEvent_lambda_2b9d4475(q, &value);
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_High_lambda_a10c58fc_operator_call

// @f4 0x140e63c00  game/ai/AIProcess_High.cpp:3253
namespace ns_AIProcess_High_lambda_2b9d4475_operator_call {
// src: PC_PDB_2019 0x140e63c00
// An animation-event sink: forward "*.something" events to the animation
// system's sinks when the actor's graph manager is available.

extern BSFixedString FixedStrings_strAnimObjLoad;
extern BSFixedString FixedStrings_strAnimObjDraw;

struct BSTSmartPointerIntrusiveRefCount {};

class BSAnimationGraphManager {
public:
    virtual void Release(int) = 0;
    virtual void ProcessEvent() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual bool GetGraphManager(void*& out) = 0;
    long refCount;
};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        BSAnimationGraphManager* p = ptr;
        if (p && _InterlockedDecrement((long*)&p->refCount) == 0)
            p->Release(1);
    }
};

typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> GraphManagerPtr;

struct IAnimationGraphManagerHolder {
    virtual void Reserved0() {}
    virtual void NotifyAnimationGraphImpl() {}
    virtual void EventSuccessfullyProcessed() {}
    virtual void ModifyInitialAnimationStateImpl() {}
    virtual bool GetGraphManager(GraphManagerPtr& out) { return false; }
};

class TESObjectREFR {
public:
    char reserved[0x48];
    IAnimationGraphManagerHolder holder;
};

namespace BGSAnimationSystemUtils {
    bool NotifySinksAnimEvent(const GraphManagerPtr& sp,
                              const char* a, const char* b,
                              const TESObjectREFR* refr);
}

struct AIProcess_High_lambda_2b9d4475_operator_call {
    TESObjectREFR* refr;
    __declspec(nothrow) int operator()(const BSFixedString& arEventName, int formal) const;
};

__declspec(nothrow) int AIProcess_High_lambda_2b9d4475_operator_call::operator()(const BSFixedString& arEventName, int formal) const
{
    const char* dot = strchr(arEventName.QString(), '.');
    if (dot) {
    const char* prefix = FixedStrings_strAnimObjLoad.QString();
    const char* name = arEventName.QString();
    if (!_strnicmp(name, prefix, FixedStrings_strAnimObjLoad.QLength())) {
        GraphManagerPtr spgraphManager;
        if (refr->holder.GetGraphManager(spgraphManager)) {
            BGSAnimationSystemUtils::NotifySinksAnimEvent(spgraphManager,
                FixedStrings_strAnimObjLoad.QString(), dot + 1, refr);
            BGSAnimationSystemUtils::NotifySinksAnimEvent(spgraphManager,
                FixedStrings_strAnimObjDraw.QString(), dot + 1, refr);
        }
    }
    }
    return 1;
}
}   // namespace ns_AIProcess_High_lambda_2b9d4475_operator_call

// @f4 0x140e63d10  game/ai/AIProcess_High.cpp:3356
namespace ns_IsDefaultAnimationChangeNecessary {
// Array stand-ins as in the submitted sibling 0x140e63e80 (IsWeaponAnimationChangeNecessary, same unit) and
// submitted/0x140f91980 (same BGSAnimationSystemUtils family).
struct SubgraphIdentifier {
  unsigned __int64 value;
  bool operator==(const SubgraphIdentifier &rhs) const { return value == rhs.value; }
};
namespace BGSAnimationSubGraphDataSingleton {
enum Role { kRole0, kRole1 };
}

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    char buffer[16];
  };
};

extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore *self) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self) throw();

template <class T> struct BSScrapArray {
  BSScrapArrayAllocator a;
  BSTArrayBase b;
  BSScrapArray() throw() {
    a.heap = 0;
    a.data = 0;
    a.capacity = 0;
    BSTArrayBase_ctor(&b);
  }
  ~BSScrapArray() throw() {
    if (a.data) {
      BSScrapArrayAllocator_Deallocate(&a);
      b.size = 0;
    }
    BSTArrayBase_dtor(&b);
  }
};

template <class T, unsigned N> struct BSTSmallArray {
  BSTSmallArrayHeapAllocatorCore a;
  BSTArrayBase b;
  BSTSmallArray() throw() {
    a.capacity = 0;
    a.local = 1;
    BSTArrayBase_ctor(&b);
  }
  ~BSTSmallArray() throw() {
    if (a.local ? static_cast<void *>(a.buffer) : a.heap) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(&a);
      b.size = 0;
    }
    BSTArrayBase_dtor(&b);
  }
  unsigned int size() const { return b.size; }
  T &operator[](unsigned int aiIndex) {
    return static_cast<T *>(a.local ? static_cast<void *>(a.buffer) : a.heap)[aiIndex];
  }
};

// The element access the listing calls out of line (folded with BSTArray<DEFAULT_OBJECT,
// BSTSmallArrayHeapAllocator<8> >::operator[]); body as proven EQUAL at its own address for submitted/0x140e63e80.
// The game keeps subGraphIDs' size, heap pointer and flags in registers across the calls, which needs its body.
// @f4-second-body 0x140e6aaf0
const SubgraphIdentifier &BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_operator_index(const BSTSmallArray<SubgraphIdentifier, 2> *self, unsigned int aiIndex) {
  return static_cast<const SubgraphIdentifier *>(
      self->a.local ? self->a.buffer : self->a.heap)[aiIndex];
}

extern void BGSAnimationSystemUtils_GatherAnimationSubGraph(const Actor &arActorC, const BGSAnimationSubGraphDataSingleton::Role &areRole,
                          const BSScrapArray<const IKeywordFormBase *> &arTargetA,
                          BSTSmallArray<SubgraphIdentifier, 2> &arSubGraphIDA) throw();

// src: PC_PDB_2019 `anonymous namespace'::IsDefaultAnimationChangeNecessary (AIProcess_High.cpp); named FUN_ because
// an anonymous-namespace definition nothing calls is not emitted
bool IsDefaultAnimationChangeNecessary(const Actor &arActor, const BSTSmallArray<SubgraphIdentifier, 2> &arCompareSubGraphID) {
  BSScrapArray<const IKeywordFormBase *> targetKeywordBaseA;
  BSTSmallArray<SubgraphIdentifier, 2> subGraphIDs;
  BGSAnimationSubGraphDataSingleton::Role role = BGSAnimationSubGraphDataSingleton::kRole0;
  BGSAnimationSystemUtils_GatherAnimationSubGraph(arActor, role, targetKeywordBaseA, subGraphIDs);  // BGSAnimationSystemUtils::GatherAnimationSubGraph
  bool bsame = false;
  if (subGraphIDs.size() == arCompareSubGraphID.size()) {
    bsame = true;
    for (unsigned int i = 0; i < arCompareSubGraphID.size() && bsame; ++i) {
      bsame = false;
      for (unsigned int j = 0; j < subGraphIDs.size() && !bsame; ++j)
        bsame = BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_operator_index(&arCompareSubGraphID, i) == subGraphIDs[j];  // arCompareSubGraphID[i]
    }
  }
  return !bsame;
}
}   // namespace ns_IsDefaultAnimationChangeNecessary

// @f4 0x140e63e80  game/ai/AIProcess_High.cpp:3370
namespace ns_IsWeaponAnimationChangeNecessary {
// Array stand-ins as in the verified sibling submitted/0x140f91980 (same BGSAnimationSystemUtils family).
struct SubgraphIdentifier {
  unsigned __int64 value;
  bool operator==(const SubgraphIdentifier &rhs) const { return value == rhs.value; }
};
namespace BGSAnimationSubGraphDataSingleton {
enum Role { kRole0, kRole1 };
}

extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    char buffer[16];
  };
};

struct ScrapFunctor {
  const void *const *vtable;
  void *allocator;
};

extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, ScrapFunctor &arFunctor, unsigned int auiReserveSize,
                          unsigned int auiElemSize) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore *self) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self) throw();

template <class T> struct BSScrapArray {
  BSScrapArrayAllocator a;
  BSTArrayBase b;
  BSScrapArray(unsigned int auiReserveSize) throw() {
    a.heap = 0;
    a.data = 0;
    a.capacity = 0;
    BSTArrayBase_ctor(&b);
    ScrapFunctor f;
    f.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    f.allocator = &a;
    BSTArrayBase_InitialReserve(&b, f, auiReserveSize, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (a.data) {
      BSScrapArrayAllocator_Deallocate(&a);
      b.size = 0;
    }
    BSTArrayBase_dtor(&b);
  }
};

template <class T, unsigned N> struct BSTSmallArray {
  BSTSmallArrayHeapAllocatorCore a;
  BSTArrayBase b;
  BSTSmallArray() throw() {
    a.capacity = 0;
    a.local = 1;
    BSTArrayBase_ctor(&b);
  }
  ~BSTSmallArray() throw() {
    if (a.local ? static_cast<void *>(a.buffer) : a.heap) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(&a);
      b.size = 0;
    }
    BSTArrayBase_dtor(&b);
  }
  unsigned int size() const { return b.size; }
  T &operator[](unsigned int aiIndex) {
    return static_cast<T *>(a.local ? static_cast<void *>(a.buffer) : a.heap)[aiIndex];
  }
};

// The element access the listing calls out of line (folded with BSTArray<DEFAULT_OBJECT,
// BSTSmallArrayHeapAllocator<8> >::operator[]). Its body is in this unit as in the game's: cl's summary of it (reads
// only) is what lets the game keep subGraphIDs' size, heap pointer and flags in registers across the calls and into
// the destructor; with only a declaration every iteration reloads them.
// @f4-second-body 0x140e6aaf0
const SubgraphIdentifier &BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_operator_index(const BSTSmallArray<SubgraphIdentifier, 2> *self, unsigned int aiIndex) {
  return static_cast<const SubgraphIdentifier *>(
      self->a.local ? self->a.buffer : self->a.heap)[aiIndex];
}

extern void MiddleHighUtil_AddActorWeaponsToTargetKeywords(const Actor &arActor, BSScrapArray<const IKeywordFormBase *> &arKeywordBaseA) throw();
extern void BGSAnimationSystemUtils_GatherAnimationSubGraph(const Actor &arActorC, const BGSAnimationSubGraphDataSingleton::Role &areRole,
                          const BSScrapArray<const IKeywordFormBase *> &arTargetA,
                          BSTSmallArray<SubgraphIdentifier, 2> &arSubGraphIDA) throw();

// src: PC_PDB_2019 `anonymous namespace'::IsWeaponAnimationChangeNecessary (AIProcess_High.cpp); named FUN_ because
// an anonymous-namespace definition nothing calls is not emitted
bool IsWeaponAnimationChangeNecessary(const Actor &arActor, const BSTSmallArray<SubgraphIdentifier, 2> &arCompareSubGraphID) {
  BSScrapArray<const IKeywordFormBase *> targetKeywordBaseA(2);
  MiddleHighUtil_AddActorWeaponsToTargetKeywords(arActor, targetKeywordBaseA);  // MiddleHighUtil::AddActorWeaponsToTargetKeywords
  BSTSmallArray<SubgraphIdentifier, 2> subGraphIDs;
  BGSAnimationSubGraphDataSingleton::Role role = BGSAnimationSubGraphDataSingleton::kRole1;
  BGSAnimationSystemUtils_GatherAnimationSubGraph(arActor, role, targetKeywordBaseA, subGraphIDs);  // BGSAnimationSystemUtils::GatherAnimationSubGraph
  bool bsame = false;
  if (subGraphIDs.size() == arCompareSubGraphID.size()) {
    bsame = true;
    for (unsigned int i = 0; i < arCompareSubGraphID.size() && bsame; ++i) {
      bsame = false;
      for (unsigned int j = 0; j < subGraphIDs.size() && !bsame; ++j)
        bsame = BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_operator_index(&arCompareSubGraphID, i) == subGraphIDs[j];  // arCompareSubGraphID[i]
    }
  }
  return !bsame;
}
}   // namespace ns_IsWeaponAnimationChangeNecessary

// @f4 0x140e64090  game/ai/AIProcess_High.cpp:7820
namespace ns_AIProcess_High_lambda_c5a9f73b_operator_call {
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;
};
class BSAudioManager
{
public:
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afMinTime, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apData) throw();
};

BSAudioManager* BSAudioManager_QInstance() throw();

class TESObjectREFR
{
public:
    virtual void Dummy0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Dummy76();
    virtual void Dummy77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Dummy112();
    virtual void Dummy113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Dummy139();
    virtual NiAVObject* GetNode();      // 0x460
};

struct SoundOwner
{
    char pad00[0x3d4];
    BSSoundHandle handle;               // 0x3d4
};

struct Process
{
    char pad00[0x10];
    SoundOwner* pOwner;       // 0x10
};

struct Item
{
    char pad00[0x20];
    char descriptor[1];                 // 0x20
};

struct EquippedItem
{
    char pad00[0x188];
    Item* pItem;              // 0x188
};

struct Closure
{
    Process* pProcess;        // 0x00
    TESObjectREFR** ppFollow;  // 0x08
    int AIProcess_High_lambda_c5a9f73b_operator_call(EquippedItem* const* arEquippedItem);
};

int Closure::AIProcess_High_lambda_c5a9f73b_operator_call(EquippedItem* const* arEquippedItem)
{
    Item* item = (*arEquippedItem)->pItem;
    int result = 1;
    if (item)
    {
        BSSoundHandle& handle = pProcess->pOwner->handle;
        BSAudioManager_QInstance()->GetSoundHandle(handle, *(const BSISoundDescriptor*)item->descriptor, 0.0f, 0, 0);
        handle.SetObjectToFollow((*ppFollow)->GetNode());
        handle.Play();
        result = 0;
    }
    return result;
}
}   // namespace ns_AIProcess_High_lambda_c5a9f73b_operator_call

// @f4 0x140e641b0  game/ai/AIProcess_High.cpp:8705
namespace ns_PendingHeadTrackQueue_CheckPendingAndUpdateTarget {
struct MiddleHighProcessData;
extern BSSpinLock PendingLock;
extern uint32_t uiCurrentNumPending;

struct Elem {
    uint64_t unk0;
    void* p8;
    uint32_t v[3];
    uint32_t unk1c;
};

extern Elem PendingTrackStaticDataA[];

bool PendingHeadTrackQueue_CheckPendingAndUpdateTarget(MiddleHighProcessData* apData, const uint32_t* arTargetLocation) {
    PendingLock.Lock();
    uint32_t n = uiCurrentNumPending;
    bool found = false;
    for (uint32_t i = 0; i < n; ++i) {
        found = (PendingTrackStaticDataA[i].p8 == apData);
        if (found) {
            PendingTrackStaticDataA[i].v[0] = arTargetLocation[0];
            PendingTrackStaticDataA[i].v[1] = arTargetLocation[1];
            PendingTrackStaticDataA[i].v[2] = arTargetLocation[2];
            i = n;
        }
    }
    PendingLock.Unlock();
    return found;
}
}   // namespace ns_PendingHeadTrackQueue_CheckPendingAndUpdateTarget

// @f4 0x140e64270  game/ai/AIProcess_High.cpp:9192
namespace ns_GetActorKnowledge_Util {
struct Object
{
    uint32_t key;
    uint32_t unk04;
    void* value;
};

struct Container
{
    uint8_t unk00[0x2e8];
    Object* entries;
    uint64_t unk2f0;
    uint32_t count;
    uint32_t unk2fc;
    uint64_t lock;
};

struct Query
{
    uint8_t unk00[0x14];
    uint32_t key;
};

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct Guard
{
    void* lock;
    explicit Guard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~Guard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

void* GetActorKnowledge_Util(Container* arData, Query* apTarget)
{
    Guard guard(&arData->lock);

    uint32_t count = arData->count;
    uint32_t searchKey = apTarget->key;
    int index = -1;
    bool found = false;
    void* result = 0;

    if (count == 0)
        index = 0;
    else
    {
        int high = (int)count - 1;
        int low = 0;
        if (high >= 0)
        {
            while (low <= high && index == -1)
            {
                uint32_t mid = low + ((high - low) >> 1);
                Object* entry = &arData->entries[mid];
                if (searchKey <= entry->key)
                {
                    int cmp = (searchKey < entry->key) ? -1 : 0;
                    if (cmp > 0)
                        low = mid + 1;
                    else if (cmp < 0)
                        high = mid - 1;
                    else
                    {
                        index = mid;
                        found = true;
                    }
                }
                else
                    low = mid + 1;
            }
        }
        if (index == -1)
            index = low;
    }

    uint32_t chosen = found ? (uint32_t)index : 0xffffffffu;
    if (chosen != 0xffffffffu)
        result = arData->entries[chosen].value;
    return result;
}
}   // namespace ns_GetActorKnowledge_Util

// @f4 0x140e64360  game/ai/AIProcess_High.cpp:9203
namespace ns_CheckShouldAggro {
// Global data (from DECLS.txt)
extern "C" float fTeammateAggroOnDistancefromPlayer_uValue_str;           // fTeammateAggroOnDistancefromPlayer.uValue.f
extern "C" unsigned __int64 pPlayer_2;  // pPlayer.m_pObject

// Actor type - fields at offsets used by this function
struct Actor {
    void* vtable;
    char pad8[0x128];
    unsigned int nLifeState;     // offset 0x130
    char pad134[0x19c];
    unsigned int m_uFlags;       // offset 0x2d0
};

extern "C" Actor* TESObjectREFR_pPlayerRefr;          // TESObjectREFR::pPlayerRefr

// Callee declarations
extern "C" char Actor_IsInCombatantFaction(Actor* apActor);  // Actor::IsInCombatantFaction
extern "C" char Actor_AreCombatTargetsInCombatantFaction(Actor* apActor);  // Actor::AreCombatTargetsInCombatantFaction
extern "C" float TESObjectREFR_GetDistanceSqFromReference(Actor* apTarget, unsigned __int64 pObject, int param1, int param2, char param3);  // TESObjectREFR::GetDistanceSqFromReference
extern "C" char Actor_IsInCombatWithActor(Actor* apOwner, Actor* apTarget);  // Actor::IsInCombatWithActor
extern "C" char Actor_GetShouldAttackActor(Actor* apOwner, Actor* apTarget, unsigned char tag);  // Actor::GetShouldAttackActor

bool CheckShouldAggro(Actor* apOwner, Actor* apTarget)  // src: PDB 1.10.155 ('anonymous namespace'::CheckShouldAggro)
{
    unsigned int ownerFlags = apOwner->m_uFlags;

    if (((unsigned char)(ownerFlags >> 0x1a) & 1) == 0 || apTarget == TESObjectREFR_pPlayerRefr)
    {
        if (Actor_IsInCombatantFaction(apOwner)
            || !Actor_IsInCombatantFaction(apTarget)
            || Actor_AreCombatTargetsInCombatantFaction(apTarget) == 0)
        {
            unsigned int targetFlags = apTarget->m_uFlags;
            if (((unsigned char)(targetFlags >> 0x1a) & 1) != 0)
            {
                float f = fTeammateAggroOnDistancefromPlayer_uValue_str;
                float fSquared = f * f;
                float distance = TESObjectREFR_GetDistanceSqFromReference(apTarget, pPlayer_2, 0, 0, 1);
                if (distance >= fSquared)
                {
                    return false;
                }
            }
            if ((char)((char(__fastcall*)(Actor*, int))(*(void***)apTarget)[0x600 / 8])(apTarget, 0))
            {
                return false;
            }
            unsigned int lifeState = apTarget->nLifeState;
            if ((lifeState & 0x1e0000) == 0x60000)
            {
                return false;
            }
            if (Actor_IsInCombatWithActor(apOwner, apTarget))
            {
                return false;
            }
            if (Actor_GetShouldAttackActor(apOwner, apTarget, 255))
            {
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_CheckShouldAggro

// @f4 0x140e64600  game/ai/AIProcess_High.cpp:9234
namespace ns_CheckShouldSpectate {
struct Actor
{
    void** vtable;
    uint8_t unk08[0x2c8];
    uint32_t m_uFlags;
    uint8_t unk2d4[0x168];
    uint32_t uiFlags;
};

extern void* pPlayer_2;

bool Actor_IsInActiveCombat(Actor* entity);
bool Actor_IsInCombatWithActor(Actor* entity, Actor* other);
bool Actor_IsAlarmed(Actor* other);

bool CheckShouldSpectate(Actor* apOwner, Actor* apTarget)
{
    bool result = false;

    if (apTarget != pPlayer_2) {
        if (!((bool (__fastcall *)(Actor*))apOwner->vtable[0x7f0 / 8])(apOwner)) {
            if (Actor_IsInActiveCombat(apTarget)) {
                if (!((uint8_t)(apTarget->m_uFlags >> 14) & 1)) {
                    if (!((bool (__fastcall *)(Actor*, uint32_t))apTarget->vtable[0x600 / 8])(apTarget, 0)) {
                        if (!Actor_IsInCombatWithActor(apTarget, apOwner)) {
                            if (!Actor_IsAlarmed(apOwner)) {
                                if (!((uint8_t)(apOwner->uiFlags >> 3) & 1))
                                    result = true;
                            }
                        }
                    }
                }
            }
        }
    }

    return result;
}
}   // namespace ns_CheckShouldSpectate

// @f4 0x140e64810  game/ai/AIProcess_High.cpp:9272
namespace ns_CheckAggroRadius {
// src: PC_PDB_2019 0x140e64810

class TESPackage;


class TESActorBase
{
public:
    char pad000[0xf8];
    TESAIForm m_aiForm;             // +0x0f8
};

enum ACTOR_AGGRO_RADIUS
{
    AGGRO_RADIUS_NEAR = 2,
    AGGRO_RADIUS_FAR = 3
};

class Actor
{
public:
    void** m_vtbl;                  // +0x000
    char pad008[0x128];
    unsigned int m_stateFlags130;   // +0x130
    char pad134[0x19c];
    unsigned int m_uFlags;          // +0x2d0
    char pad2d4[0x2c];
    AIProcess* pCurrentProcess;     // +0x300
    char pad308[0x134];
    unsigned int uiFlags;           // +0x43c
    char pad440[0x50];

    TESActorBase* GetActorBase() const;
    bool IsKnockedOut() const;
    bool IsInCombatWithActor(Actor* apOther) const;
    bool IsTargetInAggroRadius(Actor* apOther, ACTOR_AGGRO_RADIUS aeRadius);
    bool GetShouldAttackActor(Actor* apOther, char a3);
};

class TESPackage
{
public:
    char pad000[0x24];
    unsigned char m_type24;         // +0x024
};

typedef bool (*VfnTwoArgs)(void*, int);
typedef bool (*VfnOneArg)(void*);

extern Actor* pPlayer_2;

extern "C" TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess* apProcess);

namespace
{
bool CheckAggroRadius(Actor* apOwner, Actor* apTarget)
{
    bool bResult = false;

    if (!apOwner->GetActorBase()->m_aiForm.HasAnAggroRadius())
        goto done;
    if (((VfnTwoArgs*)apTarget->m_vtbl)[0xc0](apTarget, 0))
        goto done;
    if (apTarget->IsKnockedOut())
        goto done;
    {
        unsigned int uHigh = apTarget->m_uFlags >> 31;
        bool bHigh = (uHigh & 1) != 0;
        if (bHigh)
            goto done;
    }
    if ((apTarget->m_stateFlags130 & 0x1e0000) == 0x60000)
        goto done;
    if (apTarget == pPlayer_2)
    {
        unsigned int uHighOwner = apOwner->uiFlags >> 11;
        bool bHighOwner = (uHighOwner & 1) != 0;
        if (bHighOwner)
            goto done;
    }
    bool bFlag = ((VfnOneArg*)apOwner->m_vtbl)[0xfe](apOwner);
    ACTOR_AGGRO_RADIUS eRadius = (ACTOR_AGGRO_RADIUS)(3 + (bFlag ? -1 : 0));
    if (!apOwner->IsTargetInAggroRadius(apTarget, eRadius))
        goto done;
    if (apOwner->IsInCombatWithActor(apTarget))
        goto done;
    if (!apOwner->GetShouldAttackActor(apTarget, 1))
        goto done;
    {
        TESPackage* pPackage = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(apOwner->pCurrentProcess);
        bResult = !(pPackage && pPackage->m_type24 == 0xe);
    }
done:
    return bResult;
}
}
}   // namespace ns_CheckAggroRadius

// @f4 0x140e64940  game/ai/AIProcess_High.cpp:9293
namespace ns_CheckShouldCallTrespassAlarm {
class Actor
{
public:
    virtual void v000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v005();
    virtual void v006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v050();
    virtual void v051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v076();
    virtual void v077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual void v140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void v161();
    virtual void v162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsCommandedActor(bool abFlag) const;

    bool IsProcessingTresPassAlarm();

    char pad8[0x2d0 - 8];
    uint32_t uiBoolBits;
    char pad2d4[0x43c - 0x2d4];
    uint32_t uiBoolFlags;

    bool IsBit26() const { return (uiBoolBits >> 26) & 1; }
    bool IsBit12() const { return (uiBoolFlags >> 12) & 1; }
};

extern Actor* pPlayer_2;

namespace {
bool CheckShouldCallTrespassAlarm(Actor* apOwner, Actor* apTarget)
{
    return !(apTarget == pPlayer_2 && apOwner->IsBit26()) && apTarget->IsBit12()
        && !apTarget->IsCommandedActor(false) && !apOwner->IsProcessingTresPassAlarm();
}
}

bool (*g_keep)(Actor*, Actor*) = CheckShouldCallTrespassAlarm;
}   // namespace ns_CheckShouldCallTrespassAlarm

// @f4 0x140e649b0  game/ai/AIProcess_High.cpp:9301
namespace ns_CheckShouldArrest {
// Bit flags owned by class Owner (src: PC_PDB_2019 type name; the member names are guesses).
template <class T, class Owner>
class NiTFlags {
public:
    bool GetBit(T auiBit) const { return ((m_uFlags >> auiBit) & 1) != 0; }
    void ClearBit(T auiBit) { m_uFlags &= ~(T(1) << auiBit); }

    T m_uFlags;
};


// Only the members this function uses are named. Virtual slots 0x00-0xBF, 0xC1-0xD8, 0xDA-0xFD and 0xFF-0x133 are
// unnamed placeholders: they only put the named virtuals at their real vtable offsets (checked against the
// PlayerCharacter vftable).
class Actor {
public:
    virtual void Unk000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void Unk005(); virtual void Unk006(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void Unk032(); virtual void Unk033();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void Unk04C(); virtual void Unk04D(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void Unk070(); virtual void Unk071(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void Unk08B();
    virtual void Unk08C(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel(); virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin();
    virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation();
    virtual void CollectPickNodes(); virtual void Unk0A1(); virtual void Unk0A2(); virtual void GetCurrentBiped();
    virtual void SetBiped(); virtual void AttachWeapon(); virtual void RemoveWeapon(); virtual void CreateInventoryList();
    virtual void DestroyInventoryList(); virtual void SetRunsInLow(); virtual void SetObjectReference(); virtual void MoveHavok();
    virtual void GetLinearVelocity(); virtual void ApplyMovementDelta(); virtual void SetActionComplete(); virtual void SetMovementComplete();
    virtual void Disable(); virtual void ResetInventory(); virtual void GetCurrent3D(); virtual void Unk0B3();
    virtual void Unk0B4(); virtual void Unk0B5(); virtual void Unk0B6(); virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh(); virtual void TryMoveToMiddleLow(); virtual void TryChangeSkyCellActorsProcessLevel(); virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime(); virtual void SaveGameTest(); virtual void GetSaveParentCell(); virtual void SetParentCell();
    virtual bool IsDead(bool abNotEssential) const;                    // slot 0xC0
    virtual void ProcessInWater(); virtual void ApplyCurrent(); virtual void GetDecalGroup(); virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper(); virtual void PlayPickUpSound(); virtual void GetHeading(); virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands(); virtual void SetPosition(); virtual void KillDying(); virtual void Resurrect();
    virtual void PutActorInChairBedQuick(); virtual void PutActorOnMountQuick(); virtual void Update(); virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState(); virtual void UpdateCharacterControllerSimulationSettings(); virtual void PotentiallyFixRagdollState(); virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow(); virtual void SetCrimeGoldValue(); virtual void ModCrimeGoldValue(); virtual void RemoveCrimeGoldValue();
    virtual uint32_t GetCrimeGoldValue(const TESFaction* apFaction) const;   // slot 0xD9
    virtual void GoToPrison(); virtual void ServePrisonTime(); virtual void PayFine(); virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer(); virtual void GetCannibal(); virtual void SetCannibal(); virtual void GetVampireFeed();
    virtual void SetVampireFeed(); virtual void InitiateVampireFeedPackage(); virtual void InitiateCannibalPackage(); virtual void GetEyeHeading();
    virtual void GetEyeAngles(); virtual void GetEyeVector(); virtual void SetRefraction(); virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag(); virtual void DropObject(); virtual void PickUpObject(); virtual void AttachArrow();
    virtual void DetachArrow(); virtual void ReloadWeapon(); virtual void UseAmmo(); virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup(); virtual void SetCombatGroup(); virtual void CheckValidTarget(); virtual void InitiateDialogue();
    virtual void EndDialogue(); virtual void SetUpTalkingActivatorActor(); virtual void InitiateFlee(); virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage(); virtual void UpdateAlpha(); virtual void SetAlpha(); virtual void GetAlpha();
    virtual bool IsInCombat();   // slot 0xFE, meaning unknown (the player version returns bit 1 of the byte at +0xDFF)
    virtual void UpdateCombat(); virtual void StopCombat(); virtual void GetUsesAttackPercents(); virtual void GetPowerAttackPercent();
    virtual void WeaponSwingCallBack(); virtual void SetActorStartingPosition(); virtual void SetLifeState(); virtual void HasBeenAttacked();
    virtual void SetBeenAttacked(); virtual void UseSkill(); virtual void IsAtPoint(); virtual void IsInFaction();
    virtual void HasPerkEntries(); virtual void ForEachPerkEntry(); virtual void ApplyPerksFromBase(); virtual void StartPowerAttackCoolDown();
    virtual void IsPowerAttackCoolingDown(); virtual void HandleHealthDamage(); virtual void QSpeakingDone(); virtual void SetSpeakingDone();
    virtual void CalculateLOSLocation(); virtual void CreateMovementController(); virtual void ShouldPivotToFaceCamera(); virtual void GetSpeakingAnimArchType();
    virtual void KillImpl(); virtual void DoReparentWeapon(); virtual void DrinkPotion(); virtual void CheckCast();
    virtual void CheckTempModifiers(); virtual void SetLastRiddenMount(); virtual void QLastRiddenMount(); virtual void CalculateCachedOwnerIsUndead();
    virtual void CalculateCachedOwnerIsNPC(); virtual void SetSneaking(); virtual void ResetHavokPhysics(); virtual void ShouldDoCharacterUpdate();
    virtual void GetAnimationCanBeInterpolated(); virtual void GetResponseString(); virtual void ModifyMovementData(); virtual void UpdateCombatControllerSettings();
    virtual void UpdateFadeSettings(); virtual void ComputeMotionFeedbackSpeedAndDirection(); virtual void UpdateFeedbackGraphSpeedAndDirection(); virtual void UpdateActor3DPosition();
    virtual void PrecacheData(); virtual void WornArmorChanged(); virtual void ProcessTracking(); virtual void CreateActorMover();
    virtual void DestroyActorMover(); virtual void ShouldRespondToActorCollision(); virtual void CheckClampDamageModifier(); virtual void ValidateNewPath();
    virtual void InitiateSpectator();
    virtual uint32_t GetViolentCrimeGold(const TESFaction* apFaction) const;      // slot 0x134 (guessed name)
    virtual uint32_t GetNonViolentCrimeGold(const TESFaction* apFaction) const;   // slot 0x135 (guessed name)

    bool IsFightingOrAlarmed() const;
    bool IsPlayerResistingArrest();
    TESFaction* GetCrimeTrackingFaction() const;

    // Unknown members (placeholders).
    uint64_t uiUnknown008, uiUnknown010, uiUnknown018, uiUnknown020, uiUnknown028, uiUnknown030;
    uint64_t uiUnknown038, uiUnknown040, uiUnknown048, uiUnknown050, uiUnknown058, uiUnknown060;
    uint64_t uiUnknown068, uiUnknown070, uiUnknown078, uiUnknown080, uiUnknown088, uiUnknown090;
    uint64_t uiUnknown098, uiUnknown0A0, uiUnknown0A8, uiUnknown0B0, uiUnknown0B8, uiUnknown0C0;
    uint64_t uiUnknown0C8, uiUnknown0D0, uiUnknown0D8, uiUnknown0E0, uiUnknown0E8, uiUnknown0F0;
    uint64_t uiUnknown0F8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120;
    uint64_t uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150;
    uint64_t uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180;
    uint64_t uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0;
    uint64_t uiUnknown1B8, uiUnknown1C0, uiUnknown1C8, uiUnknown1D0, uiUnknown1D8, uiUnknown1E0;
    uint64_t uiUnknown1E8, uiUnknown1F0, uiUnknown1F8, uiUnknown200, uiUnknown208, uiUnknown210;
    uint64_t uiUnknown218, uiUnknown220, uiUnknown228, uiUnknown230, uiUnknown238, uiUnknown240;
    uint64_t uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260, uiUnknown268, uiUnknown270;
    uint64_t uiUnknown278, uiUnknown280, uiUnknown288, uiUnknown290, uiUnknown298, uiUnknown2A0;
    uint64_t uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0, uiUnknown2C8;
    NiTFlags<unsigned int, Actor> m_uFlags;   // +0x2D0
    uint32_t uiUnknown2D4;
};

class PlayerCharacter : public Actor {
public:
    // Unknown members (placeholders).
    uint64_t uiUnknown2D8, uiUnknown2E0, uiUnknown2E8, uiUnknown2F0, uiUnknown2F8, uiUnknown300;
    uint64_t uiUnknown308, uiUnknown310, uiUnknown318, uiUnknown320, uiUnknown328, uiUnknown330;
    uint64_t uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360;
    uint64_t uiUnknown368, uiUnknown370, uiUnknown378, uiUnknown380, uiUnknown388, uiUnknown390;
    uint64_t uiUnknown398, uiUnknown3A0, uiUnknown3A8, uiUnknown3B0, uiUnknown3B8, uiUnknown3C0;
    uint64_t uiUnknown3C8, uiUnknown3D0, uiUnknown3D8, uiUnknown3E0, uiUnknown3E8, uiUnknown3F0;
    uint64_t uiUnknown3F8, uiUnknown400, uiUnknown408, uiUnknown410, uiUnknown418, uiUnknown420;
    uint64_t uiUnknown428, uiUnknown430, uiUnknown438, uiUnknown440, uiUnknown448, uiUnknown450;
    uint64_t uiUnknown458, uiUnknown460, uiUnknown468, uiUnknown470, uiUnknown478, uiUnknown480;
    uint64_t uiUnknown488, uiUnknown490, uiUnknown498, uiUnknown4A0, uiUnknown4A8, uiUnknown4B0;
    uint64_t uiUnknown4B8, uiUnknown4C0, uiUnknown4C8, uiUnknown4D0, uiUnknown4D8, uiUnknown4E0;
    uint64_t uiUnknown4E8, uiUnknown4F0, uiUnknown4F8, uiUnknown500, uiUnknown508, uiUnknown510;
    uint64_t uiUnknown518, uiUnknown520, uiUnknown528, uiUnknown530, uiUnknown538, uiUnknown540;
    uint64_t uiUnknown548, uiUnknown550, uiUnknown558, uiUnknown560, uiUnknown568, uiUnknown570;
    uint64_t uiUnknown578, uiUnknown580, uiUnknown588, uiUnknown590, uiUnknown598, uiUnknown5A0;
    uint64_t uiUnknown5A8, uiUnknown5B0, uiUnknown5B8, uiUnknown5C0, uiUnknown5C8, uiUnknown5D0;
    uint64_t uiUnknown5D8, uiUnknown5E0, uiUnknown5E8, uiUnknown5F0, uiUnknown5F8, uiUnknown600;
    uint64_t uiUnknown608, uiUnknown610, uiUnknown618, uiUnknown620, uiUnknown628, uiUnknown630;
    uint64_t uiUnknown638, uiUnknown640, uiUnknown648, uiUnknown650, uiUnknown658, uiUnknown660;
    uint64_t uiUnknown668, uiUnknown670, uiUnknown678, uiUnknown680, uiUnknown688, uiUnknown690;
    uint64_t uiUnknown698, uiUnknown6A0, uiUnknown6A8, uiUnknown6B0, uiUnknown6B8, uiUnknown6C0;
    uint64_t uiUnknown6C8, uiUnknown6D0, uiUnknown6D8, uiUnknown6E0, uiUnknown6E8, uiUnknown6F0;
    uint64_t uiUnknown6F8, uiUnknown700, uiUnknown708, uiUnknown710, uiUnknown718, uiUnknown720;
    uint64_t uiUnknown728, uiUnknown730, uiUnknown738, uiUnknown740, uiUnknown748, uiUnknown750;
    uint64_t uiUnknown758, uiUnknown760, uiUnknown768, uiUnknown770, uiUnknown778, uiUnknown780;
    uint64_t uiUnknown788, uiUnknown790, uiUnknown798, uiUnknown7A0, uiUnknown7A8, uiUnknown7B0;
    uint64_t uiUnknown7B8, uiUnknown7C0, uiUnknown7C8, uiUnknown7D0, uiUnknown7D8, uiUnknown7E0;
    uint64_t uiUnknown7E8, uiUnknown7F0, uiUnknown7F8, uiUnknown800, uiUnknown808, uiUnknown810;
    uint64_t uiUnknown818, uiUnknown820, uiUnknown828, uiUnknown830, uiUnknown838, uiUnknown840;
    uint64_t uiUnknown848, uiUnknown850, uiUnknown858, uiUnknown860, uiUnknown868, uiUnknown870;
    uint64_t uiUnknown878, uiUnknown880, uiUnknown888, uiUnknown890, uiUnknown898, uiUnknown8A0;
    uint64_t uiUnknown8A8, uiUnknown8B0, uiUnknown8B8, uiUnknown8C0, uiUnknown8C8, uiUnknown8D0;
    uint64_t uiUnknown8D8, uiUnknown8E0, uiUnknown8E8, uiUnknown8F0, uiUnknown8F8, uiUnknown900;
    uint64_t uiUnknown908, uiUnknown910, uiUnknown918, uiUnknown920, uiUnknown928, uiUnknown930;
    uint64_t uiUnknown938, uiUnknown940, uiUnknown948, uiUnknown950, uiUnknown958, uiUnknown960;
    uint64_t uiUnknown968, uiUnknown970, uiUnknown978, uiUnknown980, uiUnknown988, uiUnknown990;
    uint64_t uiUnknown998, uiUnknown9A0, uiUnknown9A8, uiUnknown9B0, uiUnknown9B8, uiUnknown9C0;
    uint64_t uiUnknown9C8, uiUnknown9D0, uiUnknown9D8, uiUnknown9E0, uiUnknown9E8, uiUnknown9F0;
    uint64_t uiUnknown9F8, uiUnknownA00, uiUnknownA08, uiUnknownA10, uiUnknownA18, uiUnknownA20;
    uint64_t uiUnknownA28;
    uint32_t uiUnknownA30;   // +0xA30 meaning unknown
    uint32_t uiUnknownA34;
    uint64_t uiUnknownA38, uiUnknownA40, uiUnknownA48, uiUnknownA50, uiUnknownA58, uiUnknownA60;
    uint64_t uiUnknownA68, uiUnknownA70, uiUnknownA78, uiUnknownA80, uiUnknownA88, uiUnknownA90;
    uint64_t uiUnknownA98, uiUnknownAA0, uiUnknownAA8, uiUnknownAB0, uiUnknownAB8, uiUnknownAC0;
    uint64_t uiUnknownAC8, uiUnknownAD0, uiUnknownAD8, uiUnknownAE0, uiUnknownAE8, uiUnknownAF0;
    uint64_t uiUnknownAF8, uiUnknownB00, uiUnknownB08, uiUnknownB10, uiUnknownB18, uiUnknownB20;
    uint64_t uiUnknownB28, uiUnknownB30, uiUnknownB38, uiUnknownB40, uiUnknownB48, uiUnknownB50;
    uint64_t uiUnknownB58, uiUnknownB60, uiUnknownB68, uiUnknownB70, uiUnknownB78, uiUnknownB80;
    uint64_t uiUnknownB88, uiUnknownB90, uiUnknownB98, uiUnknownBA0, uiUnknownBA8, uiUnknownBB0;
    uint64_t uiUnknownBB8, uiUnknownBC0, uiUnknownBC8, uiUnknownBD0, uiUnknownBD8, uiUnknownBE0;
    uint64_t uiUnknownBE8, uiUnknownBF0, uiUnknownBF8, uiUnknownC00, uiUnknownC08, uiUnknownC10;
    uint64_t uiUnknownC18, uiUnknownC20, uiUnknownC28, uiUnknownC30, uiUnknownC38, uiUnknownC40;
    uint64_t uiUnknownC48, uiUnknownC50, uiUnknownC58, uiUnknownC60, uiUnknownC68, uiUnknownC70;
    uint64_t uiUnknownC78, uiUnknownC80, uiUnknownC88, uiUnknownC90, uiUnknownC98, uiUnknownCA0;
    uint64_t uiUnknownCA8, uiUnknownCB0, uiUnknownCB8, uiUnknownCC0, uiUnknownCC8, uiUnknownCD0;
    uint64_t uiUnknownCD8, uiUnknownCE0, uiUnknownCE8, uiUnknownCF0, uiUnknownCF8, uiUnknownD00;
    uint64_t uiUnknownD08, uiUnknownD10, uiUnknownD18, uiUnknownD20, uiUnknownD28, uiUnknownD30;
    uint64_t uiUnknownD38, uiUnknownD40, uiUnknownD48, uiUnknownD50, uiUnknownD58, uiUnknownD60;
    uint64_t uiUnknownD68, uiUnknownD70, uiUnknownD78, uiUnknownD80, uiUnknownD88, uiUnknownD90;
    uint64_t uiUnknownD98, uiUnknownDA0, uiUnknownDA8, uiUnknownDB0, uiUnknownDB8, uiUnknownDC0;
    uint64_t uiUnknownDC8, uiUnknownDD0, uiUnknownDD8, uiUnknownDE0, uiUnknownDE8, uiUnknownDF0;
    uint8_t ucUnknownDF8, ucUnknownDF9, ucUnknownDFA, ucUnknownDFB, ucUnknownDFC, ucUnknownDFD, ucUnknownDFE;
    uint8_t ucUnknownDFF;
    uint8_t ucUnknownE00;   // +0xE00 meaning unknown
};

extern PlayerCharacter* pPlayer_2;   // the player

extern SettingT<GameSettingCollection> iArrestOnSightNonViolent;
extern SettingT<GameSettingCollection> iArrestOnSightViolent;

namespace {

// src: PC_PDB_2019 0x140e649b0
bool CheckShouldArrest(Actor* apOwner, Actor* apTarget)
{
    bool bResult = false;

    if ((pPlayer_2->ucUnknownE00 & 2) == 0 && apOwner->m_uFlags.GetBit(30) && !apTarget->IsDead(false) &&
        !apOwner->IsFightingOrAlarmed() && !apOwner->IsPlayerResistingArrest() && apTarget == pPlayer_2 &&
        pPlayer_2->uiUnknownA30 <= 0) {
        if (pPlayer_2->IsInCombat() && pPlayer_2->m_uFlags.GetBit(15)) {
            bResult = true;
            pPlayer_2->m_uFlags.ClearBit(15);
        } else {
            TESFaction* pFaction = apOwner->GetCrimeTrackingFaction();
            if (pFaction) {
                if (pFaction->GetPCAnEnemy() && pPlayer_2->GetCrimeGoldValue(pFaction) != 0) {
                    bResult = true;
                } else {
                    uint32_t uiViolentGold = pPlayer_2->GetViolentCrimeGold(pFaction);
                    uint32_t uiNonViolentGold = pPlayer_2->GetNonViolentCrimeGold(pFaction);
                    if (iArrestOnSightNonViolent.uValue.i > 0 &&
                        uiNonViolentGold > (uint32_t)iArrestOnSightNonViolent.uValue.i) {
                        bResult = true;
                    } else if (iArrestOnSightViolent.uValue.i > 0 &&
                               (uint32_t)iArrestOnSightViolent.uValue.i < uiViolentGold) {
                        bResult = true;
                    }
                }
            }
        }
    }

    return bResult;
}

}  // namespace
}   // namespace ns_CheckShouldArrest

// @f4 0x140e64b40  game/ai/AIProcess_High.cpp:9345
namespace ns_CheckShouldReactToDeadBody {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern float fDeadReactionDistance_uValue_str;

uint32_t *Actor_GetCommandingActor(void *owner, uint32_t *outHandle);
bool Actor_IsFightingOrAlarmed(void *owner);
bool TESObjectREFR_GetEditorDead(void *target);
float TESObjectREFR_GetDistanceSqFromReference(void *target, void *owner, int unkArg3, int unkArg4, bool flag);
bool Actor_ShouldSkipFallOutBehavior(void *owner, int state);
uint32_t *Actor_GetActorHandle(void *target, uint32_t *outHandle);
bool AIProcess_GetReactedToDeadBody(void *map, uint32_t *handle);

// The owner of the lookup table this check runs against.
struct LookupOwner {
    uint64_t unk000, unk008, unk010, unk018;
    uint64_t unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098;
    uint64_t unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8;
    uint64_t unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158;
    uint64_t unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198;
    uint64_t unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218;
    uint64_t unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258;
    uint64_t unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8;
    uint64_t unk2e0, unk2e8, unk2f0, unk2f8;
    void *unk300;
};

// The object being checked.
struct LookupTarget {
    void **vtable;
};

typedef bool (__fastcall *TargetCheck)(LookupTarget *, unsigned char);

bool CheckShouldReactToDeadBody(LookupOwner *apOwner, LookupTarget *apTarget)
{
    bool result = false;
    uint32_t handle;

    if (*Actor_GetCommandingActor(apOwner, &handle) == BSUntypedPointerHandle_21_5_hNull &&
        !Actor_IsFightingOrAlarmed(apOwner) &&
        ((TargetCheck)apTarget->vtable[0xc0])(apTarget, 1) &&
        !TESObjectREFR_GetEditorDead(apTarget))
    {
        float limit = fDeadReactionDistance_uValue_str;
        float distance = TESObjectREFR_GetDistanceSqFromReference(apTarget, apOwner, 0, 0, true);
        if (!(distance > limit * limit) && !Actor_ShouldSkipFallOutBehavior(apOwner, FALLOUT_BEHAVIORS_REACT_TO_DEAD_BODY)) {
            void *map = apOwner->unk300;
            uint32_t *found = Actor_GetActorHandle(apTarget, &handle);
            if (!AIProcess_GetReactedToDeadBody(map, found))
                result = true;
        }
    }

    return result;
}
}   // namespace ns_CheckShouldReactToDeadBody

// @f4 0x140e64c50  game/ai/AIProcess_High.cpp:9362
namespace ns_CheckShouldWarnToLeave {
struct Actor;
struct Object2;
struct TESObjectCELL;

struct Actor
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void vf140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void vf161();
    virtual void vf162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual unsigned char IsInCombat();
    uint8_t pad8[0xb0]; // +0x8
    TESObjectCELL* pParentCell; // +0xb8
    uint8_t padc0[0x240]; // +0xc0
    Object2* pCurrentProcess; // +0x300
};

struct Object2
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void vf140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void vf161();
    virtual void vf162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual unsigned char IsDead(int);
    uint8_t pad8[0x128]; // +0x8
    uint32_t m130; // +0x130
    uint8_t pad134[0x19c]; // +0x134
    uint32_t m_uFlags_Flags; // +0x2d0
};

struct TESObjectCELL
{
    uint8_t pad0[0x40]; // +0x0
    volatile uint8_t m40; // +0x40
};

extern "C" void* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(void*);
extern "C" unsigned char TESObjectCELL_GetActorInLockList(TESObjectCELL*, Actor*);
extern "C" unsigned char Actor_IsKnockedOut(Object2*);
extern "C" unsigned char TESObjectCELL_IsActorCellOwner(TESObjectCELL*, Object2*);
extern "C" bool Actor_GetShouldAttackActor(Actor*, Object2*, unsigned char);

bool CheckShouldWarnToLeave(Actor* apOwner, Object2* apTarget)
{
    bool result = false;
    void* cellOwner = apOwner->pCurrentProcess;
    TESObjectCELL* cell = cellOwner != 0 ? (TESObjectCELL*)AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(cellOwner) : 0;
    if (apOwner->IsInCombat() == 0 && cell == 0)
    {
        cell = apOwner->pParentCell;
        unsigned char af1 = (cell != 0) ? (unsigned char)(((uint8_t)cell->m40) & 1) : 0;
        if ((af1) != 0) {
                uint16_t flags16 = *(uint16_t*)&cell->m40;
                if (((uint8_t)(flags16 >> 9) & 1) != 0)
                {
                    if (TESObjectCELL_GetActorInLockList(cell, apOwner) != 0)
                    {
                        if (apTarget->IsDead(0) == 0)
                        {
                            uint32_t state = apTarget->m130;
                            state = state & 0x1e0000;
                            if (state != 0x20000)
                            {
                                if (Actor_IsKnockedOut(apTarget) == 0)
                                {
                                    uint32_t state2 = apTarget->m_uFlags_Flags;
                                    state2 = state2 >> 31;
                                    if (((uint8_t)state2 & 1) == 0)
                                    {
                                        uint32_t state3 = apTarget->m130;
                                        state3 = state3 & 0x1e0000;
                                        if (state3 != 0x60000)
                                        {
                                            if (TESObjectCELL_IsActorCellOwner(cell, apTarget) == 0)
                                            {
                                                result = Actor_GetShouldAttackActor(apOwner, apTarget, 1);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
    }
    return result;
}
}   // namespace ns_CheckShouldWarnToLeave

// @f4 0x140e64d70  game/ai/AIProcess_High.cpp:9394
namespace ns_CheckShouldListen {
struct Actor;

bool CheckShouldSpectate(Actor* apOwner, Actor* apTarget);
bool CheckAggroRadius_Actor(Actor* apOwner, Actor* apTarget);
bool CheckShouldAggro(Actor* apOwner, Actor* apTarget);
bool CheckShouldHelp(Actor* apOwner, Actor* apTarget);
bool CheckShouldAvoid(Actor* apOwner, Actor* apTarget);
bool CheckShouldWarnToLeave(Actor* apOwner, Actor* apTarget);
bool CheckShouldCallTrespassAlarm_Actor(Actor* apOwner, Actor* apTarget);
bool CheckShouldArrest_Actor(Actor* apOwner, Actor* apTarget);
bool CheckShouldReactToDeadBody(Actor* apOwner, Actor* apTarget);

// src: PC_PDB_2019 0x140e64d70
bool CheckShouldListen(Actor* apOwner, Actor* apTarget)
{
    bool result = false;
    if (CheckShouldSpectate(apOwner, apTarget))
        result = true;
    else if (CheckAggroRadius_Actor(apOwner, apTarget))
        result = true;
    else if (CheckShouldAggro(apOwner, apTarget))
        result = true;
    else if (CheckShouldHelp(apOwner, apTarget))
        result = true;
    else if (CheckShouldAvoid(apOwner, apTarget))
        result = true;
    else if (CheckShouldWarnToLeave(apOwner, apTarget))
        result = true;
    else if (CheckShouldCallTrespassAlarm_Actor(apOwner, apTarget))
        result = true;
    else if (CheckShouldArrest_Actor(apOwner, apTarget))
        result = true;
    else if (CheckShouldReactToDeadBody(apOwner, apTarget))
        result = true;
    return result;
}
}   // namespace ns_CheckShouldListen

// @f4 0x140e65060  game/ai/AIProcess_High.cpp:9666
namespace ns_AIProcess_High_lambda_359b4acd_operator_call {
struct ActorKnowledge;

struct HandleEntry
{
    uint32_t uiIndex : 21;
    uint32_t uiAge : 5;
    uint32_t bInUse : 1;
    uint32_t pad04;
    struct HandleObject { uint64_t unk00; uint32_t uiHandleInfo; }* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern float AITimer_fTimer;
extern float fDetectionStateExpireTime_uValue_str;

struct DetectionState
{
    virtual void DeleteThis0();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount() { if (_InterlockedDecrement(&iRefCount) == 0) DeleteThis(); }

    volatile long iRefCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t fDetectionRunTimeStamp;
};

struct ActorHandle
{
    uint32_t uiIndex : 21;
    uint32_t uiAge : 5;
};

struct ActorKnowledge
{
    void ClearDetectionState();

    uint64_t unk00;
    uint64_t unk08;
    uint32_t hOwner_iBits;
    ActorHandle hTarget;
    uint64_t unk18;
    uint64_t unk20;
    DetectionState* pDetection;
};

struct KnowledgePair
{
    uint64_t key;
    ActorKnowledge* pKnowledge;
};

inline bool IsHandleValid(const ActorHandle& arHandle)
{
    uint32_t index = arHandle.uiIndex;
    HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    if (entry.bInUse && entry.uiAge == arHandle.uiAge)
        return (entry.pObject->uiHandleInfo >> 11) == index;
    return false;
}

inline float AsFloat(uint32_t bits)
{
    union { uint32_t u; float f; } value;
    value.u = bits;
    return value.f;
}

enum ForEachResult
{
    kContinue = 1
};

struct KnowledgeUpdater
{
    ForEachResult AIProcess_High_lambda_359b4acd_operator_call(KnowledgePair& arPair, bool& arbRemove) const;
};

// src: PC_PDB_2019 0x140e65060
ForEachResult KnowledgeUpdater::AIProcess_High_lambda_359b4acd_operator_call(KnowledgePair& arKnowledgeData, bool& arbRemove) const
{
    ActorKnowledge* knowledge = arKnowledgeData.pKnowledge;
    if (IsHandleValid(knowledge->hTarget))
    {
        DetectionState* detection = knowledge->pDetection;
        if (detection)
        {
            detection->IncRefCount();
            if (AITimer_fTimer - AsFloat(detection->fDetectionRunTimeStamp) > fDetectionStateExpireTime_uValue_str)
                knowledge->ClearDetectionState();
            detection->DecRefCount();
        }
    }
    else
    {
        arbRemove = true;
    }
    return kContinue;
}
}   // namespace ns_AIProcess_High_lambda_359b4acd_operator_call

// @f4 0x140e65260  game/ai/AIProcess_High.cpp:18355
namespace ns_AIProcess_High_lambda_6073d2ea_operator_call {
extern "C" void Actor_ReparentWeapon(void* a, void* b, uint32_t c, uint32_t d);
extern "C" void EquippedWeaponData_GenerateFireLocationData(void* a, void* b, void* c, uint32_t d);

struct Cls {
    void** unk00;
    uint8_t* unk08;
};

struct Cls_b {
    void* unk00;
    uint8_t unk08[0x10];
    uint32_t unk18;
    uint8_t unk1c[0x4];
    void* unk20;
};

extern "C" int AIProcess_High_lambda_6073d2ea_operator_call(Cls* self, Cls_b* arEquippedWeapon)
{
    uint8_t* p = self->unk08;
    uint32_t r8d = arEquippedWeapon->unk18;
    void* rcx = *self->unk00;
    uint32_t r9d = *p;
    void* rdx = arEquippedWeapon->unk00;
    Actor_ReparentWeapon(rcx, rdx, r8d, r9d);
    void* rdx2 = *self->unk00;
    uint32_t r9d2 = arEquippedWeapon->unk18;
    void* rcx2 = arEquippedWeapon->unk20;
    EquippedWeaponData_GenerateFireLocationData(rcx2, rdx2, arEquippedWeapon, r9d2);
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_High_lambda_6073d2ea_operator_call

// @f4 0x140e65300  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AIProcess_High_lambda_89f621b7_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool AIProcess_High_lambda_89f621b7_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_AIProcess_High_lambda_89f621b7_operator_call

// @f4 0x140e65380  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AIProcess_High_lambda_a4a75e85_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool AIProcess_High_lambda_a4a75e85_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AIProcess_High_lambda_a4a75e85_operator_call

// @f4 0x140e65400  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AIProcess_High_lambda_a6d2d7a4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool AIProcess_High_lambda_a6d2d7a4_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AIProcess_High_lambda_a6d2d7a4_operator_call

// @f4 0x140e654b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AIProcess_High_lambda_50a3e8bb_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool AIProcess_High_lambda_50a3e8bb_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_AIProcess_High_lambda_50a3e8bb_operator_call

// @f4 0x140e65500  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AIProcess_High_lambda_50a3e8bb_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140e65580  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AIProcess_High_lambda_25962b32_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool AIProcess_High_lambda_25962b32_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AIProcess_High_lambda_25962b32_operator_call

// @f4 0x140e655a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AIProcess_High_lambda_25962b32_helper_func_cdecl {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

// BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>::Force  // src: PDB 1.10.155
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(unsigned __int64 entryDb, void* handle);

// <lambda_25962b3284c480669cab280b33c27c06>::<helper_func_cdecl>  // src: PDB 1.10.155
char AIProcess_High_lambda_25962b32_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return 1;
}
}   // namespace ns_AIProcess_High_lambda_25962b32_helper_func_cdecl

// @f4 0x140e655d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AIProcess_High_lambda_c7db568b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AIProcess_High_lambda_c7db568b_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AIProcess_High_lambda_c7db568b_operator_call

// @f4 0x140e65620  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AIProcess_High_lambda_c7db568b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AIProcess_High_lambda_c7db568b_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AIProcess_High_lambda_c7db568b_helper_func_cdecl

// @f4 0x140e656e0  game/ai/AIProcess.h:1441
namespace ns_AIProcess_High_lambda_087eb0f0_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int AIProcess_High_lambda_087eb0f0_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_High_lambda_087eb0f0_operator_call

// @f4 0x140e65720  game/ai/AIProcess.h:1453
namespace ns_AIProcess_High_lambda_60470389_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void *object);

int AIProcess_High_lambda_60470389_operator_call(void *object) {
  void *first = *reinterpret_cast<void **>(object);
  void *second = *reinterpret_cast<void **>(first);
  BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(second);
  return BSContainer::Continue;
}
}   // namespace ns_AIProcess_High_lambda_60470389_operator_call

// @f4 0x140e658b0  game/ai/combat/Projectile.h:361
namespace ns_AIProcess_High_lambda_844387d1_operator_call {
uint8_t Projectile_Manager_IsProjectileCellAttached(char*);
uint32_t AIProcess_High_lambda_53ba5a99_operator_call(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t AIProcess_High_lambda_844387d1_operator_call(char* self, char* aspProjectile)
{
    uint8_t result1 = Projectile_Manager_IsProjectileCellAttached(aspProjectile);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(self);
        return AIProcess_High_lambda_53ba5a99_operator_call(value2, aspProjectile);
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_High_lambda_844387d1_operator_call

// @f4 0x140e65910  game/ai/AIProcess.h:1453
namespace ns_AIProcess_High_lambda_4fd4d345_operator_call {
uint64_t Actor_ReparentWeapon(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t EquippedWeaponData_GenerateFireLocationData(uint64_t, uint64_t, uint64_t, uint32_t);

uint32_t AIProcess_High_lambda_4fd4d345_operator_call(uint64_t self, uint64_t arEquippedItem)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arEquippedItem + 0x18);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arEquippedItem);
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(value3);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value4);
    Actor_ReparentWeapon(value7, value5, value2, static_cast<uint32_t>(value6));
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value1);
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arEquippedItem + 0x18);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value9);
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(arEquippedItem + 0x20);
    EquippedWeaponData_GenerateFireLocationData(value12, value11, arEquippedItem, value10);
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_High_lambda_4fd4d345_operator_call

// @f4 0x140e65990  game/ai/AIProcess.h:1441
namespace ns_AIProcess_High_lambda_0ad48614_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t AIProcess_High_lambda_0ad48614_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_AIProcess_High_lambda_0ad48614_operator_call

// @f4 0x140e65a30  game/ai/AIProcess.h:1441
namespace ns_AIProcess_High_lambda_898fbaca_operator_call {
struct Info {
    char pad[0x1a];
    uint8_t kind;
};

struct Item {
    Info* info;       // 0x00
    char pad08[0x10];
    uint32_t value;             // 0x18
    uint32_t pad1c;
    void* target;               // 0x20
};

struct Ctx {
    void** first;               // 0x00
    uint8_t* flag;              // 0x08
};

void Actor_ReparentWeapon(void* a, Info* info, uint32_t value, uint32_t flag) throw();
void EquippedWeaponData_GenerateFireLocationData(void* target, void* a, Item* item, uint32_t value) throw();

struct Closure {
    uint8_t* kind;              // 0x00
    Ctx** ctx;        // 0x08

    int AIProcess_High_lambda_898fbaca_operator_call(Item* item);
};

int Closure::AIProcess_High_lambda_898fbaca_operator_call(Item* arEquippedItem)
{
    if (arEquippedItem->info->kind == *kind) {
        Ctx* c = *ctx;
        Actor_ReparentWeapon(*c->first, arEquippedItem->info, arEquippedItem->value, *c->flag);
        EquippedWeaponData_GenerateFireLocationData(arEquippedItem->target, *c->first, arEquippedItem, arEquippedItem->value);
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_High_lambda_898fbaca_operator_call

// @f4 0x140e65ae0  bssystem/BSTSmartPointer.h:224
namespace ns_BSTSmartPointer_operator_assign_PathingRequest_PathingRequestFlee {
struct PathingRequest
{
	virtual void* Dtor(unsigned int auiFlags);
	long uiRefCount;
};

PathingRequest** BSTSmartPointer_operator_assign_PathingRequest_PathingRequestFlee(PathingRequest** apThis, PathingRequest* const* aRhs)
{
	PathingRequest* pNew = *aRhs;
	PathingRequest* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->uiRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PathingRequest_PathingRequestFlee

// @f4 0x140e65b20  bscore/BSTArray.inl:238
namespace ns_BSTArray_AppendTo_AnimationStateAdjustment {
// src: PC_PDB_2019 0x140e65b20

extern "C" {
void* BSTObjectArenaScrapAlloc_Allocate(void* arena, unsigned int size);
void BSFixedString_ctor_2(void* dest, const void* src);
}

struct BSFixedString_ {
    void* data;
};

namespace AnimationSpeedInformationTypes {
struct AnimationStateAdjustment_ {
    BSFixedString_ state;
    unsigned int adjustment;
    unsigned char flag0;
    unsigned char flag1;
};
}

struct BSTObjectArenaScrapAlloc_ {
    void* heap;
};

template <class T, class Allocator, int PageSize>
struct BSTObjectArena_ : Allocator {
    struct Page {
        T items[PageSize];
        Page* pNext;
    };
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int Size;
};

template <class T, class Allocator>
struct BSTArray_ : Allocator, BSTArrayBase {
    T const* begin() const {
        if (size == 0) return 0;
        return (T const*)((BSTArrayHeapAllocator*)this)->data;
    }
    T const* end() const {
        if (size == 0) return 0;
        T const* base = (T const*)(this)->data;
        return base + size;
    }
};

typedef AnimationSpeedInformationTypes::AnimationStateAdjustment_ U;
typedef BSTObjectArena_<U, BSTObjectArenaScrapAlloc_, 16> Arena;
typedef BSTArray_<U, BSTArrayHeapAllocator> Self;

struct IterRef { U const* p; unsigned int dummy; };

bool BSTArray_AppendTo_AnimationStateAdjustment(Self const* self, Arena* arDestObjectArena)
{
    IterRef itr = { self->begin(), 0 };
    U const* endPtr = self->end();
    for (; itr.p != endPtr; ++itr.p)
    {
        unsigned char const* f = (unsigned char const*)&itr.p->flag0;
        Arena::Page* page = arDestObjectArena->pCurr;
        if (!page || arDestObjectArena->pCurrAddPos == arDestObjectArena->pCurr->items + 16)
        {
            Arena::Page* np = arDestObjectArena->pAvail;
            if (np) arDestObjectArena->pAvail = np->pNext;
            else np = (Arena::Page*)BSTObjectArenaScrapAlloc_Allocate(arDestObjectArena, sizeof(Arena::Page));
            if (np) { np->pNext = 0; *arDestObjectArena->ppTail = np; arDestObjectArena->ppTail = &np->pNext; }
            else np = 0;
            arDestObjectArena->pCurr = np;
            arDestObjectArena->pCurrAddPos = np->items;
            if (!arDestObjectArena->pCurrHeadPos) arDestObjectArena->pCurrHeadPos = np->items;
        }
        U* slot = arDestObjectArena->pCurrAddPos;
        ++arDestObjectArena->Size;
        arDestObjectArena->pCurrAddPos = slot + 1;
        if (slot)
        {
            BSFixedString_ctor_2(&slot->state, &itr.p->state);
            slot->adjustment = itr.p->adjustment;
            slot->flag0 = f[0];
            slot->flag1 = f[1];
        }
    }
    return true;
}
}   // namespace ns_BSTArray_AppendTo_AnimationStateAdjustment

// @f4 0x140e65d80  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_ActorKnowledge {


template <class K, class V>
struct BSTTuple {
    K first;
    V second;
};

namespace TupleUtils {
    template <class K, class V>
    struct FirstObjectSortingFunctor {
        bool operator()(const BSTTuple<K, V>& value, const BSTTuple<K, V>& pivot) const {
            return value.first > pivot.first;
        }
    };
}

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef BSTTuple<unsigned, NiPointer<ActorKnowledge> > KnowledgeEntry;
typedef TupleUtils::FirstObjectSortingFunctor<unsigned, NiPointer<ActorKnowledge> > KnowledgeOrder;

template <>
// src: PC_PDB_2019 0x140e65d80
unsigned ArrayPartitionRecursive(BSTArray<KnowledgeEntry, BSTArrayHeapAllocator>& arArray,
                                 const KnowledgeOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const KnowledgeEntry& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(KnowledgeEntry)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_ActorKnowledge

// @f4 0x140e65e70  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_ActorKnowledge {
unsigned int ArrayPartitionRecursive_ActorKnowledge(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_ActorKnowledge(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_ActorKnowledge(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_ActorKnowledge(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_ActorKnowledge

// @f4 0x140e65f50  bscore/bstarrayalg.h:137
namespace ns_ClearArray_QueuedDialogueType_BSTArrayHeapAllocator {
// ClearArray_QueuedDialogueType_BSTArrayHeapAllocator: gives every item of an array of heap blocks back to the heap, then empties the array (its buffer goes
// back too when asked). The array uses include/ BSTArray.h (begin and end after CommonLibF4's BSTArray: null for an
// empty array); MemoryManager::Deallocate is bound by name; the owning struct is a private stand-in.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BlockArray
{
    void ClearArray_QueuedDialogueType_BSTArrayHeapAllocator(bool release);

    bool empty() const { return base.size == 0; }
    void** begin() { return empty() ? 0 : static_cast<void**>(allocator.data); }
    void** end() { return empty() ? 0 : static_cast<void**>(allocator.data) + base.size; }

    void clear(bool release)
    {
        if (allocator.data)
        {
            if (release)
                allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BlockArray::ClearArray_QueuedDialogueType_BSTArrayHeapAllocator(bool abFreeMemory)
{
    for (void* block : *this)
        GetMemoryManager().Deallocate(block, false);
    clear(abFreeMemory);
}
}   // namespace ns_ClearArray_QueuedDialogueType_BSTArrayHeapAllocator

// @f4 0x140e66010  game/ai/AIProcess_High.cpp:3446
namespace ns_ClearUnusedSubgraph_bool_cdecl_Actor_BSTSmallArray_SubgraphIdentifier_2 {
struct Object {
    uint32_t flags;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t count;
    uint32_t unk1c;
};

void BGSAnimationSystemUtils_SwapSubGraphContainers(void* a, void* b);
void BSTArray_CopyTo_SubgraphIdentifier(Object* buffer, void* arg);
void BGSAnimationSystemUtils_ReleaseSubGraph(void* a, void* b, uint8_t c);
void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* buffer);

typedef bool (*Callback)(void* context, Object* buffer);

void ClearUnusedSubgraph_bool_cdecl_Actor_BSTSmallArray_SubgraphIdentifier_2(void* arActor, Callback arNeedChangeFunctor, void* arCurrentSubGraphID, void* arCurrentSubGraphHandle, Object* arLoadingSubGraphID, void* arLoadingSubGraphHandle)
{
    if (arLoadingSubGraphID->count != 0)
    {
        if (!arNeedChangeFunctor(arActor, arLoadingSubGraphID))
        {
            BGSAnimationSystemUtils_SwapSubGraphContainers(arLoadingSubGraphHandle, arCurrentSubGraphHandle);
            BSTArray_CopyTo_SubgraphIdentifier(arLoadingSubGraphID, arCurrentSubGraphID);
        }

        BGSAnimationSystemUtils_ReleaseSubGraph(arActor, arLoadingSubGraphHandle, 1);

        void* data;
        if (arLoadingSubGraphID->flags & 0x80000000)
            data = (uint8_t*)arLoadingSubGraphID + 8;
        else
            data = *(void**)((uint8_t*)arLoadingSubGraphID + 8);

        if (data != 0)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(arLoadingSubGraphID);
            arLoadingSubGraphID->count = 0;
        }
    }
}
}   // namespace ns_ClearUnusedSubgraph_bool_cdecl_Actor_BSTSmallArray_SubgraphIdentifier_2

// @f4 0x140e660b0  bscore/bstarrayalg.inl:522
namespace ns_CompareArraysIgnoreOrder_SubgraphIdentifier {
struct SubgraphIdentifier {
    void* ptr;
};

struct BSTArray {
    uint32_t flags;
    uint32_t pad0;
    SubgraphIdentifier* data;
    uint64_t pad1;
    uint32_t size;
};

void* BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_operator_index(void* arArray, uint32_t index);

bool CompareArraysIgnoreOrder_SubgraphIdentifier(BSTArray* arArray, BSTArray* arOtherArray, void* arFunctor)
{
    uint32_t otherSize = arOtherArray->size;
    uint32_t size = arArray->size;
    bool bResult;
    if (otherSize == size)
    {
        bResult = true;
        for (uint32_t i = 0; i < size; i++)
        {
            if (!bResult)
                break;
            bResult = false;
            for (uint32_t j = 0; j < otherSize; j++)
            {
                if (bResult)
                    break;
                SubgraphIdentifier* data;
                if (arOtherArray->flags & 0x80000000)
                    data = (SubgraphIdentifier*)((uint8_t*)arOtherArray + 8);
                else
                    data = arOtherArray->data;
                bResult = (*(void**)BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_operator_index(arArray, i) == data[j].ptr);
            }
        }
    }
    else
    {
        return false;
    }
    return bResult;
}
}   // namespace ns_CompareArraysIgnoreOrder_SubgraphIdentifier

// @f4 0x140e663e0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_AnimationStateAdjustment {
class BSFixedString;
extern void BSFixedString_ctor_2(BSFixedString*, const BSFixedString*) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_2(this, &other); }
private:
    const char* text;
};

namespace AnimationSpeedInformationTypes {
    struct AnimationStateAdjustment {
        BSFixedString state;
        float adjustment;
        bool enabled;
        bool relative;
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class P0>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0&& aP0);
};

typedef AnimationSpeedInformationTypes::AnimationStateAdjustment Adjustment;

template <> template <>
// src: PC_PDB_2019 0x140e663e0
void BSTArray<Adjustment, BSTArrayHeapAllocator>::ConstructItems<const Adjustment&>(
    unsigned aiStartIndex, unsigned aiCount, const Adjustment& aP0) {
    Adjustment* next = static_cast<Adjustment*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Adjustment(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_AnimationStateAdjustment

// @f4 0x140e664d0  bscore/BSTArray.inl:208
namespace ns_BSTArray_CopyTo_AnimationStateAdjustment {
// src: PC_PDB_2019 0x140e664d0
// BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::CopyTo<..., BSTObjectArenaScrapAlloc, 16>
// (Game/AI/AIProcess_High.cpp): empties the destination arena, then appends this array's adjustments to it.

// src: modding community (BSFixedString)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

namespace AnimationSpeedInformationTypes
{
    // src: PC_PDB_2019 (AnimationSpeedInformationTypes::AnimationStateAdjustment, 16 bytes; field names reasoned)
    struct AnimationStateAdjustment
    {
        BSFixedString StateName;   // 00
        float fSpeedMult;          // 08
    };
}

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)

// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, N>: a queue of T kept in pages of N items)
template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T Items[N];      // 000
        Page* pNext;     // N * sizeof(T)
    };

    __forceinline void Clear()
    {
        while (Size) {
            ((T*)pCurrHeadPos)->~T();
            Page* pPage = pHead;
            pCurrHeadPos += sizeof(T);
            if (pCurrHeadPos >= (char*)&pPage->pNext)
                ReleaseHeadPage(pPage);
            --Size;
        }
        while (pHead)
            ReleaseHeadPage(pHead, pHead->pNext);
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
    }

private:
    void ReleaseHeadPage(Page* pPage)
    {
        ReleaseHeadPage(pPage, pPage->pNext);
    }

    void ReleaseHeadPage(Page* pPage, Page* pNext)
    {
        if (pPage == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = (char*)pNext;
        }
        pPage->pNext = pAvail;
        pAvail = pHead;
        pHead = pNext;
    }

public:
    Page* pHead;            // 08
    Page** ppTail;          // 10
    Page* pCurr;            // 18
    Page* pAvail;           // 20
    char* pCurrAddPos;      // 28
    char* pCurrHeadPos;     // 30
    unsigned int Size;      // 38
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U, class ArenaAllocator, unsigned int N>
    bool AppendTo(BSTObjectArena<U, ArenaAllocator, N>& arDestObjectArena) const;

    template <class U, class ArenaAllocator, unsigned int N>
    bool CopyTo(BSTObjectArena<U, ArenaAllocator, N>& arDestObjectArena) const
    {
        arDestObjectArena.Clear();
        return AppendTo(arDestObjectArena);
    }
};

template bool BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::CopyTo<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>(
    BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>& arDestObjectArena) const;
}   // namespace ns_BSTArray_CopyTo_AnimationStateAdjustment

// @f4 0x140e665d0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_SubgraphHandle_16 {
struct SubgraphHandle
{
    SubgraphHandle& operator=(const SubgraphHandle& arOther)
    {
        uiValue = arOther.uiValue;
        return *this;
    }

    uint64_t uiValue;
};


template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> > : public BSTSmallArrayHeapAllocator<16>, public BSTArrayBase
{
    typedef SubgraphHandle T;

public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(ExtendedBuffer + 8) : *reinterpret_cast<T**>(ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140e665d0
template <>
bool BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >::CopyTo<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >(BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >(&arDestArray), uiCapacity, size, sizeof(T)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_SubgraphHandle_16

// @f4 0x140e66750  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_SubgraphIdentifier {
struct SubgraphIdentifier
{
    SubgraphIdentifier& operator=(const SubgraphIdentifier& arOther)
    {
        uiValue = arOther.uiValue;
        return *this;
    }

    uint64_t uiValue;
};


template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> > : public BSTSmallArrayHeapAllocator<16>, public BSTArrayBase
{
    typedef SubgraphIdentifier T;

public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(ExtendedBuffer + 8) : *reinterpret_cast<T**>(ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140e66750
template <>
bool BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> >::CopyTo<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> >(BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >(&arDestArray), uiCapacity, size, sizeof(T)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_SubgraphIdentifier

// @f4 0x140e66960  bscore/bstarrayalg.h:197
namespace ns_Find_MarkerData {
struct Entry
{
    uint32_t value;
    uint8_t unknown004[0x24];
};

struct Container
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

int Find_MarkerData(Container* arArray, uint32_t* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i)
    {
        if (arArray->entries[i].value == *arValue)
            result = (int)i;
    }
    return result;
}
}   // namespace ns_Find_MarkerData

// @f4 0x140e669b0  bscore/bstarrayalg.h:220
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}

// @f4 0x140e66a00  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_AIProcess_High {

class BGSProcedureTreeSimultaneousExecState {
public:
    struct ChildInfo {
        unsigned int iIndex;
        IProcedureTreeExecState* pExecState;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(this->data)[auiIndex];
    }
};

template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& arLeft, const T& arRight) const {
        if (arLeft.iIndex > arRight.iIndex) {
            return 1;
        }
        if (arRight.iIndex <= arLeft.iIndex) {
            return 0;
        }
        return -1;
    }
};

template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted_ActorKnowledge(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor)
{
    unsigned int uiFound = 0xFFFFFFFFu;
    if (arArray.size == 0) {
        uiFound = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu) {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0) {
                iLow = iMid + 1;
            } else if (iCmp < 0) {
                iHigh = iMid - 1;
            } else {
                uiFound = static_cast<unsigned int>(iMid);
            }
        }
        if (uiFound == 0xFFFFFFFFu) {
            uiFound = static_cast<unsigned int>(iLow);
        }
    }
    return uiFound;
}

// src: PC_PDB_2019 0x140e66a00
template unsigned int FindFirstGreaterEqualSorted_ActorKnowledge<
    BGSProcedureTreeSimultaneousExecState::ChildInfo,
    ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>,
    BSTArrayHeapAllocator,
    BGSProcedureTreeSimultaneousExecState::ChildInfo>(
    const BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>& arArray,
    const BGSProcedureTreeSimultaneousExecState::ChildInfo& arValue,
    const ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>& arFunctor);
}   // namespace ns_FindFirstGreaterEqualSorted_AIProcess_High

// @f4 0x140e66a80  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_uint_NiPointer_ActorKnowledge_TupleUtils_FirstObjectSortingFunctor_bool {


template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace TupleUtils
{
    template <class T1, class T2>
    struct FirstObjectSortingFunctor
    {
        int operator()(const BSTTuple<T1, T2>& a, const BSTTuple<T1, T2>& b) const
        {
            if (a.first > b.first)
                return 1;
            if (b.first > a.first)
                return -1;
            return 0;
        }
    };
}

typedef BSTTuple<unsigned int, NiPointer<ActorKnowledge> > KnowledgeTuple;
typedef TupleUtils::FirstObjectSortingFunctor<unsigned int, NiPointer<ActorKnowledge> > KnowledgeFunctor;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != -1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result < 0)
            high = mid - 1;
        else if (result > 0)
            low = mid + 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

// src: PC_PDB_2019 0x140e66a80
template <>
unsigned int FindFirstGreaterEqualSorted<KnowledgeTuple, KnowledgeFunctor, BSTArrayHeapAllocator, KnowledgeTuple>(const BSTArray<KnowledgeTuple, BSTArrayHeapAllocator>& arArray, const KnowledgeTuple& arKey, const KnowledgeFunctor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    unsigned int uiResult;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, iFound, arbFoundExact);
        if (iFound != -1)
            uiResult = iFound;
        else
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_uint_NiPointer_ActorKnowledge_TupleUtils_FirstObjectSortingFunctor_bool

// @f4 0x140e66b20  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_FindSortedActorKnowledgeFunctor {
// src: PC_PDB_2019 0x140e66b20


// src: PC_PDB_2019 0x140e66b20
template <class First, class Second>
struct BSTTuple {
    First first;   // src: Reasoned name for the first tuple element.
    Second second; // src: Reasoned name for the second tuple element.
};

// src: PC_PDB_2019 0x140e66b20
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

namespace {

// src: PC_PDB_2019 0x140e66b20
struct FindSortedActorKnowledgeFunctor {
    int operator()(unsigned int key, const BSTTuple<unsigned int, NiPointer<ActorKnowledge>>& entry) const
    {
        if (key > entry.first) {
            return 1;
        }
        return key < entry.first ? -1 : 0;
    }
};

} // namespace

// src: Reasoned name for an actor knowledge entry.
typedef BSTTuple<unsigned int, NiPointer<ActorKnowledge>> ActorKnowledgeEntry;

// src: PC_PDB_2019 0x140e66b20
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue,
                                         const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    const unsigned int count = arArray.size;
    int foundIndex = -1;
    int low;
    if (count == 0) {
        low = 0;
    } else {
        low = 0;
        int high = static_cast<int>(count - 1);
        while (low <= high) {
            if (foundIndex != -1) {
                return static_cast<unsigned int>(foundIndex);
            }
            const int middle = low + ((high - low) >> 1);
            const int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                low = middle + 1;
            } else if (comparison < 0) {
                high = middle - 1;
            } else {
                foundIndex = middle;
                arbFoundExact = true;
            }
        }
        if (foundIndex != -1) {
            return static_cast<unsigned int>(foundIndex);
        }
    }
    return static_cast<unsigned int>(low);
}

template unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<ActorKnowledgeEntry, BSTArrayHeapAllocator>&, const unsigned int&,
    const FindSortedActorKnowledgeFunctor&, bool&);
}   // namespace ns_FindFirstGreaterEqualSorted_FindSortedActorKnowledgeFunctor

// @f4 0x140e66f90  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_QueuedDialogueType {
// BSTArray_ForEach_QueuedDialogueType: gives every item of an array of heap blocks back to the heap (the array itself is left as it is) and
// returns 1. The array uses include/ BSTArray.h (begin and end after CommonLibF4's BSTArray: null for an
// empty array); MemoryManager::Deallocate is bound by name; the owning struct is a private stand-in.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BlockArray
{
    uint32_t BSTArray_ForEach_QueuedDialogueType();

    bool empty() const { return base.size == 0; }
    void** begin() { return empty() ? 0 : static_cast<void**>(allocator.data); }
    void** end() { return empty() ? 0 : static_cast<void**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BlockArray::BSTArray_ForEach_QueuedDialogueType()
{
    for (void* block : *this)
        GetMemoryManager().Deallocate(block, false);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_QueuedDialogueType

// @f4 0x140e67010  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_RandomDialogueFunctor {
class RandomDialogueFunctor
{
public:
    uint32_t RandomDialogueFunctor_operator_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_RandomDialogueFunctor(RandomDialogueFunctor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_RandomDialogueFunctor(RandomDialogueFunctor* functor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = functor->RandomDialogueFunctor_operator_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_RandomDialogueFunctor

// @f4 0x140e67090  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_087eb0f0 {
struct Form
{
    const void* const* methods;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadOrder;
    uint8_t type;
};

struct FormMatchEntry
{
    Form* form;
    void* extraData;
    void* context;
    uint32_t count;
    void* reference;
};

struct ScratchMatchArray;

struct FormTypeFilter
{
    const uint8_t* type;
    ScratchMatchArray** matches;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(ScratchMatchArray* matches, const FormMatchEntry* entry);

struct FormMatchArray
{
    FormMatchEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t length;

    const FormMatchEntry* GetIterator(uint32_t index, uint32_t count) const
    {
        const FormMatchEntry* iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }

    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_087eb0f0(const FormTypeFilter& filter) const;
};

uint32_t FormMatchArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_087eb0f0(const FormTypeFilter& functor) const
{
    const uint32_t count = length;
    const FormMatchEntry* entry = GetIterator(0, count);
    const FormMatchEntry* end = GetIterator(count, count);

    for (; entry != end; ++entry)
    {
        if (entry->form->type == *functor.type)
            BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*functor.matches, entry);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_087eb0f0

// @f4 0x140e67110  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_4d9f81dd {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_f5ba1f7d_lambda_f9b33f71(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_4d9f81dd(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_f5ba1f7d_lambda_f9b33f71(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_4d9f81dd

// @f4 0x140e671a0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7b855bfb {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}


// One entry of the equipped item list (40 bytes).
struct EquippedItem
{
    TESForm* pObject;
    uint8_t pad08[0x20];
};

struct EquipVisitContext;

// Visits one equipped item that passed the form type filter.
BSContainer::ForEachResult AIProcess_High_lambda_c5a9f73b_operator_call(EquipVisitContext* pContext, const EquippedItem* pItem);

// The closure that forwards every equipped item of the requested form type.
struct EquippedItemLambda7b855bfb
{
    const uint8_t* pFormType;
    EquipVisitContext* pContext;

    BSContainer::ForEachResult operator()(const EquippedItem& item) const
    {
        if (item.pObject->cFormType == *pFormType)
            return AIProcess_High_lambda_c5a9f73b_operator_call(pContext, &item);
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const_iterator end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140e671a0
template <>
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach<EquippedItemLambda7b855bfb>(const EquippedItemLambda7b855bfb& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const EquippedItem& item : *this)
    {
        eResult = functor(item);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7b855bfb

// @f4 0x140e67240  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_lambda_844387d1 {
class FilteredElement;
class FilterVisitor;

bool Projectile_Manager_IsProjectileCellAttached(FilteredElement** element);                         // whether the element takes part
uint32_t AIProcess_High_lambda_53ba5a99_operator_call(FilterVisitor* visitor, FilteredElement** element);  // visits it; returns 1 to go on

// A BSTArray of element pointers.
struct FilteredElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

inline FilteredElement** BeginOf(FilteredElementArray* array)
{
    return array->size == 0 ? 0 : static_cast<FilteredElement**>(array->data);
}

inline FilteredElement** EndOf(FilteredElementArray* array)
{
    return array->size == 0 ? 0 : static_cast<FilteredElement**>(array->data) + array->size;
}

// Visits the element when it passes the filter; returns 1 (go on) for one that does not.
inline uint32_t VisitIfKept(FilterVisitor** visitor, FilteredElement** element)
{
    uint32_t result = 1;
    if (Projectile_Manager_IsProjectileCellAttached(element)) {
        result = AIProcess_High_lambda_53ba5a99_operator_call(*visitor, element);
    }
    return result;
}

// src: reasoned name (one instance of a filtered walk template). Hands each element that passes the filter to the
// visitor until it asks to stop, and returns its last answer (1 when the walk reached the end).
uint32_t BSTArray_ForEach_lambda_844387d1(FilteredElementArray* array, FilterVisitor** functor)
{
    FilteredElement** it = BeginOf(array);
    FilteredElement** end = EndOf(array);
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = VisitIfKept(functor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_844387d1

// @f4 0x140e672e0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_898fbaca {
// src: PC_PDB_2019 0x140e672e0

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

class TESObjectWEAP {
public:
    char pad[0x1a];
    unsigned char type;
};


class Actor {
public:
    void ReparentWeapon(TESObjectWEAP const*, BGSEquipIndex, bool);
};


class EquippedWeaponData {
public:
    void GenerateFireLocationData(Actor const&, BGSObjectInstanceT<TESObjectWEAP> const&, BGSEquipIndex);
};

class EquippedItem {
public:
    TESObjectWEAP* object;
    char pad[0x10];
    BGSEquipIndex equipIndex;
    char pad2[4];
    EquippedWeaponData* weaponData;
};

class WeaponHolder {
public:
    Actor** actor;
    bool const* flag;
};

class LambdaFunctor {
public:
    unsigned char const* type;
    WeaponHolder** holder;
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return size == 0 ? nullptr : (T*)data; }
    T* end() const { return size == 0 ? nullptr : (T*)data + size; }
};

BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_898fbaca(BSTArrayT<EquippedItem, BSTArrayHeapAllocator> const* self, LambdaFunctor const& functor)
{
    EquippedItem* it = self->begin();
    EquippedItem* last = self->end();
    for (; it != last; ++it) {
        if (it->object->type == *functor.type) {
            WeaponHolder* h = *functor.holder;
            (*h->actor)->ReparentWeapon(it->object, it->equipIndex, *h->flag);
            it->weaponData->GenerateFireLocationData(**h->actor, *(BGSObjectInstanceT<TESObjectWEAP> const*)it, it->equipIndex);
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_898fbaca

// @f4 0x140e67390  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_AnimationSystemUtils {
struct Arg { void* value; };
struct NodeA;
struct NodeB;
void ClipGeneratorData_ForEachEvent_lambda_2b9d4475(NodeA* node, Arg* arg);
void BoundAnimationData_ForEachEvent_lambda_2b9d4475(NodeB* node, Arg* arg);

struct Entry
{
    NodeA* a;
    NodeB* b;
    char pad[0x10];
};

struct Owner
{
    char pad0[8];
    Entry* data;   // 0x08
    char pad1[8];
    uint32_t size;           // 0x18

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_AnimationSystemUtils(Arg* argp);
};

int Owner::BSTArray_ForEach_AnimationSystemUtils(Arg* functor)
{
    Entry* it = begin();
    Entry* last = end();
    for (; it != last; ++it)
    {
        Arg arg = *functor;
        if (it->a)
            ClipGeneratorData_ForEachEvent_lambda_2b9d4475(it->a, &arg);
        if (it->b)
            BoundAnimationData_ForEachEvent_lambda_2b9d4475(it->b, &arg);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_AnimationSystemUtils

// @f4 0x140e67410  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_acacc005 {
struct Element
{
    uint32_t unknown000;
    uint8_t unknown004[0x4];
    uint8_t unknown008[0x8];
};

class Visitor
{
public:
    uint32_t GuardUtils_FindActorToWarn_operator_call(uint32_t value, uint8_t* data);
};

struct Context
{
    Visitor* visitor;
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_acacc005(Context* context);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_acacc005(Context* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        uint32_t value = element->unknown000;
        result = functor->visitor->GuardUtils_FindActorToWarn_operator_call(value, element->unknown008);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_acacc005

// @f4 0x140e67490  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_f5ba1f7d_lambda_f9b33f71 {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_f5ba1f7d_lambda_f9b33f71(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_f5ba1f7d_lambda_f9b33f71(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_f5ba1f7d_lambda_f9b33f71

// @f4 0x140e67560  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_4fd4d345 {
BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_898fbaca(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_4fd4d345(void* object, FlagValue aeFormType, void* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &aeFormType, arFunctor };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_898fbaca(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_4fd4d345

// @f4 0x140e67610  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_953a2414 {
struct EntryTarget {
    char field_00[0x1a];
    uint8_t kind;
};

struct ListEntry {
    EntryTarget* target;
    char field_08[0x20];
};

// A BSTArray<ListEntry> laid out as the engine's arrays are.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListEntry* begin() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data);
    }
    ListEntry* end() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data) + base.size;
    }
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* container);
EntryArray* AIProcess_GetEquippedItemArray(void* container);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target, ListEntry* entry);

int AIProcess_ForEachEquippedItem_lambda_953a2414(void* container, uint8_t aeFormType, void* const* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(container);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    EntryArray* entries = AIProcess_GetEquippedItemArray(container);
    if (entries) {
        for (ListEntry& entry : *entries) {
            if (entry.target->kind == aeFormType) {
                BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*arFunctor, &entry);
            }
        }
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        uint32_t newCount = lockCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            return newCount + 1;
        }
        _InterlockedDecrement((long*)&lock->lockCount);
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_953a2414

// @f4 0x140e676f0  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_c5a9f73b {
// addr: 0x140e676f0
// src: PC_PDB_2019 0x140e676f0
// src: public symbol name, PC_PDB_2019 0x140e676f0
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.


struct EquippedItem {
    TESForm* pInfo;
    uint8_t unknown08[0x20];
};

struct EquippedItemArray {
    EquippedItem* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
};

struct Functor;
struct LocalAIProcess;

uint32_t AIProcess_High_lambda_c5a9f73b_operator_call(const Functor& arFunctor, EquippedItem* apItem);
BSSpinLock* AIProcess_GetEquippedItemArrayLock(const LocalAIProcess* apProcess);
EquippedItemArray* AIProcess_GetEquippedItemArray(const LocalAIProcess* apProcess);

uint32_t AIProcess_ForEachEquippedItem_lambda_c5a9f73b(const LocalAIProcess* apProcess, uint8_t aeFormType, const Functor& arFunctor)
{
    BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(apProcess);
    if (pLock)
        pLock->Lock();
    EquippedItemArray* pArray = AIProcess_GetEquippedItemArray(apProcess);
    uint32_t eResult;
    if (!pArray) {
        eResult = 1;
    } else {
        eResult = 1;
        EquippedItem* pIter = 0;
        if (pArray->uiSize)
            pIter = pArray->pData;
        EquippedItem* pEnd = !pArray->uiSize ? 0 : pArray->pData + pArray->uiSize;
        for (; pIter != pEnd; ++pIter) {
            if (pIter->pInfo->cFormType == aeFormType) {
                eResult = AIProcess_High_lambda_c5a9f73b_operator_call(arFunctor, pIter);
                if (eResult != 1)
                    break;
            } else {
                eResult = 1;
            }
        }
    }
    if (pLock)
        pLock->Unlock();
    return eResult;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_c5a9f73b

// @f4 0x140e677e0  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_6073d2ea {
// Stand-in (Q5 flagged until include/ has the class).
class AIProcess {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
public:
    int ForEachEquippedWeapon(void* arFunctor);
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_898fbaca(void*, void**);

int AIProcess::ForEachEquippedWeapon(void* arFunctor)
{
    void* q = arFunctor;
    char c = '+';
    AIProcess* obj = (AIProcess*)AIProcess_GetEquippedItemArrayLock(this);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(this);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_898fbaca(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_6073d2ea

// @f4 0x140e67880  bsanimation/AnimationClipDataSingleton.h:357
namespace ns_BoundAnimationData_ForEachEvent_lambda_2b9d4475 {
struct NameString {
    const char* text;
    uint64_t extra;
};

struct BSAnimationGraphManager {
    virtual void Destroy(int deleteFlag);
    volatile long refCount;
};

struct IAnimationGraphManagerHolder {
    virtual void Vfunc0();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool Resolve(BSAnimationGraphManager** result);
};

struct TESObjectREFR {
    char pad[0x48];
    IAnimationGraphManagerHolder resolver;
};

struct NameList {
    char pad[0x34];
    uint8_t count;
    char pad35[3];
    NameString names[1];
};

extern NameString FixedStrings_strAnimObjLoad;
extern NameString FixedStrings_strAnimObjDraw;

const char* BSFixedString_QString(const void* str);
uint32_t BSFixedString_QLength(const void* str);
void BGSAnimationSystemUtils_NotifySinksAnimEvent(BSAnimationGraphManager** target, const char* key, const char* value, TESObjectREFR* context);

void BoundAnimationData_ForEachEvent_lambda_2b9d4475(NameList* list, TESObjectREFR** arfunctor)
{
    for (uint32_t i = 0; i < list->count; ++i) {
        const char* dot = strchr(BSFixedString_QString(&list->names[i]), '.');
        if (!dot)
            continue;
        const char* prefix = BSFixedString_QString(&FixedStrings_strAnimObjLoad);
        const char* name = BSFixedString_QString(&list->names[i]);
        if (_strnicmp(name, prefix, BSFixedString_QLength(&FixedStrings_strAnimObjLoad)) != 0)
            continue;
        BSAnimationGraphManager* object = 0;
        if ((*arfunctor)->resolver.Resolve(&object)) {
            BGSAnimationSystemUtils_NotifySinksAnimEvent(&object, BSFixedString_QString(&FixedStrings_strAnimObjLoad), dot + 1, *arfunctor);
            BGSAnimationSystemUtils_NotifySinksAnimEvent(&object, BSFixedString_QString(&FixedStrings_strAnimObjDraw), dot + 1, *arfunctor);
        }
        BSAnimationGraphManager* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->Destroy(1);
    }
}
}   // namespace ns_BoundAnimationData_ForEachEvent_lambda_2b9d4475

// @f4 0x140e67b00  shared/animation/AnimationSystemUtils.h:63
namespace ns_AnimationSystemUtils_UtilsClipData_ForEachEvent_lambda_2b9d4475 {
// src: reasoned name — a small holder with two optional callback/pointer slots.
void ClipGeneratorData_ForEachEvent_lambda_2b9d4475(void* a);
void BoundAnimationData_ForEachEvent_lambda_2b9d4475(void* a, void* b);

struct UtilsClipData {
    void* pClipData;   // offset 0
    void* pAnimData;  // offset 8
    void ForEachEvent(void* arg);
};

void UtilsClipData::ForEachEvent(void* arfunctor) {
    if (pClipData)
        ClipGeneratorData_ForEachEvent_lambda_2b9d4475(pClipData);
    if (pAnimData)
        BoundAnimationData_ForEachEvent_lambda_2b9d4475(pAnimData, arfunctor);
}
}   // namespace ns_AnimationSystemUtils_UtilsClipData_ForEachEvent_lambda_2b9d4475

// @f4 0x140e67c30  game/ai/combat/Projectile.h:354
namespace ns_Projectile_Manager_ForEachProjectile_lambda_53ba5a99 {
// src: PC_PDB_2019 (projectile array element type)
class Projectile;


template <class HandleInterface>
class BSPointerHandleSmartPointer {
public:
    TESObjectREFR* const& GetReference() const { return reference; }

private:
    TESObjectREFR* reference;
};


// src: PC_PDB_2019 (collector result type, continuation value inferred from traversal)
enum class ForEachResult { Continue = 1 };

// src: PC_PDB_2019 (projectile array layout and ForEach member)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size)
            first = static_cast<T*>(this->data);
        return BSTArrayIterator<T>(first);
    }

    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(!size ? nullptr : static_cast<T*>(this->data) + size);
    }

    template <class Functor>
    ForEachResult ForEach(Functor& visit)
    {
        // Q14: Bind the starting iterator to its temporary for the duration of the traversal.
        auto&& current = begin();
        const auto last = end();
        for (; current != last; ++current) {
            const auto result = visit(*current);
            if (result != ForEachResult::Continue)
                return result;
        }
        return ForEachResult::Continue;
    }
};

// src: PC_PDB_2019 (manager base)
template <class T>
struct BSTSingletonSDM {
    uint8_t singletonBasePad;
};

// Q14: the functor is a lambda in the original (its type name cannot be spelled); this stand-in calls its
// operator() at 0x140e65170 by the placeholder name.
class Lambda {
public:
    ForEachResult AIProcess_High_lambda_53ba5a99_operator_call(TESObjectREFR* const& reference) const throw(); // Q14: The lambda has no unwind path.
    ForEachResult operator()(TESObjectREFR* const& reference) const throw() { return AIProcess_High_lambda_53ba5a99_operator_call(reference); }
};

class Projectile {
public:
    class Manager;
};

// src: PC_PDB_2019 (manager fields)
class Projectile::Manager : public BSTSingletonSDM<Projectile::Manager> {
public:
    template <class Functor>
    void ForEachProjectile(
        const Functor& arFunctor, bool abIncludeUnlimited, bool abIncludeLimited, bool abIncludePending);

    typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePointer;

    static bool IsProjectileCellAttached(const ProjectilePointer& projectile) throw(); // Q14: The attachment check has no unwind path.

private:

    BSTArray<ProjectilePointer> UnlimitedA;
    BSTArray<ProjectilePointer> LimitedA;
    BSTArray<ProjectilePointer> PendingA;
    BSSpinLock ProjectileLock;
};

// src: PC_PDB_2019 0x140e67c30
template <>
void Projectile::Manager::ForEachProjectile(
    const Lambda& arFunctor, bool abIncludeUnlimited, bool abIncludeLimited, bool abIncludePending)
{
    BSAutoLock<BSSpinLock> lock(ProjectileLock);

    const auto visitAttached = [&arFunctor](const ProjectilePointer& projectile) throw() {
        if (IsProjectileCellAttached(projectile))
            return arFunctor(projectile.GetReference());
        return ForEachResult::Continue;
    };

    if (abIncludeUnlimited)
        UnlimitedA.ForEach(visitAttached);
    if (abIncludeLimited)
        LimitedA.ForEach(visitAttached);
    if (abIncludePending)
        PendingA.ForEach(visitAttached);
}
}   // namespace ns_Projectile_Manager_ForEachProjectile_lambda_53ba5a99

// @f4 0x140e67dd0  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_LoadedReferenceMap_ForEachRef_lambda_ce48759b {
class LockedKeyCollection;
class KeyTable;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl_lambda_6e130bc2(KeyTable* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable(LockedKeyCollection* collection, uintptr_t arFunctor)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = arFunctor;
    KeyTable* table = reinterpret_cast<KeyTable*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl_lambda_6e130bc2(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEachRef_lambda_ce48759b

// @f4 0x140e68130  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSKeyword_AITimeStamp_AIProcess_High {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSKeyword_AITimeStamp_AIProcess_High(Table* t, Entry* apTable, uint32_t auiHashValue, uint64_t* aKey, uint32_t* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSKeyword_AITimeStamp_AIProcess_High

// @f4 0x140e681c0  bscore/bstarrayalg.h:305
int Find_AnimationStateAdjustment(void* self, void* arg0, int arg1, void* arg2);

bool IsInArray_AnimationSpeedInformationTypes_AnimationStateAdjustment_ArrayEqualFunctor(void* self, void* arValue, void* arFunctor)
{
    return Find_AnimationStateAdjustment(self, arValue, 0, arFunctor) != -1;
}

// @f4 0x140e68280  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSKeyword_AITimeStamp {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSKeyword_AITimeStamp(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSKeyword_AITimeStamp

// @f4 0x140e68340  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSListForm {

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSListForm; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSListForm(Reader* reader, BGSListForm** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSListForm*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSListForm

// @f4 0x140e683f0  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_ActorKnowledge {
uint32_t ArrayPartitionRecursive_ActorKnowledge(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_ActorKnowledge(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_ActorKnowledge(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_ActorKnowledge(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_ActorKnowledge(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_ActorKnowledge(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_ActorKnowledge

// @f4 0x140e68470  game/ai/AIProcess_High.cpp:3389
namespace ns_RequestLoadSubgraphChange {
// src: PC_PDB_2019 0x140e68470


enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_INVALID = 0
};

// The storage of a small array: the elements live in the inline buffer until they outgrow it.
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t capacity;                      // 0x00 bit 31: the elements are in the inline buffer
    uint32_t pad;                           // 0x04
};

template <uint32_t Size>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    enum
    {
        InlineFlag = 0x80000000u
    };

    void* GetData()
    {
        return (capacity & InlineFlag) ? (void*)m_storage.buffer : m_storage.data;
    }

private:
    union Storage
    {
        void*   data;                       // 0x08 the heap block
        uint8_t buffer[Size];               // 0x08 the inline elements
    } m_storage;
};


template <class T, int Count>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * Count> >
{
};



class TES
{
public:
    IO_TASK_PRIORITY GetCellPriority(TESObjectCELL const* pCell, NiPoint3* pPos);
};

namespace BGSAnimationSystemUtils
{
    void ReleaseSubGraph(Actor const& arActor, BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandle, bool abFlag);
}

extern void* TESObjectREFR_pPlayerRefr;
extern TES*  tes_2;

bool RequestLoadSubgraphChange(Actor const& arActor,
                   bool (*const& arNeedChangeFunctor)(Actor const&, BSTSmallArray<SubgraphIdentifier, 2> const&),
                   bool (*const& arRequestFunctor)(Actor const&, IO_TASK_PRIORITY const&, BSTSmallArray<SubgraphHandle, 2>&, BSTSmallArray<SubgraphIdentifier, 2>&),
                   BSTSmallArray<SubgraphIdentifier, 2>& arCurrentSubGraphID,
                   BSTSmallArray<SubgraphIdentifier, 2>& arLoadingSubGraphID,
                   BSTSmallArray<SubgraphHandle, 2>& arLoadingSubGraphHandle)
{
    if (arNeedChangeFunctor(arActor, arCurrentSubGraphID))
    {
        if (arLoadingSubGraphHandle.size != 0)
        {
            if (!arNeedChangeFunctor(arActor, arLoadingSubGraphID))
                return true;

            BGSAnimationSystemUtils::ReleaseSubGraph(arActor, arLoadingSubGraphHandle, true);

            if (arLoadingSubGraphID.GetData() != 0)
            {
                arLoadingSubGraphID.Deallocate();
                arLoadingSubGraphID.size = 0;
            }
        }

        IO_TASK_PRIORITY epriority;
        if ((void*)&arActor == TESObjectREFR_pPlayerRefr)
            epriority = IO_TASK_PRIORITY_INVALID;
        else
            epriority = tes_2->GetCellPriority(arActor.pParentCell, 0);

        return arRequestFunctor(arActor, epriority, arLoadingSubGraphHandle, arLoadingSubGraphID);
    }

    return false;
}
}   // namespace ns_RequestLoadSubgraphChange

// @f4 0x140e68550  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_AITimeStamp_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSKeyword_AITimeStamp(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSKeyword_AITimeStamp_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSKeyword_AITimeStamp(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_AITimeStamp_NoOpPreviousValueFunctor

// @f4 0x140e686c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeyword_AITimeStamp_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSKeyword_AITimeStamp(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSKeyword_AITimeStamp_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSKeyword_AITimeStamp_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSKeyword_AITimeStamp_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSKeyword_AITimeStamp(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeyword_AITimeStamp_BSTScatterTableKernel

// @f4 0x140e68750  bscore/bstarrayalg.inl:372
namespace ns_SortedFind_NiPointer {
class ActorKnowledge;


template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

typedef BSTTuple<unsigned int, NiPointer<ActorKnowledge> > ActorKnowledgeEntry;

namespace
{
    // Compares a target handle key against a sorted actor knowledge tuple.
    struct FindSortedActorKnowledgeFunctor
    {
        int operator()(const unsigned int& arValue, const ActorKnowledgeEntry& arEntry) const
        {
            return (arValue > arEntry.first) ? 1 : ((arValue < arEntry.first) ? -1 : 0);
        }
    };
}

template <class T, class Functor, class Allocator, class Key>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor);

// Binary search over a sorted array of actor knowledge entries; returns the matching index or 0xFFFFFFFF.
// src: PC_PDB_2019 0x140e68750
template <>
unsigned int SortedFind<ActorKnowledgeEntry, FindSortedActorKnowledgeFunctor, BSTArrayHeapAllocator, unsigned int>(
    const BSTArray<ActorKnowledgeEntry, BSTArrayHeapAllocator>& arArray,
    const unsigned int& arValue,
    const FindSortedActorKnowledgeFunctor& arFunctor)
{
    bool bFound = false;
    unsigned int uiIndex = 0xFFFFFFFF;
    unsigned int uiCount = arArray.QSize();
    if (uiCount == 0)
    {
        uiIndex = 0;
    }
    else
    {
        int iLow = 0;
        int iHigh = uiCount - 1;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            unsigned int uiMid = ((iHigh - iLow) >> 1) + iLow;
            int iCmp = arFunctor(arValue, arArray[uiMid]);
            if (iCmp > 0)
            {
                iLow = uiMid + 1;
            }
            else if (iCmp < 0)
            {
                iHigh = uiMid - 1;
            }
            else
            {
                uiIndex = uiMid;
                bFound = true;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
        {
            uiIndex = iLow;
        }
    }
    return bFound ? uiIndex : 0xFFFFFFFF;
}
}   // namespace ns_SortedFind_NiPointer

// @f4 0x140e687e0  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_ActorKnowledge {
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_ActorKnowledge(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_Insert_ActorKnowledge(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_ActorKnowledge(SortedArray* arArray, const ArrayEntry& arValue)
{
    const int32_t index = FindFirstGreaterEqualSorted_ActorKnowledge(arArray, arValue);
    if (index != -1)
        BSTArray_Insert_ActorKnowledge(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_ActorKnowledge

// @f4 0x140e68820  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f0f7eb1d {
// BSVisit_TraverseScenegraphNPCollision_lambda_f0f7eb1d: walks a scene graph depth first from an object: an object whose collision object is a
// bhkNPCollisionObject has that collision object marked (bit 0x40 of its word at +0x18) by the visitor, which then
// asks to go on; a node's children (up to its array's free index) are walked in turn until a walk answers 1 (stop),
// and the last answer is returned. Slot names and member offsets after CommonLibF4 (NiObject.h, NiAVObject.h,
// NiNode.h, NiTArray.h, NiCollisionObject.h); private stand-ins until include/ has them.

class NiNode;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

class NiAVObject;

// src: RTTI (class name); member after CommonLibF4 NiCollisionObject.h
class NiCollisionObject : public NiObject
{
public:
    NiAVObject* sceneObject;   // 10
    uint16_t unknown018;
};

// src: RTTI (class name); member after CommonLibF4 NiAVObject.h
class NiAVObject : public NiObject
{
public:
    uint8_t unknown010[0xf0];
    NiCollisionObject* collisionObject;   // 100
    uint8_t unknown108[0x18];
};

// The children array of a node, after CommonLibF4 NiTArray.h.
struct NiChildArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;   // 08
    uint16_t _capacity;   // 10
    uint16_t _freeIdx;    // 12
    uint16_t _size;       // 14
    uint16_t _growthSize; // 16
};

// src: RTTI (class name); member after CommonLibF4 NiNode.h
class NiNode : public NiAVObject
{
public:
    NiChildArray children;   // 120
};

struct CollisionMarker
{
    // Marks the collision object and asks to go on.
    uint32_t operator()(NiCollisionObject* collision) const
    {
        collision->unknown018 |= 0x40;
        return 0;
    }
};

uint32_t BSVisit_TraverseScenegraphNPCollision_lambda_f0f7eb1d(NiAVObject* apAVObject, const CollisionMarker& visitor)
{
    uint32_t result = 0;
    if (apAVObject)
    {
        NiCollisionObject* collision = apAVObject->collisionObject;
        if (collision && collision->IsbhkNPCollisionObject())
            result = visitor(collision);
        if (result == 0)
        {
            NiNode* node = apAVObject->IsNode();
            if (node)
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_f0f7eb1d(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f0f7eb1d

// @f4 0x140e68900  bspathfinding/BSPathfind.h:76
namespace ns_BSPathfindingTemporary_PathingRequestCover_ctor {
extern unsigned char BSPathfindingTemporary_PathingRequestCover_vftable[];

struct Object
{
    unsigned char* unknown000;
    long refCount;
};

void PathingRequestCover_ctor(void* object);

Object* BSPathfindingTemporary_PathingRequestCover_ctor(Object* object)
{
    PathingRequestCover_ctor(object);
    object->unknown000 = BSPathfindingTemporary_PathingRequestCover_vftable;
    InterlockedIncrement(&object->refCount);
    return object;
}
}   // namespace ns_BSPathfindingTemporary_PathingRequestCover_ctor

// @f4 0x140e68930  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_AttractData_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<`anonymous_namespace'::AttractData>: a BSTArray<`anonymous_namespace'::AttractData, BSScrapArrayAllocator>.
class Anonymous_namespace_AttractDataScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_AttractDataScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_AttractDataScrapArray* Anonymous_namespace_AttractDataScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 16  /* sizeof(`anonymous_namespace'::AttractData) */);
    return this;
}
}   // namespace ns_BSScrapArray_AttractData_ctor

// @f4 0x140e689a0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_InteractionUtils_MarkerData_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<InteractionUtils::MarkerData>: a BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>.
class InteractionUtils_MarkerDataScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    InteractionUtils_MarkerDataScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
InteractionUtils_MarkerDataScrapArray* InteractionUtils_MarkerDataScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 40  /* sizeof(InteractionUtils::MarkerData) */);
    return this;
}
}   // namespace ns_BSScrapArray_InteractionUtils_MarkerData_ctor_uint

// @f4 0x140e68a10  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_PathingCoverLocation_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_PathingCoverLocation_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_PathingCoverLocation_ctor

// @f4 0x140e68a40  bscore/BSTArray.inl:43
namespace ns_BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_ctor

// @f4 0x140e68a60  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ActorKnowledge {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ActorKnowledge(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ActorKnowledge

// @f4 0x140e68a80  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_AnimationStateAdjustment {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_AnimationStateAdjustment(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_AnimationStateAdjustment

// @f4 0x140e68aa0  bscore/BSTArray.inl:56
namespace ns_BSTArray_AttractData_BSScrapArrayAllocator_ctor {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes scrap-backed storage and reserves the requested element count.
uint8_t* InitializeScrapArrayFor10ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    *reinterpret_cast<uint64_t*>(fields) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 0x10) = 0;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, aiReserveSize, 0x10);
    return fields;
}
}   // namespace ns_BSTArray_AttractData_BSScrapArrayAllocator_ctor

// @f4 0x140e68b10  bscore/BSTArray.inl:43
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_ctor

// @f4 0x140e68b40  bscore/BSTArray.inl:56
namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>
class InteractionUtils_MarkerDataScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    InteractionUtils_MarkerDataScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
InteractionUtils_MarkerDataScrapBSTArray* InteractionUtils_MarkerDataScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 40  /* sizeof(InteractionUtils::MarkerData) */);
    return this;
}
}   // namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_ctor_uint

// @f4 0x140e68bb0  bscore/BSTArray.inl:43
namespace ns_BSTArray_PathingCoverLocation_BSScrapArrayAllocator_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_PathingCoverLocation_BSScrapArrayAllocator_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_PathingCoverLocation_BSScrapArrayAllocator_ctor

// @f4 0x140e68be0  bscore/BSTArray.inl:43
namespace ns_BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_ctor

// @f4 0x140e68db0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_IDLE_REPLAY_DELAY_1_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_IDLE_REPLAY_DELAY_1_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_IDLE_REPLAY_DELAY_1_ctor

// @f4 0x140e68de0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_DEFAULT_OBJECT_2_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_DEFAULT_OBJECT_2_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_DEFAULT_OBJECT_2_ctor

// @f4 0x140e68f20
namespace ns_AnimationSpeedInformationTypes_AnimationStateAdjustment_ctor_AIProcess_High {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString {
    void* pData;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
};

extern "C" BSFixedString* AnimationSpeedInformationTypes_AnimationStateAdjustment_ctor_AIProcess_High(BSFixedString* self, const BSFixedString* other)
{
    BSFixedString_ctor_2(self, other);
    self->unk08 = other->unk08;
    self->unk0c = other->unk0c;
    self->unk0d = other->unk0d;
    return self;
}
}   // namespace ns_AnimationSpeedInformationTypes_AnimationStateAdjustment_ctor_AIProcess_High

// @f4 0x140e69030  game/ai/AIProcess_High.cpp:6856
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void* a, void* b);

struct FindActorsToRespondCrimeAlarmVisitor {
    void* rActor;
    void* rCrime;
    void* rDoorsA;
    void* spCriminal;
    uint8_t bReported;
};

extern "C" FindActorsToRespondCrimeAlarmVisitor* FindActorsToRespondCrimeAlarmVisitor_ctor(FindActorsToRespondCrimeAlarmVisitor* self, void* a, void* b, void* c)
{
    self->rActor = a;
    self->rCrime = b;
    self->rDoorsA = c;
    uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(b) + 0xC);
    self->spCriminal = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&v, &self->spCriminal);
    self->bReported = 0;
    return self;
}

// @f4 0x140e69090  game/ai/AIProcess_High.cpp:1390
namespace ns_HandlePlayerPerspectiveSwitchForEyeTracking_ctor {
extern void* HandlePlayerPerspectiveSwitchForEyeTracking_vftable[];
void FirstThirdPersonSwitch_RegisterForEvent(void* apThis);

void** HandlePlayerPerspectiveSwitchForEyeTracking_ctor(void** apThis)
{
	*apThis = HandlePlayerPerspectiveSwitchForEyeTracking_vftable;
	FirstThirdPersonSwitch_RegisterForEvent(apThis);
	return apThis;
}
}   // namespace ns_HandlePlayerPerspectiveSwitchForEyeTracking_ctor

// @f4 0x140e69a10  game/ai/AIProcess_High.cpp:7453
uint64_t BSFaceGenPendingHeadData_ctor(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t, uint8_t, uint32_t, uint64_t);

extern unsigned char AIProcess_PendingActorHeadData_vftable[];

uint64_t AIProcess_PendingActorHeadData_ctor(uint64_t self, uint64_t apNPC, uint64_t ahActor, uint64_t abChargen, uint64_t abUpdateBodyTint, uint64_t ausUpdateFlags)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(ahActor);
    outputValue1 = value1;
    BSFaceGenPendingHeadData_ctor(self, apNPC, reinterpret_cast<uintptr_t>(&outputValue1), abChargen, 1, static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(abUpdateBodyTint))), IO_TASK_PRIORITY_CRITICAL, static_cast<uint64_t>(0));
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(AIProcess_PendingActorHeadData_vftable);
    *reinterpret_cast<uint16_t*>(self + 0x88) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(ausUpdateFlags)));
    return self;
}

// @f4 0x140e69a70
namespace ns_PendingTrack_ctor {
void* PendingTrack_ctor(void* value)
{
    return value;
}
}   // namespace ns_PendingTrack_ctor

// @f4 0x140e69a80  game/ai/AIProcess_High.cpp:578
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* QueuedDialogueType_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;

    return self;
}

// @f4 0x140e69aa0  game/ai/AIProcess_High.cpp:466
Pointer* RandomDialogueFunctor_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x140e69ab0  game/ai/AIProcess_High.cpp:1502
namespace ns_RandomDialogueStoryEventProcessor_ctor {
struct RandomDialogueStoryEventProcessor
{
	void** pVtable;
	unsigned char bRegistered;
};
extern void* RandomDialogueStoryEventProcessor_vftable[];

RandomDialogueStoryEventProcessor* RandomDialogueStoryEventProcessor_ctor(RandomDialogueStoryEventProcessor* apThis)
{
	apThis->bRegistered = 0;
	apThis->pVtable = RandomDialogueStoryEventProcessor_vftable;
	return apThis;
}
}   // namespace ns_RandomDialogueStoryEventProcessor_ctor

// @f4 0x140e69ad0  game/ai/AIProcess_High.cpp:499
namespace ns_ReanimateData_ctor {
// Samples the process-wide value at BSUntypedPointerHandle_21_5_hNull into the object's first field, gives the
// pointer-width field that follows it the value zero, and hands the object back. Nothing here reads
// the object, checks a bound, or calls anything: the field records a reading of the global taken at
// this moment, not a copy of anything the caller supplied. The two writes happen in that order and
// only those two fields are touched, which is why they are two writes rather than one wide store.

// The process-wide value being sampled. Declared rather than defined: a definition here would create
// a separate object of ours, and the reference would stop reaching the game's value. The read is a
// dword, which fixes the width; nothing shifts, masks or compares the value, so the bytes carry no
// evidence about its signedness and none is claimed.
extern unsigned int BSUntypedPointerHandle_21_5_hNull;

// The object, as far as this reaches: the two fields written here and nothing else. The four bytes
// between them are left alone, and whatever precedes and follows this pair is not seen from here.
struct ReanimateData
{
    unsigned int hCaster;             // +0x00 takes the reading of the global
    unsigned long long clearedField; // +0x08 is given the value zero
};

// Records the current reading of the global and gives the field that follows it the value zero.
//
// The reading is written through a name bound to the field. That is load-bearing, not decoration:
// written as two plain member assignments - in either statement order, and the same through a member
// of this class - this compiler schedules the wide zero first and the reading second, which is the
// opposite of the order the two stores happen in here. Reaching either field through a bound name is
// enough to keep the order as written, and the bytes do not say which of the two was bound, so only
// one is bound rather than claiming both.
ReanimateData* ReanimateData_ctor(ReanimateData* object)
{
    unsigned int& sample = object->hCaster;
    sample = BSUntypedPointerHandle_21_5_hNull;
    object->clearedField = 0;
    return object;
}
}   // namespace ns_ReanimateData_ctor

// @f4 0x140e69af0
namespace ns_StandardDetectionListener_ctor {
extern uint8_t NiRefObject_ms_uiObjects[];
extern void* const NiRefObject_vftable[];
extern void* const StandardDetectionListener_vftable[];

// src: RTTI
struct NiRefObject {
    void* vfptr;
    long refCount;
};

struct StandardDetectionListener : NiRefObject {
    int unk10;
};

StandardDetectionListener* StandardDetectionListener_ctor(StandardDetectionListener* self)
{
    self->refCount = 0;
    self->vfptr = (void*)NiRefObject_vftable;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    self->vfptr = (void*)StandardDetectionListener_vftable;
    return self;
}
}   // namespace ns_StandardDetectionListener_ctor

// @f4 0x140e69b20  game/ai/AIProcess_High.cpp:1444
// A 32-bit value at +0x0 and an 8-bit value at +0x4.
struct IntAndByte
{
	int m_value;          // 00
	unsigned char m_tag;  // 04

	IntAndByte* RandomDialogueStoryEventProcessor_VisitHighProcesses_ctor(int a_value, unsigned char a_tag);
};

// Sets both and returns the object.
IntAndByte* IntAndByte::RandomDialogueStoryEventProcessor_VisitHighProcesses_ctor(int a_value, unsigned char a_tag)
{
	m_value = a_value;
	m_tag = a_tag;
	return this;
}

// @f4 0x140e69b30  bspathfinding/BSPathfind.h:92
namespace ns_BSPathfindingTemporary_PathingRequestCover_dtor {
struct BSPathfindingTemporary_PathingRequestCover_dtor_Object {
    void** vtable;
    volatile long count;
};

void PathingRequest_dtor(BSPathfindingTemporary_PathingRequestCover_dtor_Object* object);

extern void* BSPathfindingTemporary_PathingRequestCover_vftable[];

// Destructor: installs the vtable, drops the live-instance count and runs the base destructor.
void BSPathfindingTemporary_PathingRequestCover_dtor(BSPathfindingTemporary_PathingRequestCover_dtor_Object* object)
{
    object->vtable = BSPathfindingTemporary_PathingRequestCover_vftable;
    _InterlockedDecrement(&object->count);
    PathingRequest_dtor(object);
}
}   // namespace ns_BSPathfindingTemporary_PathingRequestCover_dtor

// @f4 0x140e69b50
namespace ns_BSScrapArray_AttractData_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_AttractData_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_AttractData_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_AttractData_dtor

// @f4 0x140e69b80
namespace ns_BSScrapArray_PathingCoverLocation_dtor {
struct PathingCoverLocation
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x60];
};

struct Object
{
    uint8_t unknown000[8];
    PathingCoverLocation* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSScrapArray_PathingCoverLocation_dtor(Object* object)
{
    PathingCoverLocation* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                entry->unknown000(0);
                ++entry;
            } while (--remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSScrapArray_PathingCoverLocation_dtor

// @f4 0x140e69be0  bscore/BSTArray.inl:155
namespace ns_BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_dtor {
struct QueuedDialogueType;  // QueuedDialogueType
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<QueuedDialogueType*, BSTArrayHeapAllocator>
struct QueuedDialogueTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void QueuedDialogueTypePtrArray::BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_dtor

// @f4 0x140e69c20  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ActorKnowledge {



// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x140e69c20
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<BSTTuple<uint32_t, NiPointer<ActorKnowledge> >, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace ns_BSTArray_dtor_ActorKnowledge

// @f4 0x140e69ca0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_AnimationStateAdjustment {
extern void BSFixedString_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_AnimationStateAdjustment(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedString_dtor(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_dtor_AnimationStateAdjustment

// @f4 0x140e69d10  bscore/BSTArray.inl:155
namespace ns_BSTArray_AttractData_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_AttractData_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_AttractData_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_AttractData_BSScrapArrayAllocator_dtor

// @f4 0x140e69d40  bscore/BSTArray.inl:155
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_dtor {
// BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_dtor

// @f4 0x140e69d80  bscore/BSTArray.inl:155
namespace ns_BSTArray_PathingCoverLocation_BSScrapArrayAllocator_dtor {
struct PathingCoverLocation
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x60];
};

struct Object
{
    uint8_t unknown000[8];
    PathingCoverLocation* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_PathingCoverLocation_BSScrapArrayAllocator_dtor(Object* object)
{
    PathingCoverLocation* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                entry->unknown000(0);
                ++entry;
            } while (--remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSTArray_PathingCoverLocation_BSScrapArrayAllocator_dtor

// @f4 0x140e69de0  bscore/BSTArray.inl:155
namespace ns_BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_dtor {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_dtor

// @f4 0x140e69ee0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSKeyword_AITimeStamp {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSKeyword_AITimeStamp(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSKeyword_AITimeStamp(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSKeyword_AITimeStamp(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSKeyword_AITimeStamp

// @f4 0x140e69fd0
namespace ns_BSTSmallArray_IDLE_REPLAY_DELAY_1_dtor {
// BSTSmallArray_IDLE_REPLAY_DELAY_1_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_IDLE_REPLAY_DELAY_1_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTSmallArray_IDLE_REPLAY_DELAY_1_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_IDLE_REPLAY_DELAY_1_dtor

// @f4 0x140e6a010
namespace ns_BSTSmallArray_DEFAULT_OBJECT_2_dtor {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTSmallArray_DEFAULT_OBJECT_2_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTSmallArray_DEFAULT_OBJECT_2_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_DEFAULT_OBJECT_2_dtor

// @f4 0x140e6a7b0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_AIProcess_High {
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_AIProcess_High(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_AIProcess_High(RefObject* apRhs)
{
    RefObject* old = object;
    if (apRhs != old) {
        if (apRhs)
            _InterlockedIncrement(&apRhs->refCount);
        object = apRhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_AIProcess_High

// @f4 0x140e6a7f0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_ActorKnowledge_operator_assign_AIProcess_High {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_ActorKnowledge_operator_assign_AIProcess_High(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_ActorKnowledge_operator_assign_AIProcess_High

// @f4 0x140e6a830  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_StandardDetectionListener_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_StandardDetectionListener_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_StandardDetectionListener_operator_assign

// @f4 0x140e6a930
// addr: 0x140e6a930
// src: reasoned name -- memberwise copy of movement type data


extern "C" {
BSFixedString* BSFixedString_operator_assign(BSFixedString* self, const BSFixedString* other);
}

struct Row {
    float f[4];
};

struct MaxSpeeds {
    Row r[7];

    MaxSpeeds& operator=(const MaxSpeeds& o)
    {
        for (int i = 0; i < 7; ++i)
            for (int j = 0; j < 4; ++j)
                r[i].f[j] = o.r[i].f[j];
        return *this;
    }
};

struct TypeData {
    BSFixedString TypeName;
    MaxSpeeds DefaultData;
    float fFloatHeight;
    float fFlightAngleGain;

    TypeData& Movement_TypeData_operator_assign(const TypeData& that);
};

TypeData& TypeData::Movement_TypeData_operator_assign(const TypeData& that)
{
    BSFixedString_operator_assign(&TypeName, &that.TypeName);
    DefaultData = that.DefaultData;
    fFloatHeight = that.fFloatHeight;
    fFlightAngleGain = that.fFlightAngleGain;
    return *this;
}

// @f4 0x140e6aaf0  bscore/BSTArray.inl:471
namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_operator_index {
// BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_operator_index: returns the element at an index of a small array whose elements sit in place while the high bit of
// its first word is set, and in a heap block otherwise. A private stand-in (the layout of BSTSmallArray after CommonLibF4
// BSTArray.h, with an 8-byte element) until include/ has it.

struct SmallArray
{
    void*& BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_operator_index(uint32_t index);

    void** GetData() { return (capacity & 0x80000000) ? local : heap; }

    uint32_t capacity;   // high bit: the elements are stored in place
    uint8_t unknown004[4];
    union
    {
        void** heap;
        void* local[1];
    };
};

void*& SmallArray::BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_operator_index(uint32_t aiIndex)
{
    return GetData()[aiIndex];
}
}   // namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_operator_index

// @f4 0x140e6ab10  bscore/BSTArray.inl:462
namespace ns_BSTArray_PathingCoverLocation_BSScrapArrayAllocator_operator_index {
// One 0x68-byte entry of the table below (its contents are not known here).
struct TableEntry
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
};

// A table whose entries start at the pointer at +0x8.
struct EntryTable
{
	void* pContext;
	TableEntry* m_entries;  // 08

	TableEntry* BSTArray_PathingCoverLocation_BSScrapArrayAllocator_operator_index(unsigned int a_index);
};

// Address of entry a_index.
TableEntry* EntryTable::BSTArray_PathingCoverLocation_BSScrapArrayAllocator_operator_index(unsigned int aiIndex)
{
	return &m_entries[aiIndex];
}
}   // namespace ns_BSTArray_PathingCoverLocation_BSScrapArrayAllocator_operator_index

// @f4 0x140e6ab20  bscore/BSTArray.inl:462
// name: inline/heap storage flag 0x80000000

struct BSSimpleArray {
    uint32_t flags;
    uint32_t size;
    void* data;
};

// src: reasoned name (returns a pointer to element `index`, inline or heap storage)
void* SmallArray_GetElementPtr(BSSimpleArray* array, uint32_t index)
{
    char* base;
    if (array->flags & 0x80000000) {
        base = reinterpret_cast<char*>(array) + 8;
    } else {
        base = static_cast<char*>(array->data);
    }
    return base + static_cast<size_t>(index) * 4;
}

// @f4 0x140e6ab40  gamebryo/corelibs/nimain/nismartpointer.h:125
__int64 NiPointer_ActorKnowledge_operator_cast_ActorKnowledge(const __int64* value)
{
    return *value;
}

// @f4 0x140e6ab50  gamebryo/corelibs/nimain/nismartpointer.h:125
__int64 NiPointer_operator_anonymous_namespace_StandardDetectionListener_ptr64(const __int64* value)
{
    return *value;
}

// @f4 0x140e6ab60  bscore/BSTArray.inl:1602
__int64 BSTArrayConstIterator_operator_mul_AnimationSpeedInformationTypes(const __int64* value)
{
    return *value;
}

// @f4 0x140e6ab70  bscore/BSTArray.inl:1602
__int64 BSTArrayConstIterator_SubgraphIdentifier_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x140e6ab80  bscore/BSTArray.inl:1707
__int64 BSTArrayIterator_QueuedDialogueType_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x140e6ab90  bscore/BSTArray.inl:1707
// Returns the pointer stored in the first slot of the object it is given.
void* BSTArrayIterator_operator_mul_AnimationSpeedInformationTypes(void** object)
{
    return *object;
}

// @f4 0x140e6aba0  bscore/BSTArray.inl:1707
// Returns the pointer stored in the first slot of the object it is given.
void* BSTArrayIterator_AnimationSystemUtils_UtilsClipData_operator_mul(void** object)
{
    return *object;
}

// @f4 0x140e6abb0  bscore/BSTObjectArena.h:517
// Returns the pointer stored in the first slot of the object it is given.
void* BSTObjectArena_Iterator_operator_mul_AnimationSpeedInformationTypes(void** object)
{
    return *object;
}

// @f4 0x140e6abc0  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_operator_inc_AnimationSpeedInformationTypes {
struct Self { long long value; };

Self* BSTArrayConstIterator_operator_inc_AnimationSpeedInformationTypes(Self* self)
{
    self->value += 16;
    return self;
}
}   // namespace ns_BSTArrayConstIterator_operator_inc_AnimationSpeedInformationTypes

// @f4 0x140e6abd0  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_SubgraphIdentifier_operator_inc {
struct Self { long long value; };

Self* BSTArrayConstIterator_SubgraphIdentifier_operator_inc(Self* self)
{
    self->value += 8;
    return self;
}
}   // namespace ns_BSTArrayConstIterator_SubgraphIdentifier_operator_inc

// @f4 0x140e6abe0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_QueuedDialogueType_operator_inc {
struct Self { long long value; };

Self* BSTArrayIterator_QueuedDialogueType_operator_inc(Self* self)
{
    self->value += 8;
    return self;
}
}   // namespace ns_BSTArrayIterator_QueuedDialogueType_operator_inc

// @f4 0x140e6abf0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_operator_inc_AnimationSpeedInformationTypes {
struct Self { long long value; };

Self* BSTArrayIterator_operator_inc_AnimationSpeedInformationTypes(Self* self)
{
    self->value += 16;
    return self;
}
}   // namespace ns_BSTArrayIterator_operator_inc_AnimationSpeedInformationTypes

// @f4 0x140e6ac00  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_AnimationSystemUtils_UtilsClipData_operator_inc {
struct Self { long long value; };

Self* BSTArrayIterator_AnimationSystemUtils_UtilsClipData_operator_inc(Self* self)
{
    self->value += 32;
    return self;
}
}   // namespace ns_BSTArrayIterator_AnimationSystemUtils_UtilsClipData_operator_inc

// @f4 0x140e6ac10  bscore/bscoremath.h:148
namespace ns_BSTAtomicValue_unsigned_int_operator_inc {
struct RefCounted {
    long refCount;
};

int BSTAtomicValue_unsigned_int_operator_inc(RefCounted* object)
{
    return _InterlockedIncrement(&object->refCount);
}
}   // namespace ns_BSTAtomicValue_unsigned_int_operator_inc

// @f4 0x140e6ac20  bscore/BSTObjectArena.h:491
// A 16-byte item stored in a block list.
struct BlockItem {
    uint64_t unk00;
    uint64_t unk08;
};

// Sixteen items followed by a link to the next block.
struct ItemBlock {
    BlockItem items[16];
    ItemBlock* next;
};

// Walks every item of a chain of blocks.
struct BlockItemIterator {
    BlockItem* current;
    ItemBlock* block;

    BlockItemIterator* BSTObjectArena_Iterator_operator_inc_AnimationSpeedInformationTypes();
};

// Steps to the next item, moving on to the next block once the current one is used up.
BlockItemIterator* BlockItemIterator::BSTObjectArena_Iterator_operator_inc_AnimationSpeedInformationTypes()
{
    ++current;
    if (current >= block->items + 16) {
        block = block->next;
        if (block)
            current = block->items;
    }
    return this;
}

// @f4 0x140e6ac50  bscore/bscoremath.h:149
// src: reasoned - atomically decrements a 32-bit counter and returns its new value.
long DecrementCounter(volatile long* counter)
{
    return _InterlockedDecrement(counter);
}

// @f4 0x140e6ac60  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_QueuedDialogueType_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_QueuedDialogueType_operator_call(void* apArg1, void* apThing)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apThing, 0);
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_QueuedDialogueType_operator_call

// @f4 0x140e6b370
namespace ns_BSPathfindingTemporary_PathingRequestCover_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSPathfindingTemporary_PathingRequestCover_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* PathingRequest_dtor(Object*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSPathfindingTemporary_PathingRequestCover_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSPathfindingTemporary_PathingRequestCover_vftable;
    _InterlockedDecrement((long*)&apArg1->m8);
    PathingRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSPathfindingTemporary_PathingRequestCover_scalar_deleting_dtor

// @f4 0x140e6b3e0
namespace ns_BSTEventSink_BGSEventProcessedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BGSEventProcessedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSEventProcessedEvent@@@@)
template <>
class BSTEventSink<BGSEventProcessedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSEventProcessedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSEventProcessedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSEventProcessedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BGSEventProcessedEvent_scalar_deleting_dtor

// @f4 0x140e6b430
namespace ns_BSTEventSink_FirstThirdPersonSwitch_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace FirstThirdPersonSwitch {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@FirstThirdPersonSwitch@@@@)
template <>
class BSTEventSink<FirstThirdPersonSwitch::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<FirstThirdPersonSwitch::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<FirstThirdPersonSwitch::Event>* object, unsigned int flags)
{
    object->BSTEventSink<FirstThirdPersonSwitch::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_FirstThirdPersonSwitch_Event_scalar_deleting_dtor

// @f4 0x140e6b480
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSKeyword_AITimeStamp {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSKeyword_AITimeStamp(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSKeyword_AITimeStamp

// @f4 0x140e6b4d0
namespace ns_BSTTuple_unsigned_int_NiPointer_ActorKnowledge_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x8];
	NiRefObject* p8;
};


Object* BSTTuple_unsigned_int_NiPointer_ActorKnowledge_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p8 = apThis->p8)
	{
		if (_InterlockedDecrement(&p8->m_uiRefCount) == 0)
			p8->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSTTuple_unsigned_int_NiPointer_ActorKnowledge_scalar_deleting_dtor

// @f4 0x140e6b540
namespace ns_AnimationSpeedInformationTypes_AnimationStateAdjustment_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* AnimationSpeedInformationTypes_AnimationStateAdjustment_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_AnimationSpeedInformationTypes_AnimationStateAdjustment_scalar_deleting_dtor

// @f4 0x140e6b5a0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CachedValues_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CachedValues_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CachedValues_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x140e6b600
namespace ns_Crime_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Crime_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Crime_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Crime_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_Crime_scalar_deleting_dtor

// @f4 0x140e6b660
namespace ns_DetectionListener_scalar_deleting_dtor {
extern char NiRefObject_vftable;
extern long NiRefObject_ms_uiObjects;
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class DetectionListener {
public:
    void* vtbl;         // +0x00

    DetectionListener* DetectionListener_scalar_deleting_dtor(int flags);
};

DetectionListener* DetectionListener::DetectionListener_scalar_deleting_dtor(int flags)
{
    vtbl = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_DetectionListener_scalar_deleting_dtor

// @f4 0x140e6b6c0
namespace ns_HandlePlayerPerspectiveSwitchForEyeTracking_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace FirstThirdPersonSwitch {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@FirstThirdPersonSwitch@@@@)
template <>
class BSTEventSink<FirstThirdPersonSwitch::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUHandlePlayerPerspectiveSwitchForEyeTracking@?A0x4d4c0cb0@@; in an anonymous namespace in the original)
struct HandlePlayerPerspectiveSwitchForEyeTracking : public BSTEventSink<FirstThirdPersonSwitch::Event> {
public:
    virtual ~HandlePlayerPerspectiveSwitchForEyeTracking() {}
};

// src: RTTI (slot 0 of HandlePlayerPerspectiveSwitchForEyeTracking's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HandlePlayerPerspectiveSwitchForEyeTracking* object, unsigned int flags)
{
    object->HandlePlayerPerspectiveSwitchForEyeTracking::~HandlePlayerPerspectiveSwitchForEyeTracking();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_HandlePlayerPerspectiveSwitchForEyeTracking_scalar_deleting_dtor

// @f4 0x140e6b710
namespace ns_HighProcessData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HighProcessData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HighProcessData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HighProcessData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_HighProcessData_scalar_deleting_dtor

// @f4 0x140e6b770
namespace ns_MiddleHighProcessData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MiddleHighProcessData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MiddleHighProcessData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MiddleHighProcessData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_MiddleHighProcessData_scalar_deleting_dtor

// @f4 0x140e6b7d0
namespace ns_AIProcess_PendingActorHeadData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BSFaceGenPendingHeadData_dtor(void* object);

namespace AIProcess
{
// src: RTTI (AIProcess::PendingActorHeadData, vtable slot 0 is its scalar deleting destructor)
	class PendingActorHeadData
	{
	public:
		virtual ~PendingActorHeadData() { BSFaceGenPendingHeadData_dtor(this); }

		void* AIProcess_PendingActorHeadData_scalar_deleting_dtor(unsigned int flags);
	};

	void* PendingActorHeadData::AIProcess_PendingActorHeadData_scalar_deleting_dtor(unsigned int flags)
	{
		this->PendingActorHeadData::~PendingActorHeadData();
		if (flags & 1) {
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
		}
		return this;
	}
}
}   // namespace ns_AIProcess_PendingActorHeadData_scalar_deleting_dtor

// @f4 0x140e6b830
namespace ns_RandomDialogueStoryEventProcessor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BGSEventProcessedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSEventProcessedEvent@@@@)
template <>
class BSTEventSink<BGSEventProcessedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AURandomDialogueStoryEventProcessor@?A0x4d4c0cb0@@; in an anonymous namespace in the original)
struct RandomDialogueStoryEventProcessor : public BSTEventSink<BGSEventProcessedEvent> {
public:
    virtual ~RandomDialogueStoryEventProcessor() {}
};

// src: RTTI (slot 0 of RandomDialogueStoryEventProcessor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RandomDialogueStoryEventProcessor* object, unsigned int flags)
{
    object->RandomDialogueStoryEventProcessor::~RandomDialogueStoryEventProcessor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_RandomDialogueStoryEventProcessor_scalar_deleting_dtor

// @f4 0x140e6b880
namespace ns_StandardDetectionListener_scalar_deleting_dtor {
extern char NiRefObject_vftable;
extern long NiRefObject_ms_uiObjects;
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class StandardDetectionListener {
public:
    void* vtbl;         // +0x00

    StandardDetectionListener* StandardDetectionListener_scalar_deleting_dtor(int flags);
};

StandardDetectionListener* StandardDetectionListener::StandardDetectionListener_scalar_deleting_dtor(int flags)
{
    vtbl = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_StandardDetectionListener_scalar_deleting_dtor

// @f4 0x140e6b920  bscore/BSTArray.inl:584
namespace ns_BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_Add

// @f4 0x140e6ba30  bscore/BSTArray.inl:602
namespace ns_BSTArray_AttractData_BSScrapArrayAllocator_Add {
// `anonymous_namespace'::AttractData
struct Anonymous_namespace_AttractData {
    Anonymous_namespace_AttractData(const Anonymous_namespace_AttractData& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<`anonymous_namespace'::AttractData, BSScrapArrayAllocator>
struct Anonymous_namespace_AttractDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(Anonymous_namespace_AttractData&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t Anonymous_namespace_AttractDataArrayScrap::Add(Anonymous_namespace_AttractData&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_AttractData));
    new (&static_cast<Anonymous_namespace_AttractData*>(data)[index]) Anonymous_namespace_AttractData(amValue);
    return index;
}
}   // namespace ns_BSTArray_AttractData_BSScrapArrayAllocator_Add

// @f4 0x140e6ba90  bscore/BSTArray.inl:584
namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_Add {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<16> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to 2 pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x18
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_Add(SmallPointerArray* array, void* const& aValue)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_Add

// @f4 0x140e6bb10  bscore/BSTArray.inl:584
namespace ns_BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_Add {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? local : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray {
    BSTSmallArrayHeapAllocator<8> allocator;  // 00
    BSTArrayBase base;                        // 10

    uint32_t BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_Add(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray::BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_Add(const uint32_t& aValue)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_Add

// @f4 0x140e6bb90  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_AnimationSpeedInformationTypes {
// src: reasoned (an entry: a name string, a value and two flags)
struct AnimationStateAdjustment
{
    uint8_t  name[8]; // 0x00
    uint32_t AdjustmentVariable;   // 0x08
    bool     bUseFloat;  // 0x0C
    bool     bIsVariable;  // 0x0D
};

void BSFixedString_ctor_2(void* dest, const void* source); // copies the name string

// src: reasoned
struct List
{
    int32_t          BSTObjectArena_Add_AnimationSpeedInformationTypes_AnimationStateAdjustment_16(const AnimationStateAdjustment& entry);
    AnimationStateAdjustment* BSTObjectArena_Reserve_AnimationSpeedInformationTypes(); // adds an uninitialised slot

    uint8_t  unk00[0x38];
    int32_t  count; // 0x38
};

// Appends a copy of the entry; returns its index.
int32_t List::BSTObjectArena_Add_AnimationSpeedInformationTypes_AnimationStateAdjustment_16(const AnimationStateAdjustment& arElem)
{
    AnimationStateAdjustment* slot = BSTObjectArena_Reserve_AnimationSpeedInformationTypes();
    if (slot)
    {
        BSFixedString_ctor_2(slot->name, arElem.name);
        slot->AdjustmentVariable = arElem.AdjustmentVariable;
        slot->bUseFloat = arElem.bUseFloat;
        slot->bIsVariable = arElem.bIsVariable;
    }
    return count - 1;
}
}   // namespace ns_BSTObjectArena_Add_AnimationSpeedInformationTypes

// @f4 0x140e6bbf0  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_ObjectstoAcquire_AddTail {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode {
    explicit ListNode(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode* next;  // 08

    void BSSimpleList_ObjectstoAcquire_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_ObjectstoAcquire_AddTail(void* const& value, ListNode* (*apAllocateFn)(void* value, void* apArg), void* apArg)
{
    if (value == NULL)
    {
        return;
    }
    ListNode* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (apAllocateFn != NULL)
        {
            node->next = apAllocateFn(value, apArg);
            return;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ListNode), 0, false);
        node->next = memory ? new (memory) ListNode(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace ns_BSSimpleList_ObjectstoAcquire_AddTail

// @f4 0x140e6bcc0  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x140e6bd00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_AnimationStateAdjustment {
struct AnimationSpeedInformationTypes_AnimationStateAdjustment;  // AnimationSpeedInformationTypes::AnimationStateAdjustment

// BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>
struct AnimationSpeedInformationTypes_AnimationStateAdjustmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t AnimationSpeedInformationTypes_AnimationStateAdjustmentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(AnimationSpeedInformationTypes::AnimationStateAdjustment) */);
}
}   // namespace ns_BSTArray_AddUninitialized_AnimationStateAdjustment

// @f4 0x140e6bd40  bscore/BSTArray.inl:731
namespace ns_BSTArray_AttractData_BSScrapArrayAllocator_AddUninitialized {
struct Anonymous_namespace_AttractData;  // `anonymous_namespace'::AttractData
class ScrapHeap;

// BSTArray<`anonymous_namespace'::AttractData, BSScrapArrayAllocator>
struct Anonymous_namespace_AttractDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_AttractDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(`anonymous_namespace'::AttractData) */);
}
}   // namespace ns_BSTArray_AttractData_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140e6bd80  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SubgraphIdentifier {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_SubgraphIdentifier();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_SubgraphIdentifier()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_SubgraphIdentifier

// @f4 0x140e6bdc0  bscore/BSTArray.inl:731
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize4(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x4);
}

// @f4 0x140e6be00  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSKeyword_AITimeStamp {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSKeyword_AITimeStamp(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSKeyword_AITimeStamp

// @f4 0x140e6be60  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_AnimationSpeedInformationTypes {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin_AnimationSpeedInformationTypes(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_AnimationSpeedInformationTypes

// @f4 0x140e6bed0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_Clear {
struct QueuedDialogueType;  // QueuedDialogueType

// BSTArray<QueuedDialogueType*, BSTArrayHeapAllocator>
struct QueuedDialogueTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void QueuedDialogueTypePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_Clear

// @f4 0x140e6bf00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ActorKnowledge {



// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x140e6bf00
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool abFreeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (abFreeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<BSTTuple<uint32_t, NiPointer<ActorKnowledge> >, BSTArrayHeapAllocator>::Clear(bool);
}   // namespace ns_BSTArray_Clear_ActorKnowledge

// @f4 0x140e6bf80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_AnimationStateAdjustment {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_AnimationStateAdjustment(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedString_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_AnimationStateAdjustment

// @f4 0x140e6bff0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_AttractData_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_AttractData_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_AttractData_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_AttractData_BSScrapArrayAllocator_Clear

// @f4 0x140e6c020  bscore/BSTArray.inl:1188
namespace ns_BSTArray_PathingCoverLocation_BSScrapArrayAllocator_Clear {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_PathingCoverLocation_BSScrapArrayAllocator_Clear(int64_t self,char abFreeMemory)

{

  uint64_t *value1;

  uint64_t value2;

  value1 = *(uint64_t **)(self + 8);

  if (value1 != (uint64_t *)0x0) {

    if (*(uint32_t *)(self + 0x18) != 0) {

      value2 = (uint64_t)*(uint32_t *)(self + 0x18);

      do {

        (*reinterpret_cast<const StoredCallback1*>(*value1))((uint64_t)(value1), (uint64_t)(0));

        value1 = value1 + 0xd;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    if (abFreeMemory != '\0') {

      BSScrapArrayAllocator_Deallocate((uint64_t)(self));

    }

    *(uint32_t *)(self + 0x18) = 0;

  }

  return;

}
}   // namespace ns_BSTArray_PathingCoverLocation_BSScrapArrayAllocator_Clear

// @f4 0x140e6c090  bscore/BSTArray.inl:1188
namespace ns_BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_Clear {
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);

struct SmallArray_140e6c090
{
    uint32_t flags;         // 0x00: top bit set = storage is inline
    uint32_t pad04;
    void* storage;          // 0x08 (pointer, or inline storage start)
    uint32_t size;          // 0x10
};

void BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_Clear(SmallArray_140e6c090* self, bool abFreeMemory)
{
    void* data = (self->flags & 0x80000000) ? (void*)&self->storage : self->storage;
    if (data)
    {
        if (abFreeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_Clear

// @f4 0x140e6c0d0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_AnimationSpeedInformationTypes {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item_140e6c0d0 {
    uint64_t a;
    uint64_t b;
    ~Item_140e6c0d0() {
        BSFixedString_dtor(this);
    }
};

struct Page_140e6c0d0 {
    Item_140e6c0d0 items[16];
    Page_140e6c0d0* next;
};

struct ChunkQueue_140e6c0d0 {
    uint64_t unk00;
    Page_140e6c0d0* head;
    Page_140e6c0d0** tailNext;
    Page_140e6c0d0* tail;
    Page_140e6c0d0* freeList;
    Item_140e6c0d0* headPtr;
    Item_140e6c0d0* curItem;
    uint32_t count;

    void PopFrontPage(Page_140e6c0d0* cur, Page_140e6c0d0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued string items and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_140e6c0d0::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item_140e6c0d0();
        Page_140e6c0d0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[16]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page_140e6c0d0* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_AnimationSpeedInformationTypes

// @f4 0x140e6c230  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_AnimationSpeedInformationTypes {
extern "C" void BSFixedString_dtor(void* p);
extern "C" void BSTObjectArena_RemoveHeadPage_AnimationSpeedInformationTypes(void* self, uint8_t flag);

struct Cls_140e6c230 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10[0x20];
    uint64_t unk30;
    int32_t unk38;
};

extern "C" void BSTObjectArena_ClearFront_AnimationSpeedInformationTypes(Cls_140e6c230* self, uint8_t abFreeMemory)
{
    BSFixedString_dtor(reinterpret_cast<void*>(self->unk30));
    uint64_t limit = self->unk08 + 0x100;
    self->unk30 += 0x10;
    if (self->unk30 >= limit) {
        BSTObjectArena_RemoveHeadPage_AnimationSpeedInformationTypes(self, abFreeMemory);
    }
    --self->unk38;
}
}   // namespace ns_BSTObjectArena_ClearFront_AnimationSpeedInformationTypes

// @f4 0x140e6c2c0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_SubgraphIdentifier {
void SubgraphIdentifier_ctor_BSSubGraphDataTypes(void* element);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructDefaultItems_SubgraphIdentifier(ElementArray* object, uint32_t aiStartIndex, uint32_t aiCount)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (current != NULL)
            SubgraphIdentifier_ctor_BSSubGraphDataTypes(current);
        ++current;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_SubgraphIdentifier

// @f4 0x140e6c320  bscore/BSTArray.inl:1313
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ConstructDefaultItems {
void BGSObjectInstance_ctor_TESForm(void* item, uint32_t zero0, uint32_t zero1);

struct Slot_140e6c320
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t unk18;
    uint32_t pad1C;
    uint64_t unk20;
};

struct SlotTable_140e6c320
{
    Slot_140e6c320* slots;
};

void BSTArray_EquippedItem_BSTArrayHeapAllocator_ConstructDefaultItems(SlotTable_140e6c320* table, uint32_t aiStartIndex, uint32_t aiCount)
{
    Slot_140e6c320* slot = &table->slots[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (slot != nullptr)
        {
            BGSObjectInstance_ctor_TESForm(slot, 0, 0);
            slot->unk10 = 0;
            slot->unk18 = -1;
            slot->unk20 = 0;
        }
        ++slot;
    }
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x140e6c3b0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSKeyword_AITimeStamp {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSKeyword_AITimeStamp(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSKeyword_AITimeStamp

// @f4 0x140e6c410  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_ActorKnowledge {
extern "C" long _InterlockedDecrement(long volatile* value);



template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge> >, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x140e6c410
void BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge> >, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTTuple<unsigned int, NiPointer<ActorKnowledge> > Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~Element();
}
}   // namespace ns_BSTArray_DestructItems_ActorKnowledge

// @f4 0x140e6c460  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_AnimationSpeedInformationTypes {
void BSFixedString_dtor(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_DestructItems_AnimationSpeedInformationTypes(Owner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* entry = &owner->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSFixedString_dtor(entry);
        ++entry;
    }
}
}   // namespace ns_BSTArray_DestructItems_AnimationSpeedInformationTypes

// @f4 0x140e6c4b0  bscore/BSTArray.inl:1452
struct Item_140e6c4b0 {
    virtual void unk00(int flags);
    uint8_t unk08[0x68 - 8];
};

struct Owner_140e6c4b0 {
    uint64_t field00;
    Item_140e6c4b0* items;
};

void BSTArray_PathingCoverLocation_BSScrapArrayAllocator_DestructItems(Owner_140e6c4b0* owner, uint32_t index, uint32_t count)
{
    Item_140e6c4b0* item = owner->items + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        item->unk00(0);
        ++item;
    }
}

// @f4 0x140e6c500  game/ai/detection/DetectionListener.h:31
class DetectionListener;

// src: RTTI (slot 3 of DetectionListener's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void DetectionListener_DetectionListenerAdded(DetectionListener* object)
{
}

// @f4 0x140e6c510  game/ai/AIProcess_High.cpp:492
namespace ns_StandardDetectionListener_DetectionListenerAdded {
// Virtual function slot 3 of the standard detection listener (RTTI): raises the
// "detected" bit at +0x48 of the listener it is handed.
// src: RTTI

class StandardDetectionListener
{
public:
    virtual void slot00();
    virtual void DeleteThis();
    virtual void DetectionUpdated();
    virtual void MarkDetected(void* listener);
};

void StandardDetectionListener::MarkDetected(void* apKnowledge)
{
    unsigned int* state = static_cast<unsigned int*>(apKnowledge);
    state[0x48 / 4] |= 2;
}
}   // namespace ns_StandardDetectionListener_DetectionListenerAdded

// @f4 0x140e6c520  game/ai/AIProcess_High.cpp:493
namespace ns_StandardDetectionListener_DetectionListenerRemoved {
// Virtual function slot 3 of the standard detection listener (RTTI): clears the
// "detected" bit at +0x48 of the listener it is handed.
// src: RTTI

class StandardDetectionListener
{
public:
    virtual void slot00();
    virtual void DeleteThis();
    virtual void DetectionUpdated();
    virtual void ClearDetected(void* listener);
};

void StandardDetectionListener::ClearDetected(void* apKnowledge)
{
    unsigned int* state = static_cast<unsigned int*>(apKnowledge);
    state[0x48 / 4] &= 0xfffffffd;
}
}   // namespace ns_StandardDetectionListener_DetectionListenerRemoved

// @f4 0x140e6c530  game/ai/AIProcess_High.cpp:478
namespace ns_StandardDetectionListener_DetectionUpdated {
class DetectionState
{
public:
    virtual void unknown000();
    virtual void DeleteThis();

    long m_uiRefCount;
    uint8_t unknown00C[0x40];
    int16_t DetectionLevel_sVisualLevel;
    int16_t DetectionLevel_sSoundLevel;
};

struct ActorKnowledge
{
    uint8_t unknown000[0x28];
    DetectionState* spDetectionState;
};

bool HandleDetection(ActorKnowledge* holder);

int StandardDetectionListener_DetectionUpdated(void* context, ActorKnowledge* apKnowledge)
{
    DetectionState* object = apKnowledge->spDetectionState;
    int result = 3;
    if (object != NULL)
    {
        _InterlockedIncrement(&object->m_uiRefCount);
        int16_t value = object->DetectionLevel_sSoundLevel;
        if (object->DetectionLevel_sVisualLevel > value)
            value = object->DetectionLevel_sVisualLevel;
        if (value >= 0)
        {
            if (!HandleDetection(apKnowledge))
                result = 0;
        }
        if (_InterlockedDecrement(&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }
    return result;
}
}   // namespace ns_StandardDetectionListener_DetectionUpdated

// @f4 0x140e6c590  game/ai/AIProcess_High.cpp:7520
extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueActorHeadPostLoad(void*, void*);

void AIProcess_PendingActorHeadData_DoOnTaskFinished(void* apArg1)
{
    TaskQueueInterface_QueueActorHeadPostLoad(TaskQueueInterface_pInstance, apArg1);
}

// @f4 0x140e6c5a0  bscore/BSTObjectArena.h:535
struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_End_AnimationSpeedInformationTypes() const;
};

Position PagedBuffer::BSTObjectArena_End_AnimationSpeedInformationTypes() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}

// @f4 0x140e6c5e0  game/ai/AIProcess.h:789
// Does nothing (an empty override or callback).
void AIProcess_EndMoveMessage()
{
}

// @f4 0x140e6c5f0  shared/ai/Package.h:256
struct Object_140e6c5f0
{
    bool TESPackage_FlyGetUseHeightOffset() const;

    uint8_t unk00[0x2A];
    uint16_t unkBits : 12; // 0x2A
    uint16_t flag : 1;    // bit 12
};

// Returns flag bit 12.
bool Object_140e6c5f0::TESPackage_FlyGetUseHeightOffset() const
{
    return flag;
}

// @f4 0x140e6c600  bscore/BSTArray.inl:481
// BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_140e6c600 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_GetAt(uint32_t a_index);
};

uint64_t* Object_140e6c600::BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_GetAt(uint32_t a_index)
{
    return &data[a_index];
}

// @f4 0x140e6c610  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BGSKeyword_AITimeStamp {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BGSKeyword_AITimeStamp(void*);

void BSTHashMapBase_GetAt_BGSKeyword_AITimeStamp(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BGSKeyword_AITimeStamp(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSKeyword_AITimeStamp

// @f4 0x140e6c620  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSKeyword_AITimeStamp_AIProcess_High_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSKeyword_AITimeStamp_AIProcess_High_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSKeyword_AITimeStamp_AIProcess_High_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSKeyword_AITimeStamp_AIProcess_High_2

// @f4 0x140e6c680  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSKeyword_AITimeStamp {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_BGSKeyword_AITimeStamp(uint8_t* self, const uint64_t* aKey, uint32_t* aValue) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *aKey;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSKeyword_AITimeStamp

// @f4 0x140e6c740  shared/tesforms/character/TESRace.h:928
namespace ns_TESRace_GetChatterMaxValue {
// src: RTTI (class key)
class TESRace;

// Two values kept together in the chatter range table.  src: reasoned (8 bytes, copied whole)
struct ChatterRange {
    float minValue;
    float maxValue;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the chatter-range hash table.  src: reasoned (key, value, next: 24 bytes)
struct ChatterRangeEntry {
    const TESRace* key;
    ChatterRange value;
    ChatterRangeEntry* next;
};

// A hash table from race to chatter range.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct ChatterRangeMap {
    ChatterRangeEntry* Find(const TESRace* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        ChatterRangeEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ChatterRangeEntry* sentinel;
    uint64_t pad20;
    ChatterRangeEntry* entries;
};

// The chatter range of each race.  src: reasoned (read by GetChatterMaxValue)
extern ChatterRangeMap TESRace_AllIdleChatterMinMaxMap;

// src: RTTI
class TESRace {
public:
    float GetChatterMaxValue() const;
};

// The largest chatter value of this race, or 0.  src: modding community (Buffout 4 PDB)
float TESRace::GetChatterMaxValue() const
{
    float result = 0.0f;
    ChatterRangeEntry* entry = TESRace_AllIdleChatterMinMaxMap.Find(this);
    if (entry) {
        ChatterRange chatterdata = entry->value;
        result = chatterdata.maxValue;
    }
    return result;
}
}   // namespace ns_TESRace_GetChatterMaxValue

// @f4 0x140e6c7d0  shared/tesforms/character/TESRace.h:921
namespace ns_TESRace_GetChatterMinValue {
// src: RTTI (class key)
class TESRace;

// Two values kept together in the chatter range table.  src: reasoned (8 bytes, copied whole)
struct ChatterRange {
    float minValue;
    float maxValue;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the chatter-range hash table.  src: reasoned (key, value, next: 24 bytes)
struct ChatterRangeEntry {
    const TESRace* key;
    ChatterRange value;
    ChatterRangeEntry* next;
};

// A hash table from race to chatter range.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct ChatterRangeMap {
    ChatterRangeEntry* Find(const TESRace* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        ChatterRangeEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ChatterRangeEntry* sentinel;
    uint64_t pad20;
    ChatterRangeEntry* entries;
};

// The chatter range of each race.  src: reasoned (read by GetChatterMinValue)
extern ChatterRangeMap TESRace_AllIdleChatterMinMaxMap;

// src: RTTI
class TESRace {
public:
    float GetChatterMinValue() const;
};

// The smallest chatter value of this race, or 0.  src: modding community (Buffout 4 PDB)
float TESRace::GetChatterMinValue() const
{
    float result = 0.0f;
    ChatterRangeEntry* entry = TESRace_AllIdleChatterMinMaxMap.Find(this);
    if (entry) {
        ChatterRange chatterdata = entry->value;
        result = chatterdata.minValue;
    }
    return result;
}
}   // namespace ns_TESRace_GetChatterMinValue

// @f4 0x140e6c910  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSKeyword_AITimeStamp {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_BGSKeyword_AITimeStamp(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSKeyword_AITimeStamp(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSKeyword_AITimeStamp

// @f4 0x140e6cb00  bscore/BSTArray.inl:1486
namespace ns_BSTArray_AttractData_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_AttractData_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_AttractData_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_AttractData_BSScrapArrayAllocator_InitialReserve

// @f4 0x140e6cb40  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_MarkerData {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_MarkerData(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_MarkerData(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 40);
}
}   // namespace ns_BSTArray_InitialReserve_MarkerData

// @f4 0x140e6cba0  bscore/BSTArray.inl:745
namespace ns_BSTArray_Insert_ActorKnowledge {
// addr: 0x140e6cba0
// src: PC_PDB_2019 0x140e6cba0
// src: public symbol name BSTArray<BSTTuple<unsigned int,NiPointer<ActorKnowledge> > >::Insert

// BSTArrayBase::InsertUninitialized
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);


struct ActorKnowledgePtr_140e6cba0
{
    ActorKnowledgePtr_140e6cba0(const ActorKnowledgePtr_140e6cba0& rhs)
    {
        ptr = rhs.ptr;
        ActorKnowledge* p = rhs.ptr;
        if (p)
            _InterlockedIncrement(&p->m_uiRefCount);
        ptr = p;
    }

    ActorKnowledge* ptr;
};

struct ActorKnowledgeTuple_140e6cba0
{
    uint32_t first;
    ActorKnowledgePtr_140e6cba0 second;
};

// inline forwarder for the uninitialized-slot insert
inline bool InsertUninit_140e6cba0(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, void* d, uint32_t c, uint32_t i, uint32_t sz)
{
    return BSTArrayBase_InsertUninitialized(self, f, d, c, i, sz);
}

struct ActorKnowledgeArray_140e6cba0
{
    bool BSTArray_Insert_ActorKnowledge(uint32_t aiIndex, const ActorKnowledgeTuple_140e6cba0& aValue);

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

bool ActorKnowledgeArray_140e6cba0::BSTArray_Insert_ActorKnowledge(uint32_t aiIndex, const ActorKnowledgeTuple_140e6cba0& aValue)
{
    bool inserted = InsertUninit_140e6cba0(&base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&alloc), alloc.data, alloc.capacity, aiIndex, sizeof(ActorKnowledgeTuple_140e6cba0));
    if (inserted)
        new (&((ActorKnowledgeTuple_140e6cba0*)alloc.data)[aiIndex]) ActorKnowledgeTuple_140e6cba0(aValue);
    return inserted;
}
}   // namespace ns_BSTArray_Insert_ActorKnowledge

// @f4 0x140e6cc30  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_ActorKnowledge {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_ActorKnowledge(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_ActorKnowledge(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 16);
}
}   // namespace ns_BSTArray_InsertUninitialized_ActorKnowledge

// @f4 0x140e6ccb0  bspathfinding/BSPathingLocation.h:137
namespace ns_BSPathingLocation_IsLoaded {
// Answers a yes/no question.  src: reasoned name
struct BSPathingCell {
    virtual void Unknown00();
    virtual void GetType();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsEqual();
    virtual void GetSpace();
    virtual void GetBhkWorld();
    virtual void QValid();
    virtual void QAttached();
    virtual bool Check() = 0;  // vtable +0x50
};

// An object with an optional part at +0x20.  src: reasoned name
struct BSPathingLocation {
    char unknown000[0x20];
    BSPathingCell* part;

    bool BSPathingLocation_IsLoaded() const;
};

// True when there is a part and it says yes.
bool BSPathingLocation::BSPathingLocation_IsLoaded() const
{
    return part && part->Check();
}
}   // namespace ns_BSPathingLocation_IsLoaded

// @f4 0x140e6cd90  bscore/BSTArray.inl:1478
namespace ns_BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_MoveItems {
struct QueuedDialogueType;  // QueuedDialogueType

// BSTArray<QueuedDialogueType*, BSTArrayHeapAllocator>
struct QueuedDialogueTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void QueuedDialogueTypePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(QueuedDialogueType*));
}
}   // namespace ns_BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_MoveItems

// @f4 0x140e6cdc0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ActorKnowledge {
struct BSTTupleUintNiPointerActorKnowledge;  // BSTTuple<uint,NiPointer<ActorKnowledge>>

// BSTArray<BSTTuple<uint,NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>
struct BSTTupleUintNiPointerActorKnowledgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleUintNiPointerActorKnowledgeArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BSTTuple<uint,NiPointer<ActorKnowledge>>) */);
}
}   // namespace ns_BSTArray_MoveItems_ActorKnowledge

// @f4 0x140e6cdf0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSKeyword_AITimeStamp {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSKeyword_AITimeStamp()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSKeyword_AITimeStamp

// @f4 0x140e6ce00  bscore/BSTObjectArena.h:66
// src: reasoned - address of subobject at 0x100
void* BSTObjectArena_PageEnd_AnimationSpeedInformationTypes(void* self)
{
    return (char*)self + 0x100;
}

// @f4 0x140e6ce10  bscore/BSTObjectArena.h:68
// src: reasoned - address of subobject at 0x100
void* BSTObjectArena_PageEndT_AnimationSpeedInformationTypes(void* self)
{
    return (char*)self + 0x100;
}

// @f4 0x140e6d270  game/ai/AIProcess_High.cpp:1505
uint64_t ProcessLists_ForHighProcessArray_RandomDialogueStoryEventProcessor(uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_ProcessLists;

uint32_t RandomDialogueStoryEventProcessor_ProcessEvent(uint64_t self, uint64_t arEvt)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint8_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arEvt);
    const uint64_t value2 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    localState1.value1 = value1;
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arEvt + 0x4);
    localState1.value2 = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    if (value2 == 0) {
        return 0;
    }
    ProcessLists_ForHighProcessArray_RandomDialogueStoryEventProcessor(value2, reinterpret_cast<uintptr_t>(&localState1));
    return 0;
}

// @f4 0x140e6d370  shared/ai/ActorValue.h:221
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlotF0() {
    return BSTSingletonImplicit_ActorValue_QInstance()[30];
}

// @f4 0x140e6d390  shared/ai/ActorValue.h:220
namespace ns_ActorValue_QIDLE_CHATTER_TIME_MIN {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlotE8() {
    return BSTSingletonImplicit_ActorValue_QInstance()[29];
}
}   // namespace ns_ActorValue_QIDLE_CHATTER_TIME_MIN

// @f4 0x140e6d510  bspathfinding/MovementDefines.h:268
namespace ns_Movement_TypeData_QValid {
uint32_t BSFixedString_QLength();

bool Movement_TypeData_QValid()
{
    return BSFixedString_QLength() != 0;
}
}   // namespace ns_Movement_TypeData_QValid

// @f4 0x140e6d580  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSKeyword_AITimeStamp {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSKeyword_AITimeStamp_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSKeyword_AITimeStamp();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSKeyword_AITimeStamp() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSKeyword_AITimeStamp_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSKeyword_AITimeStamp

// @f4 0x140e6d710  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_Crime_Remove {
struct ListNode {
    void* item;
    ListNode* next;
};

void BSSimpleList_Crime_dtor(ListNode* node);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

typedef void (*NodeCallback)(ListNode* node, void* context);

// Removes the first node holding the given item from a singly linked list whose head node is embedded.
void BSSimpleList_Crime_Remove(ListNode* list, void** itemPointer, NodeCallback apDeallocateFn, void* apArg)
{
    void* item = *itemPointer;
    if (item == 0)
        return;
    ListNode* second = list->next;
    if (second == 0 && list->item == 0)
        return;
    ListNode* previous = list;
    ListNode* node = list;
    do {
        if (node->item == item)
            break;
        previous = node;
        node = node->next;
    } while (node);
    if (node == 0)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (apDeallocateFn) {
                apDeallocateFn(second, apArg);
                return;
            }
            BSSimpleList_Crime_dtor(second);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
        } else {
            list->item = 0;
        }    } else {
        previous->next = node->next;
        node->next = 0;
        if (apDeallocateFn) {
            apDeallocateFn(node, apArg);
            return;
        }
        BSSimpleList_Crime_dtor(node);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
}
}   // namespace ns_BSSimpleList_Crime_Remove

// @f4 0x140e6d840  bscore/BSTArray.inl:1040
void BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x140e6d8a0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_ActorKnowledge {
extern "C" long _InterlockedDecrement(long volatile* value);



template <class K, class V>
struct BSTTuple {
    K first;
    V second;
};
typedef BSTTuple<unsigned, NiPointer<ActorKnowledge>> KnowledgeEntry;
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<KnowledgeEntry, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140e6d8a0
void BSTArray<KnowledgeEntry, BSTArrayHeapAllocator>::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef KnowledgeEntry Item;
    if (aiHowMany == size) {
        Item* item = static_cast<Item*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~Item();
            size = 0;
        }
    } else {
        Item* item = static_cast<Item*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~Item();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(Item));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_ActorKnowledge

// @f4 0x140e6d990  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_ActorKnowledge {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator BSTArray_RemoveAt_uint(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void BSTArray_Remove_ActorKnowledge(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::BSTArray_RemoveAt_uint(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    BSTArray_Remove_ActorKnowledge(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_RemoveAt_ActorKnowledge

// @f4 0x140e6da00  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSTTuple_NiPointer_ActorKnowledge_BSTArrayIterator {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator BSTArray_RemoveFast_BSTTuple_NiPointer_ActorKnowledge_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void BSTArray_RemoveFast_BSTTuple_uint_NiPointer_ActorKnowledge(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::BSTArray_RemoveFast_BSTTuple_NiPointer_ActorKnowledge_BSTArrayIterator(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    BSTArray_RemoveFast_BSTTuple_uint_NiPointer_ActorKnowledge(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_NiPointer_ActorKnowledge_BSTArrayIterator

// @f4 0x140e6da70  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTTuple_uint_NiPointer_ActorKnowledge {
extern "C" long _InterlockedDecrement(long volatile* value);



template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};
typedef BSTTuple<unsigned int, NiPointer<ActorKnowledge> > KnowledgeEntry;

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<KnowledgeEntry, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140e6da70
void BSTArray<KnowledgeEntry, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef KnowledgeEntry Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_uint_NiPointer_ActorKnowledge

// @f4 0x140e6db20  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_AnimationSpeedInformationTypes {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_AnimationSpeedInformationTypes(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_AnimationSpeedInformationTypes

// @f4 0x140e6dba0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_AnimationSpeedInformationTypes {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x100];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_AnimationSpeedInformationTypes(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x100) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x108);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_AnimationSpeedInformationTypes

// @f4 0x140e6dc80  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_AnimationStateAdjustment {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_AnimationSpeedInformationTypes(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_AnimationSpeedInformationTypes(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_SetAllocSize_AnimationStateAdjustment

// @f4 0x140e6dcc0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_SetAllocSize {
struct SubgraphIdentifier;  // SubgraphIdentifier

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>
struct SubgraphIdentifierArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void SubgraphIdentifierArraySmall16::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 8  /* sizeof(SubgraphIdentifier) */);
}
}   // namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_SetAllocSize

// @f4 0x140e6dd10  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_AITimeStamp_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSKeyword_AITimeStamp(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSKeyword_AITimeStamp_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSKeyword_AITimeStamp(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_AITimeStamp_BSTScatterTableHeapAllocator

// @f4 0x140e6de60  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeyword_AITimeStamp_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSKeyword_AITimeStamp_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSKeyword_AITimeStamp(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSKeyword_AITimeStamp_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSKeyword_AITimeStamp_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSKeyword_AITimeStamp(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeyword_AITimeStamp_BSTScatterTableHeapAllocator

// @f4 0x140e6dfd0  bscore/BSTArray.inl:380
namespace ns_BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_SetSize

// @f4 0x140e6e060  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_ActorKnowledge {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class CombatCoverSearchDebugData
{
public:
    virtual ~CombatCoverSearchDebugData();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject && AtomicDecrement(&pObject->m_uiRefCount) == 0)
            pObject->DeleteThis();
    }

    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void BSTArray_DestructItems_ActorKnowledge(void*, uint32_t, uint32_t);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* p = (T*)data + index;
        if (count) {
            size_t i = count;
            do {
                new (p) T;
                ++p;
            } while (--i);
        }
    }
    void DestructItems(uint32_t index, uint32_t count);
};

typedef BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> > DebugDataEntry;

template <>
bool BSTArray<DebugDataEntry, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            DebugDataEntry* it = (DebugDataEntry*)data;
            uint32_t n = size;
            if (n) {
                size_t i = n;
                do {
                    it->~DebugDataEntry();
                    ++it;
                } while (--i);
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(DebugDataEntry));
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(DebugDataEntry));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            BSTArray_DestructItems_ActorKnowledge(this, aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_SetSize_ActorKnowledge

// @f4 0x140e6e190  bscore/BSTArray.inl:380
namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_SetSize {
class BSTSmallArrayHeapAllocatorCore
{
public:
    bool Allocate(uint32_t aiCount, uint32_t aiItemSize, uint32_t aiLocalSize);
    bool Reallocate(uint32_t aiNewCount, uint32_t aiOldCount, uint32_t aiFront, uint32_t aiBack, uint32_t aiItemSize, uint32_t aiLocalSize);

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    uint32_t pad04;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetData() { return uiUsingInternalBuffer ? (void*)&buffer : buffer; }

    union
    {
        void* buffer;
        char local[N];
    };
};


template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    void ConstructDefaultItems(uint32_t aiStart, uint32_t aiCount);
};

// src: PC_PDB_2019 0x140e6e190
template <>
bool BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> >::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        if (GetData())
            size = 0;
    }
    else if (aiNewSize == size)
    {
        result = true;
    }
    else
    {
        uint32_t capacity = uiAllocSize;
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                result = Allocate(aiNewSize, sizeof(SubgraphIdentifier), 16);
            else
                result = Reallocate(aiNewSize, size, 0, 0, sizeof(SubgraphIdentifier), 16);
            if (result)
                ConstructDefaultItems(size, aiNewSize - size);
        }
        else if (aiNewSize >= size)
        {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (result)
        size = aiNewSize;
    return result;
}
}   // namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_SetSize

// @f4 0x140e6e250  bscore/BSTArray.inl:380
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_SetSize {
// addr: 0x140e6e250

// src: PC_PDB_2019 0x140e6e250
// src: reasoned from the shipped executable
// SetSize of the equipped-item array.
void BSTArray_EquippedItem_BSTArrayHeapAllocator_ConstructDefaultItems(void* self, uint32_t auiStart, uint32_t auiCount);     // ConstructDefaultItems
void BSTArray_EquippedItem_BSTArrayHeapAllocator_DestructItems(void* self, uint32_t auiStart, uint32_t auiCount);
bool BSTArrayHeapAllocator_Allocate(void* self, uint32_t auiCount, uint32_t auiItemSize);  // BSTArrayHeapAllocator::Allocate
bool BSTArrayHeapAllocator_Reallocate(void* self, uint32_t auiMinCount, uint32_t auiFrontCount, uint32_t auiShiftCount,
                   uint32_t auiBackCount, uint32_t auiItemSize);         // BSTArrayHeapAllocator::Reallocate


// The reference-counted form that releases itself through its own virtual call.
class EquippedItemData
{
public:
    virtual void Unused00();
    virtual void DeleteThis();  // 0x08

    long m_uiRefCount;             // 0x08
};

// A counted pointer to an owned object; the last reference deletes it.
class EquipOwningPointer
{
public:
    void DecRefCount()
    {
        TBO_InstanceData* pObject = m_pObject;
        if (pObject != NULL)
        {
            long lNewCount = _InterlockedDecrement(&pObject->uiRefCount);
            if (lNewCount == 0)
                delete pObject;
        }
    }

    TBO_InstanceData* m_pObject;
};

// A counted pointer to a shared instance; the last reference lets the instance go.
class EquipInstancePointer
{
public:
    void DecRefCount()
    {
        EquippedItemData* pObject = m_pObject;
        if (pObject != NULL)
        {
            long lNewCount = _InterlockedDecrement(&pObject->m_uiRefCount);
            if (lNewCount == 0)
                pObject->DeleteThis();
        }
    }

    EquippedItemData* m_pObject;
};

// One thing an actor can have equipped.  Only the two counted pointers own a reference.
class EquippedItem
{
public:
    void Destroy()
    {
        pInstance.DecRefCount();
        pOwner.DecRefCount();
    }

    uint32_t uiUnk00;               // 0x00
    uint32_t uiUnk04;               // 0x04
    EquipOwningPointer pOwner;      // 0x08
    uint32_t uiUnk10;               // 0x10
    uint32_t uiUnk14;               // 0x14
    uint32_t uiUnk18;               // 0x18
    uint32_t uiUnk1C;               // 0x1C
    EquipInstancePointer pInstance; // 0x20
};

class EquippedArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool BSTArray_EquippedItem_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize);

    __forceinline void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        EquippedItem* pItem = static_cast<EquippedItem*>(data) + aiStartIndex;
        if (aiCount == 0)
            return;
        size_t uiLeft = aiCount;
        do
        {
            pItem->Destroy();
            ++pItem;
        } while (--uiLeft);
    }

};

bool EquippedArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize)
{
    bool bResult = true;

    if (aiNewSize == 0)
    {
        if (data != NULL)
        {
            DestructItems(0, size);
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(EquippedItem));
            else
                bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(EquippedItem));

            if (bResult)
                BSTArray_EquippedItem_BSTArrayHeapAllocator_ConstructDefaultItems(this, size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            BSTArray_EquippedItem_BSTArrayHeapAllocator_DestructItems(this, aiNewSize, size - aiNewSize);
        }
        else
        {
            BSTArray_EquippedItem_BSTArrayHeapAllocator_ConstructDefaultItems(this, size, aiNewSize - size);
        }
    }

    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_SetSize

// @f4 0x140e6e3d0  game/ai/Actor.h:1323
namespace ns_Actor_ShouldAIProcessActor {
struct Actor;

struct Actor
{
	char pad00[0x10];
	unsigned int iFormFlags;
	char pad14[0x2bc];
	unsigned int m_uFlags;
	char pad2d4[0x2c];
	unsigned __int64 pCurrentProcess;
    unsigned char ShouldAIProcessActor();
};

unsigned char Actor::ShouldAIProcessActor()
{
	unsigned int u2d02 = m_uFlags;
	if (!((unsigned char)(u2d02 >> 9) & 1))
	{
	unsigned int v1 = iFormFlags >> 0x15;
	if (!((unsigned char)(v1) & 1))
	{
	if (((unsigned char)(u2d02 >> 1) & 1))
	{
	if (pCurrentProcess)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_Actor_ShouldAIProcessActor

// @f4 0x140e6e400  bscore/BSTArray.inl:1300
namespace ns_BSTArray_Swap_NiPointer {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_Swap_NiPointer(RecordArray* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + aiIndex1, object->elements + aiIndex2, &result, sizeof(Record16));
}
}   // namespace ns_BSTArray_Swap_NiPointer

// @f4 0x140e6e470  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_Swap_uint {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_Swap_uint(Arg* apItem1, Arg* apItem2)
{
    Scratch tempBuffer;
    BSTArrayInternal_SwapElements(apItem1, apItem2, &tempBuffer, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_Swap_uint

// @f4 0x140e6e550  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_AnimationSpeedInformationTypes {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin_AnimationSpeedInformationTypes(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_begin_AnimationSpeedInformationTypes

// @f4 0x142aa7f10  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AIProcess_High {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AIProcess_High();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AIProcess_High() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AIProcess_High);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AIProcess_High

// @f4 0x142aa7f40  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_AIProcess_High()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aa7f50  bscore/BSTScatterTable.h:163
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142aa7fa0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AIProcess_High {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AIProcess_High();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AIProcess_High()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AIProcess_High);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AIProcess_High

// @f4 0x142aa7fb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AIProcess_High {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AIProcess_High();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AIProcess_High()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AIProcess_High);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AIProcess_High

// @f4 0x142aa7fc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AIProcess_High {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AIProcess_High();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AIProcess_High()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AIProcess_High);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AIProcess_High

// @f4 0x142aa7fd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AIProcess_High {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AIProcess_High();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AIProcess_High()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AIProcess_High);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AIProcess_High

// @f4 0x142aa7fe0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AIProcess_High {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AIProcess_High();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AIProcess_High()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AIProcess_High);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AIProcess_High

// @f4 0x142aa7ff0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AIProcess_High {
// At-exit destructor of a global.
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AIProcess_High();
// atexit
int atexit_atonexit(void (*function)());

// Static initializer: schedule the destructor of a global that needs no dynamic construction.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AIProcess_High()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AIProcess_High);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AIProcess_High

// @f4 0x142aa8000  shared/ai/BGSProcedure.h:361
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_AIProcess_High();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_AIProcess_High()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_AIProcess_High);
}

// @f4 0x142aa8020  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_AIProcess_High {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_AIProcess_High();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_AIProcess_High()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_AIProcess_High);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_AIProcess_High

// @f4 0x142aa8040  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_AIProcess_High {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_AIProcess_High();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_AIProcess_High()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_AIProcess_High);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_AIProcess_High

// @f4 0x142aa8060  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_AIProcess_High {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureSandboxExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_AIProcess_High();

void init_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_AIProcess_High()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureSandboxExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_AIProcess_High);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_AIProcess_High

// @f4 0x142aa8080  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_AIProcess_High {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_AIProcess_High();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_AIProcess_High()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_AIProcess_High);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_AIProcess_High

// @f4 0x142aa80a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_AIProcess_High {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_AIProcess_High();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_AIProcess_High()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_AIProcess_High);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_AIProcess_High

// @f4 0x142aa80c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_AIProcess_High {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_AIProcess_High();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_AIProcess_High()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_AIProcess_High);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_AIProcess_High

// @f4 0x142aa80e0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_AIProcess_High {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_AIProcess_High();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_AIProcess_High()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_AIProcess_High);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_AIProcess_High

// @f4 0x142aa8100  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_AIProcess_High {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_AIProcess_High();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_AIProcess_High()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_AIProcess_High);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_AIProcess_High

// @f4 0x142aa8120  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_AIProcess_High {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_AIProcess_High();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_AIProcess_High()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_AIProcess_High);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_AIProcess_High

// @f4 0x142aa8140  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_AIProcess_High {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_AIProcess_High();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_AIProcess_High()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_AIProcess_High);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_AIProcess_High

// @f4 0x142aa8160  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_AIProcess_High {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_AIProcess_High();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_AIProcess_High()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_AIProcess_High);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_AIProcess_High

// @f4 0x142aa8180  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_AIProcess_High {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_AIProcess_High();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_AIProcess_High()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_AIProcess_High);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_AIProcess_High

// @f4 0x142aa81a0  game/ai/AIProcess_High.cpp:557
namespace ns_init_AttractionKeywordDelayMap {
// At-exit destructor of a global.
void atexit_AttractionKeywordDelayMap();
// atexit
int atexit_atonexit(void (*function)());

// Static initializer: schedule the destructor of a global that needs no dynamic construction.
void init_AttractionKeywordDelayMap()
{
    atexit_atonexit(atexit_AttractionKeywordDelayMap);
}
}   // namespace ns_init_AttractionKeywordDelayMap

// @f4 0x142aa81b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_AIProcess_High {
extern float DEG_1_AIProcess_High;
extern float real_41700000;
extern float DEG_15_AIProcess_High;

void init_DEG_15_AIProcess_High()
{
	DEG_15_AIProcess_High = real_41700000 * DEG_1_AIProcess_High;
}
}   // namespace ns_init_DEG_15_AIProcess_High

// @f4 0x142aa81d0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_AIProcess_High {
extern float DEG_TO_RAD_AIProcess_High;
extern float DEG_1_AIProcess_High;

void init_DEG_1_AIProcess_High()
{
    DEG_1_AIProcess_High = DEG_TO_RAD_AIProcess_High;
}
}   // namespace ns_init_DEG_1_AIProcess_High

// @f4 0x142aa81f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AIProcess_High[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AIProcess_High()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AIProcess_High, 0);
}

// @f4 0x142aa8200  game/ai/AIProcess_High.cpp:8660
extern int PendingLock_uiLockCount;

void init_PendingLock()
{
    PendingLock_uiLockCount = 0;
}

// @f4 0x142aa8210  game/ai/AIProcess_High.cpp:8670
namespace ns_init_PendingTrackStaticDataA {
struct PendingTrack {
    char data[0x20];
};
extern PendingTrack PendingTrackStaticDataA[32];
void PendingTrack_ctor(PendingTrack* entry);

// Constructs each of the 32 entries of the table at 0x145ac7520.
void init_PendingTrackStaticDataA()
{
    PendingTrack* entry = PendingTrackStaticDataA;
    int count = 31;
    do {
        PendingTrack_ctor(entry);
        ++entry;
    } while (--count >= 0);
}
}   // namespace ns_init_PendingTrackStaticDataA

// @f4 0x142aa8250  game/ai/AIProcess_High.cpp:391
namespace ns_init_PlayerEyeSwapUV {
extern void* PlayerEyeSwapUV;
extern void* NiPoint2_ZERO;

void* init_PlayerEyeSwapUV()
{
    PlayerEyeSwapUV = NiPoint2_ZERO;
    return NiPoint2_ZERO;
}
}   // namespace ns_init_PlayerEyeSwapUV

// @f4 0x142aa8260  game/ai/AIProcess_High.cpp:1436
namespace ns_init_PlayerPerspectiveHandler {
extern unsigned char PlayerPerspectiveHandler[];
void FirstThirdPersonSwitch_RegisterForEvent(void*);
void atexit_atonexit(void (*)());
void atexit_PlayerPerspectiveHandler();

void init_PlayerPerspectiveHandler()
{
    FirstThirdPersonSwitch_RegisterForEvent(PlayerPerspectiveHandler);
    atexit_atonexit(atexit_PlayerPerspectiveHandler);
}
}   // namespace ns_init_PlayerPerspectiveHandler

// @f4 0x142aa82e0  game/ai/AIProcess_High.cpp:1517
namespace ns_init_eventProcessor {
void atexit_eventProcessor();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object eventProcessor is statically initialised with the `anonymous namespace'::RandomDialogueStoryEventProcessor vtable)
// Registers the exit-time destructor of that `anonymous namespace'::RandomDialogueStoryEventProcessor object.
int RegisterExitDestructor_RandomDialogueStoryEventProcessor()
{
    return atexit_atonexit(atexit_eventProcessor);
}
}   // namespace ns_init_eventProcessor

// @f4 0x142aa8360  bshavok/bhkconvert.h:58
// Ratio of two globals stored into a third global (leaf function).
extern "C" {
extern float real_3f800000;
extern float fHk2BSScaleSC_AIProcess_High;
extern float fBS2HkScaleSC_AIProcess_High;
}

void init_bhkConvert_fBS2HkScaleSC_AIProcess_High()
{
    fBS2HkScaleSC_AIProcess_High = real_3f800000 / fHk2BSScaleSC_AIProcess_High;
}

// @f4 0x142aa83f0  game/ai/AIProcess_High.cpp:341
namespace ns_init_fFlightLandingSearchStartDist {
struct Object;

struct Object
{
    virtual void unk0();
    virtual void Add(void*);
};

extern Object* SettingT_INISettingCollection_pCollection;
extern __declspec(thread) int etMemContextS;
extern float fFlightLandingSearchStartDist_uValue_str;
extern unsigned char fFlightLandingSearchStartDist[];
void SettingT_INISettingCollection_InitCollection();
void atexit_atonexit(void (*)());
void atexit_fFlightLandingSearchStartDist();

void init_fFlightLandingSearchStartDist()
{
    fFlightLandingSearchStartDist_uValue_str = 4096.0f;
    int value = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(fFlightLandingSearchStartDist);
    etMemContextS = value;
    atexit_atonexit(atexit_fFlightLandingSearchStartDist);
}
}   // namespace ns_init_fFlightLandingSearchStartDist

// @f4 0x142aa84e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AIProcess_High {
extern float DEG_15_AIProcess_High;
extern float fMaxAngleToConsiderForwardC_AIProcess_High;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_AIProcess_High()
{
    fMaxAngleToConsiderForwardC_AIProcess_High = DEG_15_AIProcess_High;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AIProcess_High

// @f4 0x142aa8500  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AIProcess_High {
extern float DEG_15_AIProcess_High;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AIProcess_High;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AIProcess_High()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AIProcess_High = DEG_15_AIProcess_High;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AIProcess_High

// @f4 0x142aa86e0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_AIProcess_High {
extern float DEG_1_AIProcess_High;
extern float fSmallAngleS_AIProcess_High;

void init_Movement_Constants_fSmallAngleS_AIProcess_High()
{
    fSmallAngleS_AIProcess_High = DEG_1_AIProcess_High;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_AIProcess_High

// @f4 0x142aa8700  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AIProcess_High {
extern float DEG_1_AIProcess_High;
extern float fSmallAngleSpeedS_AIProcess_High;

void init_Movement_Constants_fSmallAngleSpeedS_AIProcess_High()
{
    fSmallAngleSpeedS_AIProcess_High = DEG_1_AIProcess_High;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AIProcess_High

// @f4 0x142aa8790  game/ai/AIProcess_High.cpp:390
namespace ns_init_hNullLipHandleC {
void atexit_hNullLipHandleC();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_hNullLipHandleC()
{
    atexit_atonexit(atexit_hNullLipHandleC);
}
}   // namespace ns_init_hNullLipHandleC

// @f4 0x142aa8800  game/ai/AIProcess_High.cpp:1216
namespace ns_init_strLookupHead {
class BSFixedString;

extern BSFixedString strLookupHead;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_strLookupHead();
extern int atexit_atonexit(void (*cleanup)());

void init_strLookupHead()
{
    BSFixedString_ctor_char(&strLookupHead, "Head");
    atexit_atonexit(atexit_strLookupHead);
}
}   // namespace ns_init_strLookupHead

// @f4 0x142aa8830  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_AIProcess_High {
extern float fBS2HkScaleSC_AIProcess_High;
extern float vBS2HkScaleSC_AIProcess_High;
extern float vBS2HkScaleSC_m128_f32_1_AIProcess_High;
extern float vBS2HkScaleSC_m128_f32_2_AIProcess_High;

void init_bhkConvert_vBS2HkScaleSC_AIProcess_High()
{
	vBS2HkScaleSC_AIProcess_High = fBS2HkScaleSC_AIProcess_High;
	vBS2HkScaleSC_m128_f32_1_AIProcess_High = fBS2HkScaleSC_AIProcess_High;
	vBS2HkScaleSC_m128_f32_2_AIProcess_High = fBS2HkScaleSC_AIProcess_High;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_AIProcess_High

// @f4 0x142aa8860  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_AIProcess_High {
extern float fHk2BSScaleSC_AIProcess_High;
extern float vHk2BSScaleSC_AIProcess_High;
extern float vHk2BSScaleSC_m128_f32_1_AIProcess_High;
extern float vHk2BSScaleSC_m128_f32_2_AIProcess_High;

void init_bhkConvert_vHk2BSScaleSC_AIProcess_High()
{
	vHk2BSScaleSC_AIProcess_High = fHk2BSScaleSC_AIProcess_High;
	vHk2BSScaleSC_m128_f32_1_AIProcess_High = fHk2BSScaleSC_AIProcess_High;
	vHk2BSScaleSC_m128_f32_2_AIProcess_High = fHk2BSScaleSC_AIProcess_High;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AIProcess_High

// @f4 0x142bdf470
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bdf4d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AIProcess_High {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AIProcess_High()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AIProcess_High

// @f4 0x142bdf4e0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AIProcess_High()
{
}

// @f4 0x142bdf4f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AIProcess_High {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AIProcess_High()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AIProcess_High

// @f4 0x142bdf500
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AIProcess_High {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AIProcess_High()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AIProcess_High

// @f4 0x142bdf510
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AIProcess_High {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AIProcess_High()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AIProcess_High

// @f4 0x142bdf520
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AIProcess_High {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AIProcess_High()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AIProcess_High

// @f4 0x142bdf530
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_AIProcess_High {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_AIProcess_High() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_AIProcess_High

// @f4 0x142bdf540
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_AIProcess_High {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_AIProcess_High() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_AIProcess_High

// @f4 0x142bdf550
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_AIProcess_High {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_AIProcess_High() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_AIProcess_High

// @f4 0x142bdf560
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_AIProcess_High {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureSandboxExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_AIProcess_High() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureSandboxExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_AIProcess_High

// @f4 0x142bdf570
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_AIProcess_High {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_AIProcess_High() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_AIProcess_High

// @f4 0x142bdf580
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_AIProcess_High {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_AIProcess_High() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_AIProcess_High

// @f4 0x142bdf590
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_AIProcess_High {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_AIProcess_High() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_AIProcess_High

// @f4 0x142bdf5a0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_AIProcess_High {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_AIProcess_High() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_AIProcess_High

// @f4 0x142bdf5b0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_AIProcess_High {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_AIProcess_High() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_AIProcess_High

// @f4 0x142bdf5c0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_AIProcess_High {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_AIProcess_High() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_AIProcess_High

// @f4 0x142bdf5d0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_AIProcess_High {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_AIProcess_High() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_AIProcess_High

// @f4 0x142bdf5e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_AIProcess_High() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }

// @f4 0x142bdf5f0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_AIProcess_High {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_AIProcess_High() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_AIProcess_High

// @f4 0x142bdf600
namespace ns_atexit_AttractionKeywordDelayMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttractionKeywordDelayMap_at_8;
void BSTScatterTableBase_dtor_BGSKeyword_AITimeStamp(void *object);

void atexit_AttractionKeywordDelayMap() { BSTScatterTableBase_dtor_BGSKeyword_AITimeStamp(&AttractionKeywordDelayMap_at_8); }
}   // namespace ns_atexit_AttractionKeywordDelayMap

// @f4 0x142bdf610
namespace ns_atexit_PlayerPerspectiveHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_FirstThirdPersonSwitch_Event_vftable;
extern void* PlayerPerspectiveHandler;

void atexit_PlayerPerspectiveHandler()
{
    PlayerPerspectiveHandler = &BSTEventSink_FirstThirdPersonSwitch_Event_vftable;
}
}   // namespace ns_atexit_PlayerPerspectiveHandler

// @f4 0x142bdf660
namespace ns_atexit_eventProcessor {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_BGSEventProcessedEvent_vftable;
extern void* eventProcessor;

void atexit_eventProcessor()
{
    eventProcessor = &BSTEventSink_BGSEventProcessedEvent_vftable;
}
}   // namespace ns_atexit_eventProcessor

// @f4 0x142bdf6f0
namespace ns_atexit_fFlightLandingSearchStartDist {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fFlightLandingSearchStartDist:Pathfinding".
extern SettingT<INISettingCollection> fFlightLandingSearchStartDist;

// Exit-time destructor of the INI setting "fFlightLandingSearchStartDist:Pathfinding".  src: STRING "fFlightLandingSearchStartDist:Pathfinding" (the setting's key)
void DestroyINISetting_fFlightLandingSearchStartDist_Pathfinding()
{
    fFlightLandingSearchStartDist.~SettingT();
}
}   // namespace ns_atexit_fFlightLandingSearchStartDist

// @f4 0x142bdf870
namespace ns_atexit_fSpecialIdlePickTime {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fSpecialIdlePickTime:Animation".
extern SettingT<INISettingCollection> fSpecialIdlePickTime;

// Exit-time destructor of the INI setting "fSpecialIdlePickTime:Animation".  src: STRING "fSpecialIdlePickTime:Animation" (the setting's key)
void DestroyINISetting_fSpecialIdlePickTime_Animation()
{
    fSpecialIdlePickTime.~SettingT();
}
}   // namespace ns_atexit_fSpecialIdlePickTime

// @f4 0x142bdf8b0
namespace ns_atexit_hNullLipHandleC {
// BSResource entry-DB stand-ins: include/ does not define these types.
// Source shape of EntryBucketQueue::Push is the one recorded in technique L0545
// (a 32-bit add, then a size_t mask), which keeps the +1 add alive.
class LipSynchAnim;

namespace LipSynchAnimDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
    };

    template <class Traits> class EntryDB;

    template <class Traits, class DB> struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class CArgs> class Entry : public EntryBase
    {
    };

    template <class EntryT> struct EntryQueue
    {
        void Push(EntryT* apEntry);

        unsigned int Lock;
        EntryT* pHead;
        EntryT** ppTail;
    };

    template <class EntryT, unsigned int BUCKETS> struct EntryBucketQueue
    {
        EntryQueue<EntryT> Buckets[BUCKETS];
        volatile unsigned int uiStep;

        void Push(EntryT* apEntry)
        {
            unsigned int s = uiStep + (BUCKETS - 1U);
            Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
        }
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* pEntry);
    };

    typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> LipSynchEntry;

    template <class Traits> class EntryDB
    {
    public:
        unsigned long long unk0000[0x4e0];

        EntryBucketQueue<LipSynchEntry, 2> ReleaseQueue;
    };
}

// The static lip-synch handle, whose destruction this function performs.
struct RHandleType
{
    BSResource::LipSynchEntry* pEntry;
};

extern BSResource::EntryDB<LipSynchAnimDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
extern RHandleType hNullLipHandleC;

// src: PC_PDB_2019 0x142bdf8b0
void atexit_hNullLipHandleC()
{
    BSResource::LipSynchEntry* pEntry = hNullLipHandleC.pEntry;
    if (pEntry)
    {
        BSResource::EntryDB<LipSynchAnimDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
        {
            pDB->ReleaseQueue.Push(pEntry);
        }
    }
}
}   // namespace ns_atexit_hNullLipHandleC

// @f4 0x142bdf950
namespace ns_atexit_strLookupHead {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strLookupHead;
void BSFixedString_dtor(void *object);

void atexit_strLookupHead() { BSFixedString_dtor(&strLookupHead); }
}   // namespace ns_atexit_strLookupHead
