// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "BSSoundHandle.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "Actor.h"
#include <xmmintrin.h>
#include "BSIntrusiveRefCounted.h"
#include "AIProcess.h"
#include "ActorValue.h"
#include "NiPointer.h"
#include <float.h>
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "Setting.h"
#include "WEAPON_STATE.h"
#include "BSExtraData.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <math.h>
#include "BSTArray.h"
#include "havok_base.h"
#include <emmintrin.h>
#include "BSPointerHandle.h"
#include "NiAVObject.h"
#include "NiExtraData.h"
#include "NiTransform.h"
#include "shared/BGSDefaultObjectManager.h"
#include "BSTSingletonImplicit.h"
#include "shared/HandleManager.h"
#include "shared/NiTObjectArray.h"
#include "types/BaseExtraList.h"
#include "ActorState.h"
#include "types/BSInputEnableManager.h"
#include "types/hknpCharacterContext.h"
#include "types/TESFaction.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSKeyword.h"
#include "types/BGSSoundOutput.h"
#include "types/BSAudioManager.h"
#include "types/BGSLocation.h"
#include "types/DialogueResponse.h"
#include "types/LipSynchAnim.h"
#include "types/TESTopic.h"
#include "types/BSFixedStringCS.h"
#include "TESObjectREFR.h"
#include "types/ActorMover.h"
#include "types/BGSLocationRefType.h"
#include "types/RagDollData.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/MovementMessage.h"
#include "types/TESObjectCELL.h"
#include "types/BSPathEventManager.h"
#include "types/BSFaceGenNiNode.h"
#include "types/ExtraDataList.h"
#include "types/NiNode.h"
#include "types/BSFadeNode.h"
#include "types/BGSSoundCategory.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiIntegerExtraData.h"
#include "enums/BGSBodyPartDefs.h"

// @f4 0x140d72380  game/ai/Actor.cpp:4824
namespace ns_Actor_CanRun {
class ActorValueInfo;
class ActorValue { public: ActorValueInfo* unk00; ActorValueInfo* unk08; };
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};
class ExtraDataList {
public:
    bool HasType(uint8_t type) const
    {
        BSAutoReadLock kLock(&ExtraRWLock);
        return BaseExtraList_.HasExtra(type);
    }
    void* unk00;
    BaseExtraList BaseExtraList_;
    mutable BSReadWriteLock ExtraRWLock;
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
};
class TESObjectREFRBase {
public:
    virtual ~TESObjectREFRBase();
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
};
class TESObjectREFR : public TESObjectREFRBase, public ActorValueOwner {
public:
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8;
    uint64_t unkb0, unkb8, unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    ExtraDataList* extraList;
    uint64_t unk108, unk110, unk118, unk120;
};
class Actor;
class BGSEntryPoint {
public:
    enum ENTRY_POINT { ENTRY_POINT_ALLOW_RUNNING_WHILE_OVER_ENCUMBERED = 0x83 };
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* perkOwner, ...);
};
class Actor : public TESObjectREFR, public ActorState {
public:
    bool CanRun() const;
    bool IsOverEncumbered() const;
    uint8_t GetMobilityCrippled() const;
};
struct PlayerControlState_Actor_CanRun {
    uint8_t unk000[0xb48];
    int32_t unkb48;
    uint32_t unkb4c, unkb50, unkb54, unkb58, unkb5c;
    float unkb60;
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern PlayerControlState_Actor_CanRun* pPlayer_2;
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern const float fZKeyHeavyWeight_uValue_str;

// src: PC_PDB_2019 0x140d72380
bool Actor::CanRun() const
{
    bool result = true;
    if (DoGetMoveModeBits(0x400))
    {
        if (extraList->HasType(0xBB))
            result = false;
    }

    float foverEncumberedRunAllowed = 0.0f;
    ActorValue& actorValues = BSTSingletonImplicit<ActorValue>::QInstance();
    if (GetActorValue(*actorValues.unk08) != 0.0f)
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_ALLOW_RUNNING_WHILE_OVER_ENCUMBERED,
                                        (Actor*)this, &foverEncumberedRunAllowed);

    if (result)
    {
        if ((IsOverEncumbered() && foverEncumberedRunAllowed == 0.0f) || (this == TESObjectREFR_pPlayerRefr && pPlayer_2->unkb48 != 0 && fZKeyHeavyWeight_uValue_str < pPlayer_2->unkb60))
            result = false;
    }
    if (result)
    {
        if (GetMobilityCrippled())
            result = false;
    }
    if (result)
    {
        if (this == TESObjectREFR_pPlayerRefr && !BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->OtherEventEnabled(0x100))
            result = false;
    }
    return result;
}
}   // namespace ns_Actor_CanRun

// @f4 0x140d73770  game/ai/Actor.cpp:4932
namespace ns_Actor_Jump {
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
struct ActionEventName : BSFixedString {
  ActionEventName() throw() { BSFixedString_ctor(this); }
  ~ActionEventName() throw() { BSFixedString_dtor(this); }
};
class TESIdleForm;
class TESObjectREFR;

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
  ActionEventName AnimEvent, TargetAnimEvent;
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
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();

class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class ActorValueInfo : public TESForm {};
extern TESForm *JumpHeightModifyingActorValueDO_pForm;
inline ActorValueInfo *GetJumpHeightModifier() {
  if (JumpHeightModifyingActorValueDO_pForm && JumpHeightModifyingActorValueDO_pForm->cFormType == 0x62)
    return static_cast<ActorValueInfo *>(JumpHeightModifyingActorValueDO_pForm);
  return 0;
}
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const throw();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceInterfaces[0x58 - 0x30];
  ActorValueOwner actorValues;
  float GetScale() const throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  void Release() {
    if (ptr)
      ptr->Release();
  }
};
extern int hknpCharacterContext_getState(const hknpCharacterContext *) throw();
class bhkCharacterController {
  char characterData[0x2a0];
  hknpCharacterContext Context;

public:
  int GetState() const { return hknpCharacterContext_getState(&Context); }
  void Jump(float) throw();
};
class AIProcess {
public:
  bhkCharacterController *GetCharController() throw();
};
extern unsigned uiNumLegsToConsiderFullyCrippledSC;
extern bool bForceJumpingFromGraph_uValue_str;
extern float fJumpHeightMin_uValue_str, fJumpSwimmingMult_uValue_str, fPowerArmorPowerDrainPerJump_uValue_str;
class Actor;
extern Actor *TESObjectREFR_pPlayerRefr;
namespace PowerArmor {
bool QActorInPowerArmor(const Actor &) throw();
void DrainPlayerBattery(float) throw();
} // namespace PowerArmor
class Actor : public TESObjectREFR {
  char processData[0x300 - 0x60];
  AIProcess *pCurrentProcess;
  char characterData[0x43c - 0x308];
  unsigned uiFlags;

public:
  unsigned char GetMobilityCrippled() const throw();
  bool GetControllingActor(NiPointer<Actor> &) throw();
  bool IsInActiveCombat() const throw();
  bool IsJumpRestricted() const { return ((uiFlags >> 3) & 1) != 0; }
  void Jump(float afRequestedJumpHeightC);
};
// src: PC_PDB_2019 0x140d73770
void Actor::Jump(float afRequestedJumpHeightC) {
  if (GetMobilityCrippled() == uiNumLegsToConsiderFullyCrippledSC)
    return;
  bhkCharacterController *controller =
      pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
  NiPointer<Actor> spactor;
  if (controller && GetControllingActor(spactor) &&
      !spactor.ptr->IsJumpRestricted()) {
    BGSDefaultObjectManager &defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    TESActionData actionData(ActionInput::Normal, spactor.ptr,
                             defaults.objects[44], 0, ActionInput::Data(0));
    bool canJump =
        actionData.DoIt() || controller->GetState() == 5 || IsInActiveCombat();
    if (!bForceJumpingFromGraph_uValue_str && canJump && spactor.ptr == this) {
      float height = afRequestedJumpHeightC;
      if (height <= 0.0f) {
        float baseHeight = fJumpHeightMin_uValue_str;
        height = GetScale() * baseHeight;
        if (controller->GetState() == 5)
          height *= fJumpSwimmingMult_uValue_str;
        ActorValueInfo *jumpModifier = GetJumpHeightModifier();
        if (jumpModifier) {
          float modifier = actorValues.GetActorValue(*jumpModifier);
          if (modifier != 0.0f)
            height *= modifier;
        }
      }
      controller->Jump(height);
      if (this == TESObjectREFR_pPlayerRefr && PowerArmor::QActorInPowerArmor(*this))
        PowerArmor::DrainPlayerBattery(fPowerArmorPowerDrainPerJump_uValue_str);
    }
  }
  spactor.Release();
}
}   // namespace ns_Actor_Jump

// @f4 0x140d87600  game/ai/Actor.cpp:20005
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Actor_CalculateMountPointClear {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS


class bhkCharacterController {
public:
  struct CheckGoodType {
    bool bNotPlayer;
    bool bFlag1, bFlag2, bFlag3, bFlag4;
  };
};

extern bool Actor_GetRider(Actor const *self, NiPointer<Actor> &arspRider);
extern const NiPoint3 &AIProcess_GetActorMountEntryPosition(AIProcess const *self);
extern bhkCharacterController *AIProcess_GetCharController(AIProcess *self);
extern bool bhkCharacterController_CheckGoodPos(bhkCharacterController *self, const NiPoint3 &arPosition,
                          const bhkCharacterController::CheckGoodType &arCheckType, bool abCastToPoint);
extern Actor *pPlayer_2;

struct ReferenceMethods {
  void *beforeGet3D[140];
  void *(*Get3D)(const Actor *);
};
extern const float real_41c80000;
static __forceinline AIProcess *GetCurrentProcess(const Actor *apActor) { return apActor->pCurrentProcess; }

// src: PC_PDB_2019 0x140d87600
void Actor_CalculateMountPointClear(Actor *self) { // Actor::CalculateMountPointClear
  NiPointer<Actor> sprider;
  if (Actor_GetRider(self, sprider) && (*reinterpret_cast<ReferenceMethods **>(self))->Get3D(self)) {
    NiPoint3 entryPoint = AIProcess_GetActorMountEntryPosition(GetCurrentProcess(sprider));
    bhkCharacterController *controller = AIProcess_GetCharController(GetCurrentProcess(sprider));
    if (controller) {
      bhkCharacterController::CheckGoodType checkGoodType = {sprider != pPlayer_2, false, false, false, false};
      if (bhkCharacterController_CheckGoodPos(controller, entryPoint, checkGoodType, false)) {
        __declspec(align(16)) NiPoint3A entryA;
        entryA.x = entryPoint.x; entryA.y = entryPoint.y; entryA.z = entryPoint.z;
        __m128 diff = _mm_sub_ps(_mm_load_ps(&self->data.Location.x), _mm_load_ps(&entryA.x));
        NiPoint3 dir(diff.m128_f32[0], diff.m128_f32[1], diff.m128_f32[2]);
        dir.Unitize();
        entryPoint = dir * real_41c80000 + entryPoint;
        if (!bhkCharacterController_CheckGoodPos(AIProcess_GetCharController(GetCurrentProcess(sprider)), entryPoint, checkGoodType, false))
          self->uiFlags &= ~4u;
        else
          self->uiFlags |= 4;
        return;
      }
      self->uiFlags &= ~4u;
      return;
    }
  }
  self->uiFlags |= 4;
}
}   // namespace ns_Actor_CalculateMountPointClear
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140d906e0  game/ai/Actor.cpp:20377
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
namespace ns_Actor_GetShouldAttackActor {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct BSHandleEntry
{
    unsigned uiEntryData;
    BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut)
{
    unsigned uiHandle = aHandle.iBits;
    if (uiHandle)
    {
        unsigned uiIndex = uiHandle & 0x1fffff;
        unsigned uiAge = uiHandle & 0x3e00000;
        BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        spSmartPointerOut = static_cast<Actor*>(rEntry.pPointer);
        unsigned uiEntryData = rEntry.uiEntryData;
        if (!((uiEntryData >> 26) & 1) || (uiEntryData & 0x3e00000) != uiAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != uiIndex)
            spSmartPointerOut = 0;
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

class PlayerCharacter : public Actor
{
  public:
    char playerData[0xdfc - sizeof(Actor)];
    unsigned char otherFlags : 7;
    unsigned char bEscaping : 1;
};

class ActorKnowledge : public NiRefObject
{
  public:
    ActorHandle hOwner;
    ActorHandle hTarget;
    int eFactionFightReaction;
    AITimeStamp fShouldAttackTargetTimeStamp;
    char detectionData[0x48 - 0x20];
    int iFlags;
    void SetAttack(bool value)
    {
        if (value)
            iFlags |= 4;
        else
            iFlags &= ~4;
    }
};

struct ActorQueries
{
    void (*referenceMethods[126])();
    bool (*IsChild)(const Actor*);
    void (*actorMethods[127])();
    bool (*IsInCombat)(const Actor*);
};

static inline const ActorQueries& Queries(const Actor* actor)
{
    return **reinterpret_cast<const ActorQueries* const*>(actor);
}

static inline bool GetActorFlag(const Actor* actor, unsigned bit)
{
    return (*reinterpret_cast<const unsigned*>(actor->m_uFlags) >> bit) & 1;
}

static inline bool GetMoreFlag(const Actor* actor, unsigned bit)
{
    return (actor->uiFlags >> bit) & 1;
}

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
// GetCommandingActor writes the returned handle into the caller's second argument.
extern ActorHandle* AIProcess_GetCommandingActor(const AIProcess* process, ActorHandle* result);
extern bool AIProcess_GetEndAlarm(const AIProcess* process);
extern ActorKnowledge* AIProcess_CreateActorKnowledge(AIProcess* process, Actor* apOwner, Actor* apTarget);

static inline NiPointer<Actor> GetCommandingActor(const Actor* actor)
{
    ActorHandle handle;
    if (actor->pCurrentProcess)
        AIProcess_GetCommandingActor(actor->pCurrentProcess, &handle);
    else
        handle = BSUntypedPointerHandle_21_5_hNull;
    NiPointer<Actor> result;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, result);
    return result;
}

class BGSObjectInstance
{
  public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = spInstanceData;
        if (data && !data->DecRef())
            delete data;
    }
};

extern bool Actor_IsAngryWithPlayer(Actor* self);
extern bool Actor_IsInCombatWithActor(const Actor* self, Actor* apActor);
extern bool ActorUtils_ShouldFrenziedAttack(Actor& arAggressor, const Actor& arTarget, bool& arAttack);
// Both reaction results are compared as signed 32-bit enum values.
extern int ActorKnowledge_CalculateFightReaction(ActorKnowledge* self);
extern int Actor_CalculateFactionFightReaction(Actor* self, Actor* apActor, bool abIgnoreCrimeFaction);
extern bool Actor_IsFleeing(Actor* self);
extern TESFaction* Actor_GetCrimeTrackingFaction(const Actor* self);
extern bool TESFaction_IsPlayerResistingArrest(TESFaction* self);
// The assistance result is compared as a 32-bit enum.
extern int Actor_GetActorAggression(Actor* self);
// The entry point selector is passed as a 32-bit enum.
extern bool BGSEntryPoint_HandleEntryPoint(int aeEntryPoint, Actor* apActor, ...);
extern NiPointer<PlayerCharacter> pPlayer;
extern float AITimer_fTimer;

static inline bool InProcess(const Actor* actor, int level)
{
    return (actor->pCurrentProcess ? (int)actor->pCurrentProcess->ucProcessLevel : -1) == level;
}

static inline ActorKnowledge* CreateKnowledge(Actor* owner, Actor* target)
{
    return owner->pCurrentProcess ? AIProcess_CreateActorKnowledge(owner->pCurrentProcess, owner, target) : 0;
}

// The shared Actor declaration omits this member. The recursive call passes the receiver first.
// src: PC_PDB_2019 0x140d906e0
bool GetShouldAttackActor(Actor* self, Actor* apActor, char acAttacked)
{
    ActorValueInfo* pAggressionInfo = ActorValue::QInstance().pAGGRESSION;
    int aggression = (int)self->GetActorValue(*pAggressionInfo);
    if (aggression == -1 || apActor == self)
        return false;
    Actor* pOwner = (GetActorFlag(self, 26) && !Actor_IsAngryWithPlayer(self)) ? pPlayer
                    : GetMoreFlag(self, 16)                          ? (Actor*)GetCommandingActor(self)
                                                                     : 0;
    AIProcess* playerProcess = pPlayer->pCurrentProcess;
    bool bEndAlarm = AIProcess_GetEndAlarm(playerProcess);
    if (pOwner)
    {
        if (!(apActor == pPlayer && !bEndAlarm &&
              ((GetActorFlag(self, 26) &&
                (GetMoreFlag(self, 11) || (Actor_IsAngryWithPlayer(self) && aggression > 0))) ||
               (GetMoreFlag(self, 16) && GetMoreFlag(self, 11)))))
        {
            if (!Queries(apActor).IsInCombat(apActor))
                return false;
            if (Queries(apActor).IsChild(apActor))
                return false;
            if (!Actor_IsInCombatWithActor(apActor, pOwner) && !Actor_IsInCombatWithActor(apActor, self))
                return false;
        }
        return true;
    }
    {
        NiPointer<Actor> spowner = GetCommandingActor(apActor);
        Actor* pTargetOwner = GetActorFlag(apActor, 26) && !Actor_IsAngryWithPlayer(apActor) ? pPlayer
                                                                                   : (Actor*)spowner;
        if (pTargetOwner)
            return GetShouldAttackActor(self, pTargetOwner, acAttacked);
    }
    bool bAttack = false;
    if (!ActorUtils_ShouldFrenziedAttack(*self, *apActor, bAttack))
    {
        ActorKnowledge* pKnowledge = InProcess(apActor, 0) ? CreateKnowledge(self, apActor) : 0;
        if (acAttacked == -1 && pKnowledge)
        {
            AITimeStamp time = pKnowledge->fShouldAttackTargetTimeStamp;
            if (time.fTimeStamp == AITimer_fTimer)
                return (((unsigned)pKnowledge->iFlags >> 2) & 1) ? true : false;
        }
        int eReaction;
        if (pKnowledge)
        {
            eReaction = pKnowledge->eFactionFightReaction;
            if (eReaction == 4)
                eReaction = ActorKnowledge_CalculateFightReaction(pKnowledge);
        }
        else
        {
            eReaction = Actor_CalculateFactionFightReaction(self, apActor, false);
        }
        bool bfight = acAttacked == 1;
        if (acAttacked == -1 && apActor != pPlayer && Actor_IsInCombatWithActor(apActor, self))
        {
            if (!Actor_IsFleeing(apActor))
                bfight = true;
        }
        if (apActor == pPlayer && !GetMoreFlag(apActor, 15))
        {
            if (GetActorFlag(self, 30))
            {
                if (pPlayer->bEscaping)
                    goto attack; // Escaping uses the shared positive decision.
                TESFaction* pFaction = Actor_GetCrimeTrackingFaction(self);
                if (pFaction && TESFaction_IsPlayerResistingArrest(pFaction))
                    goto attack; // Resisting arrest joins the same positive decision.
            }
            if (!bEndAlarm && GetMoreFlag(self, 11))
            {
                bAttack = true;
                goto entry; // The alarm override skips the fight test.
            }
        }
        if (bfight)
        {
            if (Actor_GetActorAggression(apActor) == 3)
                goto attack; // The assistance override skips the reaction check.
            if ((unsigned)(eReaction - 2) <= 1)
                goto entry; // Both reactions keep the existing decision.
        attack:
            bAttack = true;
        }
        else
        {
            switch (aggression)
            {
            case 0:
                if (eReaction == 1 && GetMoreFlag(apActor, 15))
                    bAttack = true;
                break;
            case 1:
                if (eReaction == 1)
                    bAttack = true;
                break;
            case 2:
                if (eReaction <= 1)
                    bAttack = true;
                break;
            }
        }
    entry:
        BGSObjectInstance instance(apActor, 0);
        BGSEntryPoint_HandleEntryPoint(7, self, &instance, &bAttack);
        if (acAttacked == -1 && pKnowledge)
        {
            AITimeStamp time = {AITimer_fTimer};
            bool attackResult = bAttack;
            pKnowledge->fShouldAttackTargetTimeStamp = time;
            pKnowledge->SetAttack(attackResult);
        }
    }
    return bAttack;
}
}   // namespace ns_Actor_GetShouldAttackActor
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")

