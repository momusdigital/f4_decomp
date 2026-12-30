#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_Workshop
#define HKMASKALIGN_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "ActorValue.h"
#include "TESObjectREFR.h"
#include "stddef.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/NiCamera.h"
#include "types/BGSDefaultObject.h"

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
};

struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    unsigned m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    union {
      unsigned m_shapeCollisionFilterInfo;
      struct {
        unsigned short flags, group;
      } filter;
    };
    hkPadSpu<hkUint64> m_shapeUserData;
  };
  hkVector4f m_position, m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo, m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
};

class hknpShape;
class ActorValueInfo;

class TESBoundObject : public TESForm {};


struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags;
  unsigned pad44;
  const hknpShape *m_shape;
  char pad50[0x90 - 0x50];
};

class hknpBSWorld {
public:
  char pad000[0x20];
  hkArray<hknpBody> m_bodies;
  char pad030[0x690 - 0x30];
  mutable hknpThreadSafetyCheck m_check;
  struct ReadAccess {
    hknpThreadSafetyCheck *check;
    __forceinline ReadAccess(hknpThreadSafetyCheck *c) : check(c) { check->acquireReadAccess(); }
    __forceinline ~ReadAccess() { check->releaseReadAccess(); }
  };
  __forceinline const hknpBody &getBody(hknpBodyId aId) const {
    ReadAccess access(&m_check);
    return m_bodies[static_cast<int>(aId.value())];
  }
};

class hknpClosestHitCollector {
public:
  virtual ~hknpClosestHitCollector();
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &);
  char collectorState[0x18];
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
};

extern const float fHk2BSScaleSC_Workshop;
extern const float Workshop_fPointInFrustumRadius_uValue_str;
extern const float Workshop_fWorkshopShapeCastMinNormal_uValue_str;
extern const BGSDefaultObject Workshop_MaterialTypeTerrain;
extern NiCamera *Main_WorldRootCamera();
bool PointInFrustum(NiPoint3 aTestLocation, NiCamera *apCamera, float afDistance);
// The original object lookup receives the reference as its only argument.
extern TESBoundObject *TESObjectREFR_GetOriginalObjectReference(const TESObjectREFR *self);
namespace bhkUtilFunctions {
unsigned GetMaterialForShape(const hknpShape *, unsigned);
}
namespace Workshop {
bool SkipHit(const hknpBSWorld &, const hknpCollisionResult &, bool, TESObjectREFR **);
bool IsMatchingMaterial(unsigned, const BGSDefaultObject &);

class hknpWorkshopCastCollector : public hknpClosestHitCollector {
  const hknpBSWorld *pPhysicsWorld;
  const TESObjectREFR *pIgnoreRef;
  TESObjectREFR *pSettledRef;
  hknpBodyId SettledCombinedObjectBody;
  bool bCheckHitReference;
  bool AllStaticsStackable;
  bool IgnoreFrustumCheck;

  __forceinline bool HasMatchingMaterial(const hknpCollisionResult &hit) const {
    const hknpBSWorld *pWorld = pPhysicsWorld;
    unsigned key = hit.m_hitBodyInfo.m_shapeKey;
    const hknpBody &body = pWorld->getBody(hit.m_hitBodyInfo.m_bodyId);
    return IsMatchingMaterial(bhkUtilFunctions::GetMaterialForShape(body.m_shape, key), Workshop_MaterialTypeTerrain);
  }

public:
  virtual void addHit(const hknpCollisionResult &);
};

// src: PC_PDB_2019 0x1402519d0
void hknpWorkshopCastCollector::addHit(const hknpCollisionResult &hit) {
  static_assert(offsetof(hknpClosestHitCollector, m_hit) == 0x20, "hit");
  static_assert(offsetof(hknpWorkshopCastCollector, pPhysicsWorld) == 0x90, "world");
  static_assert(offsetof(hknpWorkshopCastCollector, IgnoreFrustumCheck) == 0xae, "frustum");
  // Q14: Scale each coordinate before the visibility check and pass the point by value.
  NiPoint3 kHitLocation;
  kHitLocation.x = hit.m_position.getComponent(0).getReal() * fHk2BSScaleSC_Workshop;
  kHitLocation.y = hit.m_position.getComponent(1).getReal() * fHk2BSScaleSC_Workshop;
  kHitLocation.z = hit.m_position.getComponent(2).getReal() * fHk2BSScaleSC_Workshop;
  const bool bVisible = IgnoreFrustumCheck ? true :
      PointInFrustum(kHitLocation, Main_WorldRootCamera(), Workshop_fPointInFrustumRadius_uValue_str);
  TESObjectREFR *phitRef = 0;
  if (!bVisible)
    return;
  if (!(fabsf(hit.m_normal.m_quad.m128_f32[2]) > Workshop_fWorkshopShapeCastMinNormal_uValue_str))
    return;
  if (SkipHit(*pPhysicsWorld, hit, false, &phitRef))
    return;
  TESObjectREFR *pRefr = phitRef;
  if (pIgnoreRef && pRefr == pIgnoreRef)
    return;
  if (bCheckHitReference && pRefr) {
    TESObjectREFR *pActor = pRefr->cFormType == 0x41 ? pRefr : 0;
    const TESForm *pBase = pActor ? TESObjectREFR_GetOriginalObjectReference(pRefr) : pRefr->data.pObjectReference;
    const unsigned char type = pBase->cFormType;
    // Q14: Each form branch checks its own material before accepting the reference.
    if (type == 0x4b) {
      pSettledRef = pRefr;
    } else if (type == 0x24 || type == 0x1f) {
      if (!AllStaticsStackable) {
        const ActorValueInfo *stackable = ActorValue::QInstance().pWORKSHOP_STACKABLE_ITEM;
        if (pRefr->GetBaseActorValue(*stackable) == 0.0f && !HasMatchingMaterial(hit))
          return;
      }
      pSettledRef = pRefr;
    } else if (type == 0x28) {
      if (!HasMatchingMaterial(hit))
        return;
      pSettledRef = pRefr;
    } else {
      return;
    }
  } else if (bCheckHitReference) {
    if (hit.m_hitBodyInfo.filter.group == 7)
      SettledCombinedObjectBody = hit.m_hitBodyInfo.m_bodyId;
    const hknpBSWorld *pWorld = pPhysicsWorld;
    const hknpBody &body = pWorld->getBody(hit.m_hitBodyInfo.m_bodyId);
    if (body.m_flags & 0x10)
      return;
  }
  hknpClosestHitCollector::addHit(hit);
}
} // namespace Workshop
