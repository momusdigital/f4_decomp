#include "Actor.h"
#include "TESForm.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include "shared/ConditionCheckParams.h"
#include "shared/BGSEquipIndex.h"
#include "types/BGSListForm.h"
#include "types/TBO_InstanceData.h"

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Both arguments are passed by reference, and the resolver updates them in
// place.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &aHandle,
                   NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class> class BSTSmartPointer;
class VATS {
public:
  bool GetConditionFunctionAction(
      BSTSmartPointer<class VATSCommand, BSTSmartPointerIntrusiveRefCount> &);
};
class BGSProjectile;
class EffectSetting {
public:
  BGSProjectile *GetProjectile(bool);
};
class TESAmmo;
class MagicItem {
public:
  struct Methods {
    void *boundObjectMethods[105];
    int (*GetCastingType)(const MagicItem *);
    void *setCastingType;
    int (*GetDelivery)(const MagicItem *);
    void *magicMethods[15];
    bool (*IsTwoHanded)(const MagicItem *);
  };
  const Methods *methods;
  EffectSetting *GetAVEffect();
};
namespace MagicSystem {
enum CastingSource { LeftHand, RightHand };
}
class MagicCaster {
public:
  char castingData[0x28];
  MagicItem *pCurrentSpell;
};
class TESObjectWEAP : public TESForm {
public:
  struct InstanceData;
  struct Data {
    char weaponData[0x137];
    char eType;
  };
  char formData[0x198 - 0x20];
  BGSProjectile *GetProjectile(const TESAmmo *, const InstanceData *) const;
  Data WeaponData;
};
class BGSProjectile {
public:
  struct BGSProjectileData {
    unsigned iFlags;
    char projectileData[0x80 - 4];
    BGSProjectile *pVATSProjectile;
  };
  char formData[0xc0];
  BGSProjectileData Data;
  unsigned ProjectileType() const { return Data.iFlags & 0x7f0000; }
};
class TESBoundObject : public TESForm {};
extern float TESObjectREFR_GetDistanceFromReference(const TESObjectREFR *, const TESObjectREFR *, bool,
                           bool);
extern TESAmmo *Actor_GetCurrentAmmo(const Actor *, BGSEquipIndex);
extern bool Actor_GetIsDualCasting(const Actor *);
// The second argument selects the casting hand by its 32-bit index.
extern MagicCaster *Actor_GetMagicCasterAt(Actor *, MagicSystem::CastingSource);
static inline Actor *AsActor(TESObjectREFR *p) {
  return p->cFormType == 65 ? static_cast<Actor *>(p) : 0;
}
struct BGSObjectInstance {
  TESForm *pObject;
  struct InstanceDataPointer {
    TBO_InstanceData *pObject;
  } spInstanceData;
};
template <class T> struct BGSObjectInstanceT : BGSObjectInstance {
  T *GetObject() const { return static_cast<T *>(pObject); }
  const typename T::InstanceData *GetInstanceData() const {
    return reinterpret_cast<const typename T::InstanceData *>(
        spInstanceData.pObject);
  }
};
struct HitData {
  char hitVectors[0x58];
  BGSObjectInstanceT<TESObjectWEAP> Weapon;
  TESForm *pCriticalEffect;
  char impactData[0xc4 - 0x70];
  unsigned uiFlags;
};
class VATSCommand {
public:
  unsigned uiRefCount;
  int eAction;
  ObjectRefHandle hTarget;
  int eLimb;
  char aimData[0x20 - 0x10];
  HitData hitData;
  char actionTiming[0x121 - 0xe8];
  bool bStranger : 1, bParalyzingPalm : 1, bLeftHandCast : 1,
      bExecuteAction : 1, bActionExecuteSuccess : 1,
      bNextShotCausesCritical : 1, bSpendCriticalCharge : 1,
      bAttackChanceHit : 1;
  bool bShotFired : 1, bCriticalAttack : 1, bSyncedAnim : 1;
};
enum VATSValueQuery {
  WeaponIs = 0,
  WeaponInList = 1,
  TargetBaseIs = 2,
  TargetBaseInList = 3,
  TargetDistance = 4,
  TargetLimbIs = 5,
  ActionIs = 6,
  AttackHit = 7,
  CriticalAttack = 8,
  CriticalEffectIs = 9,
  CriticalEffectInList = 10,
  WeaponTypeIs = 15,
  Stranger = 16,
  ParalyzingPalm = 17,
  ProjectileTypeIs = 18,
  SpellDeliveryIs = 19,
  SpellCastingTypeIs = 20,
  SyncedAnimation = 21
};
class FOScriptFunctions {
public:
  static bool GetVATSValueConditionFunction(ConditionCheckParams &arData,
                                            void *apParam1, void *apParam2,
                                            float &afReturnValue);
};
extern const float real_3f800000;
extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;
extern Actor *pPlayer_2;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
class CombatUtilities {
public:
  static float CalculateMeleeRange(const Actor *, const Actor *);
};
extern void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(class VATSCommand *apPtr);