// @f4 0x140d91410  game/ai/Actor.cpp:16099
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_Actor_UpdateInDialogue {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class Actor;
class AIProcess;
class BGSScene;
class DialogueItem;
class MenuTopicManager;
class PlayerActor;
class PlayerCamera;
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


// The handle manager's table entry: the entry's handle bits, then the object.
struct BSHandleEntry
{
    unsigned int iHandleEntryBits;
    BSHandleRefObject* pPointer;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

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
        BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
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


// The smart pointer that looks its object up from a handle on construction.
template<class HandleManagerInterface> class BSPointerHandleSmartPointer : public NiPointer<typename HandleManagerInterface::ObjectType>
{
public:
    typedef typename HandleManagerInterface::H H;
    BSPointerHandleSmartPointer(const H& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }
};



class TESTopicInfo
{
public:
    char unknown000[0x44];
    unsigned short m_Data_usFlags;                       // 0x44 (TOPIC_INFO_DATA flags)
    char unknown046[0x50 - 0x46];
    BGSScene* GetScene() const;
    bool GetDataBit(unsigned int uiBitNumber) const { return ((m_Data_usFlags >> uiBitNumber) & 1) != 0; }   // Q14: stand-in flag accessor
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

extern Setting fDialogueDefaultInterruptPercent;
extern float real_3c23d70a;
extern float real_3f800000;
extern Setting fAIInDialogueModewithPlayerTimer;
extern float real_3a83126f;
extern float real_bf800000;
extern float appTimer_fDelta;
extern Setting fAIInDialogueModeWithPlayerDistance;
extern Setting fAIInDialogueModeSlowDownPlayerDistance;
extern float real_7f7fffff;
extern Setting fAIDelayShowDialogueMenuonFocus;
extern Setting fAICommentWaitingForPlayerInput;
extern Setting fGameOutofDialogueCameraMenuTimer;
extern Setting fGameOutofDialogueMenuTimer;
extern Setting bBackgroundLoadLipFiles;
extern Setting bDialogueDelayMenuExit;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern NiPointer<PlayerActor> pPlayer_2;
extern ViewCasterBase* BSTSingletonSDMBase_pinstanceS_ViewCaster;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

BSAudioManager* BSAudioManager_QInstance();                    // BSAudioManager::QInstance
bool BSSoundHandle_IsValid(const BSSoundHandle* handle);    // BSSoundHandle::IsValid
void AIProcess_SetGreetingTimer(AIProcess* apProcess, float fTimer); // AIProcess::SetGreetingTimer
bool BGSScene_QPlayerDialogueScene(BGSScene* apScene);              // BGSScene::QPlayerDialogueScene
float AIProcess_GetGreetingTimer(AIProcess* apProcess);          // AIProcess::GetGreetingTimer

// src: PC_PDB_2019 0x140d91410
bool Actor::UpdateInDialogue(DialogueResponse* apResponse, bool __formal)
{
    bool bResult = false;   // Q14: returned at the end, set when the speech line is accepted (the PDB lists no such local)
    BSSoundHandle phan;
    if (!pCurrentProcess)
    {
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->SpeakerShutMenu(this, 0, true);
    }
    else
    {
    float fVoiceScale = fDialogueDefaultInterruptPercent.Float();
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
                fVoiceScale = (float)pResponse2->uiPercent * real_3c23d70a;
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
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->ComputeCenterPoint();

    bool bMoreFlagsBit7 = ((uiMoreFlags >> 7) & 1) != 0;   // Q14: materialised flag bit for the challenge test (the PDB lists no such local)
    if (!bMoreFlagsBit7 && !pPlayer_2->IsTalking() && !BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bCanSkip)
    {
        bool bAudioFlagBit = ((BSAudioManager_QInstance()->uiStateFlags >> 5) & 1) != 0;   // Q14: materialised audio flag bit (the PDB lists no such local)
        if (!bAudioFlagBit)
        {
            if (this != BSTSingletonSDMBase_pinstanceS_MenuTopicManager->GetActorIsInDialogue())
                goto challenge_done;
            if (pItem)
            {
                if (pItem->pInfo->GetDataBit(6))
                    goto challenge_done;
                if (!pItem->bCanSkip && !bItemCanSkip)
                    goto challenge_done;
            }
        }

        if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bCanSkip)
            goto challenge_done;
        bool bAudioFlagBitAgain = ((BSAudioManager_QInstance()->uiStateFlags >> 5) & 1) != 0;   // Q14: materialised audio flag bit (the PDB lists no such local)
        if (!bAudioFlagBitAgain && pItem && !pItem->bCanSkip && bUsePercent)
            goto challenge_done;
        if (pItem && pItem->pInfo && pItem->pInfo->GetScene())
            goto challenge_done;

        BGSScene* pScene = pPlayer_2->GetCurrentScene();
        if (!bUsePercent && pScene)
            pScene->uiFlags |= 0x400;
        if (pScene)
        {
            if (pScene->DisplayPlayerSpeechChallenge())
            {
                BSTSingletonSDMBase_pinstanceS_MenuTopicManager->SetCanSkip(true);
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
        pCurrentProcess->SetDialogHeadTrackTarget(this, pPlayer_2);

        if (!pCurrentProcess->GetLipAnim() && !pCurrentProcess->GetLipFileFailed())
        {
            if (pCurrentProcess->GetAwarePlayerTimer() > real_3f800000)
                pCurrentProcess->ModAwarePlayerTimer(fAIInDialogueModewithPlayerTimer.Float() - pCurrentProcess->GetAwarePlayerTimer());
            else
                pCurrentProcess->ModAwarePlayerTimer(fAIInDialogueModewithPlayerTimer.Float());

            if (apResponse->pVoiceSound)
            {
                BSSoundHandle handle = PlayASound(*apResponse->pVoiceSound, true);
                unsigned __int64 uiDuration = handle.GetDuration();
                float fSeconds = (float)uiDuration * real_3a83126f;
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
            bool bLipEnabled = bBackgroundLoadLipFiles.uValue.b;
            const char* pcVoiceText = apResponse->strVoice.QString();
            unsigned int uiTextLength = apResponse->cText.QLength();
            float fSpeakResult = SpeakSoundFunction(pcVoiceText, phan, pArchType, (int)uiTextLength, true, 0, bLipEnabled, bSoundLipValue, false);
            BSSoundHandle handle = pCurrentProcess->GetSoundHandle(ACTOR_SOUND_HANDLE_0);
            if (!bLipEnabled || pCurrentProcess->GetLipAnim() || pCurrentProcess->GetLipFileFailed() || fSpeakResult == real_bf800000 || (BSSoundHandle_IsValid(&handle) && handle.IsReady()))
            {
                SetBit(false, 8);
                bResult = true;
            }
        }
    }
    else
    {
        if (GetBit(12) && !BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen)
        {
            if (pCurrentProcess->GetGreetingFlag())
            {
                pCurrentProcess->ProcessGreet(this, 0, 0, false, false, false, false);
                goto greeting_done;
            }
            float fGreetingTimer = AIProcess_GetGreetingTimer(pCurrentProcess);
            AIProcess_SetGreetingTimer(pCurrentProcess, fGreetingTimer - appTimer_fDelta);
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
        pCurrentProcess->ModAwarePlayerTimer(appTimer_fDelta * real_bf800000);

    greeting_done:
        ;
    }

    BGSScene* pScene = GetCurrentScene();
    if (pScene)
    {
        bool bInDialogue;
        if (pScene->pTemplateScene)
            bInDialogue = BGSScene_QPlayerDialogueScene(pScene->pTemplateScene);
        else
            bInDialogue = ((pScene->uiFlags >> 5) & 1) != 0;

        if (bInDialogue)
        {
            float fNearDistance = fAIInDialogueModeSlowDownPlayerDistance.Float();   // Q14: near distance, read before the scene call (the PDB lists no such local)
            float fMaxDistance = fAIInDialogueModeWithPlayerDistance.Float() + GetCurrentScene()->fMaxREFDistanceCenter;
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sppickRef(BSTSingletonSDMBase_pinstanceS_ViewCaster->QActivatePickRef());

            BGSScene* pDistanceScene = GetCurrentScene()->QTemplateScene();
            float fMaxRaw = pDistanceScene->GetMaxDialogueDistanceRaw();
            if (fMaxRaw == 0.0f)
                fMaxRaw = fAIInDialogueModeWithPlayerDistance.Float();
            if (fMaxRaw > 0.0f)
            {
                pDistanceScene = GetCurrentScene()->QTemplateScene();
                fMaxRaw = pDistanceScene->GetMaxDialogueDistanceRaw();
                if (fMaxRaw == 0.0f)
                    fMaxRaw = fAIInDialogueModeWithPlayerDistance.Float();
                fMaxDistance = fMaxRaw + GetCurrentScene()->fMaxREFDistanceCenter;
            }

            if ((pPlayer_2->unknownE00 & 0x20) != 0 && pPlayer_2->GetDistanceSqFromPoint(BSTSingletonSDMBase_pinstanceS_MenuTopicManager->QCenterPoint()) < fNearDistance * fNearDistance && sppickRef == this && !BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(0xc))
                BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuSlow = true;
            else
                BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuSlow = false;

            if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->fNotInMenuTimer > 0.0f)
            {
                if (GetCurrentScene())
                {
                    if (!GetCurrentScene()->QTemplateFlag6())
                        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->UpdateOutofDialogueMenuTimer();

                    if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->fNotInMenuTimer <= 0.0f)
                    {
                        StopCurrentDialogue(true);
                        GetCurrentScene()->SetPlayerWalkAway(true);
                        goto menu_done;
                    }
                    else if (sppickRef == this)
                    {
                        if (pPlayer_2->GetDistanceSqFromPoint(BSTSingletonSDMBase_pinstanceS_MenuTopicManager->QCenterPoint()) <= fMaxDistance * fMaxDistance)
                        {
                            bool bWeaponDrawn = pPlayer_2->IsWeaponDrawn();   // Q14: the drawn test kept as a value for both restart-timer tests
                            if (bWeaponDrawn && BSTSingletonSDMBase_pinstanceS_MenuTopicManager->fRestartMenuOnFocus == real_7f7fffff)
                            {
                                BSTSingletonSDMBase_pinstanceS_MenuTopicManager->fRestartMenuOnFocus = fAIDelayShowDialogueMenuonFocus.Float();
                            }
                            else if (bWeaponDrawn && BSTSingletonSDMBase_pinstanceS_MenuTopicManager->fRestartMenuOnFocus > 0.0f)
                            {
                                BSTSingletonSDMBase_pinstanceS_MenuTopicManager->fRestartMenuOnFocus -= appTimer_fDelta;
                            }
                            else
                            {
                                pCurrentProcess->ProcessGreet(this, DIALOGUE_TYPE_7, DIALOGUE_SUBTYPE_75, pPlayer_2, 0, false, false, false, false);
                                pPlayer_2->pCurrentProcess->SetAwarePlayerTimer(fAICommentWaitingForPlayerInput.Float());
                                BSTSingletonSDMBase_pinstanceS_MenuTopicManager->Initialize(this, false, 0, false);
                                BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bShowhelpbutton = true;
                            }
                            goto menu_done;
                        }
                    }

                    BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bShowhelpbutton = false;
                    BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bAllowInput = false;
                    BSTSingletonSDMBase_pinstanceS_MenuTopicManager->fRestartMenuOnFocus = FLT_MAX;

                menu_done:
                    ;
                }
            }

            if (!GetCurrentScene()->GetBit(9))
            {
                if (pPlayer_2->GetDistanceSqFromPoint(BSTSingletonSDMBase_pinstanceS_MenuTopicManager->QCenterPoint()) > fMaxDistance * fMaxDistance)
                {
                    if (!bDialogueDelayMenuExit.uValue.b)
                    {
                        if (!GetCurrentScene()->QTemplateFlag6())
                        {
                            GetCurrentScene()->SetPlayerWalkAway(true);
                            goto dialogue_done;
                        }
                    }
                    if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->fNotInMenuTimer <= 0.0f)
                    {
                        DialogueMenuUtils::CloseMenu();
                        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->SetOutofDialogueMenuTimer(BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(0xc) ? fGameOutofDialogueCameraMenuTimer.Float() : fGameOutofDialogueMenuTimer.Float());
                    }
                    goto dialogue_done;
                }
            }

            MenuTopicManager* pMenu = BSTSingletonSDMBase_pinstanceS_MenuTopicManager;   // Q14: the menu manager read once for the shut test and the shut call
            if (GetCurrentProcessLevel() == 0 && !pMenu->bShutMenu)
            {
                AIProcess* pPlayerProcess = pPlayer_2->pCurrentProcess;   // Q14: the player's process read into its own local
                if (pPlayerProcess->GetAwarePlayerTimer() < 0.0f)
                {
                    if (pCurrentProcess)
                        pCurrentProcess->ProcessGreet(this, DIALOGUE_TYPE_7, DIALOGUE_SUBTYPE_75, pPlayer_2, 0, false, false, false, false);
                    pPlayer_2->pCurrentProcess->SetAwarePlayerTimer(fAICommentWaitingForPlayerInput.Float());
                }
            }
            else
            {
                pMenu->SpeakerShutMenu(this, pPlayer_2->GetCurrentScene(), true);
                AIProcess* pProcess = pCurrentProcess;   // Q14: the process read once for the test, the first read and the update
                if (pProcess)
                    pProcess->ModAwarePlayerTimer(pProcess->GetAwarePlayerTimer() - pCurrentProcess->GetAwarePlayerTimer());
            }

        dialogue_done:
            ;
        }
        else
        {
            if (pPlayer_2->GetCurrentScene())
                pPlayer_2->GetCurrentScene()->SetPlayerWalkAway(true);
        }
    }
    else
    {
        BGSScene* pPlayerScene = pPlayer_2->GetCurrentScene();
        if (pPlayerScene)
        {
            SetCurrentScene(pPlayer_2->GetCurrentScene());
        }
        else if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bLeaveMenuOpen)
        {
            BSTSingletonSDMBase_pinstanceS_MenuTopicManager->SpeakerShutMenu(this, 0, true);
        }
    }

    if (pCurrentProcess && pCurrentProcess->GetGreetingsQueued())
    {
        pCurrentProcess->PlayQueuedGreeting(this);
    }
    else if (!IsTalking() && pPlayer_2->IsTalking())
    {
        if (pCurrentProcess && pCurrentProcess->GetPickNewIdle())
            PlayListenIdle(0);
    }

    if (GetCurrentScene() && GetCurrentScene()->GetBit(9))
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->SpeakerShutMenu(this, 0, true);
    }
    return bResult;
}
}   // namespace ns_Actor_UpdateInDialogue
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140d92c60  game/ai/Actor.cpp:28678
#pragma push_macro("F4_SLOTS10")
namespace ns_Actor_UpdateSoundCallBack {
class BGSNote;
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
extern RefHandle BSUntypedPointerHandle_21_5_hNull; // the null handle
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
extern ActorHandle BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(Actor* apPtr);

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>: the handle table
struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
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
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, ref);
    return ref;
}
class BSFixedStringCS {
public:
    void* pData;
};
extern unsigned int BSFixedStringCS_QLength(const BSFixedStringCS* self);      // BSFixedStringCS::QLength
extern const char* BSFixedString_QString(const BSFixedString* self);         // BSFixedString::QString

