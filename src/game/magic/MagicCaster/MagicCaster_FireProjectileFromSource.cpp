#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "Actor.h"
#include "NiTransform.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "shared/EffectSetting.h"
#include "types/EffectItem.h"
#include "enums/MagicSystem.h"
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
template <class T> class NiPointer {
public:
  T *m_pObject;
  operator T *() const { return m_pObject; }
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *value) {
    if (m_pObject != value) {
      T *old = m_pObject;
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const Handle &aHandle, RefPointer &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class RefSmartPointer : public RefPointer {
public:
  explicit RefSmartPointer(Handle target) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(target, *this); }
};
struct RACE_DATA {
  float fHeight[2];
  NiPoint3 kWeight[2];
  unsigned : 16;
  unsigned bUseMagicNode : 1;
};
class TESRace {
public:
  char modelsAndForms[0x180];
  RACE_DATA Data;
};
static inline bool UsesMagicNodeAim(const Actor *actor) {
  const TESRace *race = actor->pRace;
  return race && race->Data.bUseMagicNode;
}
class NiAVObject;
// These slots follow the inherited form methods in the primary virtual table.
class ReferenceBounds : public TESObjectREFR {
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
  virtual NiAVObject *Get3D() const;
  virtual void RefMethod141();
  virtual void RefMethod142();
  virtual void RefMethod143();
  virtual void RefMethod144();
  virtual void RefMethod145();
  virtual void RefMethod146();
  virtual NiPoint3 GetBoundMin() const;
  virtual NiPoint3 GetBoundMax() const;
};
// The actor and reference calls dispatch through the same primary slots.
static inline const ReferenceBounds *Bounds(const TESObjectREFR *ref) {
  return static_cast<const ReferenceBounds *>(ref);
}

static inline void setRow(NiPoint4 &row, float x, float y, float z, float w) {
  row.v.x = x;
  row.v.y = y;
  row.v.z = z;
  row.v.w = w;
}
static inline void copyRow(NiPoint4 &dst, const NiPoint4 &src) {
  setRow(dst, src.v.x, src.v.y, src.v.z, src.v.w);
}
static inline void copyRotation(NiMatrix3 &dst, const NiMatrix3 &src) {
  copyRow(dst.m_pEntry[0], src.m_pEntry[0]);
  copyRow(dst.m_pEntry[1], src.m_pEntry[1]);
  copyRow(dst.m_pEntry[2], src.m_pEntry[2]);
}

static inline void copyTransform(NiTransform &dst, const NiTransform &src) {
  copyRotation(dst.m_Rotate, src.m_Rotate);
  dst.m_Translate = src.m_Translate;
  dst.m_fScale = src.m_fScale;
}
class BGSProjectile;
class MagicItem;
class bhkPickData;
extern const NiPoint3 NiPoint3_ZERO;
extern const NiTransform NiTransform_IDENTITY;

extern BSFixedString FixedStrings_strProjectileNode;

class NiAVObject : public NiRefObject {
public:
  char object[0x70 - 0x10];
  NiTransform m_kWorld;
};

class BSFlattenedBoneTree : public NiAVObject {
public:
  struct BoneEntry {
    char local[0x40];
    NiTransform m_kWorld;
    char parent[8];
    NiAVObject *pNode;
    char tail[0x10];
  };
  char node[0x148 - 0xb0];
  BoneEntry *pBoneA;
};

class BSFlattenedBoneRef {
public:
  BSFlattenedBoneRef() : pTree(0), iIndex(-1) {}
  ~BSFlattenedBoneRef() {
    BSFlattenedBoneTree *pObject = pTree;
    if (pObject)
      pObject->DecRefCount();
  }
  const NiTransform &GetWorldTransform() const {
    const NiTransform *pResult = &NiTransform_IDENTITY;
    if (pTree) {
      NiAVObject *pObject = pTree;
      if (iIndex >= 0) {
        BSFlattenedBoneTree::BoneEntry *pBone = &pTree->pBoneA[iIndex];
        pObject = pBone->pNode;
        if (!pObject)
          return pBone->m_kWorld;
      }
      pResult = &pObject->m_kWorld;
    }
    return *pResult;
  }
  BSFlattenedBoneTree *pTree;
  int iIndex;
};
extern bool BSFlattenedBoneTree_GetBoneByName(NiAVObject *apRoot, const BSFixedString &arName, BSFlattenedBoneRef &arOutRef);

// The delivery and sight selectors are passed as 32-bit integers.
extern EffectItem *MagicItem_GetCostliestEffect(MagicItem const *self, int aeDelivery, bool abAreaOnly);
extern EffectSetting *MagicItem_GetAVEffect(MagicItem *self);
extern BGSProjectile *EffectSetting_GetProjectile(EffectSetting *self, bool abDualCasting);
extern float Actor_GetAimHeading(Actor const *self);
extern float Actor_GetAimLooking(Actor const *self);
extern bool Actor_IsInActiveCombat(Actor const *self);
extern NiPoint3 CombatUtilities_GetAngleToProjectedTarget(NiPoint3 aStartLocation, TESObjectREFR *apTarget, float afSpeed, float afGravity, int aeLOSLocation);
extern bool CombatController_GetAimLocation(CombatController const *self, unsigned int auiOwnerID, NiPoint3 &arAimLocation);
extern void CombatUtilities_GetAimAnglesFromVector(NiPoint3 const &arVector, float &arfHorizontalAngle, float &arfVerticalAngle);
extern int EffectItem_GetArea(EffectItem const *self);

class BGSProjectile {
public:
  char form[0xc0];
  struct ProjectileData {
    unsigned uiFlags;
    float fGravity;
    float fSpeed;
  } Data;
  bool GetFlag(unsigned bit) const { return (Data.uiFlags >> bit) & 1; }
};

class MagicItem : public TESForm {};
extern Actor *pPlayer_2;
extern Actor *TESObjectREFR_pPlayerRefr;

class MagicCaster {
public:
  virtual void CasterMethod0();
  virtual void CasterMethod1();
  virtual void CasterMethod2();
  virtual void CasterMethod3();
  virtual void CasterMethod4();
  virtual void CasterMethod5();
  virtual void CasterMethod6();
  virtual void CasterMethod7();
  virtual void CasterMethod8();
  virtual void CasterMethod9();
  virtual void CasterMethod10();
  virtual void CasterMethod11();
  virtual void CasterMethod12();
  virtual void CasterMethod13();
  virtual TESObjectREFR *GetCasterStatsObject(Actor *&arpActor) const;
  virtual void CasterMethod15();
  virtual void CasterMethod16();
  virtual void CasterMethod17();
  virtual void CasterMethod18();
  virtual void CasterMethod19();
  virtual void CasterMethod20();
  virtual void CasterMethod21();
  virtual int GetCastingSource() const;
  virtual bool GetIsDualCasting() const;
  BSTArray<class BSSoundHandle, BSTArrayHeapAllocator> hSounds;
  Handle hDesiredTarget;
  MagicItem *pCurrentSpell;
  int eState;
  float fCastingTimer;
  float fCurrentSpellCost;
  float fMagnitudeOverride;
  float fNextTargetUpdate;
  float fProjectileTimer;

protected:
  BGSProjectile *FireProjectileFromSource();
  bool FireProjectile(BGSProjectile *apProjectileBase, TESObjectREFR *apShooter, CombatController *apCombatController,
                      const NiPoint3 &arOrigin, float afZAngle, float afXAngle, int aiArea, const bhkPickData *apPickData);
};

// src: PC_PDB_2019 0x140c66f60
BGSProjectile *MagicCaster::FireProjectileFromSource() {
  MagicItem *pSpell = pCurrentSpell;
  if (!pSpell)
    return 0;
  EffectItem *pEffect = MagicItem_GetCostliestEffect(pSpell, MagicSystem::AIMED, false);
  EffectSetting *pSetting = MagicItem_GetAVEffect(pSpell);
  BGSProjectile *pProjectile = pSetting ? EffectSetting_GetProjectile(pSetting, GetIsDualCasting()) : 0;
  if (pEffect && pProjectile) {
    Actor *pcasterActor = 0;
    TESObjectREFR *pCaster = GetCasterStatsObject(pcasterActor);
    if (pcasterActor || pCaster) {
      NiPoint3 origin;
      RefSmartPointer sptargetObject(hDesiredTarget);
      BSFlattenedBoneRef magicNodeBone;
      NiPoint3 angle(NiPoint3_ZERO);
      NiPoint3 offset(NiPoint3_ZERO);
      NiTransform magicNodeTransform;
      magicNodeTransform.m_fScale = 1.0f;
      bool bHasNode = false;
      if (BSFlattenedBoneTree_GetBoneByName(Bounds(pCaster)->Get3D(), FixedStrings_strProjectileNode, magicNodeBone)) {
        copyTransform(magicNodeTransform, magicNodeBone.GetWorldTransform());
        bHasNode = true;
      }
      if (pcasterActor) {
        if (bHasNode) {
          origin = magicNodeTransform.m_Translate;
        } else {
          origin = pcasterActor->data.Location;
          float fMaxZ = Bounds(pcasterActor)->GetBoundMax().z;
          float fMinZ = Bounds(pcasterActor)->GetBoundMin().z;
          offset.z = (fMaxZ - fMinZ) * 0.7f;
          origin += offset;
        }
        if (UsesMagicNodeAim(pcasterActor) && bHasNode) {
          float fy;
          float fz;
          float fx;
          magicNodeTransform.m_Rotate.ToEulerAnglesZXY(fz, fx, fy);
          angle.z = fz;
          angle.x = fx;
        } else {
          angle.z = Actor_GetAimHeading(pcasterActor);
          angle.x = Actor_GetAimLooking(pcasterActor);
          if (!Actor_IsInActiveCombat(pcasterActor) && sptargetObject && pcasterActor != TESObjectREFR_pPlayerRefr)
            angle = CombatUtilities_GetAngleToProjectedTarget(origin, sptargetObject, pProjectile->Data.fSpeed, 0.0f, 2);
        }
      } else {
        if (bHasNode) {
          origin = magicNodeTransform.m_Translate;
          if (!sptargetObject) {
            float fy;
            float fz;
            float fx;
            magicNodeTransform.m_Rotate.ToEulerAnglesZXY(fz, fx, fy);
            angle.z = fz;
            angle.x = fx;
          }
        } else {
          origin = pCaster->data.Location;
          float fHeight = Bounds(pCaster)->GetBoundMax().z;
          fHeight += Bounds(pCaster)->GetBoundMin().z;
          origin.z += fHeight * 0.5f;
        }
        if (sptargetObject)
          angle = CombatUtilities_GetAngleToProjectedTarget(origin, sptargetObject, pProjectile->Data.fSpeed, 0.0f, 2);
      }
      if (pcasterActor != pPlayer_2 && pcasterActor && Actor_IsInActiveCombat(pcasterActor)) {
        CombatController *pController = pcasterActor->pCombatController;
        NiPoint3 aimLocation(NiPoint3_ZERO);
        MagicItem *pOwnerSpell = pCurrentSpell;
        int iSource = GetCastingSource();
        if (CombatController_GetAimLocation(pController, (pOwnerSpell ? pOwnerSpell->iFormID << 8 : 0) | iSource, aimLocation) &&
            !pProjectile->GetFlag(10)) {
          NiPoint3 aimVector = aimLocation - origin;
          CombatUtilities_GetAimAnglesFromVector(aimVector, angle.z, angle.x);
        }
      }
      CombatController *pCombatController = pcasterActor ? pcasterActor->pCombatController : 0;
      if (!FireProjectile(pProjectile, pcasterActor ? pcasterActor : pCaster, pCombatController, origin, angle.z,
                          angle.x, EffectItem_GetArea(pEffect), 0))
        pProjectile = 0;
    }
  }
  return pProjectile;
}

