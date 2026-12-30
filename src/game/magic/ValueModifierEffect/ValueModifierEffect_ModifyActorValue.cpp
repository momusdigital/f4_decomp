#include "f4_common.h"
#include "Actor.h"
#include "ActorValue.h"
#include "AIProcess.h"
#include "NiPointer.h"
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "BSIntrusiveRefCounted.h"
#include "types/BGSEquipSlot.h"
#include "types/TBO_InstanceData.h"
#include "types/EffectItem.h"
#include "MagicTarget.h"

class ActorValueInfo {
public:
  char infoData[0x170];
  int eAVType;
};
class TESBoundObject;
class MagicItem;
class BGSObjectInstance {
public:
  TESBoundObject *object;
  TBO_InstanceData *data;
  ~BGSObjectInstance() {
    TBO_InstanceData *instance = data;
    if (instance && !instance->DecRef())
      delete instance;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &handle, NiPointer<Actor> &out) {
  if (handle.iBits) {
    unsigned index = handle.iBits & 0x1fffff;
    unsigned age = handle.iBits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    out = static_cast<Actor *>(entry.object);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (out->BSHandleRefObject::GetRefCount() >> 11) != index)
      out = 0;
  } else
    out = 0;
  return out != 0;
}
// IsDead dispatches through the primary table at slot 192.
struct ActorMethods {
  void *referenceSlots[192];
  bool (*IsDead)(const Actor *, bool);
};
// The call passes the process first, then the return buffer, then the slot.
extern BGSObjectInstance *AIProcess_GetEquippedItem(const AIProcess *, BGSObjectInstance *, const BGSEquipSlot *);
class MagicItem {
public:
  struct Methods {
    void *formMethods[103];
    int (*GetSpellType)(const MagicItem *);
    void *setCastingType;
    int (*GetCastingType)(const MagicItem *);
    void *magicMethods[11];
    bool (*IsPoison)(const MagicItem *);
  } *methods;
};
class EffectSetting {
public:
  char effectData[0x70];
  unsigned flags;
  bool Recovers() const { return ((flags >> 1) & 1) != 0; }
};
class ActiveEffect {
public:
  virtual ~ActiveEffect();
  char effectState[0x30];
  ActorHandle hCaster;
  char targetState[0x0c];
  MagicItem *pSpell;
  EffectItem *pEffect;
  MagicTarget* target;
  TESBoundObject *pSource;
  char castingData[0x28];
  int eCastingSource;
};
class ValueModifierEffect : public ActiveEffect {
protected:
  virtual void ModifyActorValue(Actor *, float, const ActorValueInfo *);
  const ActorValueInfo *pWhichActorValue;
  float fLastAVDelta;
};
extern Actor *TESObjectREFR_pPlayerRefr;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern EffectSetting *ActiveEffect_QEffectSetting(const ActiveEffect *);
extern const ActorValueInfo *EffectSetting_GetResistanceVariable(const EffectSetting *);
// The radiation call takes a reference to the single actor pointer stored here.
extern void TESObjectREFR_Events_SendRadiationDamage(const NiPointer<TESObjectREFR> &, bool);
extern bool EffectItem_IsHostile(EffectItem *);
extern bool Actor_DoDamage(Actor *, float, Actor *);
// Casting source and modifier travel in 32-bit integer argument registers.
extern const BGSEquipSlot *Actor_GetMagicEquipSlot(const Actor *, int);
extern void Actor_HandleKillBlowRecharge(Actor *, Actor *, TESBoundObject *, MagicItem *,
                          int);
extern bool PlayerCharacter_IsGodMode();
extern void Actor_ModActorValue_Actor_ActorValueOwner_2(Actor *, int, const ActorValueInfo &, float,
                          Actor *);

// src: PC_PDB_2019 0x140c8b180
void ValueModifierEffect::ModifyActorValue(
    Actor *apActor, float afModifier,
    const ActorValueInfo *apOverrideActorValue) {
  if (!apActor)
    return;
  if (!apOverrideActorValue)
    apOverrideActorValue = pWhichActorValue;
  bool track = pWhichActorValue == apOverrideActorValue;
  float before =
      track ? apActor->GetActorValue(*apOverrideActorValue) : 0.0f;
  bool player = apActor == TESObjectREFR_pPlayerRefr;
  bool radiation =
      ActorValue::QInstance().pRADS == apOverrideActorValue && afModifier > 0;
  int type = pSpell ? pSpell->methods->GetSpellType(pSpell) : 14;
  if (radiation) {
    NiPointer<TESObjectREFR> actor(apActor);
    const ActorValueInfo *ingestion = ActorValue::QInstance().pRAD_INGESTION_RESISTANCE;
    const EffectSetting *setting = ActiveEffect_QEffectSetting(this);
    bool ingested = EffectSetting_GetResistanceVariable(setting) == ingestion;
    TESObjectREFR_Events_SendRadiationDamage(actor, ingested);
  }
  if (player && ActiveEffect_QEffectSetting(this)->Recovers() &&
      (type == 4 ||
       (type == 6 && pSpell->methods->GetCastingType(pSpell) == 0) ||
       (type == 7 && !pSpell->methods->IsPoison(pSpell) &&
        (ActorValue::QInstance().pHEALTH == apOverrideActorValue ||
         apOverrideActorValue->eAVType == 1)))) {
    if (ActorValue::QInstance().pHEALTH == apOverrideActorValue && afModifier < 0) {
      float after = before + afModifier;
      if (after <= 0) {
        const ActorValueInfo &health = *ActorValue::QInstance().pHEALTH;
        apActor->RestoreActorValue(health, 1.0f - after);
      }
    }
    apActor->ModActorValue(AVM_PERMANENT, *apOverrideActorValue, afModifier);
  } else {
    NiPointer<Actor> spcasterActor;
    ActorHandle caster = hCaster;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(caster, spcasterActor);
    if (!EffectItem_IsHostile(pEffect))
      spcasterActor = 0;
    if (ActiveEffect_QEffectSetting(this)->Recovers()) {
      Actor_ModActorValue_Actor_ActorValueOwner_2(apActor, AVM_TEMPORARY, *apOverrideActorValue, afModifier,
                    spcasterActor);
    } else if (ActorValue::QInstance().pHEALTH == apOverrideActorValue &&
               afModifier < 0) {
      bool alive =
          !(*reinterpret_cast<ActorMethods **>(apActor))->IsDead(apActor, false) && apActor->hMyKiller.iBits == BSUntypedPointerHandle_21_5_hNull;
      bool killed = Actor_DoDamage(apActor, -afModifier, spcasterActor) ||
                    apActor->hMyKiller.iBits != BSUntypedPointerHandle_21_5_hNull;
      if (pSource && alive && killed && spcasterActor &&
          spcasterActor->pCurrentProcess) {
        TESBoundObject *used;
        {
          BGSObjectInstance equipped;
          used = AIProcess_GetEquippedItem(spcasterActor->pCurrentProcess, &equipped,
              Actor_GetMagicEquipSlot(spcasterActor, eCastingSource))->object;
        }
        if (used == pSource)
          Actor_HandleKillBlowRecharge(spcasterActor, apActor, pSource, pSpell,
                        eCastingSource);
      }
    } else if (apActor != TESObjectREFR_pPlayerRefr || !PlayerCharacter_IsGodMode()) {
      Actor_ModActorValue_Actor_ActorValueOwner_2(apActor, AVM_DAMAGE, *apOverrideActorValue, afModifier,
                    spcasterActor);
    }
  }
  if (track)
    fLastAVDelta =
        apActor->GetActorValue(*apOverrideActorValue) - before;
}