class TESTopic : public TESForm {
public:
    char pad_0020[0x12];
    unsigned short usSubtype; // 0x32: DIALOGUE_DATA subtype
};
class TESGlobal;
class TESTopicInfo : public TESForm {
public:
    TESTopic* pParentTopic;
    TESGlobal* pResetGlobal;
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
    BGSKeyword* pAnimFaceArchType;
    unsigned short uiPercent;
    BSFixedString strVoice;    // 0x18
    TESIdleForm* pSpeakerIdle; // 0x20
};
class DialogueItem;
extern void DialogueItem_dtor(DialogueItem* self); // ~DialogueItem
class TESQuest;
class DialogueItem {
public:
    ~DialogueItem() { DialogueItem_dtor(this); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    char lResponses[0x18];
    TESTopicInfo* pInfo; // 0x18
    TESTopic* pTopic;    // 0x20
    TESQuest* pQuest;
    char pad_0030[8];
    unsigned int CurrentResponse;
    bool bEndResponse; // 0x3c
    bool bCanSkip;
    bool bSubtitle; // 0x3e
};
extern DialogueResponse* DialogueItem_GetCurrentResponse(const DialogueItem* self); // GetCurrentResponse
extern bool DialogueItem_NextResponse(DialogueItem* self);                    // NextResponse

class ExtraSayToTopicInfo : public BSExtraData {
public:
    char pad_0018[0x20];
    const BGSSoundOutput* pSoundOutput;  // 0x38
    const BGSSoundCategory* pCategory;   // 0x40
};
extern DialogueItem* ExtraDataList_GetExtraSayToTopicDialogueItem(ExtraDataList* self);              // GetExtraSayToTopicDialogueItem
extern void ExtraDataList_RemoveSayToInfoExtra(ExtraDataList* self);                       // RemoveSayToInfoExtra
extern ExtraSayToTopicInfo* ExtraDataList_GetSayToExtra(const ExtraDataList* self); // GetSayToExtra

extern unsigned int BSSoundHandle_NullHandle; // BSSoundHandle's invalid id
// Both GetSoundType tests read only the low byte of the result.
extern unsigned int BSSoundHandle_IsValid(const BSSoundHandle* self);               // GetSoundType
extern bool BSSoundHandle_IsReady(const BSSoundHandle* self);               // IsReady
extern unsigned __int64 BSSoundHandle_GetDuration(const BSSoundHandle* self);   // GetDuration
// The audio flags are read at 0x20c in the platform instance.
class BSAudio {
public:
    char pad_0000[0x20c];
    unsigned int uiFlags;
};
extern BSAudio& BSAudioManager_QInstance();

enum ACTOR_SOUND_HANDLE { kVoice = 0 };
enum COMMAND_REFUSAL_TYPE : int;
enum OBJECT_ACTION : int;
enum SCENE_ACTION_TYPE : int;
enum ContainerMenuMode : int;
enum ACTOR_ACTION_TYPE : int;
enum TOPIC_INFO_RESULT_SCRIPT : int;

// AIProcess members
extern const BSSoundHandle& AIProcess_GetSoundHandle(const AIProcess* self, ACTOR_SOUND_HANDLE aeType);          // GetSoundHandle
extern void AIProcess_SetSoundHandle(AIProcess* self, ACTOR_SOUND_HANDLE aeType, const BSSoundHandle& aSound);   // SetSoundHandle
extern void AIProcess_SetDoingSayTo(AIProcess* self, bool abFlag);                               // SetDoingSayTo
extern TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* self);                                     // GetPackageThatIsRunning
extern void AIProcess_CleanUpGreetingInfo(AIProcess* self);                                            // CleanUpGreetingInfo
extern void AIProcess_SetSpeakingTopic(AIProcess* self, TESTopic* apTopic);                         // SetSpeakingTopic
extern void AIProcess_SetPlayingPCap(AIProcess* self, bool abFailed);                             // SetPCapLineFailed
extern void AIProcess_SetGreetingFlag(AIProcess* self, bool abFlag);                               // SetGreetingFlag
extern bool AIProcess_GetGreetingFlag(const AIProcess* self);                                      // GetGreetingFlag
extern DialogueItem* AIProcess_GetGreetingInfo(AIProcess* self);                                   // GetGreetingInfo
extern bool AIProcess_GetCommandState(const AIProcess* self);                                      // GetCommandWorkShopState
extern bool AIProcess_IsDoingCommand(const AIProcess* self);                                      // IsDoingCommand
extern void AIProcess_SetDoingCommand(AIProcess* self, bool abLineFired);                          // SetPCapLineFired
enum COMMAND_TYPE : int;
enum DIALOGUE_TYPE { kCommand = 4 };
enum DIALOGUE_SUBTYPE : int;
extern bool AIProcess_ProcessGreet_DIALOGUE_TYPE(AIProcess* self, Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apTarget,
                          BGSDialogueBranch* apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack); // ProcessGreet
extern bool AIProcess_ProcessGreet_TESTopic(AIProcess* self, Actor* apActor, TESTopic* apGreetTopic, TESTopicInfo* apGreetTopicInfo,
                          bool abForceSub, bool abStop, bool abQue, bool abSayCallBack); // ProcessGreet
extern void AIProcess_ClearLipAnim(AIProcess* self, Actor* apActor);                            // ClearLipAnim
extern void AIProcess_SetLastGreeted(AIProcess* self, RefHandle ahRef);                           // SetLastGreeted
extern void AIProcess_ClearActionHeadTrackTarget(AIProcess* self, Actor* apForActor, bool abHoldDefault);     // ClearActionHeadTrackTarget
extern void AIProcess_ClearDialogHeadTrackTarget(AIProcess* self, Actor* apForActor, bool abHoldDefault);     // ClearDialogHeadTrackTarget
extern void AIProcess_ClearQueueofGreetings(AIProcess* self);                                            // ClearQueueofGreetings
extern TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess* self);                                     // GetRunOncePackage
extern void AIProcess_SetRunOncePackage(AIProcess* self, TESPackage* apPack, Actor* apActor);        // SetRunOncePackage
extern void AIProcess_SetSkipVoiceEndIdleStop(AIProcess* self, bool abValue);                              // SetSkipVoiceEndIdleStop
extern void AIProcess_SetHelloTimer(AIProcess* self, float afTimer);                             // SetHelloTimer
extern void AIProcess_ClearSubtitleItem(AIProcess* self);                                            // ClearSubtitleItem
extern void AIProcess_ResetFaceData(AIProcess* self, Actor& arActor, float afOverTime);          // ResetFaceData
extern bool AIProcess_IsPlayingPCap(const AIProcess* self);                                      // IsPlayingPCap
extern const BSFixedStringCS& AIProcess_GetSubtitleItem(const AIProcess* self);                    // GetSubtitleItem

// TESObjectREFR members
extern void TESObjectREFR_SetSayToTopic(TESObjectREFR* self, TESTopic* apTopic);                     // SetSayToTopic
extern COMMAND_REFUSAL_TYPE TESObjectREFR_CalculateWouldDoFavor(TESObjectREFR* self, Actor* apActor);                         // CalculateWouldDoFavor
extern void TESObjectREFR_SetAction(TESObjectREFR* self, OBJECT_ACTION aeType);                            // SetAction
extern void TESObjectREFR_SetActionRef(TESObjectREFR* self, TESObjectREFR* apRefIn);                // SetActionRef
extern bool TESObjectREFR_VoiceSoundFunction(TESObjectREFR* self, BSSoundHandle& arOutHandle, TESTopic* apTopic, Actor* apTarget,
                          const BGSSoundOutput* apOutputModel, const BGSSoundCategory* apCategory); // VoiceSoundFunction
extern void TESObjectREFR_SetCurrentSceneActionComplete(TESObjectREFR* self, SCENE_ACTION_TYPE aeType);                            // SetCurrentSceneActionComplete
extern void TESObjectREFR_Events_SendCommandModeGiveCommand(const NiPointer<TESObjectREFR>& ahActor, const NiPointer<TESObjectREFR>& ahTarget,
                          int aiCommandValue); // TESObjectREFR_Events::SendCommandModeGiveCommand
extern void TESObjectREFR_Events_SendActivate(const NiPointer<TESObjectREFR>& ahObjectActivated,
                          const NiPointer<TESObjectREFR>& ahActionRef); // TESObjectREFR_Events::SendActivate
extern void ContainerMenu_OpenContainerMenu(TESObjectREFR& arContainer, ContainerMenuMode aeMode, bool aContainerAnimatingOpen); // ContainerMenu::OpenContainerMenu
extern BGSScene* TESTopicInfo_RunResult(TESTopicInfo* self, TOPIC_INFO_RESULT_SCRIPT aeScript, RefHandle ahRef, bool abSkipSceneStart); // RunResult
extern BGSScene* BGSNote_GetNoteScene(const BGSNote* self);                                   // BGSNote::GetNoteScene
extern void BGSScene_SetCurrentActionComplete(BGSScene* self, TESObjectREFR* apRef, SCENE_ACTION_TYPE aeType);           // SetCurrentActionComplete
extern void BGSScene_EvaluateOutsideActorAction(BGSScene* self, const TESObjectREFR* apRef, ACTOR_ACTION_TYPE aeAction, bool abActionDone); // EvaluateOutsideActorAction

// Member calls: the listing loads the manager pointer before it evaluates ShowSubtitle's arguments
class SubtitleManager {
public:
    void HideSubtitle(TESObjectREFR* apSpeaker);
    void ShowSubtitle(TESObjectREFR* apSpeaker, const BSFixedStringCS& arSubtitleText, TESTopicInfo* apTopicInfo,
                      bool aSpokenToPlayer);
};
extern SubtitleManager* BSTSingletonSDMBase_pinstanceS_SubtitleManager;

class MenuTopicManager {
public:
    char pad_0000[0x18];
    RefHandle hLastSpeaker; // 0x18
    char pad_001c[0x30];
    bool bMenuOpen; // 0x4c
    bool bShutMenu;
    bool bCanSkip; // 0x4e
};
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void MenuTopicManager_SetLastSpeaker(MenuTopicManager* self, Actor* apActor); // SetLastSpeaker

class BSFaceGenManager {
public:
    char pad_0000[0x34a4];
    bool bFlag; // 0x34a4 (name not in the facts)
};
extern BSFaceGenManager* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;

extern const float fAIHelloTimer_uValue_str; // hello timer value
extern const float real_bf800000; // -1.0
extern const float real_3a83126f; // milliseconds to seconds
extern const float fAIDefaultSpeechMult_uValue_str; // seconds per character
extern const float fDialoguePaddedAudioLengthMin_uValue_str;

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
    RefHandle Actor_GetHeadingTarget();

    RefHandle& DialogueTarget() { return reinterpret_cast<RefHandle&>(hDialogueItemTarget); }
    ActorFlags& Flags() { return *reinterpret_cast<ActorFlags*>(m_uFlags); }
};
extern void Actor_SetCommandState(Actor* self, bool abFlag, bool abWorkShopCommandMode);       // SetCommandState
extern void Actor_InitiateFavorPackage(Actor* self, TESObjectREFR* apRef, COMMAND_TYPE aeType);              // InitiateFavorPackage
extern bool Actor_PlayTalkIdle(Actor* self, TESIdleForm* apResponseSpeakerIdle, const char* arSoundFile); // PlayTalkIdle
extern Actor* TESObjectREFR_pPlayerRefr; // the player as an Actor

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
extern PlayerCharacter* pPlayer_2;
inline PlayerCharacter* PlayerCharacter::GetSingleton() { return pPlayer_2; }

struct PlayerCommand {
    const PlayerCharacter& player;
    COMMAND_TYPE GetType() const { return player.eCurrentCommand; }
    bool ShouldRespond() const { return player.bSayCommandResponse; }
};

extern void PlayerCharacter_ResetPlayerGreetFlag(PlayerCharacter* self);                   // ResetPlayerGreetFlag
extern void PlayerCharacter_SpeakDoneCallback(void* context, bool done);                    // SpeakDoneCallback
extern Actor* PlayerCharacter_GetActorDoingPlayerCommand(PlayerCharacter* self);                  // GetActorDoingPlayerCommand
extern void PlayerCharacter_SetActorDoingPlayerCommand(PlayerCharacter* self, Actor* apActor);    // SetActorDoingPlayerCommand
extern const BGSScene* PlayerCharacter_QHoloTapeScene(const PlayerCharacter* self);   // QHoloTapeScene

static inline ExtraDataList* GetExtraList(const TESObjectREFR* apRef) { return apRef->spExtraList.pPtr; }
// BSPointerHandle<Actor> of a live actor (no handle while its handle count is zero)
static inline ActorHandle GetHandle(Actor* apActor)
{
    if (!(apActor->m_uiRefCount & 0x3ff))
        return ActorHandle(BSUntypedPointerHandle_21_5_hNull);
    return BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(apActor);
}
static inline ActorHandle GetSpeakerHandle(Actor* actor)
{
    if (!(actor->m_uiRefCount & 0x3ff))
        return ActorHandle(BSUntypedPointerHandle_21_5_hNull);
    const ActorHandle h = BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(actor);
    return h;
}
// NiTFlags-style bit read
static inline bool TestBit(unsigned int auiFlags, unsigned int auiBit) { return (auiFlags >> auiBit) & 1; }

