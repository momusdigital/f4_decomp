#include "shared/HandleManager.h"
#include "types/BGSDecalGroup.h"
#include "types/BGSImpactData.h"
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_MagicCaster
extern "C" {
extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_MagicCaster[64];
}
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "havok_base.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
class CombatController;
class MagicItem;
class TESObjectCELL;
#include <xmmintrin.h>
#include "NiPoint3.h"

class RefEx : public TESObjectREFR {
public:
  TESObjectCELL *GetParentCell() const { return pParentCell; }
  bool IsDead(bool essential) const {
    typedef bool (*Call)(const TESObjectREFR *, bool);
    return (*reinterpret_cast<Call *const *>(this))[192](this, essential);
  }
};
class Projectile : public TESObjectREFR {
public:
  bool IsMine() const {
    typedef bool (*Call)(const Projectile *);
    return (*reinterpret_cast<Call *const *>(this))[210](this);
  }
  BGSDecalGroup *GetDecalGroup() const {
    typedef BGSDecalGroup *(*Call)(const Projectile *);
    return (*reinterpret_cast<Call *const *>(this))[195](this);
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  NiPointer(const NiPointer &o) throw() : ptr(o.ptr) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};

// One slot of the handle manager's table.
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};
template <> class BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> {
public:
  static bool
  GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<TESObjectREFR> &spSmartPointerOut) throw() {
    unsigned value = aHandle.iBits;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<TESObjectREFR *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->m_uiRefCount) >> 11) !=
              index) {
        aHandle.iBits = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
typedef BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>
    ProjectileHandle;
class VATSCommand {
public:
  unsigned refCount;
  int eAction;
  RefHandle hTarget;
  char commandData[0x120 - 12];
  unsigned char ucFireShots;
  void ShotFired() {
    if (ucFireShots)
      --ucFireShots;
  }
};
extern void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(VATSCommand *) throw();
struct CommandPtr {
  VATSCommand *ptr;
  CommandPtr() : ptr(0) {}
  ~CommandPtr() { BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(ptr); }
};
class VATS {
public:
  char camera[0x40];
  int eMode;
  char actions[0x14];
  Projectile *spFirstProjectile;
  char playback[0x38];
  Actor *spVATSAttacker;
};
class BGSProjectile {
public:
  char formData[0xc0];
  unsigned flags;
  unsigned GetType() const { return flags & 0x7f0000; }
};
class EffectSetting {
public:
  char effectData[0x128];
  float fDualCastScale;
};
class BGSMaterialType {
public:
  char materialData[0x68];
  unsigned materialID;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long uiRefCount;
};
struct WeaponInstance {
  void *weapon;
  TBO_InstanceData *instance;
  ~WeaponInstance() {
    TBO_InstanceData *p = instance;
    if (p && !_InterlockedDecrement(&p->uiRefCount))
      delete p;
  }
};
class TESAmmo;
class AlchemyItem;
class ProjectileLaunchData {
public:
  NiPoint3 Origin, ContactNormal;
  BGSProjectile *pProjectileBase;
  TESObjectREFR *pShooter;
  CombatController *pShooterCombatController;
  WeaponInstance FromWeapon;
  TESAmmo* pFromAmmo;
  unsigned EquipIndex;
  float fZAngle, fXAngle, fYAngle;
  TESObjectREFR *pHomingTarget;
  TESObjectCELL *pParentCell;
  MagicItem *pSpell;
  int eCastingSource;
  AlchemyItem* pPoison;
  int iArea;
  float fPower, fScale;
  char otherSettings[20];
  ProjectileLaunchData() throw();
};
struct hknpCollisionResult {
  hkVector4f position, normal;
};
class bhkPickData {
public:
  char rayInput[0x60];
  hknpCollisionResult npResult;
  char queryState[0xde - 0x80];
  bool bPickFailed;
};
extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;
extern Actor *TESObjectREFR_pPlayerRefr;
extern float fHk2BSScaleSC_MagicCaster;
class NiNode;
extern ProjectileHandle Projectile_Launch(const ProjectileLaunchData &) throw();
extern bool VATS_GetCurrentAction(VATS const *self, void *aspCommand) throw();
extern class EffectSetting *MagicItem_GetAVEffect(MagicItem *self) throw();
extern bool EffectSetting_IsProjectileScaleOverridden(EffectSetting const *self) throw();
extern float MagicItem_GetCost(MagicItem const *self, class Actor *apActor) throw();
extern float MagicFormulas_CalcDualCastingEffectivenessMult(class ActorValueOwner *__formal,
                           float afSpellCost) throw();
extern bool ActionPoints_IsAttackAction(int aeAction) throw();
extern void VATS_SetFirstProjectile(VATS *self, void *aspProjectile) throw();
extern void VATS_SetLastProjectile(VATS *self, void *aspProjectile) throw();
extern class BGSMaterialType *
Projectile_GetMaterialAtImpact_hknpCollisionResult(Projectile *self, class TESObjectREFR *apTargetRef,
              class NiPoint3 const &arHitLocation,
              struct hknpCollisionResult const &arResult,
              class NiNode *apClosestBone, int aeDamagedLimb) throw();
extern void Projectile_ApplyDecals(Projectile *self,
                          class NiPoint3 const &arContactPoint,
                          class NiPoint3 const &arContactNormal,
                          unsigned int aeMaterial, bool abPermanent,
                          class BGSImpactData *apImpactData,
                          class BGSDecalGroup *apDecalGroup, bool abForceAdd,
                          void *apImpactInstance) throw();

class MagicCaster {
  void **methods;
  char hSounds[0x18];
  RefHandle hDesiredTarget;

public:
  MagicItem *pCurrentSpell;
  int GetCastingSource() const {
    return reinterpret_cast<int (*)(const MagicCaster *)>(methods[22])(this);
  }
  bool IsDualCasting() const {
    return reinterpret_cast<bool (*)(const MagicCaster *)>(methods[23])(this);
  }
  Actor *GetCasterActor() const {
    return reinterpret_cast<Actor *(*)(const MagicCaster *)>(methods[13])(this);
  }

protected:
  bool FireProjectile(BGSProjectile *, TESObjectREFR *, CombatController *,
                      const NiPoint3 &, float, float, int, const bhkPickData *);
};
// src: PC_PDB_2019 0x140c677a0
bool MagicCaster::FireProjectile(BGSProjectile *apProjectileBase,
                                 TESObjectREFR *apShooter,
                                 CombatController *apCombatController,
                                 const NiPoint3 &arOrigin, float afZAngle,
                                 float afXAngle, int aiArea,
                                 const bhkPickData *apPickData) {
  ProjectileLaunchData data;
  data.Origin = arOrigin;
  data.pProjectileBase = apProjectileBase;
  data.pShooter = apShooter;
  data.pShooterCombatController = apCombatController;
  data.fXAngle = afXAngle;
  data.fZAngle = afZAngle;
  data.iArea = aiArea;
  data.pSpell = pCurrentSpell;
  data.eCastingSource = GetCastingSource();
  data.pParentCell = apShooter ? static_cast<RefEx *>(apShooter)->GetParentCell() : 0;
  if (apShooter && apShooter == TESObjectREFR_pPlayerRefr && BSTSingletonSDMBase_pinstanceS_VATS->eMode == 1 &&
      apProjectileBase &&
      (apProjectileBase->GetType() == 0x40000 ||
       apProjectileBase->GetType() == 0x80000)) {
    CommandPtr spcmd;
    if (VATS_GetCurrentAction(BSTSingletonSDMBase_pinstanceS_VATS, &spcmd)) {
      NiPointer<TESObjectREFR> sptarget;
      BSPointerHandleManagerInterface<
          TESObjectREFR, HandleManager>::GetSmartPointer(spcmd.ptr->hTarget,
                                                         sptarget);
      if (sptarget.ptr && !static_cast<RefEx *>(sptarget.ptr)->IsDead(false))
        data.pHomingTarget = sptarget.ptr;
    }
  }
  if (apPickData) {
    data.ContactNormal.x =
        apPickData->npResult.normal.getComponent(0).getReal();
    data.ContactNormal.y =
        apPickData->npResult.normal.getComponent(1).getReal();
    data.ContactNormal.z =
        apPickData->npResult.normal.getComponent(2).getReal();
  }
  if (IsDualCasting()) {
    EffectSetting *effect = MagicItem_GetAVEffect(data.pSpell);
    if (effect && !EffectSetting_IsProjectileScaleOverridden(effect))
      data.fScale = effect->fDualCastScale;
  }
  Actor *actor = GetCasterActor();
  if (IsDualCasting() && pCurrentSpell && actor)
    data.fPower = MagicFormulas_CalcDualCastingEffectivenessMult(actor, MagicItem_GetCost(data.pSpell, actor));
  ProjectileHandle hproj = Projectile_Launch(data);
  NiPointer<Projectile> spprojectile;
  BSPointerHandleManagerInterface<Projectile, HandleManager>::GetSmartPointer(
      hproj, spprojectile);
  CommandPtr spvatsCommand;
  if (BSTSingletonSDMBase_pinstanceS_VATS->eMode == 1) {
    Actor *attacker = BSTSingletonSDMBase_pinstanceS_VATS->spVATSAttacker;
    if (GetCasterActor() == attacker)
      VATS_GetCurrentAction(BSTSingletonSDMBase_pinstanceS_VATS, &spvatsCommand);
    if (spvatsCommand.ptr && spvatsCommand.ptr->ucFireShots &&
        ActionPoints_IsAttackAction(spvatsCommand.ptr->eAction) &&
        !BSTSingletonSDMBase_pinstanceS_VATS->spFirstProjectile) {
      VATS_SetFirstProjectile(BSTSingletonSDMBase_pinstanceS_VATS, &spprojectile);
      spvatsCommand.ptr->ShotFired();
      if (!spvatsCommand.ptr->ucFireShots)
        VATS_SetLastProjectile(BSTSingletonSDMBase_pinstanceS_VATS, &spprojectile);
    }
  }
  if (spprojectile.ptr && spprojectile.ptr->IsMine() && apPickData &&
      !apPickData->bPickFailed) {
    BGSMaterialType *material = Projectile_GetMaterialAtImpact_hknpCollisionResult(spprojectile.ptr, 0, arOrigin,
                                              apPickData->npResult, 0, -1);
    unsigned id = material ? material->materialID : 0;
    const hkVector4f &normal = apPickData->npResult.normal;
    float nx = normal.getComponent(0).getReal();
    NiPoint3 ptnormal;
    ptnormal.x = nx * fHk2BSScaleSC_MagicCaster;
    float ny = normal.getComponent(1).getReal();
    ptnormal.y = ny * fHk2BSScaleSC_MagicCaster;
    float nz = normal.getComponent(2).getReal();
    ptnormal.z = nz * fHk2BSScaleSC_MagicCaster;
    Projectile *projectile = spprojectile.ptr;
    if (projectile)
      Projectile_ApplyDecals(projectile, arOrigin, ptnormal, id, true, 0,
                    projectile->GetDecalGroup(), true, 0);
  }
  return spprojectile.ptr != 0;
}
