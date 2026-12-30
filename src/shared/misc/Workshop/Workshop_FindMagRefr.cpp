#define HK_DISABLE_MATH_CONSTRUCTORS
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "Workshop_ContextData.h"
#include "hkPlanarPrelude.h"
#include <float.h>
#include "shared/hknpThreadSafetyCheck.h"
#include "NiAVObject.h"
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant>
    hknpMaterialId;
class hknpCollisionFilter;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0),
        m_userData(0) {}
};
struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
// The hit array supplies one 32-bit body identifier by value.
struct hknpBodyId {
  unsigned m_serialAndIndex;
};
struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    unsigned short m_shapeMaterialId;
    unsigned m_shapeKey;
    unsigned m_shapeCollisionFilterInfo;
    unsigned __int64 m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  unsigned m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpAabbQuery : public hknpCollisionQuery {
  hkAabb m_aabb;
  explicit hknpAabbQuery(const hkAabb &bounds) : m_aabb(bounds) {}
};
struct ReadAccess {
  hknpThreadSafetyCheck &check;
  explicit ReadAccess(hknpThreadSafetyCheck &c) : check(c) {
    check.acquireReadAccess();
  }
  ~ReadAccess() { check.releaseReadAccess(); }
};
class hknpWorld {
public:
  char bodyAndMotionManagers[0x150];
  struct {
    char collisionSettings[0x5e8];
    hknpCollisionFilter *m_collisionQueryFilter;
  } *m_simulationContext;
  char solverAndQueryState[0x538];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  void queryAabb(const hknpAabbQuery &, hknpCollisionQueryCollector *) const;
  hknpCollisionFilter *GetQueryFilter() {
    ReadAccess access(m_threadSafetyCheck);
    return m_simulationContext->m_collisionQueryFilter;
  }
};
class hknpBSWorld : public hknpWorld {};
class bhkWorld {
public:
  char worldState[0x60];
  hknpBSWorld *spWorldNP;
};
class hknpUniqueBodyIdHitCollector : public hknpCollisionQueryCollector {
public:
  hknpUniqueBodyIdHitCollector();
  virtual ~hknpUniqueBodyIdHitCollector();
  hkInplaceArray<hknpCollisionResult, 10> m_hits;
  hknpBSWorld *spLatentWorld;
};
class TESObjectCELL {
public:
  bhkWorld *GetbhkWorld() const;
};
struct RefrMethods {
  void *beforeGet3D[140];
  NiAVObject *(*Get3D)(const TESObjectREFR *);
};
static inline NiAVObject *Get3D(const TESObjectREFR &item) {
  return (*reinterpret_cast<const RefrMethods *const *>(&item))->Get3D(&item);
}
// The member calls pass the reference as the first argument.
extern bool TESObjectREFR_IsSpline(const TESObjectREFR *self); // IsSpline
extern void TESObjectREFR_GetTransform(const TESObjectREFR *self,
                          NiTransform &arOutTransform); // GetTransform
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    RefrHandle;
namespace Workshop {
struct FindMagnetismRefrenceAlongLook {
  RefrHandle hFoundMag;
};
bool IsWorkshopItem(const TESObjectREFR &);
} // namespace Workshop
struct TransformBounds {
  TESObjectREFR &item;
  const NiPoint3 &loc, &rot;
  hkAabb &bounds;
};
// The second argument is the closure with four captured references.
extern void BSVisit_TraverseScenegraphNPCollision_lambda_4a399da0(NiAVObject *, const TransformBounds &);
extern void BuildMagPoints(TESObjectREFR &, const NiPoint3 &, const NiPoint3 &,
                          unsigned, hkVector4f *);
// The body identifier is passed as its 32-bit value, without a copy.
extern TESObjectREFR *TESHavokUtilities_FindBodyIdRef(const hknpBSWorld &, unsigned);
// The bounds check receives just the address of the box.
extern bool hkAabb_isValid(const hkAabb *);
extern void Workshop_UpdateForegroundReference(Workshop::FindMagnetismRefrenceAlongLook &,
                          const Workshop::ContextData &, bool);