// Actor::UpdateSoundCallBack uses virtual calls at slots 92, 254 and 274.
// ActorSound supplies those slots while keeping the shared Actor layout.
// src: PC_PDB_2019 0x140d92c60
void ActorSound::UpdateSoundCallBack(bool abEndSceneAction)
{
    BSSoundHandle handle = AIProcess_GetSoundHandle(pCurrentProcess, kVoice);
    if (cSoundCallBackSet == 0 && ExtraDataList_GetExtraSayToTopicDialogueItem(GetExtraList(this))) {
        TESObjectREFR_SetSayToTopic(this, 0);
        delete ExtraDataList_GetExtraSayToTopicDialogueItem(GetExtraList(this));
        ExtraDataList_RemoveSayToInfoExtra(GetExtraList(this));
        if (!Flags().Test(28))
            fVoiceTimer = 1.0f;
        AIProcess_SetDoingSayTo(pCurrentProcess, false);
        Flags().Set(0x180);
        RefHandle htarget(hDialogueItemTarget.iBits);
        NiPointer<TESObjectREFR> spactortarget;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(htarget, spactortarget);
        if (spactortarget == pPlayer_2)
            PlayerCharacter_ResetPlayerGreetFlag(pPlayer_2);
        if (pCurrentProcess) {
            TESPackage* ppackage = AIProcess_GetPackageThatIsRunning_2(pCurrentProcess);
            if (ppackage && ppackage->cPackageType == 0x1c && Flags().Test(28)) {
                if (Flags().Test(7))
                    static_cast<TESPackageType1c*>(ppackage)->fValue = 0.3f;
                else
                    static_cast<TESPackageType1c*>(ppackage)->fValue = 20.0f;
            }
        }
        Flags().Set(0x100);
        BSTSingletonSDMBase_pinstanceS_SubtitleManager->HideSubtitle(this);
        AIProcess_CleanUpGreetingInfo(pCurrentProcess);
        cSoundCallBackSet = -1;
        AIProcess_SetSpeakingTopic(pCurrentProcess, 0);
        DialogueTarget() = BSUntypedPointerHandle_21_5_hNull;
        AIProcess_SetPlayingPCap(pCurrentProcess, false);
    } else if (cSoundCallBackSet == 1) {
        Flags().Set(0x180);
        AIProcess_SetPlayingPCap(pCurrentProcess, false);
        AIProcess_SetGreetingFlag(pCurrentProcess, false);
        bool bdone = false;
        DialogueItem* pitem = AIProcess_GetGreetingInfo(pCurrentProcess);
        if (this == TESObjectREFR_pPlayerRefr) {
            PlayerCharacter_SpeakDoneCallback(0, true);
            Actor* pcommanded = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_2);
            if (pcommanded) {
                if (pcommanded->pCurrentProcess && pitem && pitem->pTopic->usSubtype == 0xb) {
                    Actor_SetCommandState(pcommanded, false, false);
                } else if (pitem && pitem->pTopic->usSubtype >= 4 && pitem->pTopic->usSubtype <= 0x10) {
                    NiPointer<TESObjectREFR> spactor(pcommanded);
                    NiPointer<TESObjectREFR> target(PlayerCharacter::GetSingleton()->GetCommandTarget());
                    const PlayerCommand command = { *PlayerCharacter::GetSingleton() };
                    COMMAND_TYPE ecommand = command.GetType();
                    if (command.ShouldRespond()) {
                        if (!AIProcess_GetCommandState(pcommanded->pCurrentProcess)) {
                            if (!slot254())
                                AIProcess_ProcessGreet_DIALOGUE_TYPE(pcommanded->pCurrentProcess, pcommanded, kCommand, DIALOGUE_SUBTYPE(0x15), pPlayer_2, 0, false, false,
                                              true, false);
                            PlayerCharacter_SetActorDoingPlayerCommand(pPlayer_2, 0);
                        } else {
                            PlayerCharacter::GetSingleton()->bSayCommandResponse = false;
                            AIProcess_ProcessGreet_DIALOGUE_TYPE(pcommanded->pCurrentProcess, pcommanded, kCommand, DIALOGUE_SUBTYPE(0x12), pPlayer_2, 0, false, false, true,
                                          false);
                        }
                    }
                    TESObjectREFR_Events_SendCommandModeGiveCommand(spactor, target, ecommand);
                    if (target) {
                        if (TestBit(target->sInGameFormFlags, 4)) {
                            AIProcess_ProcessGreet_DIALOGUE_TYPE(pcommanded->pCurrentProcess, pcommanded, kCommand, DIALOGUE_SUBTYPE(0x14), pPlayer_2, 0, false, false, true,
                                          false);
                            AIProcess_SetDoingCommand(pcommanded->pCurrentProcess, false);
                        } else if (TESObjectREFR_CalculateWouldDoFavor(target, pcommanded) == 0) {
                            Actor_InitiateFavorPackage(pcommanded, target, ecommand);
                        }
                    }
                    if (target == pcommanded) {
                        TESObjectREFR_Events_SendActivate(NiPointer<TESObjectREFR>(target), NiPointer<TESObjectREFR>(pcommanded));
                        TESObjectREFR_SetAction(this, OBJECT_ACTION(2));
                        TESObjectREFR_SetActionRef(this, pcommanded);
                    }
                    if (AIProcess_IsDoingCommand(pcommanded->pCurrentProcess))
                        AIProcess_ProcessGreet_DIALOGUE_TYPE(pcommanded->pCurrentProcess, pcommanded, kCommand, DIALOGUE_SUBTYPE(0x13), pPlayer_2, 0, false, false, true,
                                      false);
                }
            }
        }
        RefHandle htarget(hDialogueItemTarget.iBits);
        NiPointer<TESObjectREFR> spactortarget;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(htarget, spactortarget);
        if (!pitem) {
            pitem = ExtraDataList_GetExtraSayToTopicDialogueItem(GetExtraList(this));
            if (pitem && DialogueItem_GetCurrentResponse(pitem)) {
                ExtraSayToTopicInfo* psayto = ExtraDataList_GetSayToExtra(GetExtraList(this));
                const BGSSoundOutput* poutput = 0;
                const BGSSoundCategory* pcategory = 0;
                if (psayto) {
                    poutput = psayto->pSoundOutput;
                    pcategory = psayto->pCategory;
                }
                TESObjectREFR_VoiceSoundFunction(this, handle, 0, this, poutput, pcategory);
                AIProcess_SetSoundHandle(pCurrentProcess, kVoice, handle);
                cSoundCallBackSet = 3;
            }
        } else {
            unsigned short usubtype = pitem->pTopic->usSubtype;
            if (usubtype == 0x75)
                bdone = true;
            else if (usubtype == 0x17)
                ContainerMenu_OpenContainerMenu(*this, ContainerMenuMode(3), false);
            DialogueItem_NextResponse(pitem);
            if (DialogueItem_GetCurrentResponse(pitem)) {
                cSoundCallBackSet = -1;
                BSTSingletonSDMBase_pinstanceS_SubtitleManager->HideSubtitle(this);
                AIProcess_ClearLipAnim(pCurrentProcess, this);
                AIProcess_ProcessGreet_TESTopic(pCurrentProcess, this, 0, 0, false, false, false, false);
                return;
            }
        }
        if (cSoundCallBackSet != 3 && (!pitem || !DialogueItem_GetCurrentResponse(pitem) || pitem->bEndResponse)) {
            if (this == TESObjectREFR_pPlayerRefr) {
                if (PlayerCharacter_QHoloTapeScene(pPlayer_2)) {
                    BGSScene* pscene = BGSNote_GetNoteScene(PlayerCharacter::GetSingleton()->GetCurrentHolotape());
                    if (abEndSceneAction)
                        BGSScene_SetCurrentActionComplete(pscene, pPlayer_2, SCENE_ACTION_TYPE(6));
                } else if (abEndSceneAction) {
                    TESObjectREFR_SetCurrentSceneActionComplete(pPlayer_2, SCENE_ACTION_TYPE(6));
                }
            }
            NiPointer<TESObjectREFR> spHeadingTarget = Resolve(Actor_GetHeadingTarget());
            if (spHeadingTarget) {
                Actor* pactor = spHeadingTarget->cFormType == 0x41 ? static_cast<Actor*>(spHeadingTarget.operator->()) : 0;
                if (pactor && pactor->pCurrentProcess && pactor != pPlayer_2) {
                    AIProcess_SetLastGreeted(pactor->pCurrentProcess, BSUntypedPointerHandle_21_5_hNull);
                    AIProcess_ClearActionHeadTrackTarget(pactor->pCurrentProcess, pactor, true);
                }
            }
            if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen) {
                BGSScene* pscene = GetCurrentScene();
                if (pscene && TestBit(pscene->m_uFlags, 2)) {
                    BGSScene_EvaluateOutsideActorAction(pscene, this, ACTOR_ACTION_TYPE(2), true);
                    AIProcess_ClearQueueofGreetings(pCurrentProcess);
                }
                if (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(pCurrentProcess) && AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(pCurrentProcess)->cPackageType == 1)
                    AIProcess_SetRunOncePackage(pCurrentProcess, 0, this);
            }
            ActorHandle hme = GetHandle(this);
            if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->hLastSpeaker.iBits == hme.iBits)
                MenuTopicManager_SetLastSpeaker(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, 0);
            bool bholddefault = true;
            if (this == TESObjectREFR_pPlayerRefr)
                bholddefault = false;
            AIProcess_ClearActionHeadTrackTarget(pCurrentProcess, this, bholddefault);
            AIProcess_ClearDialogHeadTrackTarget(pCurrentProcess, this, bholddefault);
            if (spactortarget == pPlayer_2)
                PlayerCharacter_ResetPlayerGreetFlag(pPlayer_2);
            AIProcess_CleanUpGreetingInfo(pCurrentProcess);
            AIProcess_SetSkipVoiceEndIdleStop(pCurrentProcess, false);
            if (uiMoreFlags & 1)
                AIProcess_SetHelloTimer(pCurrentProcess, fAIHelloTimer_uValue_str);
            uiMoreFlags &= ~1u;
            TESObjectREFR_SetSayToTopic(this, 0);
            if (!GetCurrentScene())
                AIProcess_SetSpeakingTopic(pCurrentProcess, 0);
            bdone = true;
        }
        BSTSingletonSDMBase_pinstanceS_SubtitleManager->HideSubtitle(this);
        AIProcess_ClearLipAnim(pCurrentProcess, this);
        fVoiceTimer = -1.0f;
        if (bdone) {
            cSoundCallBackSet = -1;
            return;
        }
    } else if (cSoundCallBackSet == 2) {
        bool bgreet = false;
        bool bdone = false;
        AIProcess_SetPlayingPCap(pCurrentProcess, false);
        DialogueItem* pitem = AIProcess_GetGreetingInfo(pCurrentProcess);
        if (pitem) {
            DialogueItem_NextResponse(pitem);
            if (!pitem->bEndResponse && DialogueItem_GetCurrentResponse(pitem)) {
                if (!pitem->bEndResponse)
                    bgreet = true;
            } else {
                if (pitem->pTopic->usSubtype == 0x75)
                    bdone = true;
                AIProcess_CleanUpGreetingInfo(pCurrentProcess);
                TESObjectREFR_SetSayToTopic(this, 0);
                if (uiMoreFlags & 1)
                    AIProcess_SetHelloTimer(pCurrentProcess, fAIHelloTimer_uValue_str);
                uiMoreFlags &= ~1u;
                AIProcess_SetSkipVoiceEndIdleStop(pCurrentProcess, false);
            }
        }
        slot274(true);
        Flags().Set(0x180);
        if (this == TESObjectREFR_pPlayerRefr)
            PlayerCharacter_SpeakDoneCallback(0, true);
        AIProcess_ClearLipAnim(pCurrentProcess, this);
        BSTSingletonSDMBase_pinstanceS_SubtitleManager->HideSubtitle(this);
        AIProcess_ClearSubtitleItem(pCurrentProcess);
        fVoiceTimer = -1.0f;
        if (!GetCurrentScene())
            AIProcess_SetSpeakingTopic(pCurrentProcess, 0);
        cSoundCallBackSet = -1;
        if (bgreet) {
            AIProcess_ProcessGreet_TESTopic(pCurrentProcess, this, 0, 0, false, false, false, false);
        } else if (bdone) {
            cSoundCallBackSet = -1;
            return;
        }
    }
    if (cSoundCallBackSet == 3) {
        if (!TestBit(BSAudioManager_QInstance().uiFlags, 5) && static_cast<unsigned char>(BSSoundHandle_IsValid(&handle)) &&
            (!BSSoundHandle_IsReady(&handle) || (fVoiceTimer != real_bf800000 && Flags().Test(28)))) {
            if (static_cast<unsigned char>(BSSoundHandle_IsValid(&handle)))
                return;
            if (Flags().Test(8) && Flags().Test(7) && (!TestBit(uiMoreFlags, 3) || !BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bCanSkip))
                return;
        }
        if (BSSoundHandle_NullHandle == handle.iSoundID)
            return;
        if (static_cast<unsigned char>(BSSoundHandle_IsValid(&handle)) && !TestBit(BSAudioManager_QInstance().uiFlags, 5)) {
            fVoiceTimer = (float)BSSoundHandle_GetDuration(&handle) * real_3a83126f;
            if (fVoiceLengthTotal > 0.0f)
                fVoiceTimer = fVoiceLengthTotal + fVoiceTimer;
        }
        DialogueItem* pgreet = AIProcess_GetGreetingInfo(pCurrentProcess);
        if (pgreet && pgreet->pInfo)
            TESTopicInfo_RunResult(pgreet->pInfo, TOPIC_INFO_RESULT_SCRIPT(0), GetSpeakerHandle(this), false);
        if (!BSSoundHandle_GetDuration(&handle)) {
            unsigned __int64 ulength = 20;
            if (pgreet && DialogueItem_GetCurrentResponse(pgreet) && BSFixedStringCS_QLength(&DialogueItem_GetCurrentResponse(pgreet)->cText) > 20)
                ulength = BSFixedStringCS_QLength(&DialogueItem_GetCurrentResponse(pgreet)->cText);
            fVoiceTimer = (float)ulength * fAIDefaultSpeechMult_uValue_str;
        }
        cSoundCallBackSet = 4;
        fVoiceLengthTotal = fVoiceTimer;
        if (AIProcess_GetGreetingFlag(pCurrentProcess)) {
            if (!BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->bFlag)
                AIProcess_ResetFaceData(pCurrentProcess, *this, 0.0f);
            if (!AIProcess_IsPlayingPCap(pCurrentProcess) && pgreet) {
                DialogueResponse* presponse = DialogueItem_GetCurrentResponse(pgreet);
                if (presponse)
                    Actor_PlayTalkIdle(this, presponse->pSpeakerIdle, BSFixedString_QString(&presponse->strVoice));
            }
            if (pgreet && DialogueItem_GetCurrentResponse(pgreet)) {
                unsigned __int64 ulength = BSFixedStringCS_QLength(&DialogueItem_GetCurrentResponse(pgreet)->cText);
                if (this != TESObjectREFR_pPlayerRefr || !(fVoiceLengthTotal > fDialoguePaddedAudioLengthMin_uValue_str) ||
                    (float)ulength * fAIDefaultSpeechMult_uValue_str * fDialoguePaddedAudioLengthMin_uValue_str > fVoiceLengthTotal) {
                    TESTopic* ptopic = pgreet->pTopic;
                    TESTopicInfo* pinfo = pgreet->pInfo;
                    unsigned int usubtype = ptopic ? ptopic->usSubtype : 0x7d;
                    if (pinfo && !(usubtype >= 0x71 && usubtype <= 0x74)) {
                        SubtitleManager* psubtitles = BSTSingletonSDMBase_pinstanceS_SubtitleManager;
                        psubtitles->ShowSubtitle(this, AIProcess_GetSubtitleItem(pCurrentProcess), pinfo, pinfo->ucSubtitlePriority == 3);
                    }
                    pgreet->bSubtitle = true;
                }
            }
        }
        cSoundCallBackSet = -1;
    }
}
}   // namespace ns_Actor_UpdateSoundCallBack
#pragma pop_macro("F4_SLOTS10")

// @f4 0x140d97520  game/ai/Actor.cpp:4619
namespace ns_Actor_IsEscorterBehind {
class TESObjectCELL {
public:
    char pad00[0x40];
    unsigned char cellFlags;
};

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A() {}
    NiPoint3A(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; }
    NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
    NiPoint3A operator-(const NiPoint3A &p) const { return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&p.x)); }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char pad30[0xb8 - 0x30];
    TESObjectCELL *parentCell;
    char padC0[0xd0 - 0xc0];
    NiPoint3A position;
};

class TESPackage;
class Actor;

struct SmartPtr;
__declspec(noalias) bool ResolveHandle(const unsigned *, SmartPtr &);
struct SmartPtr {
    TESObjectREFR *p;
    __forceinline SmartPtr(const unsigned *ahHandle) : p(0) { ResolveHandle(ahHandle, *this); }
    ~SmartPtr() { if (p) p->DecRefCount(); }
};

class TESPackage {
public:
    char pad00[0x24];
    unsigned char type;
    const NiPoint3 GetLocationCoord(Actor *apActor);
};

extern TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *self);
extern TESObjectCELL *TESPackage_GetLocationCell(TESPackage *self, Actor *apActor);
unsigned *AIProcess_GetTarget(AIProcess *self, unsigned *out);
extern TESObjectREFR *pPlayer_2;

class Actor : public TESObjectREFR {
public:
    char pad_d0[0x300 - 0xe0];
    AIProcess *pCurrentProcess;
    bool IsEscorterBehind();
};

