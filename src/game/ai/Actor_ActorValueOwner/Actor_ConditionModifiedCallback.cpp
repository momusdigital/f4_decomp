#include "Actor.h"
#include "ActorValue.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/BGSBodyPartData.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/BaseExtraList.h"
#include "types/TBO_InstanceData.h"

class BGSBodyPart;
class IFormFactory;

extern void PerceptionConditionModified(class Actor *apActor, bool abCrippleStatusChanged,
                          float afNewValue);
extern void BrainConditionModified(class Actor &arActor, bool abCrippleStatusChanged,
                          float afNewValue);
extern void MobilityConditionModified(class Actor *apActor,
                          class ActorValueInfo const &arInfo,
                          bool abCrippleStatusChanged);
extern void AttackConditionModified(class Actor *apActor,
                          class ActorValueInfo const &arInfo,
                          bool abCrippleStatusChanged);
extern void AIProcess_SetLastCrippledValue(AIProcess *self,
                          class ActorValueInfo const *apActorValue);
// The greeting takes a pair of 32-bit dialogue identifiers.
extern bool AIProcess_ProcessGreet_DIALOGUE_TYPE(AIProcess *self, class Actor *apActor, int aeType,
                          int aeSubtype, class TESObjectREFR *apTarget,
                          class BGSDialogueBranch *apBranch, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack);
typedef BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>
    MovementPtr;
extern const MovementPtr &Actor_QMovementControllerNPC(Actor const *self);
extern void MovementControllerNPC_SetCrippled(MovementControllerNPC *self, bool abCrippled);
extern class BGSBodyPartData *Actor_GetBodyPartData(Actor const *self);
// The limb index advances as a signed integer through 26 slots.
extern class BGSBodyPart *BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(BGSBodyPartData const *self, int aType);
extern void BGSBodyPart_HideOnCrippleGeometry(unsigned int auIndex, class NiAVObject *apObj);
extern void BGSBodyPart_RemoveOnCrippleArtObject(BGSBodyPart *self, class Actor *apActor);
extern class BSExtraData *BaseExtraList_GetExtraData(BaseExtraList const *self,
                                        unsigned char acType);
extern bool BGSObjectInstanceExtra_UpdateLimbSubsegmentDamage(BGSObjectInstanceExtra *self, class Actor &arActor,
                          class ActorValueInfo const &arActorValue,
                          float aOriginalCondition, float aNewCondition);
extern class IFormFactory *IFormFactory_GetFormFactory(unsigned char aucType);
// The removed-mod array is always null here.
extern bool BGSObjectInstanceExtra_RemoveModsOnLimb(BGSObjectInstanceExtra *self, class Actor &arActor,
                          class ActorValueInfo const &arActorValue,
                          unsigned int &arModsRemaining, void *apModsRemoved);
extern bool BaseExtraList_RemoveExtra_uchar(BaseExtraList *self, unsigned char acType);
extern class TBO_InstanceData *ExtraDataList_CreateInstanceData(ExtraDataList *self,
                                             class TESBoundObject *apObject,
                                             bool abGenerateName);
extern void Actor_ForceUpdateCachedMovementType(Actor *self);

template <class T> struct ReadPolicy {
  static void Lock(T &l) { l.LockForRead(); }
  static void Unlock(T &l) { l.UnlockRead(); }
};
template <class T> struct WritePolicy {
  static void Lock(T &l) { l.LockForWrite(); }
  static void Unlock(T &l) { l.UnlockWrite(); }
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  BSExtraData *Get(unsigned char t) {
    BSAutoLock<BSReadWriteLock, ReadPolicy> read(ExtraRWLock);
    return BaseExtraList_GetExtraData(&ExtraData, t);
  }
  void Remove(unsigned char t) {
    BSAutoLock<BSReadWriteLock, WritePolicy> write(ExtraRWLock);
    BaseExtraList_RemoveExtra_uchar(&ExtraData, t);
  }
};

class TESRace {
public:
  char formAndModels[0x180];
  struct {
    char parameters[0x58];
    unsigned uiFlags2;
  } Data;
  bool subsegments() const { return (Data.uiFlags2 >> 12) & 1; }
};

struct ActorVTable {
  void *before3D[0x8c];
  NiAVObject *(*Get3D)(const Actor *);
  void *beforeRace[4];
  TESRace *(*GetVisualsRace)(const Actor *);
  void *beforeDead[0xc0 - 0x92];
  bool (*IsDead)(const Actor *, bool);
};
class TESBoundObject : public TESForm {};
static inline const ActorVTable &ActorMethods(const Actor *actor) {
  return **reinterpret_cast<const ActorVTable *const *>(actor);
}
static inline float GetValue(const Actor *actor, const ActorValueInfo &info) {
  return actor->GetActorValue(info);
}
// The final notification passes the actor and the unchanged value descriptor.
extern void Actor_NotifyOfActorValueChanged(Actor *, const ActorValueInfo &);
class BGSBodyPart {
public:
  char data[0x100];
  ActorValueInfo *actorValue;
  char geometry[0x18];
  unsigned char hideIndex;
};
class IFormFactory {
public:
  struct Methods {
    void *prefix[7];
    void *(*GetModTemplate)(IFormFactory *);
  } *vtable;
};

extern unsigned iPartialCrippleAV_uValue_str;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
// The handle result occupies a caller-owned slot passed after the reference.
extern RefHandle *TESObjectREFR_GetHandle(TESObjectREFR *, RefHandle *);
// The resolver fills a single pointer slot. The caller adopts the reference
// and copies it for the event before releasing its own reference.
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle &handle, TESObjectREFR *&resolved);