// The smart pointer output occupies one pointer slot. Take its reference
// directly and release it after the spline test.
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefrHandle &, TESObjectREFR *&);
extern RefrHandle BSUntypedPointerHandle_21_5_hNull;
extern const hkVector4f xmm_3f4000003f4000003f4000003f400000;
namespace Workshop {
// src: PC_PDB_2019 0x1402098c0
TESObjectREFR *FindMagRefr(TESObjectREFR &arWorkshopItem,
                           const NiPoint3 &arCurLoc, const NiPoint3 &arCurRot,
                           const ContextData &arContext) {
  TESObjectREFR *nearest = 0;
  hkVector4f itemMagnetismPointWSA[26];
  BuildMagPoints(arWorkshopItem, arCurLoc, arCurRot, 26, itemMagnetismPointWSA);
  hkAabb transformedAABB;
  TransformBounds bounds = {arWorkshopItem, arCurLoc, arCurRot,
                            transformedAABB};
  BSVisit_TraverseScenegraphNPCollision_lambda_4a399da0(Get3D(arWorkshopItem), bounds);
  hkVector4f margin = xmm_3f4000003f4000003f4000003f400000;
  transformedAABB.m_max.add(margin);
  transformedAABB.m_min.sub(margin);
  bhkWorld *world =
      arContext.pParentCell ? arContext.pParentCell->GetbhkWorld() : 0;
  hknpBSWorld *physics = world ? world->spWorldNP : 0;
  if (physics && hkAabb_isValid(&transformedAABB)) {
    hknpAabbQuery query(transformedAABB);
    query.m_filter = physics->GetQueryFilter();
    hknpUniqueBodyIdHitCollector collector;
    physics->queryAabb(query, &collector);
    float best = FLT_MAX;
    for (int i = 0; i < collector.m_hits.getSize(); ++i) {
      TESObjectREFR *item = TESHavokUtilities_FindBodyIdRef(
          *physics,
          collector.m_hits[i].m_hitBodyInfo.m_bodyId.m_serialAndIndex);
      if (item && IsWorkshopItem(*item) && !TESObjectREFR_IsSpline(item)) {
        NiTransform nitransf;
        nitransf.m_fScale = 1.0f;
        TESObjectREFR_GetTransform(item, nitransf);
        NiPoint3 eulerRot;
        nitransf.m_Rotate.ToEulerAnglesZXY(eulerRot.z, eulerRot.x, eulerRot.y);
        hkVector4f magnetismPointWSA[26];
        BuildMagPoints(*item, nitransf.m_Translate, eulerRot, 26,
                      magnetismPointWSA);
        for (unsigned p = 0; p < 26; ++p) {
          float closest = FLT_MAX;
          for (unsigned q = 0; q < 26; ++q) {
            hkVector4f delta;
            delta.setSub(itemMagnetismPointWSA[p], magnetismPointWSA[q]);
            float distance = delta.lengthSquared<3>().getReal();
            if (distance < closest)
              closest = delta.lengthSquared<3>().getReal();
          }
          if (best > closest) {
            nearest = item;
            best = closest;
          }
        }
      }
    }
  }
  if (!nearest) {
    FindMagnetismRefrenceAlongLook findMagLook = {BSUntypedPointerHandle_21_5_hNull};
    Workshop_UpdateForegroundReference(findMagLook, arContext, true);
    TESObjectREFR *spfoundMag = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(findMagLook.hFoundMag, spfoundMag);
    TESObjectREFR *found = spfoundMag;
    nearest = found;
    if (found) {
      TESObjectREFR *result = TESObjectREFR_IsSpline(found) ? 0 : found;
      found->DecRefCount();
      nearest = result;
    }
  }
  return nearest;
}
} // namespace Workshop