// src: PC_PDB_2019 0x140d97520
bool Actor::IsEscorterBehind() {
    bool bResult = false;
    if (pCurrentProcess) {
        TESPackage *pPackage = AIProcess_GetPackageThatIsRunning_2(pCurrentProcess);
        unsigned hTarget;
        SmartPtr sptarget(AIProcess_GetTarget(pCurrentProcess, &hTarget));
        if (pPackage && pPackage->type == 2 && sptarget.p == pPlayer_2 && sptarget.p) {
            NiPoint3A toMe = position - NiPoint3A(pPackage->GetLocationCoord(this));
            NiPoint3A toTarget = sptarget.p->position - NiPoint3A(pPackage->GetLocationCoord(this));
            TESObjectCELL *pCell = pPlayer_2->parentCell;
            TESObjectCELL *pPlayerCell;
            if (!(pCell && (pCell->cellFlags & 1) && TESPackage_GetLocationCell(pPackage, this) &&
                  (TESPackage_GetLocationCell(pPackage, this)->cellFlags & 1) &&
                  TESPackage_GetLocationCell(pPackage, this) != (pPlayerCell = pPlayer_2->parentCell))) {
                if (toMe.Length() > toTarget.Length())
                    bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace ns_Actor_IsEscorterBehind

// @f4 0x140d9a170  game/ai/Actor.cpp:3817
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_Actor_MovetoHigh {
#define NIPOINT3OPS_SPECIAL_MEMBERS
class AIProcess;
class Actor;
class ActorValueInfo;
class TESObjectREFR;

extern __declspec(thread) unsigned etMemContextS;
extern __declspec(thread) unsigned BGSSaveLoadGame_iThreadSpecificFlags;
inline bool GetThreadFlag(unsigned bit) { return (BGSSaveLoadGame_iThreadSpecificFlags >> bit) & 1; }
class MemoryContext {
  unsigned previous;

public:
  MemoryContext(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

struct NullHandleVal { unsigned iBits; };
extern NullHandleVal BSUntypedPointerHandle_21_5_hNull;
template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull.iBits) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static HandleType CreateHandle(T *apPtr);
  static HandleType GetHandle(T *apPtr) {
    if (apPtr) { if ((apPtr->m_uiRefCount & 0x3ff) == 0) return HandleType(); return CreateHandle(apPtr); } return HandleType();
  }
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) {
    Interface::GetSmartPointer(aHandle, *this);
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
typedef BSPointerHandleSmartPointer<RefManager> RefSmartPointer;

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  const T &operator[](unsigned auiIndex) const {
    return data[auiIndex];
  }
  unsigned FindHandleBits(int aBits) const {
    unsigned iIndex = 0xffffffff;
    for (unsigned i = 0; i < size; ++i) {
      if (iIndex != 0xffffffff) break;
      if (static_cast<int>(static_cast<const T *>(data)[i].iBits) == aBits)
        iIndex = i;
    }
    return iIndex;
  }
  int Find(const T &aItem) const {
    int iIndex = -1;
    unsigned uiSize = size;
    for (unsigned i = 0; i < uiSize && iIndex == -1; ++i) {
      if ((*this)[i] == aItem)
        iIndex = i;
    }
    return iIndex;
  }
};

enum SIT_SLEEP_STATE {};
enum PROCESS_TYPE {};

class ProcessLists {
public:
  char data[0x40];
  BSTArray<ActorHandle> HighActorHandleArray;
  void InsertAliveActor(ActorHandle ahActor);
  void RemoveReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);
  void AddReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);
};
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
inline ProcessLists *GetProcessLists() { return BSTSingletonSDMBase_pinstanceS_ProcessLists; }


struct GameState {
  char data[0x360];
  unsigned uiFlags;
  bool GetFlag(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
extern GameState *pSaveLoadGame;
extern Actor *pPlayer_2;
extern float fPlayerTeleportFadeSeconds_uValue_str;
extern float fElevatorFadeStartTime_uValue_str;

class ActorValue {
public:
  ActorValueInfo* pad0;
  ActorValueInfo *actionPoints;
  char pad1[0xd8 - 0x10];
  ActorValueInfo *health;
  char pad2[0x240 - 0xe0];
  ActorValueInfo *stamina;
};

class BGSLoadGameSubBuffer {
public:
  char *pBuffer;
};

class ExtraDataList {
public:
  bool ExtraDataList_HasBadPosition();
  void ExtraDataList_RemoveBadPositionExtra();
  RagDollData *GetRagDollData();
  const BGSLoadGameSubBuffer &GetSavedHavokData() const;
};



class TESPackage {
public:
  char form[0x24];
  char cPackType;
};

struct ActorPackage {
  char lock[8];
  TESPackage *pPackage;
  char data[0x24 - 0x10];
  unsigned uiModifiedPackageFlag;
  bool GetFlag(unsigned bit) const {
    return (uiModifiedPackageFlag >> bit) & 1;
  }
};

class AIProcess {
public:
  AIProcess *ResetProcRetThis() {
    TESPackage *pRunning = AIProcess_GetPackageThatIsRunning_2();
    if (pRunning && pRunning->cPackType == 6)
      SetProcedureIndexRunning(0);
    return this;
  }
public:
  char data[0x18];
  ActorPackage CurrentPackage;
  char more[0xdf - 0x40];
  unsigned char cProcessLevel;
  ActorPackage *GetCurrentPackage() {
    return CurrentPackage.pPackage ? &CurrentPackage : 0;
  }
  void ClearFurniture(Actor &arActor, SIT_SLEEP_STATE aNewState);
  void SetSitSleepState(Actor *apActor, SIT_SLEEP_STATE aeState);
  bool CheckforNewPackage(Actor *apActor, bool abFlag);
  void MoveToHigh(Actor &arActor);
  void FadeOut(Actor *apActor, TESObjectREFR *apRef, bool abTeleport);
  bool FadeUpdate(Actor *apActor, float afFadeDuration);
  void SetElevatorFadeTimer(float afTime);
  void ClearFaceAnimationData();
  bool AIProcess_GetAlert() const;
  void SetLastSeenLocationFromTarget();
  TESPackage *AIProcess_GetPackageThatIsRunning_2();
  void SetProcedureIndexRunning(int ainumb);
  bool IsAFollower() const;
  ObjectRefHandle AIProcess_GetTarget();
  void AIProcess_SetFollower(bool abFlag);
  void CheckCachedValueFlags(Actor *apActor);
  void AIProcess_CloseEyes(Actor &arActor);
  void FadeIn(Actor *apActor, bool abTeleport);
};

inline TESPackage *GetRunningPackage(AIProcess *apProcess) {
  return apProcess ? apProcess->AIProcess_GetPackageThatIsRunning_2() : 0;
}

inline void ResetProcedure(AIProcess *apProcess) {
  if (!apProcess)
    return;
  TESPackage *pPackage = apProcess->AIProcess_GetPackageThatIsRunning_2();
  if (!pPackage || pPackage->cPackType != 6)
    return;
  apProcess->SetProcedureIndexRunning(0);
}
inline TESPackage *GetRunningPackage2(AIProcess *apProcess) {
  if (!apProcess)
    return 0;
  return apProcess->AIProcess_GetPackageThatIsRunning_2();
}
struct IMovementPlayerControls {
  virtual void ControlsMethod0();
  virtual void ControlsMethod1();
  virtual void OnMoveToHigh();
};
struct MovementControllerBase {
  virtual ~MovementControllerBase();
  char data[0x120];
};
class MovementControllerNPC : public MovementControllerBase,
                              public IMovementPlayerControls {
public:
  void MovementControllerNPC_OnMoveToHigh();
};

class TESObjectCELL {
public:
  char form[0x10];
  unsigned uiFormFlags;
  bool GetFlag(unsigned bit) const { return (uiFormFlags >> bit) & 1; }
};

class TESRace {
public:
  char data[0x1d8];
  unsigned uiRaceFlags;
  bool GetFlag(unsigned bit) const { return (uiRaceFlags >> bit) & 1; }
};

class TESActorBaseData {
public:
  void *vtable;
  unsigned uiActorBaseFlags;
  bool GetFlag(unsigned bit) const { return (uiActorBaseFlags >> bit) & 1; }
  void TESActorBaseData_SetFlagBit(int aiFlag, bool abVal, bool abAddChange);
};
class TESNPC {
public:
  char form[0x68];
  TESActorBaseData ActorData;
};

class TESFileArray;
class TESForm {
public:
  virtual void FormMethod0();
  virtual void FormMethod1();
  virtual void FormMethod2();
  virtual void FormMethod3();
  virtual void FormMethod4();
  virtual void FormMethod5();
  virtual void FormMethod6();
  virtual void FormMethod7();
  virtual void FormMethod8();
  virtual void FormMethod9();
  virtual void FormMethod10();
  virtual void FormMethod11();
  virtual void FormMethod12();
  virtual bool AddChange(unsigned auiChangeFlags);
  virtual void FormMethod14();
  virtual void FormMethod15();
  virtual void FormMethod16();
  virtual void FormMethod17();
  virtual void FormMethod18();
  virtual void FormMethod19();
  virtual void FormMethod20();
  virtual void FormMethod21();
  virtual void FormMethod22();
  virtual void FormMethod23();
  virtual void FormMethod24();
  virtual void FormMethod25();
  virtual void FormMethod26();
  virtual void FormMethod27();
  virtual void FormMethod28();
  virtual void FormMethod29();
  virtual void FormMethod30();
  virtual void FormMethod31();
  virtual void FormMethod32();
  virtual void FormMethod33();
  virtual void FormMethod34();
  virtual void FormMethod35();
  virtual void FormMethod36();
  virtual void FormMethod37();
  virtual void FormMethod38();
  virtual void FormMethod39();
  virtual void FormMethod40();
  virtual void FormMethod41();
  virtual void FormMethod42();
  virtual void FormMethod43();
  virtual void FormMethod44();
  virtual void FormMethod45();
  virtual void FormMethod46();
  virtual void FormMethod47();
  virtual void FormMethod48();
  virtual void FormMethod49();
  virtual void FormMethod50();
  virtual void FormMethod51();
  virtual void FormMethod52();
  virtual void FormMethod53();
  virtual void FormMethod54();
  virtual void FormMethod55();
  virtual void FormMethod56();
  virtual void FormMethod57();
  virtual void FormMethod58();
  virtual void FormMethod59();
  virtual void FormMethod60();
  virtual void FormMethod61();
  virtual void FormMethod62();
  virtual void FormMethod63();
  virtual void FormMethod64();
  virtual void FormMethod65();
  virtual void FormMethod66();
  virtual void FormMethod67();
  virtual void FormMethod68();
  virtual void FormMethod69();
  virtual void FormMethod70();
  virtual void FormMethod71();
  virtual void FormMethod72();
  virtual void FormMethod73();
  TESFileArray* pSourceFiles;
  unsigned uiFormFlags;
  unsigned uiFormID;
  unsigned short usInGameFormFlags;
  unsigned char cFormType;
  bool GetFormFlag(unsigned bit) const { return (uiFormFlags >> bit) & 1; }
};

struct BSTEventSinkActiveGraph {
  virtual ~BSTEventSinkActiveGraph();
};
struct BSTEventSinkAnimationGraph {
  virtual ~BSTEventSinkAnimationGraph();
};
struct BSTEventSinkInventoryList {
  virtual ~BSTEventSinkInventoryList();
};
class ActorValueOwner {
public:
  virtual void OwnerMethod0();
  virtual void OwnerMethod1();
  virtual void OwnerMethod2();
  virtual float GetActorValue(const ActorValueInfo &arInfo) const;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSinkActiveGraph,
                      public BSTEventSinkAnimationGraph,
                      public BSTEventSinkInventoryList,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
  virtual void RefMethod74();
  virtual void RefMethod75();
  virtual void RefMethod76();
  virtual void RefMethod77();
  virtual void RefMethod78();
  virtual void RefMethod79();
  virtual void RefMethod80();
  virtual void RefMethod81();
  virtual void RefMethod82();
  virtual void RefMethod83();
  virtual void RefMethod84();
  virtual void RefMethod85();
  virtual void RefMethod86();
  virtual void RefMethod87();
  virtual void RefMethod88();
  virtual void RefMethod89();
  virtual void RefMethod90();
  virtual void RefMethod91();
  virtual void RefMethod92();
  virtual void RefMethod93();
  virtual void RefMethod94();
  virtual void RefMethod95();
  virtual void RefMethod96();
  virtual void RefMethod97();
  virtual void RefMethod98();
  virtual void RefMethod99();
  virtual void RefMethod100();
  virtual void RefMethod101();
  virtual void RefMethod102();
  virtual void RefMethod103();
  virtual void RefMethod104();
  virtual void RefMethod105();
  virtual void RefMethod106();
  virtual void RefMethod107();
  virtual void RefMethod108();
  virtual void RefMethod109();
  virtual void RefMethod110();
  virtual void RefMethod111();
  virtual void RefMethod112();
  virtual void RefMethod113();
  virtual void RefMethod114();
  virtual void RefMethod115();
  virtual void RefMethod116();
  virtual void RefMethod117();
  virtual void RefMethod118();
  virtual void RefMethod119();
  virtual void RefMethod120();
  virtual void RefMethod121();
  virtual void RefMethod122();
  virtual void RefMethod123();
  virtual void RefMethod124();
  virtual void RefMethod125();
  virtual void RefMethod126();
  virtual void RefMethod127();
  virtual void RefMethod128();
  virtual void RefMethod129();
  virtual void RefMethod130();
  virtual void RefMethod131();
  virtual void RefMethod132();
  virtual void RefMethod133();
  virtual void RefMethod134();
  virtual void RefMethod135();
  virtual void RefMethod136();
  virtual void RefMethod137();
  virtual void RefMethod138();
  virtual void RefMethod139();
  virtual void RefMethod140();
  virtual void RefMethod141();
  virtual void RefMethod142();
  virtual void RefMethod143();
  virtual void RefMethod144();
  virtual void RefMethod145();
  virtual void RefMethod146();
  virtual void RefMethod147();
  virtual void RefMethod148();
  virtual void RefMethod149();
  virtual void RefMethod150();
  virtual void RefMethod151();
  virtual void RefMethod152();
  virtual void RefMethod153();
  virtual void RefMethod154();
  virtual void RefMethod155();
  virtual void RefMethod156();
  virtual void RefMethod157();
  virtual void RefMethod158();
  virtual void RefMethod159();
  virtual void RefMethod160();
  virtual void RefMethod161();
  virtual void RefMethod162();
  virtual void RefMethod163();
  virtual void RefMethod164();
  virtual void RefMethod165();
  virtual void RefMethod166();
  virtual void RefMethod167();
  virtual void RefMethod168();
  virtual void RefMethod169();
  virtual void RefMethod170();
  virtual void MoveHavok(bool abForceRec);
  virtual void RefMethod172();
  virtual void RefMethod173();
  virtual void RefMethod174();
  virtual void RefMethod175();
  virtual void RefMethod176();
  virtual void RefMethod177();
  virtual void RefMethod178();
  virtual void RefMethod179();
  virtual void RefMethod180();
  virtual void RefMethod181();
  virtual void RefMethod182();
  virtual void RefMethod183();
  virtual void RefMethod184();
  virtual void RefMethod185();
  virtual void RefMethod186();
  virtual void RefMethod187();
  virtual void RefMethod188();
  virtual void RefMethod189();
  virtual void RefMethod190();
  virtual void RefMethod191();
  virtual bool IsDead(bool abNotEssential) const;
  virtual void RefMethod193();
  virtual void RefMethod194();
  virtual void RefMethod195();
  virtual void RefMethod196();
  virtual void RefMethod197();
  char referenceData[0xb8 - 0x60];
  TESObjectCELL *pParentCell;
  char rotation[0xd0 - 0xc0];
  NiPoint3 Location;
  char padding[4];
  TESNPC *pObjectReference;
  char more[0x100 - 0xe8];
  ExtraDataList *pExtraList;
  char tail[8];
  bool GetEditorDead() const;
  bool HasLocationRefType(BGSLocationRefType *apType) const;
};
extern NiAVObject *TESObjectREFR_Get3D(TESObjectREFR const *self);


class ActorState {
public:
  virtual void StateMethod0();
  virtual void StateMethod1();
  virtual void StateMethod2();
  virtual void StateMethod3();
  virtual void StateMethod4();
  virtual void StateMethod5();
  virtual void StateMethod6();
  virtual void StateMethod7();
  virtual void StateMethod8();
  virtual void StateMethod9();
  virtual void StateMethod10();
  virtual void StateMethod11();
  virtual void StateMethod12();
  virtual void StateMethod13();
  virtual void StateMethod14();
  virtual void StateMethod15();
  virtual void StateMethod16();
  virtual void StateMethod17();
  virtual void StateMethod18();
  virtual void StateMethod19();
  virtual void StateMethod20();
  virtual void StateMethod21();
  virtual void StateMethod22();
  virtual void StateMethod23();
  virtual void StateMethod24();
  virtual void StateMethod25();
  virtual void StateMethod26();
  virtual void StateMethod27();
  virtual void StateMethod28();
  virtual void StateMethod29();
  virtual void StateMethod30();
  virtual void StateMethod31();
  virtual void StateMethod32();
  virtual void StateMethod33();
  virtual void StateMethod34();
  virtual void StateMethod35();
  virtual int DoGetSitSleepState() const;
  unsigned moveMode : 14;
  unsigned flyState : 3;
  unsigned lifeState : 4;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
  virtual void ActorMethod198();
  virtual void ActorMethod199();
  virtual void ActorMethod200();
  virtual void DrawWeaponMagicHands(bool abDraw);
  virtual void ActorMethod202();
  virtual void ActorMethod203();
  virtual void ActorMethod204();
  virtual void ActorMethod205();
  virtual void ActorMethod206();
  virtual void ActorMethod207();
  virtual void ActorMethod208();
  virtual void ActorMethod209();
  virtual void ActorMethod210();
  virtual void PotentiallyFixRagdollState();
  virtual void ActorMethod212();
  virtual void ActorMethod213();
  virtual void ActorMethod214();
  virtual void ActorMethod215();
  virtual void ActorMethod216();
  virtual void ActorMethod217();
  virtual void ActorMethod218();
  virtual void ActorMethod219();
  virtual void ActorMethod220();
  virtual void ActorMethod221();
  virtual void ActorMethod222();
  virtual void ActorMethod223();
  virtual void ActorMethod224();
  virtual void ActorMethod225();
  virtual void ActorMethod226();
  virtual void ActorMethod227();
  virtual void ActorMethod228();
  virtual void ActorMethod229();
  virtual void ActorMethod230();
  virtual void ActorMethod231();
  virtual void ActorMethod232();
  virtual void ActorMethod233();
  virtual void ActorMethod234();
  virtual void ActorMethod235();
  virtual void ActorMethod236();
  virtual void ActorMethod237();
  virtual void ActorMethod238();
  virtual void ActorMethod239();
  virtual void ActorMethod240();
  virtual void ActorMethod241();
  virtual void ActorMethod242();
  virtual void ActorMethod243();
  virtual void ActorMethod244();
  virtual void ActorMethod245();
  virtual void ActorMethod246();
  virtual void ActorMethod247();
  virtual void ActorMethod248();
  virtual void ActorMethod249();
  virtual void ActorMethod250();
  virtual void UpdateAlpha();
  virtual void ActorMethod252();
  virtual void ActorMethod253();
  virtual bool IsInCombat() const;
  char sinks[0x2d0 - 0x138];
  unsigned m_uFlags;
  char editorLoc[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char mover[0x318 - 0x308];
  MovementControllerNPC *spMovementController;
  char more[0x418 - 0x320];
  TESRace *pRace;
  char perks[0x43c - 0x420];
  unsigned uiFlags;
  char modifiers[0x478 - 0x440];
  unsigned iLastSeenTime;
  bool GetFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
  int GetProcessLevel() const {
    return pCurrentProcess ? pCurrentProcess->cProcessLevel : -1;
  }
  void SetLastSeenTime(unsigned auiTime) {
    iLastSeenTime = auiTime;
    if (HasLocationRefType(0))
      BGSLocation::SetRefMetaDataSeenTime(uiFormID, iLastSeenTime);
  }
  void SetFaceToArchetypeExpression();
  bool IsFleeing();
  ActorHandle GetActorHandle();
  ActorMover *GetCurrentActorMover() const;
  bool IsFollowing(Actor *apLeader);
  bool MoveToSafePoint(bool abForceMove);
  void UpdatePackageStartLocation();
  void UnlockLockDoorsProcedure();
  void HandleCombatProcessLevelChange(PROCESS_TYPE aeOldLevel,
                                      PROCESS_TYPE aeNewLevel);
  void StartDeferredKill(bool abFromScript);
  void InitValues();
  bool MovetoHigh();

protected:
  void Repath(bool aSkipIfComplete);
  void CheckActorValueDamaged(const ActorValueInfo &arInfo);
};

// src: PC_PDB_2019 0x140d9a170
bool Actor::MovetoHigh() {
  MemoryContext context(0x6d);
  SetFaceToArchetypeExpression();
  if (pCurrentProcess && pCurrentProcess->cProcessLevel != 0 &&
      (!GetEditorDead() || GetThreadFlag(3))) {
    bool bLoading = pSaveLoadGame->GetFlag(1) || GetFormFlag(21);
    SetLastSeenTime(0);
    if (GetProcessLevel() != 1 && !pSaveLoadGame->GetFlag(1)) {
      pCurrentProcess->ClearFurniture(*this, (SIT_SLEEP_STATE)9);
      pCurrentProcess->SetSitSleepState(this, (SIT_SLEEP_STATE)0);
    }
    if (!IsInCombat() && pCurrentProcess && !bLoading)
      pCurrentProcess->CheckforNewPackage(this, true);
    IsFleeing();
    if (!IsDead(false))
      GetProcessLists()->InsertAliveActor(GetActorHandle());
    bool bWeaponDrawn = false;
    int eOldLevel = 3;
    if (pCurrentProcess) {
      eOldLevel = pCurrentProcess->cProcessLevel;
      ActorPackage *pPackage = pCurrentProcess->GetCurrentPackage();
      if (pPackage)
        bWeaponDrawn = pPackage->GetFlag(23);
      GetProcessLists()->RemoveReference(GetActorHandle(),
                                     (PROCESS_TYPE)eOldLevel);
    }
    bool bMove = false;
    bool bForce = false;
    if (!GetFormFlag(14)) {
      if (pExtraList->ExtraDataList_HasBadPosition()) {
        bMove = true;
        pExtraList->ExtraDataList_RemoveBadPositionExtra();
        const ActorValueInfo *pHealth =
            BSTSingletonImplicit<ActorValue>::QInstance().health;
        if (GetActorValue(*pHealth) > 0.0f)
          bForce = bMove;
      } else if (NiPoint3::ZERO == Location) {
        bMove = true;
      } else if (!pSaveLoadGame->GetFlag(1)) {
        if (eOldLevel == 2 || eOldLevel == 3)
          bMove = true;
      }
    }
    if (GetCurrentActorMover()->IsPathing() &&
        (flyState == 0 || flyState == 5)) {
      bForce = true;
      bMove = true;
    }
    if (bMove && !IsFollowing(pPlayer_2))
      MoveToSafePoint(bForce);
    UpdatePackageStartLocation();
    pCurrentProcess->MoveToHigh(*this);
    GetProcessLists()->AddReference(ActorManager::GetHandle(this),
                                (PROCESS_TYPE)0);
    if (pParentCell && pParentCell->GetFlag(4)) {
      pCurrentProcess->FadeOut(this, 0, false);
      pCurrentProcess->FadeUpdate(this, fPlayerTeleportFadeSeconds_uValue_str);
      pCurrentProcess->SetElevatorFadeTimer(fElevatorFadeStartTime_uValue_str);
    }
    pCurrentProcess->ClearFaceAnimationData();
    if (!IsDead(false) && !GetFlag(11) &&
        (pCurrentProcess->AIProcess_GetAlert() || bWeaponDrawn))
      DrawWeaponMagicHands(true);
    pCurrentProcess->SetLastSeenLocationFromTarget();
    UnlockLockDoorsProcedure();
    HandleCombatProcessLevelChange((PROCESS_TYPE)eOldLevel, (PROCESS_TYPE)0);
    NiAVObject *p3D = TESObjectREFR_Get3D(this);
    if (IsDead(true) && !pExtraList->GetRagDollData() &&
        !pExtraList->GetSavedHavokData().pBuffer)
      m_uFlags |= 0x800;
    MoveHavok(false);
    PotentiallyFixRagdollState();
    if (lifeState == 7 || lifeState == 8)
      uiFlags |= 0x40;
    if (p3D)
      UpdateAlpha();
    AIProcess *pProcess = pCurrentProcess ? pCurrentProcess->ResetProcRetThis() : 0;
    if (pProcess && pProcess->IsAFollower()) {
      RefSmartPointer sptarget(pProcess->AIProcess_GetTarget());
      if (sptarget) {
        Actor *pLeader =
            sptarget->cFormType == 0x41 ? static_cast<Actor *>(static_cast<TESObjectREFR *>(sptarget)) : 0;
        if (pLeader && pLeader->GetProcessLevel() != 0) {
          pProcess->AIProcess_SetFollower(false);
          GetProcessLists()->RemoveReference(GetActorHandle(), (PROCESS_TYPE)0);
          pProcess->AIProcess_SetFollower(true);
        }
      }
    }
    pCurrentProcess->CheckCachedValueFlags(this);
    if (spMovementController) {
      spMovementController->MovementControllerNPC_OnMoveToHigh();
      spMovementController->OnMoveToHigh();
    }
    TESObjectCELL *pCell = pParentCell;
    if (eOldLevel > 1 && pCell && pCell->GetFlag(13))
      Repath(true);
    if (HasAnimationGraphManager())
      AddChange(0x10000000);
    TESRace *pRaceLocal = pRace;
    if (flyState != 0 && pRaceLocal && pRaceLocal->GetFlag(13))
      StartDeferredKill(false);
    if (DoGetSitSleepState() != 7)
      uiFlags |= 0x100;
    TESNPC *pNPC = pObjectReference;
    if (!IsDead(false) && pNPC->ActorData.GetFlag(7) &&
        !pNPC->ActorData.GetFlag(22)) {
      InitValues();
      pNPC->ActorData.TESActorBaseData_SetFlagBit(0x400000, true, true);
    }
    CheckActorValueDamaged(*BSTSingletonImplicit<ActorValue>::QInstance().health);
    CheckActorValueDamaged(
        *BSTSingletonImplicit<ActorValue>::QInstance().actionPoints);
    CheckActorValueDamaged(
        *BSTSingletonImplicit<ActorValue>::QInstance().stamina);
  } else if (pCurrentProcess) {
    int eLevel = pCurrentProcess->cProcessLevel;
    if (eLevel != 0)
      GetProcessLists()->RemoveReference(ActorManager::GetHandle(this),
                                     (PROCESS_TYPE)eLevel);
    if (GetEditorDead()) {
      const int iHandleBits = static_cast<int>(ActorManager::GetHandle(this).iBits);
      if (GetProcessLists()->HighActorHandleArray.FindHandleBits(iHandleBits) == 0xffffffff) {
        GetProcessLists()->AddReference(ActorManager::GetHandle(this),
                                    (PROCESS_TYPE)0);
        pCurrentProcess->AIProcess_CloseEyes(*this);
      }
    }
    pCurrentProcess->FadeIn(this, false);
    if (!IsDead(false) && !GetFlag(11)) {
      ActorPackage *pPackage = pCurrentProcess->GetCurrentPackage();
      if (pCurrentProcess->AIProcess_GetAlert() ||
          (pPackage && pPackage->GetFlag(23)))
        DrawWeaponMagicHands(true);
    }
  }
  return true;
}
}   // namespace ns_Actor_MovetoHigh
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x140daabe0  game/ai/Actor.cpp:29365
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Actor_CalculateLOS {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

enum ACTOR_LOS_LOCATION {
    ACTOR_LOS_NONE = 0,
};

class Actor;

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long count;
    void Release() {
        if (!(_InterlockedDecrement(&count) & 0x3ff))
            DeleteThis();
    }
};
template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->refCount.Release();
    }
};
struct Process;
class Actor {
public:
    virtual void unk_000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk_005();
    virtual void unk_006();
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
    virtual void unk_050();
    virtual void unk_051();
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
    virtual void unk_076();
    virtual void unk_077();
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
    virtual void unk_112();
    virtual void unk_113();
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
    virtual void unk_139();
    virtual void* Get3D();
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
    virtual void unk_161();
    virtual void unk_162();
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
    virtual void unk_179();
    virtual void unk_180();
    virtual void unk_181();
    virtual void unk_182();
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
    virtual float Heading();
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
    virtual void IsInCombat();
    virtual void UpdateCombat();
    virtual void StopCombat();
    virtual void GetUsesAttackPercents();
    virtual void GetPowerAttackPercent();
    virtual void WeaponSwingCallBack();
    virtual void SetActorStartingPosition();
    virtual void SetLifeState();
    virtual void HasBeenAttacked();
    virtual void SetBeenAttacked();
    virtual void UseSkill();
    virtual void IsAtPoint();
    virtual void IsInFaction();
    virtual void HasPerkEntries();
    virtual void ForEachPerkEntry();
    virtual void ApplyPerksFromBase();
    virtual void StartPowerAttackCoolDown();
    virtual void IsPowerAttackCoolingDown();
    virtual void HandleHealthDamage();
    virtual void QSpeakingDone();
    virtual void SetSpeakingDone();
    virtual NiPoint3 GetPoint(unsigned);
    char form[0x18];
    NiRefObject refCount;
    char referenceFields[0x88];
    TESObjectCELL* cell;
    char rotation[0x10];
    NiPoint3 position;
    char actorFields[0x224];
    Process* process;
    char combatFields[0x78];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > target;
    ACTOR_LOS_LOCATION CalculateLOS(Actor* apTarget, float afFOV);
};
struct CollisionFilter { unsigned short layer, group; };
struct TargetInfo {
    char metadata[0x50];
    unsigned flags;
};
struct CombatTarget {
    char targetFields[0x28];
    TargetInfo* info;
    TargetInfo* GetDetectionState() const { return info; }
};
struct hkReferencedObject {
    virtual void Destroy();
    virtual void Visit();
    virtual void* Type();
    virtual void DeleteThis();
    union {
        volatile long count;
        struct { unsigned short references, allocated; };
    };
    void Release() {
        if (!allocated)
            return;
        long before, after;
        do {
            before = count;
            unsigned diff = static_cast<unsigned>(before) ^ static_cast<unsigned>(before - 1);
            after = before ^ static_cast<long>(diff & 0xffffu);
        } while (_InterlockedCompareExchange(&count, after, before) != before);
        if ((static_cast<unsigned>(after) & 0xffffu) == 0)
            DeleteThis();
    }
};
struct Collector : hkBaseObject {
    char closestHit[0x90];
    ~Collector();
};
extern void* hkBaseObject_vftable;
inline Collector::~Collector() {
    *reinterpret_cast<void**>(this) = &hkBaseObject_vftable;
}
struct CollectorGuard {
    __declspec(align(16)) unsigned char buf[sizeof(Collector)];
    Collector* ptr() { return reinterpret_cast<Collector*>(buf); }
    ~CollectorGuard() { ptr()->Collector::~Collector(); }
};
struct RayQuery {
    char shape[0xc];
    unsigned filter;
    char shapeData[0x10];
    __m128 start, direction, inverse;
    char hitData[0x70];
    hkReferencedObject* hit;
    void* result;
    Collector* collector;
    unsigned mode;
    unsigned options;
    ~RayQuery() {
        if (hit)
            hit->Release();
    }
    void SetSegment(__m128 origin, __m128 end);
};
extern const __m128 g_vectorfConstants_3_m128_f32_0, hkMath_hkSse_floatTwo;
inline void RayQuery::SetSegment(__m128 origin, __m128 end) {
    start = origin;
    __m128 zero = _mm_setzero_ps();
    __m128 delta = _mm_sub_ps(end, origin);
    __m128 high = _mm_unpackhi_ps(delta, g_vectorfConstants_3_m128_f32_0);
    __m128 lanes = _mm_shuffle_ps(delta, high, _MM_SHUFFLE(3, 0, 1, 0));
    __m128 mask = _mm_cmpeq_ps(lanes, zero);
    direction = _mm_andnot_ps(mask, lanes);
    const __m128& clean = direction;
    __m128 estimate = _mm_rcp_ps(clean);
    __m128 refined = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatTwo, _mm_mul_ps(clean, estimate)), estimate);
    __m128i sign = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(clean), 31), 31);
    __m128 large = _mm_xor_ps(_mm_castsi128_ps(sign), _mm_set1_ps(3.40282002e38f));
    __m128 zeroLanes = _mm_cmpeq_ps(clean, zero);
    __m128 inv = _mm_or_ps(_mm_andnot_ps(zeroLanes, refined), _mm_and_ps(large, zeroLanes));
    inv.m128_u32[3] = 0x3f000000 | (_mm_movemask_ps(_mm_cmple_ps(zero, clean)) & 7);
    inverse = inv;
}
extern float fDetectionViewCone_uValue_str;
extern float DEG_1_Actor, DEG_360_Actor, fBS2HkScaleSC_Actor;
extern Actor* pPlayer_2;
extern Actor* TESObjectREFR_pPlayerRefr;
extern unsigned BGSEquipIndex_INVALID;
extern void* tes_2;
extern void bhkPickData_ctor_BGSProcedureRange(RayQuery*);
extern Collector* SpecificItemCollector_ctor(void*, Actor*);
extern void* AIProcess_GetCharController(Process*);
extern CollisionFilter* bhkNPCollisionObject_GetCollisionFilterInfo(void*, CollisionFilter*);