namespace TESObjectREFR_Events {
void SendLimbCrippleEvent(const ActorValueInfo &, bool,
                          NiPointer<TESObjectREFR>, bool);
}

class ResolvedReference : public NiPointer<TESObjectREFR> {
public:
  explicit ResolvedReference(RefHandle *handle) {
    TESObjectREFR *resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(*handle, resolved);
    m_pObject = resolved;
  }
};
static __forceinline void SendEvent(Actor *actor, const ActorValueInfo &info,
                                    bool crippled, bool subsegment) {
  RefHandle handle;
  ResolvedReference target(TESObjectREFR_GetHandle(actor, &handle));
  TESObjectREFR_Events::SendLimbCrippleEvent(info, crippled, target,
                                             subsegment);
}

// Actor lacks this declaration. Its static callback takes the actor first.
// src: PC_PDB_2019 0x140df83a0
void ConditionModifiedCallback(Actor *apActor, const ActorValueInfo &arInfo,
                               float afOriginalValue, float afDelta,
                               Actor *apActorSource) {
  const bool changed =
      (afOriginalValue <= 0 && afOriginalValue + afDelta > 0) ||
      (afOriginalValue > 0 && afOriginalValue + afDelta <= 0);
  if (GetValue(apActor, *ActorValue::QInstance().pIGNORE_CRIPPLED_LIMBS) == 0) {
    if (&arInfo == ActorValue::QInstance().pLEFT_ATTACK_CONDITION ||
        &arInfo == ActorValue::QInstance().pRIGHT_ATTACK_CONDITION ||
        &arInfo == ActorValue::QInstance().pATTACK_CONDITION_ALT1 ||
        &arInfo == ActorValue::QInstance().pATTACK_CONDITION_ALT2)
      AttackConditionModified(apActor, arInfo, changed);
    else if (&arInfo == ActorValue::QInstance().pLEFT_MOBILITY_CONDITION ||
             &arInfo == ActorValue::QInstance().pRIGHT_MOBILITY_CONDITION)
      MobilityConditionModified(apActor, arInfo, changed);
    else if (&arInfo == ActorValue::QInstance().pPERCEPTION_CONDITION)
      PerceptionConditionModified(apActor, changed, afOriginalValue + afDelta);
    else if (&arInfo == ActorValue::QInstance().pBRAIN_CONDITION)
      BrainConditionModified(*apActor, changed, afOriginalValue + afDelta);
    else
      ActorValue::QInstance();
    if (changed) {
      bool crippled = afOriginalValue + afDelta <= 0;
      SendEvent(apActor, arInfo, crippled, false);
      if (crippled && !ActorMethods(apActor).IsDead(apActor, false) &&
          apActor->pCurrentProcess) {
        AIProcess_SetLastCrippledValue(apActor->pCurrentProcess, &arInfo);
        AIProcess_ProcessGreet_DIALOGUE_TYPE(apActor->pCurrentProcess, apActor, 3, 44, apActorSource,
                      0, false, false, false, false);
      }
      bool impaired =
          GetValue(apActor,
                   *ActorValue::QInstance().pLEFT_MOBILITY_CONDITION) <= 0 ||
          GetValue(apActor,
                   *ActorValue::QInstance().pRIGHT_MOBILITY_CONDITION) <= 0;
      MovementControllerNPC_SetCrippled(Actor_QMovementControllerNPC(apActor).pPtr, impaired);
      if (!crippled) {
        BGSBodyPartData *parts = Actor_GetBodyPartData(apActor);
        if (parts)
          for (int i = 0; i < 26; ++i) {
            BGSBodyPart *part = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(parts, i);
            if (part && part->actorValue == &arInfo) {
              unsigned index = part->hideIndex;
              BGSBodyPart_HideOnCrippleGeometry(index, ActorMethods(apActor).Get3D(apActor));
              BGSBodyPart_RemoveOnCrippleArtObject(part, apActor);
            }
          }
      }
    }
    TESRace *race = ActorMethods(apActor).GetVisualsRace(apActor);
    if (race && race->subsegments()) {
      bool wasDamaged = afOriginalValue <= iPartialCrippleAV_uValue_str;
      bool damaged = afOriginalValue + afDelta <= iPartialCrippleAV_uValue_str;
      if (wasDamaged != damaged)
        SendEvent(apActor, arInfo, damaged, true);
    }
  }
  BGSObjectInstanceExtra *extra = reinterpret_cast<BGSObjectInstanceExtra *>(
      apActor->spExtraList.pPtr->Get(0x35));
  if (extra) {
    bool update = false;
    if (ActorMethods(apActor).GetVisualsRace(apActor)->subsegments())
      update = BGSObjectInstanceExtra_UpdateLimbSubsegmentDamage(extra, *apActor, arInfo, afOriginalValue,
                             afOriginalValue + afDelta);
    else if (afOriginalValue > 0 && afOriginalValue + afDelta <= 0) {
      IFormFactory *factory =
          IFormFactory_GetFormFactory(apActor->data.pObjectReference->cFormType);
      if (factory && factory->vtable->GetModTemplate(factory)) {
        unsigned uimodsRemaining = 0x7fffffff;
        update = BGSObjectInstanceExtra_RemoveModsOnLimb(extra, *apActor, arInfo, uimodsRemaining, 0);
      }
    }
    if (update) {
      apActor->spExtraList.pPtr->Remove(0xba);
      ExtraDataList_CreateInstanceData(apActor->spExtraList.pPtr, apActor->data.pObjectReference,
                    false);
    }
  }
  if (&arInfo == ActorValue::QInstance().pROTATION_SPEED_CONDITION)
    Actor_ForceUpdateCachedMovementType(apActor);
  Actor_NotifyOfActorValueChanged(apActor, arInfo);
}