template <>
class BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> {
public:
  BSTSmartPointer() : pCommand(0) {}
  ~BSTSmartPointer() { BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(pCommand); }
  VATSCommand *operator->() const { return pCommand; }
  VATSCommand *pCommand;
};
// src: PC_PDB_2019 0x1404c62b0
bool FOScriptFunctions::GetVATSValueConditionFunction(
    ConditionCheckParams &arData, void *apParam1, void *apParam2,
    float &afReturnValue) {
  afReturnValue = 0;
  bool handled = false;
  BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spvatsCommand;
  if (BSTSingletonSDMBase_pinstanceS_VATS->GetConditionFunctionAction(spvatsCommand)) {
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(spvatsCommand->hTarget, spref);
    TESObjectREFR *target = spref;

    const int value = static_cast<int>(reinterpret_cast<intptr_t>(apParam2));
    BGSListForm *list = static_cast<BGSListForm *>(apParam2);
    float result;
    unsigned hitBits;
    switch (static_cast<int>(reinterpret_cast<intptr_t>(apParam1))) {
    case WeaponInList: {
      TESObjectWEAP *weapon = spvatsCommand->hitData.Weapon.GetObject();
      if (list && weapon && list->GetItemIndex(weapon) >= 0)
        afReturnValue = 1;
      break;
    }
    case TargetBaseInList: {
      if (target && list &&
          list->GetItemIndex(target->data.pObjectReference) >= 0)
        afReturnValue = 1;
      break;
    }
    case CriticalEffectInList: {
      TESForm *effect = spvatsCommand->hitData.pCriticalEffect;
      if (effect && list && list->GetItemIndex(effect) >= 0)
        afReturnValue = 1;
      break;
    }
    case WeaponIs: {
      if (apParam2 && apParam2 == spvatsCommand->hitData.Weapon.GetObject())
        afReturnValue = 1;
      break;
    }
    case WeaponTypeIs: {
      TESObjectWEAP *weapon = spvatsCommand->hitData.Weapon.GetObject();
      if (weapon) {
        if (weapon->WeaponData.eType == value)
          afReturnValue = 1;
      } else if (value == 0)
        afReturnValue = 1;
      break;
    }
    case TargetBaseIs: {
      if (apParam2 && target && apParam2 == target->data.pObjectReference)
        afReturnValue = 1;
      break;
    }
    case TargetLimbIs: {
      if (value == spvatsCommand->eLimb)
        afReturnValue = 1;
      break;
    }
    case ActionIs: {
      if (value == spvatsCommand->eAction)
        afReturnValue = 1;
      break;
    }
    case CriticalAttack: {
      if (!spvatsCommand->bCriticalAttack)
        // All false flag queries use the same zero result.
        goto zero;
      // The critical and hit queries share the same positive result.
      goto hit;
    }
    case CriticalEffectIs: {
      if (apParam2 && apParam2 == spvatsCommand->hitData.pCriticalEffect)
        afReturnValue = 1;
      break;
    }
    case TargetDistance: {
      Actor *actor = target ? AsActor(target) : 0;
      if (actor)
        afReturnValue =
            CombatUtilities::CalculateMeleeRange(pPlayer_2, actor);
      else
        afReturnValue = TESObjectREFR_GetDistanceFromReference(pPlayer_2, target, false, false);
      break;
    }
    case 11: {
      hitBits = spvatsCommand->hitData.uiFlags >> 5;
      // The hit queries converge after shifting the flag word.
      goto writeHitResult;
    }
    case 12: {
      hitBits = spvatsCommand->hitData.uiFlags >> 7;
      // The hit queries converge after shifting the flag word.
      goto writeHitResult;
    }
    case 13: {
      hitBits = spvatsCommand->hitData.uiFlags >> 6;
      // The hit queries converge after shifting the flag word.
      goto writeHitResult;
    }
    case 14: {
      hitBits = spvatsCommand->hitData.uiFlags >> 8;
    writeHitResult:
      if (!(hitBits & 1))
        // Failed hit tests use the same zero as the two action flags.
        goto zero;
    hit:
      afReturnValue = real_3f800000;
      break;
    }
    case Stranger: {
      if (!spvatsCommand->bStranger)
        // Both action flags use the same zero result.
        goto zero;
      result = 1.0f;
      // The two action flags share their final float store.
      goto storeResult;
    }
    case ParalyzingPalm: {
      if (spvatsCommand->bParalyzingPalm)
        result = 1.0f;
      else {
      zero:
        result = 0.0f;
      }
    storeResult:
      afReturnValue = result;
      break;
    }
    case ProjectileTypeIs: {
      unsigned type = 0;
      TESObjectWEAP *weapon = spvatsCommand->hitData.Weapon.GetObject();
      if (spvatsCommand->eAction == 4 && weapon &&
          weapon->WeaponData.eType >= 7 && weapon->WeaponData.eType <= 9) {
        TESAmmo *ammo = Actor_GetCurrentAmmo(pPlayer_2, BGSEquipIndex_DEFAULT);
        if (ammo) {
          BGSProjectile *projectile = weapon->GetProjectile(
              ammo, spvatsCommand->hitData.Weapon.GetInstanceData());
          if (projectile) {
            if (projectile->Data.pVATSProjectile)
              type = projectile->Data.pVATSProjectile->ProjectileType();
            else
              type = projectile->ProjectileType();
          }
        }
      } else if (spvatsCommand->eAction == 3) {
        MagicSystem::CastingSource source = MagicSystem::RightHand;
        bool dual = Actor_GetIsDualCasting(pPlayer_2);
        MagicItem *spell = 0;
        if (!dual && spvatsCommand->bLeftHandCast)
          source = MagicSystem::LeftHand;
        MagicItem *selected = pPlayer_2->pSelectedSpell[source];
        if (selected) {
          if (dual || selected->methods->IsTwoHanded(selected))
            source = MagicSystem::LeftHand;
          MagicCaster *caster = Actor_GetMagicCasterAt(pPlayer_2, source);
          if (caster)
            spell = caster->pCurrentSpell;
        }
        if (spell) {
          EffectSetting *effect = spell->GetAVEffect();
          if (effect) {
            BGSProjectile *projectile = effect->GetProjectile(dual);
            if (projectile)
              type = projectile->ProjectileType();
          }
        }
      }
      if ((1u << (value + 16)) == type)
        afReturnValue = 1;
      break;
    }
    case SpellDeliveryIs: {
      MagicSystem::CastingSource source = MagicSystem::RightHand;
      bool dual = Actor_GetIsDualCasting(pPlayer_2);
      MagicItem *spell = 0;
      if (!dual && spvatsCommand->bLeftHandCast)
        source = MagicSystem::LeftHand;
      MagicItem *selected = pPlayer_2->pSelectedSpell[source];
      if (selected) {
        if (dual || selected->methods->IsTwoHanded(selected))
          source = MagicSystem::LeftHand;
        MagicCaster *caster = Actor_GetMagicCasterAt(pPlayer_2, source);
        if (caster)
          spell = caster->pCurrentSpell;
      }
      if (spell && value == spell->methods->GetDelivery(spell))
        afReturnValue = 1;
      break;
    }
    case SpellCastingTypeIs: {
      MagicSystem::CastingSource source = MagicSystem::RightHand;
      bool dual = Actor_GetIsDualCasting(pPlayer_2);
      MagicItem *spell = 0;
      if (!dual && spvatsCommand->bLeftHandCast)
        source = MagicSystem::LeftHand;
      MagicItem *selected = pPlayer_2->pSelectedSpell[source];
      if (selected) {
        if (dual || selected->methods->IsTwoHanded(selected))
          source = MagicSystem::LeftHand;
        MagicCaster *caster = Actor_GetMagicCasterAt(pPlayer_2, source);
        if (caster)
          spell = caster->pCurrentSpell;
      }
      if (spell && value == spell->methods->GetCastingType(spell))
        afReturnValue = 1;
      break;
    }
    case AttackHit: {
      if (spvatsCommand->bAttackChanceHit)
        afReturnValue = 1;
      break;
    }
    case SyncedAnimation: {
      if (spvatsCommand->bSyncedAnim)
        afReturnValue = 1;
      break;
    }

    default:
      // An unknown query leaves the handled flag clear.
      goto done;
    }
    handled = true;
  done:;
  }
  return handled;
}