struct HandleEntry {
    volatile unsigned iHandleEntryBits;
    unsigned pad04;
    Actor* spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spOut) {
        unsigned iBits = aHandle.iBits;
        if (iBits != 0) {
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iBits & 0x1fffff];
            T* pObj = rEntry.spPointer;
            if (pObj) {
                _InterlockedIncrement(&pObj->refCount.count);
            }
            if (spOut.m_pObject) {
                spOut.m_pObject->refCount.Release();
            }
            spOut.m_pObject = pObj;
            if (!(rEntry.iHandleEntryBits & 0x4000000) ||
                (rEntry.iHandleEntryBits & 0x3e00000) != (iBits & 0x3e00000) ||
                ((rEntry.iHandleEntryBits >> 27) & 0x1f) != ((iBits >> 26) & 0x1f)) {
                aHandle.iBits = 0;
                if (spOut.m_pObject) {
                    spOut.m_pObject->refCount.Release();
                    spOut.m_pObject = 0;
                }
            }
        } else {
            if (spOut.m_pObject) {
                spOut.m_pObject->refCount.Release();
                spOut.m_pObject = 0;
            }
        }
        return spOut.m_pObject != 0;
    }
};
extern bool Actor_IsMidRangedAttack(Actor*, unsigned);
extern CombatTarget* AIProcess_GetActorKnowledge(Process*, Actor*);
extern void* TES_Pick(void*, RayQuery*);
extern Actor* TESObjectREFR_FindReferenceFor3D(void*);
extern float NiPoint3_GetZAngleFromVector(NiPoint3*);
extern float GetAngleDelta_BGSProcedureActivate(float, float);

static inline void SetPhysicsPoint(__m128& value, const NiPoint3& point) {
    value.m128_f32[0] = fBS2HkScaleSC_Actor * point.x;
    value.m128_f32[1] = fBS2HkScaleSC_Actor * point.y;
    value.m128_f32[2] = fBS2HkScaleSC_Actor * point.z;
    value.m128_f32[3] = 0;
}

// src: PC_PDB_2019 0x140daabe0
ACTOR_LOS_LOCATION Actor::CalculateLOS(Actor* apTarget, float afFOV) {
    if (!apTarget || !apTarget->Get3D() || !apTarget->process)
        return ACTOR_LOS_NONE;
    NiPoint3 targetPosition = apTarget->position;
    if (afFOV < 0.0f)
        afFOV = DEG_1_Actor * fDetectionViewCone_uValue_str;
    if (afFOV < DEG_360_Actor) {
        NiPoint3 delta(targetPosition.x - this->position.x, targetPosition.y - this->position.y, targetPosition.z - this->position.z);
        float angle = 0.0f;
        if (delta.x != 0.0f || delta.y != 0.0f) {
            float direction = NiPoint3_GetZAngleFromVector(&delta);
            angle = fabsf(GetAngleDelta_BGSProcedureActivate(this->Heading(), direction));
        }
        if (angle >= afFOV * 0.5f)
            return ACTOR_LOS_NONE;
    }
    unsigned visiblePoint = 0;
    if (this->cell && this->cell->cCellState == 8) {
        RayQuery pickRes;
        bhkPickData_ctor_BGSProcedureRange(&pickRes);
        CollectorGuard collectorGuard;
        Collector* collector = collectorGuard.ptr();
        SpecificItemCollector_ctor(collector, apTarget);
        pickRes.collector = collector;
        pickRes.mode = 1;
        void* controller;
        CollisionFilter collision, empty;
        const CollisionFilter* filter;
        if (this->process && (controller = AIProcess_GetCharController(this->process)) != 0)
            filter = bhkNPCollisionObject_GetCollisionFilterInfo(controller, &collision);
        else {
            empty.layer = empty.group = 0;
            filter = &empty;
        }
        pickRes.filter = (static_cast<unsigned>(filter->group) << 16) | 41;
        __m128 hkorigin;
        SetPhysicsPoint(hkorigin, this->GetPoint(1));
        unsigned elocationArray[3] = {3, 2, 4};
        unsigned count = 3;
        NiPointer<Actor> spcurrentCombatTarget;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(this->target, spcurrentCombatTarget);
        Actor* retained = spcurrentCombatTarget.m_pObject;
        __m128 hkdestinations[3];
        if (apTarget != pPlayer_2 && apTarget != retained && this != TESObjectREFR_pPlayerRefr) {
            count = 1;
            elocationArray[0] = 2;
            SetPhysicsPoint(hkdestinations[0], apTarget->GetPoint(2));
        } else {
            if (Actor_IsMidRangedAttack(this, BGSEquipIndex_INVALID)) {
                CombatTarget* tracked = this->process ? AIProcess_GetActorKnowledge(this->process, apTarget) : 0;
                TargetInfo* info = tracked ? tracked->GetDetectionState() : 0;
                if (info && (info->flags & 0x70) == 0x20) {
                    elocationArray[1] = 3;
                    elocationArray[0] = 2;
                }
            }
            for (unsigned i = 0; i < count; ++i) {
                SetPhysicsPoint(hkdestinations[i], apTarget->GetPoint(elocationArray[i]));
            }
        }
        for (unsigned i = 0; i < count; ++i) {
            pickRes.SetSegment(hkorigin, hkdestinations[i]);
            void* hit = TES_Pick(tes_2, &pickRes);
            Actor* actor = hit ? TESObjectREFR_FindReferenceFor3D(hit) : 0;
            if (actor == apTarget || !hit) {
                visiblePoint = elocationArray[i];
                break;
            }
        }
    }
    return static_cast<ACTOR_LOS_LOCATION>(visiblePoint);
}
}   // namespace ns_Actor_CalculateLOS
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140db1730  game/ai/Actor.cpp:32496
namespace ns_Actor_OnActorCollision {
// src: PC_PDB_2019 0x140db1730 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, virtual slots)


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_ACTOR = 0x65
};

// src: PDB 1.10.155 (member, constructor and its parameters, destructor): files the thread's allocations under one
// context while it lives (the thread's context is the shared Setting.h's placeholder)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
}

// src: PDB 1.10.155 (enumerators)
enum BUMP_TYPE
{
    BUMP_TYPE_NONE = -1,
    BUMP_TYPE_SMALL = 0,
    BUMP_TYPE_LARGE = 1
};

// src: PDB 1.10.155 (enumerator)
enum PLAYER_ACTION
{
    PLAYER_ACTION_ACTOR_COLLISION = 14
};

// src: PDB 1.10.155 (enumerator)
enum PTYPE
{
    PTYPE_BUMP_REACTION = 0x20
};


// src: PDB 1.10.155 (base, constructor, the conversion to __m128, operator-); a point held in one SSE register,
// 16-byte aligned, as its size and the game's aligned loads show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};


// src: PDB 1.10.155 (member, the constructor, the destructor, the conversion, operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member)
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the copy constructor it declares, with its parameter)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Untyped(ahThat) {}
};

class Actor;

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the actor the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<Actor>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<Actor>& ahHandle) { Interface::GetSmartPointer(ahHandle, *this); }
};


// src: PDB 1.10.155 (base, member, QOtherActor)
class MovementMessageActorCollision : public MovementMessage
{
public:
    BSPointerHandle<Actor> QOtherActor() const { return hOtherActor; }

private:
    BSPointerHandle<Actor> hOtherActor;
};

// src: PDB 1.10.155 (member)
struct PACKAGE_DATA
{
    uint8_t unknown000[0x4];
    char cPackType;  // 04
};

class TESObjectREFR;
class TESPackage;

// src: PDB 1.10.155 (GetBumped, SetBumped, SetLastBumpDirection, SetPlayerActionReactionType, RespondToSmallBump)
class AIProcess
{
public:
    BUMP_TYPE GetBumped() const;
    void SetBumped(BUMP_TYPE);
    void SetLastBumpDirection(float);
    void SetPlayerActionReactionType(PLAYER_ACTION);
    void RespondToSmallBump(Actor*, Actor*);
};

// AIProcess::GetRunOncePackage (src: PDB 1.10.155)
TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess* process);

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20); the other slots of the form and its component base by
// their offset (slot 1 as unknownVirtual008, the name of the field at 08)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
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
    virtual void unknown190();
    virtual void unknown198();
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

private:
    uint8_t DoGetNumericID[0x18];
};

// src: PDB 1.10.155 (base, member, GetPackType)
class TESPackage : public TESForm
{
public:
    PTYPE GetPackType() const { return static_cast<PTYPE>(PackData.cPackType); }

private:
    PACKAGE_DATA PackData;
};

// src: PDB 1.10.155 (member)
struct OBJ_REFR
{
    uint8_t unknown000[0x10];
    NiPoint3A Location;  // 10
    uint8_t unknown020[0x10];
};

// src: PDB 1.10.155 (bases, member; the size, 0x110); its slots by their offset
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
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
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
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
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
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
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    uint8_t unknown030[0x90];
    OBJ_REFR data;  // C0
    uint8_t unknown0F0[0x20];
};


// src: PDB 1.10.155 (the destructor in slot 0, DoGetMovementSpeed in slot 5, DoGetSprinting in slot 31,
// GetMovementSpeed, GetSprinting); the other slots by their offset
struct IMovementState
{
    virtual ~IMovementState();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual float DoGetMovementSpeed() const = 0;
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
    virtual bool DoGetSprinting() const = 0;

    float GetMovementSpeed() const { return DoGetMovementSpeed(); }
    bool GetSprinting() const { return DoGetSprinting(); }
};

// src: PDB 1.10.155 (base; the size, 0x10)
class ActorState : public IMovementState
{
private:
    uint8_t DoGetNumericID[0x8];
};

