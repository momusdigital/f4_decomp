#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "enums/ImpactResult.h"
#include "types/BGSEntryPoint.h"

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRef();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRef();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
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
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

struct hknpBodyId {
  int m_value;
};
class hknpShape;
class hknpBody {
public:
  char m_transform[0x40];
  unsigned m_flags, m_collisionFilterInfo;
  hknpShape *m_shape;
};
class NiAVObject;
class bhkNPCollisionObject {
public:
  hknpBodyId GetBodyId() const;
  const hknpBody *GetBody() const;
};
class Actor : public TESObjectREFR {};
class MagicItem {};
class AlchemyItem : public MagicItem {};
class BGSMaterialType : public TESForm {
public:
  char materialData[0x5c];
  unsigned uiFlags;
  bool HasFlag(unsigned n) const { return (uiFlags >> n) & 1; }
  static BGSMaterialType *GetMaterialFromID(unsigned);
};
class Projectile : public TESObjectREFR {
public:
  struct ImpactCreation {
    char contact[0x20];
    TESObjectREFR *pCollidee;
  };
  class ImpactData {
  public:
    NiPoint3 kLocation, kNormal;
    void *hImpactDecalQuery;
    unsigned hCollidee;
    bhkNPCollisionObject *spColObj;
    BGSMaterialType *pMaterialType;
    int eDamageLimb;
    unsigned eCollisionLayer;
    NiAVObject *spClosestBone;
    unsigned eResultOverride;
    float fDecalSize;
    unsigned iCollisionShapeKey;
    short sTargetWorldObjectCount, sTargetWorldObjectIndex;
    bool bProcessed, bSpellCast, bEffectSpawned, bBackface;
    void FindClosestBone();
  };
  char refState[0xe0];
  ImpactData *ImpactsA;
  char movementState[0x90];
  ObjectRefHandle hShooter;
  char sounds[0x1c];
  MagicItem *pSpell;
  char effectData[0x90];
  unsigned __int64 uiFlags;
  char artState[8];
  float GetTotalDamage() const throw(); // Q14: nonthrowing damage query
};
class MissileProjectile : public Projectile {
protected:
  virtual unsigned AddImpact(const ImpactCreation &);
  char collisionData[0x48];
  unsigned eImpactResult;
  bool bWaitingToInitialize3D, bDeferProcessImpale;
};
class ArrowProjectile : public MissileProjectile {
protected:
  virtual unsigned AddImpact(const ImpactCreation &);
  AlchemyItem *pPoison;
};
namespace bhkUtilFunctions {
bhkNPCollisionObject *FindFirstCollisionObject(NiAVObject *);
unsigned GetMaterialForShape(const hknpShape *, unsigned);
} // namespace bhkUtilFunctions
class TaskQueueInterface;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern unsigned Main_iSceneIsComplex;
extern bool BGSEntryPoint_HandleEntryPoint(int, Actor *, ...);
extern float BSRandom_Float(float, float);
extern void TaskQueueInterface_QueueAttackedBy(TaskQueueInterface *, Actor &, Actor &, const void *,
                          void *) throw(); // Q14: nonthrowing engine call
extern void TESObjectREFR_QuickRelease_MagicItem(TESObjectREFR *, MagicItem *, TESObjectREFR *,
                          void *) throw(); // Q14: nonthrowing engine call

static __forceinline Actor *AsActor(TESObjectREFR *ref) throw() {
  if (!ref)
    return 0;
  return ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0;
}

// src: PC_PDB_2019 0x140fa2620
unsigned ArrowProjectile::AddImpact(const ImpactCreation &arCData) {
  unsigned index = MissileProjectile::AddImpact(arCData);
  if (index != ~0u) {
    ImpactData &impact = ImpactsA[index];
    Actor *target = AsActor(arCData.pCollidee);
    if (target) {
      impact.FindClosestBone();
      bhkNPCollisionObject *collision =
          impact.spClosestBone
              ? bhkUtilFunctions::FindFirstCollisionObject(impact.spClosestBone)
              : 0;
      if (collision && collision->GetBodyId().m_value != 0x7fffffff) {
        if (const hknpBody *body = collision->GetBody()) {
          impact.pMaterialType = BGSMaterialType::GetMaterialFromID(
              bhkUtilFunctions::GetMaterialForShape(body->m_shape, ~0u));
          impact.eCollisionLayer = body->m_collisionFilterInfo & 127;
          if ((body->m_collisionFilterInfo & 0x1f00) == 0x1200) {
            uiFlags |= 0x8000000;
            float fbounceChance = 0.0f;
            BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::MOD_SHIELD_DEFLECT_ARROW_CHANCE, target, &fbounceChance);
            float roll = BSRandom_Float(0, 100.0f);
            if (roll < (fbounceChance < 100.0f ? fbounceChance : 100.0f)) {
              eImpactResult = 2;
              impact.eResultOverride = IR_BOUNCE;
            }
          }
        }
      }
    }
    NiPointer<TESObjectREFR> spshooter;
    ObjectRefHandle handle = hShooter;
    BSPointerHandleManagerInterface<TESObjectREFR,
                                    HandleManager>::GetSmartPointer(handle,
                                                                    spshooter);
    if (spshooter && target && pPoison) {
      if (GetTotalDamage() <= 0 && !pSpell && AsActor(spshooter))
        TaskQueueInterface_QueueAttackedBy(TaskQueueInterface_pInstance, *target, *AsActor(spshooter), 0, 0);
      TESObjectREFR_QuickRelease_MagicItem(spshooter, pPoison, arCData.pCollidee, 0);
    }
    if (!impact.eResultOverride && eImpactResult <= 2)
      eImpactResult =
          impact.pMaterialType ? (impact.pMaterialType->HasFlag(1) ? 4 : 2) : 1;
    if (!target && Main_iSceneIsComplex)
      eImpactResult = 1;
  }
  return index;
}