// src: PDB 1.10.155 (bases, member, GetHeading in slot 199, ShouldRespondToActorCollision in slot 304, OnActorCollision
// and the methods it calls); the other slots by their offset; the size, 0x490
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual void unknown630();
    virtual float GetHeading() const;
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
    virtual void unknown6A0();
    virtual void unknown6A8();
    virtual void unknown6B0();
    virtual void unknown6B8();
    virtual void unknown6C0();
    virtual void unknown6C8();
    virtual void unknown6D0();
    virtual void unknown6D8();
    virtual void unknown6E0();
    virtual void unknown6E8();
    virtual void unknown6F0();
    virtual void unknown6F8();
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
    virtual void unknown7A0();
    virtual void unknown7A8();
    virtual void unknown7B0();
    virtual void unknown7B8();
    virtual void unknown7C0();
    virtual void unknown7C8();
    virtual void unknown7D0();
    virtual void unknown7D8();
    virtual void unknown7E0();
    virtual void unknown7E8();
    virtual void unknown7F0();
    virtual void unknown7F8();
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
    virtual void unknown890();
    virtual void unknown898();
    virtual void unknown8A0();
    virtual void unknown8A8();
    virtual void unknown8B0();
    virtual void unknown8B8();
    virtual void unknown8C0();
    virtual void unknown8C8();
    virtual void unknown8D0();
    virtual void unknown8D8();
    virtual void unknown8E0();
    virtual void unknown8E8();
    virtual void unknown8F0();
    virtual void unknown8F8();
    virtual void unknown900();
    virtual void unknown908();
    virtual void unknown910();
    virtual void unknown918();
    virtual void unknown920();
    virtual void unknown928();
    virtual void unknown930();
    virtual void unknown938();
    virtual void unknown940();
    virtual void unknown948();
    virtual void unknown950();
    virtual void unknown958();
    virtual void unknown960();
    virtual void unknown968();
    virtual void unknown970();
    virtual void unknown978();
    virtual bool ShouldRespondToActorCollision(
        const MovementMessageActorCollision&,
        const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >&) const;

    BSContainer::ForEachResult OnActorCollision(const MovementMessageActorCollision& arCollision);

    bool IsBeingRidden() const;
    bool GetMount(NiPointer<Actor>&) const;
    bool IsEscortingPlayer();
    bool IsFollowing(Actor*);
    void InitiateBumpReactionPackage(TESObjectREFR*, bool, bool);

private:
    uint8_t GetIgnoredBySandbox[0x1C8];
    AIProcess* pCurrentProcess;  // 300
    uint8_t unknown308[0x188];
};

// src: PDB 1.10.155 (base, members)
class PlayerCharacter : public Actor
{
public:
    uint8_t unknown490[0x96E];
    bool bAiControlledFromPos : 1;  // DFE
    bool bAiControlledPackage : 1;
};

extern NiPointer<PlayerCharacter> pPlayer_2;  // pPlayer (src: PDB 1.10.155)

extern SettingT<GameSettingCollection> fBigBumpSpeed;

// Another actor ran into this one. When this actor responds to it and the two positions differ in the plane, the AI
// process records a small bump (unless a bump is already set), the bump's direction relative to this actor's heading
// and the collision as the player's action. If the other actor is the player (not on an AI-controlled package, with
// this actor not escorting the player) or the player's mount: when this actor moves at the big-bump speed or faster,
// or the other sprints, and this actor does not follow the player, it starts the large bump reaction; otherwise it
// responds to a small bump, unless it already runs the bump reaction package. The memory context's other arguments
// do not reach the code: written false, __FILE__ and __LINE__.
BSContainer::ForEachResult Actor::OnActorCollision(const MovementMessageActorCollision& arCollision)
{
    AutoMemContext memContext(MC_GAME_ACTOR, false, __FILE__, __LINE__);
    BSPointerHandle<Actor> hotherActor = arCollision.QOtherActor();
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spotherActor(hotherActor);
    if (spotherActor)
    {
        if (ShouldRespondToActorCollision(arCollision, spotherActor))
        {
            NiPoint3 deltaVec = spotherActor->data.Location - data.Location;
            if (deltaVec.x != 0.0f || deltaVec.y != 0.0f)
            {
                float bumpDirection = deltaVec.GetZAngleFromVector() - GetHeading();
                if (pCurrentProcess)
                {
                    TESPackage* runOncePackage = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(pCurrentProcess);
                    if (pCurrentProcess->GetBumped() == BUMP_TYPE_NONE)
                        pCurrentProcess->SetBumped(BUMP_TYPE_SMALL);
                    pCurrentProcess->SetLastBumpDirection(bumpDirection);
                    pCurrentProcess->SetPlayerActionReactionType(PLAYER_ACTION_ACTOR_COLLISION);

                    NiPointer<Actor> spplayerMount;
                    if (spotherActor->IsBeingRidden())
                        pPlayer_2->GetMount(spplayerMount);

                    if ((spotherActor == pPlayer_2 && !pPlayer_2->bAiControlledPackage && !IsEscortingPlayer()) ||
                        spotherActor == spplayerMount)
                    {
                        if ((GetMovementSpeed() >= fBigBumpSpeed.uValue.f || spotherActor->GetSprinting()) &&
                            !IsFollowing(pPlayer_2))
                        {
                            pCurrentProcess->SetBumped(BUMP_TYPE_LARGE);
                            InitiateBumpReactionPackage(spotherActor, true, false);
                        }
                        else if (!runOncePackage || runOncePackage->GetPackType() != PTYPE_BUMP_REACTION)
                        {
                            pCurrentProcess->RespondToSmallBump(this, spotherActor);
                        }
                    }
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_OnActorCollision

// @f4 0x140db2480  game/ai/Actor.cpp:32950
namespace ns_Actor_SetPathfindingGoalWithEvent {
class TESWorldSpace;
class BSPathingAvoidNodeArray;

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    unsigned int uiRefCount;   // 0x8
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* p) : pPtr(p) { if (pPtr) _InterlockedIncrement((long*)&pPtr->uiRefCount); }
    BSTSmartPointer(const BSTSmartPointer& o) : pPtr(o.pPtr) { if (pPtr) _InterlockedIncrement((long*)&pPtr->uiRefCount); }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U>& o) : pPtr(o.pPtr) { if (pPtr) _InterlockedIncrement((long*)&pPtr->uiRefCount); }
    ~BSTSmartPointer() { T* p = pPtr; if (p && _InterlockedDecrement((long*)&p->uiRefCount) == 0) delete p; }
    BSTSmartPointer& operator=(const BSTSmartPointer& o)
    {
        T* pOld = pPtr;
        if (o.pPtr != pOld)
        {
            if (o.pPtr) _InterlockedIncrement((long*)&o.pPtr->uiRefCount);
            pPtr = o.pPtr;
            if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0) delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class MovementParameters : public BSIntrusiveRefCounted
{
public:
    MovementParameters(float afSpeed, float af20, float af24, float af28)
    {
        fSpeed[0] = afSpeed;
        fSpeed[1] = afSpeed;
        fSpeed[2] = afSpeed;
        fSpeed[3] = afSpeed;
        fScale[0] = af20;
        fScale[1] = af24;
        fScale[2] = af28;
    }
    virtual ~MovementParameters();
    unsigned int uiPad0c;
    static void* operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    float fSpeed[4];   // 0x10
    float fScale[3];   // 0x20
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    unsigned char pad_0010[0x100 - 0x10];
    BSTSmartPointer<MovementParameters> spMovementParameters;   // 0x100
    __forceinline void SetMovementParameters(BSTSmartPointer<MovementParameters> aspParams) { spMovementParameters = aspParams; }
};

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();
    static void* operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    unsigned char pad_0108[0x140 - 0x108];
};

class TESRace
{
public:
    unsigned char pad_0000[0x1a4];
    float Data_fAccelerate;   // 0x1a4
    float Data_fDecelerate;   // 0x1a8
    unsigned char pad_01ac[0x1d0 - 0x1ac];
    float Data_fAngleAccelerate;   // 0x1d0
};

inline float Inv1a4(const TESRace* apRace) { float f = 1.0f; if (apRace && apRace->Data_fAccelerate != 0.0f) f = 1.0f / apRace->Data_fAccelerate; return f; }
inline float Inv1a8(const TESRace* apRace) { float f = 1.0f; if (apRace && apRace->Data_fDecelerate != 0.0f) f = 1.0f / apRace->Data_fDecelerate; return f; }
inline float Inv1d0(const TESRace* apRace) { float f = 1.0f; if (apRace && apRace->Data_fAngleAccelerate != 0.0f) f = 1.0f / apRace->Data_fAngleAccelerate; return f; }

class TESObjectREFR
{
public:
    unsigned char pad_0000[0xb8];
    TESObjectCELL* pParentCell;   // 0xb8
    unsigned char pad_00c0[0x10];
    NiPoint3 kLocation;           // 0xd0
};

class Actor : public TESObjectREFR
{
public:
    unsigned int SetPathfindingGoalWithEvent(TESObjectREFR& arReference, float afSpeedPercent);
    unsigned char pad_00e0[0x418 - 0xe0];
    TESRace* pRace;   // 0x418
};

extern BSPathEventManager* BSTSingletonSDMBase_pinstanceS_BSPathEventManager;
extern const float real_bf800000;
TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR* apThis);
bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor* apThis, const BSTSmartPointer<BSPathingRequest>& arspRequest);
void Actor_BuildRequest_TESObjectCELL(Actor* apThis, const BSTSmartPointer<BSPathingRequest>& arspRequest, const NiPoint3& arGoal, TESObjectCELL* apCell, TESWorldSpace* apWorld, float afRadius, BSPathingAvoidNodeArray* apAvoid, bool abFurniture);
unsigned int BSPathEventManager_AddRequest(BSPathEventManager* apThis, const BSPathingRequest* apRequest);

inline float InvScale(float af)
{
    float f = 1.0f;
    if (af != 0.0f)
        f = 1.0f / af;
    return f;
}

// src: PC_PDB_2019 0x140db2480
unsigned int Actor::SetPathfindingGoalWithEvent(TESObjectREFR& arReference, float afSpeedPercent)
{
    unsigned int uiResult = 0xFFFFFFFF;
    BSTSmartPointer<PathingRequest> spRequest(new PathingRequest);
    {
        BSTSmartPointer<BSPathingRequest> spBase(spRequest);
        TESObjectCELL* pCell = arReference.pParentCell;
        Actor_BuildRequest_TESObjectCELL(this, spBase, arReference.kLocation, pCell, TESObjectREFR_GetWorldSpace(&arReference), real_bf800000, 0, false);
    }
    if (afSpeedPercent >= 0.0f && afSpeedPercent <= 1.0f)
    {
        BSTSmartPointer<MovementParameters> spParams(new MovementParameters(afSpeedPercent,
            Inv1a4(pRace), Inv1a8(pRace), Inv1d0(pRace)));
        spRequest->SetMovementParameters(spParams);
        if (Actor_SetPathfindingGoal_BSTSmartPointer(this, spRequest))
            uiResult = BSPathEventManager_AddRequest(BSTSingletonSDMBase_pinstanceS_BSPathEventManager, spRequest.pPtr);
    }
    return uiResult;
}
}   // namespace ns_Actor_SetPathfindingGoalWithEvent

// @f4 0x140db49c0  game/ai/Actor.cpp:14703
namespace ns_Actor_DoApplyCriticalStage {
class Actor;
class ActorValueInfo;
class TaskQueueInterface;
class TESObjectCELL;
class bhkWorld;
class hknpBSWorld;


// Actor values are kept in a singleton table of ActorValueInfo pointers.
class ActorValue {
public:
    char pad000[0x320];
    ActorValueInfo* Paralysis;
};


class BGSBodyPartDefs {
public:
    enum LIMB_ENUM : int { kLimbNone = 0 };
};

namespace bhkUtilFunctions {
struct DetachCollisionObjectsMassMode {
    enum Enum { kKeepMass = 0, kMassFromRoot = 1 };
};
void DetachCollisionObjects(NiAVObject* root, DetachCollisionObjectsMassMode::Enum mode);
}

// One dismembered limb of an actor.
struct DismemberedLimbData {
    char pad00[0x24];
    uint8_t limb;
    bool bDamaged;
    char pad26[2];
    bool bDismembered;
};

// The extra data that lists an actor's dismembered limbs.
class ExtraDismemberedLimbs {
public:
    char pad00[0x20];
    BSTArrayHeapAllocator limbStorage;
    BSTArrayBase limbs;
};

BSExtraData* GetDismemberedLimbsExtraData(const ExtraDataList* extraList);

class AIProcess {
public:
    void SetFaceSkinnedNode(BSFaceGenNiNode* node);
    void ClearNodes();
    void ClearFaceAnimationData();
    NiNode* GetDamageNode(BGSBodyPartDefs::LIMB_ENUM limb) const;
    void FinishDying(Actor* actor);
};

class TaskQueueInterface {
public:
    void QueueActorKnockParalyze(Actor* __restrict actor, bool paralyze);
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class bhkWorld {
public:
    char pad00[0x60];
    hknpBSWorld* pWorld;
};

extern "C" void hknpBSWorld_markForWrite(hknpBSWorld* world);
extern "C" void hknpBSWorld_unmarkForWrite(hknpBSWorld* world);
extern "C" void hknpBSWorld_unmarkForRead(hknpBSWorld* world);
extern "C" void hknpBSWorld_markForRead(hknpBSWorld* world);

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Holds a Havok world's read or write lock for the lifetime of the object (kNone while locking is disabled).
class bhkWorldLock {
public:
    enum Mode { kRead = 0, kWrite = 1, kNone = 2 };

    bhkWorldLock(bhkWorld* world, Mode mode) : eMode(mode) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (world) {
                pWorld = world->pWorld;
                if (pWorld) {
                    if (eMode == kRead) {
                        hknpBSWorld_markForRead(pWorld);
                    } else {
                        hknpBSWorld_markForWrite(pWorld);
                    }
                }
            } else {
                pWorld = nullptr;
            }
        } else {
            eMode = kNone;
            pWorld = nullptr;
        }
    }
    ~bhkWorldLock() {
        if (pWorld) {
            if (eMode == kRead) {
                hknpBSWorld_unmarkForRead(pWorld);
            } else {
                hknpBSWorld_unmarkForWrite(pWorld);
            }
        }
    }

    hknpBSWorld* pWorld;
    Mode eMode;
};

// The actor-value interface of a reference.
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo* info);
    virtual float GetPermanentActorValue(const ActorValueInfo* info);
    virtual float GetBaseActorValue(const ActorValueInfo* info);
    virtual void SetBaseActorValue(const ActorValueInfo* info, float value);
    virtual void ModBaseActorValue(const ActorValueInfo* info, float delta);
    virtual void ModActorValue(int modifier, const ActorValueInfo* info, float delta);
};

enum ACTOR_CRITICAL_STAGE {
    CRITICAL_STAGE_NONE = 0,
    CRITICAL_STAGE_GOO_START = 1,
    CRITICAL_STAGE_GOO_END = 2,
    CRITICAL_STAGE_DISINTEGRATE_START = 3,
    CRITICAL_STAGE_DISINTEGRATE_END = 4,
    CRITICAL_STAGE_FREEZE_START = 5,
    CRITICAL_STAGE_FREEZE_END = 6
};

// The part of a reference that precedes its actor-value interface.
class TESObjectREFRBase {
public:
    virtual ~TESObjectREFRBase();
    char pad008[0x58 - 0x08];
};

class Actor : public TESObjectREFRBase, public ActorValueOwner {
public:
    void DoDeathStuff();
    NiAVObject* GetRoot3D() const;

    // Virtual functions of the reference, called through their vtable slots; the names are reasoned from use.

    void* GetCurrent3D() {
        typedef void* (*Fn)(Actor*);
        return reinterpret_cast<Fn*>(*reinterpret_cast<void***>(this))[0x460 / 8](this);
    }
    void UpdateCritical(int flags) {
        typedef void (*Fn)(Actor*, int);
        reinterpret_cast<Fn*>(*reinterpret_cast<void***>(this))[0x600 / 8](this, flags);
    }
    void Set3DCulled(int flags, bool culled) {
        typedef void (*Fn)(Actor*, int, bool);
        reinterpret_cast<Fn*>(*reinterpret_cast<void***>(this))[0x440 / 8](this, flags, culled);
    }
    void Update3D(int flags) {
        typedef void (*Fn)(Actor*, int);
        reinterpret_cast<Fn*>(*reinterpret_cast<void***>(this))[0x420 / 8](this, flags);
    }
    NiAVObject* Get3D(bool firstPerson) {
        typedef NiAVObject* (*Fn)(Actor*, bool);
        return reinterpret_cast<Fn*>(*reinterpret_cast<void***>(this))[0x458 / 8](this, firstPerson);
    }

    char pad060[0xb8 - 0x60];
    TESObjectCELL* parentCell;
    char pad0c0[0x100 - 0xc0];
    ExtraDataList* extraList;
    char pad108[0x130 - 0x108];
    uint32_t uiStateFlags;
    char pad134[0x300 - 0x134];
    AIProcess* pCurrentProcess;
    char pad308[0x378 - 0x308];
    ACTOR_CRITICAL_STAGE eCriticalStage;

protected:
    void DoApplyCriticalStage();
};

extern "C" Actor* TESObjectREFR_pPlayerRefr;
extern "C" Actor* pPlayer_2;
extern "C" TaskQueueInterface* TaskQueueInterface_pInstance;

// src: PC_PDB_2019 0x140db49c0
void Actor::DoApplyCriticalStage() {
    if (!GetCurrent3D()) {
        return;
    }
    UpdateCritical(0);

    switch (eCriticalStage) {
    case CRITICAL_STAGE_GOO_END:
    case CRITICAL_STAGE_DISINTEGRATE_END: {
        NiNode* damageNode = nullptr;
        ExtraDismemberedLimbs* dismembered =
            reinterpret_cast<ExtraDismemberedLimbs*>(GetDismemberedLimbsExtraData(extraList));
        if (dismembered && pCurrentProcess) {
            uint32_t count = dismembered->limbs.size;
            for (uint32_t i = 0; i < count; ++i) {
                if (damageNode) {
                    break;
                }
                DismemberedLimbData* limb = static_cast<DismemberedLimbData**>(dismembered->limbStorage.data)[i];
                if (limb->bDismembered) {
                    limb->bDamaged = true;
                    damageNode = pCurrentProcess->GetDamageNode(static_cast<BGSBodyPartDefs::LIMB_ENUM>(limb->limb));
                }
            }
        }
        if (damageNode) {
            damageNode->SetAppCulled(true);
            eCriticalStage = CRITICAL_STAGE_NONE;
            return;
        }
        if (pCurrentProcess) {
            pCurrentProcess->SetFaceSkinnedNode(nullptr);
            pCurrentProcess->ClearNodes();
            pCurrentProcess->ClearFaceAnimationData();
        }
        if (this == TESObjectREFR_pPlayerRefr) {
            pPlayer_2->Get3D(true)->SetAppCulled(true);
            pPlayer_2->Get3D(false)->SetAppCulled(true);
        } else {
            Set3DCulled(0, true);
        }
        Update3D(0);
        if ((uiStateFlags & 0x1e0000) == 0x20000) {
            DoDeathStuff();
            if (pCurrentProcess) {
                pCurrentProcess->FinishDying(this);
            }
        }
        return;
    }
    case CRITICAL_STAGE_FREEZE_START:
    {
        ActorValue& actorValues = BSTSingletonImplicit<ActorValue>::QInstance();
        ModActorValue(1, actorValues.Paralysis, 1.0f);
        TaskQueueInterface_pInstance->QueueActorKnockParalyze(this, true);
        return;
    }
    case CRITICAL_STAGE_FREEZE_END: {
        ActorValue& actorValues = BSTSingletonImplicit<ActorValue>::QInstance();
        ModActorValue(1, actorValues.Paralysis, -1.0f);
        ActorValue& actorValuesAgain = BSTSingletonImplicit<ActorValue>::QInstance();
        if (GetActorValue(actorValuesAgain.Paralysis) == 0.0f) {
            bhkWorldLock lock(parentCell ? parentCell->GetHavokWorld() : nullptr, bhkWorldLock::kWrite);
            bhkUtilFunctions::DetachCollisionObjects(GetRoot3D(),
                                                     bhkUtilFunctions::DetachCollisionObjectsMassMode::kMassFromRoot);
        }
        eCriticalStage = CRITICAL_STAGE_NONE;
        return;
    }
    default:
        return;
    }
}
}   // namespace ns_Actor_DoApplyCriticalStage

// @f4 0x140dc9b40  game/ai/Actor.cpp:22230
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_Actor_lambda_7773402c_operator_call {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class NiNode;
class NiSwitchNode;
class NiRTTI;
class NiTimeController;
class ActorValueInfo;
class BGSTextureSet;
class BGSDismembermentManager;

class NiObjectNET : public NiRefObject {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual NiNode *IsNode();
    virtual const NiNode *IsNode() const;
    virtual NiSwitchNode *IsSwitchNode();
    virtual BSFadeNode *IsFadeNode();
    BSFixedString m_kName;
    NiTimeController *m_spControllers;
    NiExtraDataContainer *pExtra;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode *m_pkParent;
    NiTransform m_kLocal, m_kWorld;
    float m_kWorldBound[4];
    NiTransform m_kPreviousWorld;
    NiRefObject *m_spCollisionObject;
    struct {
        unsigned __int64 sceneFlags : 14;
        unsigned __int64 modelRoot : 1;
    } m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    bool IsModelRoot() {
        bool root = m_uFlags.modelRoot != 0;
        return root && IsFadeNode();
    }
};


class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    void SetAppCulled(bool culled) {
        struct NodeTable {
            void *objectMethods[45];
            void (*SetAppCulled)(NiNode *, bool);
        };
        (*reinterpret_cast<NodeTable **>(this))->SetAppCulled(this, culled);
    }
};

class BSShaderTextureSet : public NiRefObject {};
class bhkNPCollisionObject : public NiRefObject {
public:
    NiAVObject *m_pkSceneObject;
    NiAVObject *GetSceneObject() const { return m_pkSceneObject; }
};
struct DamageImpactData {
    NiPoint3A kLocation, kNormal, kVelocity;
    NiPointer<bhkNPCollisionObject> spColObj;
};
class BGSArtObject;
struct PART_DATA {
    char debris[0x4c];
    NiPoint3 kGoreTranslate, kGoreRotate;
    void *impactDataSets[3];
    ActorValueInfo *pActorValue;
    BGSArtObject* pArtObject;
    float fExplosionSpecialDebrisScale;
    unsigned char cFlags, cType;
    unsigned char chancesAndCounts[10];
    unsigned char cGeometrySegmentIndex;
};
class BGSBodyPart {
public:
    BSFixedString NodeName;
    char namesAndReactionData[0x78];
    PART_DATA Data;
};
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
    BGSObjectInstance &operator=(const BGSObjectInstance &arCopy);
    TESForm *pObject;
    TBO_InstanceData *spInstanceData;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
// The handle result has a hidden destination followed by the actor.
extern ActorHandle *BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(ActorHandle *result, Actor *apPtr);
// The by-value handle travels indirectly, and the limb index uses a 32-bit argument.
extern void BGSDismembermentManager_RemoveStumpAndMeatCuff(BGSDismembermentManager *self, const ActorHandle &ahActor, NiAVObject *apObject, int aeLimb);
static __forceinline void GetHandle(ActorHandle &handle, Actor *actor) {
    if (actor && !(actor->BSHandleRefObject::m_uiRefCount & 0x3ff))
        handle.iBits = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&handle, actor);
}
static inline NiAVObject *Get3D(Actor *actor) {
    struct ActorTable {
        void *formAndReferenceMethods[140];
        NiAVObject *(*Get3D)(Actor *);
    };
    return (*reinterpret_cast<ActorTable **>(actor))->Get3D(actor);
}

extern const BSFixedString FixedStrings_strLimbNodeName;
extern const BSFixedString BSDismembermentLimbExtraData_sTag;
extern BGSDismembermentManager *BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;
extern const NiTransform NiTransform_IDENTITY;

namespace DirectX {
    struct XMVECTORF32 { __m128 v; };
    extern const XMVECTORF32 g_XMIdentityR3, g_XMOne;
}
static __forceinline __m128 TransformDirection(__m128 translation, __m128 x, __m128 y, __m128 z) {
    // Weight the rotation rows by the three translation components.
    translation = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0xaa), z),
                             _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0), x),
                                        _mm_mul_ps(_mm_shuffle_ps(translation, translation, 0x55), y)));
    return translation;
}

static __forceinline void InvertTransform(const NiTransform &source, NiTransform &dest) {
    // The inverse starts with unit scale before the packed translation replaces it.
    dest.m_fScale = 1.0f;
    __m128 x = _mm_load_ps(source.m_Rotate.m_pEntry[0].m_pt);
    __m128 y = _mm_load_ps(source.m_Rotate.m_pEntry[1].m_pt);
    __m128 z = _mm_load_ps(source.m_Rotate.m_pEntry[2].m_pt);
    __m128 w = DirectX::g_XMIdentityR3.v;
    const __m128 xy = _mm_shuffle_ps(x, y, 0x44);
    const __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
    const __m128 zw = _mm_shuffle_ps(z, w, 0x44);
    // Q14: Read the translation between the two shuffles of the last row pair.
    __m128 translation = _mm_load_ps(&source.m_Translate.x);
    x = _mm_shuffle_ps(xy, zw, 0x88);
    y = _mm_shuffle_ps(xy, zw, 0xdd);
    const __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
    z = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    __m128 scale = _mm_div_ps(DirectX::g_XMOne.v, _mm_shuffle_ps(translation, translation, 0xff));
    translation = _mm_sub_ps(_mm_setzero_ps(), translation);
    __m128 inv = _mm_mul_ps(TransformDirection(translation, x, y, z), scale);
    // Store the reciprocal scale in the W component.
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    inv = _mm_move_ss(inv, scale);
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, x);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, y);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, z);
    _mm_store_ps(&dest.m_Translate.x, inv);
}

static __forceinline NiPoint3A TransformPoint(const NiTransform &mat, __m128 position) {
    __m128 translation = _mm_load_ps(&mat.m_Translate.x);
    __m128 scale = _mm_shuffle_ps(translation, translation, 0xff);
    __m128 rotated = TransformDirection(position, _mm_load_ps(mat.m_Rotate.m_pEntry[0].m_pt),
                                       _mm_load_ps(mat.m_Rotate.m_pEntry[1].m_pt),
                                       _mm_load_ps(mat.m_Rotate.m_pEntry[2].m_pt));
    return NiPoint3A(_mm_add_ps(_mm_mul_ps(rotated, scale), translation));
}

static __forceinline void CopyTransform(NiTransform &dest, const NiTransform &src) {
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt));
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt));
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt));
    _mm_store_ps(&dest.m_Translate.x, _mm_load_ps(&src.m_Translate.x));
}
struct ReferencePoseTransform : NiTransform {
    ReferencePoseTransform() {
        m_fScale = 1.0f;
        CopyTransform(*this, NiTransform_IDENTITY);
    }
};

struct ActorHandleDefault : ActorHandle {
    ActorHandleDefault() { iBits = 0; }
    void operator=(const ActorHandle &handle) { iBits = handle.iBits; }
};
struct DISMEMBERMENT_CREATION_DATA {
    ReferencePoseTransform ReferencePose;
    ActorHandleDefault hActor;
    NiPointer<NiNode> spModelRoot, spDismemberBone;
    NiPointer<BSShaderTextureSet> spDismemberTexSet, spMeatCollarTexSet;
    BGSObjectInstance DismemberObject;
    const ActorValueInfo *pDismemberLocation;
    float fCutOffset, fCutRadius, fTessellationFactor;
    int eLimb, eDismemberCause;
    unsigned uiSeg;
    bool bAlreadyDismembered, bBodyBloodSpray, bSpawnEffects, bExplode;
    bool bBloodyMess, bModelSwapDismemberment, bNoBodyStump, bFindFirstValidChildBone;
    DISMEMBERMENT_CREATION_DATA() : hActor(), DismemberObject(0, 0),
        pDismemberLocation(0), fCutOffset(0), fCutRadius(3), fTessellationFactor(16),
        eLimb(-1), eDismemberCause(-1), uiSeg(0), bAlreadyDismembered(false),
        bBodyBloodSpray(true), bSpawnEffects(true), bExplode(false), bBloodyMess(false),
        bModelSwapDismemberment(false), bNoBodyStump(false), bFindFirstValidChildBone(false) {}
    ~DISMEMBERMENT_CREATION_DATA();
};
extern class NiAVObject * BSUtilities_GetObjectByName(class NiAVObject * apScene, class BSFixedString const & aName, bool bTestScenegraph, bool abDefer); // BSUtilities::GetObjectByName
extern class NiExtraData * NiObjectNET_GetExtraData(NiObjectNET const *self, class BSFixedString const & kKey); // NiObjectNET::GetExtraData
// The node and both texture lookups take the limb enum as a 32-bit argument.
extern class NiNode * AIProcess_GetDamageNode(AIProcess const *self, int aeIndex); // AIProcess::GetDamageNode
extern bool BSDismember_GetReferencePoseForBone_Actor(class Actor * apActor, class BSFixedString const & arBoneName, class NiTransform & arReferencePose); // BSDismember::GetReferencePoseForBone
extern void BSDismember_CalculateBoneOriginOffset_BSDismemberUtils(class Actor * apActor); // BSDismember::CalculateBoneOriginOffset
extern class BGSTextureSet const * TESRace_GetMeatCapTextureSet(TESRace const *self, int aeLimb); // TESRace::GetMeatCapTextureSet
extern class BSShaderTextureSet * BGSTextureSet_CreateShaderTextureSet(BGSTextureSet *self); // BGSTextureSet::CreateShaderTextureSet
extern class BGSTextureSet const * TESRace_GetMeatCollarTextureSet(TESRace const *self, int aeLimb); // TESRace::GetMeatCollarTextureSet
extern void BGSDismembermentManager_QueueDismemberment(BGSDismembermentManager *self, struct DISMEMBERMENT_CREATION_DATA const & arInput); // BGSDismembermentManager::QueueDismemberment

// The closure carries the root by reference and the actor by pointer.
struct lambda_7773402c7f93eb5397003fdf64fd34f3 {
    NiPointer<NiNode> *root;
    Actor *actor;
    const DamageImpactData *impact;
    const bool *useCurrentPose;
    const BGSObjectInstance *object;
    const int *cause;

    TESRace *GetRace() const { return actor->pRace; }
    void operator()(BGSBodyPart *apBodyPart, bool abDismember, bool abExplode, bool abNoBodyStump, bool abBloodyMess) const;
};

// src: PC_PDB_2019 0x140dc9b40
void lambda_7773402c7f93eb5397003fdf64fd34f3::operator()(BGSBodyPart *apBodyPart, bool abDismember, bool abExplode,
                                                        bool abNoBodyStump, bool abBloodyMess) const {
    if (!abDismember && !abExplode)
        return;
    NiAVObject *stump = BSUtilities_GetObjectByName(*root, FixedStrings_strLimbNodeName, true, true);
    NiNode *parent = stump ? stump->IsNode() : 0;
    unsigned count = parent ? parent->m_kChildren.m_usSize : 0;
    bool alreadyCut = false;
    for (unsigned i = 0; i < count && !alreadyCut; ++i) {
        NiPointer<NiAVObject> child(parent->m_kChildren.m_usSize > i
            ? static_cast<NiAVObject *>(parent->m_kChildren.m_pBase[i]) : 0);
        if (child) {
            NiIntegerExtraData *limb = static_cast<NiIntegerExtraData *>(NiObjectNET_GetExtraData(child, BSDismembermentLimbExtraData_sTag));
            if (limb && limb->m_iValue == apBodyPart->Data.cType)
                alreadyCut = true;
        }
    }
    if ((alreadyCut && !apBodyPart->Data.cType) || abNoBodyStump) {
        ActorHandle handle;
        GetHandle(handle, actor);
        BGSDismembermentManager *manager = BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;
        BGSDismembermentManager_RemoveStumpAndMeatCuff(manager, handle, Get3D(actor), BGSBodyPartDefs::LIMB_NONE);
    }

    NiAVObject *hit = impact->spColObj ? impact->spColObj->GetSceneObject() : 0;
    NiPointer<NiNode> bone(hit ? hit->IsNode() : 0);
    if (abExplode || abBloodyMess || (apBodyPart->Data.cFlags & 0x10) || !bone) {
        NiNode *damageNode = AIProcess_GetDamageNode(actor->pCurrentProcess, apBodyPart->Data.cType);
        if ((!bone || bone->IsModelRoot()) && damageNode)
            bone = damageNode;
        if (actor->pCurrentProcess->ucProcessLevel == 3 && (!bone || bone->IsModelRoot())) {
            NiAVObject *part = BSUtilities_GetObjectByName(*root, apBodyPart->NodeName, true, true);
            bone = part ? part->IsNode() : 0;
            if (alreadyCut)
                bone->SetAppCulled(false);
        }
        if (hit) {
            NiAVObject *ancestor = hit;
            while (ancestor && ancestor != bone && ancestor != *root)
                ancestor = ancestor->m_pkParent;
            if (bone == ancestor)
                bone = hit->IsNode();
        }
    }
    if (!bone || bone->IsModelRoot())
        return;

    float offset = 0;
    if (hit) {
        NiTransform invTrans;
        InvertTransform(hit->m_kWorld, invTrans);
        __m128 location;
        _mm_store_ps(location.m128_f32, _mm_load_ps(&impact->kLocation.x));
        __m128 local;
        _mm_store_ps(local.m128_f32, TransformPoint(invTrans, location));
        offset = local.m128_f32[0];
    }
    if (apBodyPart->Data.kGoreTranslate.y != 0) {
        float minOffset = apBodyPart->Data.kGoreTranslate.x;
        if (offset > apBodyPart->Data.kGoreTranslate.y)
            offset = apBodyPart->Data.kGoreTranslate.y;
        else if (offset < minOffset)
            offset = minOffset;
    }

    NiTransform referencePoseTransform;
    referencePoseTransform.m_fScale = 1.0f;
    CopyTransform(referencePoseTransform, NiTransform_IDENTITY);
    if (!*useCurrentPose)
        BSDismember_GetReferencePoseForBone_Actor(actor, bone->m_kName, referencePoseTransform);
    BSDismember_CalculateBoneOriginOffset_BSDismemberUtils(actor);
    DISMEMBERMENT_CREATION_DATA data;
    data.spModelRoot = *root;
    data.spDismemberBone = bone;
    for (int row = 0; row < 3; ++row)
        data.ReferencePose.m_Rotate.m_pEntry[row] = referencePoseTransform.m_Rotate.m_pEntry[row];
    _mm_store_ps(&data.ReferencePose.m_Translate.x, _mm_load_ps(&referencePoseTransform.m_Translate.x));
    data.pDismemberLocation = apBodyPart->Data.pActorValue;
    data.fCutOffset = offset;
    data.eLimb = apBodyPart->Data.cType;
    data.bModelSwapDismemberment = (apBodyPart->Data.cFlags & 0x10) || !apBodyPart->Data.cType;
    data.DismemberObject = *object;
    data.eDismemberCause = *cause;
    data.bSpawnEffects = true;
    data.bNoBodyStump = abNoBodyStump;
    data.bBodyBloodSpray = !abNoBodyStump;
    data.bExplode = abExplode;
    data.bFindFirstValidChildBone = abBloodyMess;
    ActorHandle current;
    GetHandle(current, actor);
    data.hActor = current;
    float radius = 3.0f;
    if (apBodyPart->Data.kGoreTranslate.z != 0)
        radius = apBodyPart->Data.kGoreTranslate.z;
    data.fCutRadius = radius;
    data.uiSeg = apBodyPart->Data.cGeometrySegmentIndex;
    const BGSTextureSet *cap = TESRace_GetMeatCapTextureSet(GetRace(), apBodyPart->Data.cType);
    data.spDismemberTexSet = cap ? BGSTextureSet_CreateShaderTextureSet(const_cast<BGSTextureSet *>(cap)) : 0;
    const BGSTextureSet *collar = TESRace_GetMeatCollarTextureSet(GetRace(), apBodyPart->Data.cType);
    data.spMeatCollarTexSet = collar ? BGSTextureSet_CreateShaderTextureSet(const_cast<BGSTextureSet *>(collar)) : 0;
    float tessellation = apBodyPart->Data.kGoreRotate.z > 0 ? apBodyPart->Data.kGoreRotate.z : 16.0f;
    data.fTessellationFactor = tessellation;
    if (data.fTessellationFactor > 32.0f)
        data.fTessellationFactor = 32;
    else if (data.fTessellationFactor < 1)
        data.fTessellationFactor = 1;
    BGSDismembermentManager_QueueDismemberment(BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager, data);
}
}   // namespace ns_Actor_lambda_7773402c_operator_call
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
