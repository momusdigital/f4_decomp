// Functions of shared/camera/CameraCaster in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include <intrin.h>
#include "shared/hknpThreadSafetyCheck.h"
#include "hknpCollisionTypes.h"
#include "Actor.h"
#include "TESObjectREFR.h"

// @f4 0x140823130  shared/camera/CameraCaster.cpp:244
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CameraCaster_Pick {
#define HKVOLATILE_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

static inline void setEndPoints(hkcdRay &ray, const hkVector4f &start, const hkVector4f &end,
                                const hkSimdFloat32 &fraction) {
  hkVector4f direction;
  direction.setSub(end, start);
  hkVector4f dir;
  dir.setXYZ_W(direction, fraction);
  hkVector4f zero;
  zero.setZero();
  dir.zeroIfTrue(zero.equal(dir));

  hkVector4f inv;
  hkVector4fComparison parallel = zero.equal(dir);
  inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(dir);
  hkVector4f limit;
  limit.m_quad = _mm_set1_ps(3.40282e38f);
  limit.setFlipSign(limit, dir);
  inv.setSelect(parallel, limit, inv);
  inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
  ray.m_direction = dir;
  ray.m_invDirection = inv;
  ray.m_origin = start;
}
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;
class hknpCollisionFilter;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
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
class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  hkReal m_convexRadius;
  hkUlong m_userData;
  void *m_properties;
  hknpShape(hkUint8 dispatchType, float radius) : m_properties(0) {
    m_flags = 1;
    m_numShapeKeyBits = 0;
    m_dispatchType = dispatchType;
    m_convexRadius = radius;
    m_userData = 0;
  }
};
template <class T> struct hkRelArray {
  hkUint16 m_size, m_offset;
  T *begin() { return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset); }
};
class hknpConvexShape : public hknpShape {
public:
  __declspec(align(16)) hkRelArray<hkVector4f> m_vertices;
  hknpConvexShape(int numVertices, float radius) : hknpShape(1, radius) {
    m_vertices.m_offset = 16;
    m_vertices.m_size = static_cast<hkUint16>(numVertices);
  }
  hkVector4f *getVertices() { return m_vertices.begin(); }
};
class hknpSphereShape : public hknpConvexShape {
public:
  hknpSphereShape(const hkVector4f &center, float radius) : hknpConvexShape(4, radius) {
    m_flags = 0x111;
    hkVector4f *v = getVertices();
    v[0] = center;
    v[1] = center;
    v[2] = center;
    v[3] = center;
    v[0].setInt24W(0);
    v[1].setInt24W(0);
    v[2].setInt24W(0);
    v[3].setInt24W(0);
  }
  static __forceinline hknpSphereShape *createInPlace(const hkVector4f &center, float radius,
                                                      void *buffer) {
    hknpSphereShape *sphere = new (buffer) hknpSphereShape(center, radius);
    sphere->setMemorySizeAndFlags(0);
    return sphere;
  }
};
struct hknpShapeCastQuery : hknpCollisionQuery {
  const hknpShape *m_shape;
  hkcdRay m_ray;
  float m_accuracy, m_startTolerance, m_hitTolerance;
  const void *m_body;
  hknpShapeCastQuery(const hknpShape *shape, const hkVector4f &start, const hkVector4f &end)
      : m_shape(shape), m_accuracy(0.001f), m_body(0) {
    m_startTolerance = 0;
    m_hitTolerance = 0;
    setEndPoints(m_ray, start, end, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
  }
};
struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  unsigned m_hitResult;
  hknpBodyId getHitBodyId() const { return m_hitBodyInfo.m_bodyId; }
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId = m_queryBodyInfo.m_shapeMaterialId.invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
    m_hitResult = 0;
  }
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  virtual void reset() = 0;
  virtual void addHit(const hknpCollisionResult &) = 0;
  virtual bool hasHit() const = 0;
  virtual int getNumHits() const = 0;
  virtual const hknpCollisionResult *getHits() const = 0;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void addHit(const hknpCollisionResult &);
  bool hasHit() const { return m_hits.getSize() != 0; }
  int getNumHits() const { return m_hits.getSize(); }
  const hknpCollisionResult *getHits() const { return m_hits.begin(); }
  void sortHits();
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  __forceinline hknpAllHitsCollector() { reset(); }
  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
  }
};
struct ReadAccess {
  hknpThreadSafetyCheck &check;
  ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
  ~ReadAccess() { check.releaseReadAccess(); }
};
struct hknpModifierManager {
  char m_modifiers[0x5e8];
  hknpCollisionFilter *m_collisionFilter;
};
class NiAVObject;
class bhkNPCollisionObject {
public:
  char objectHeader[0x10];
  NiAVObject *m_pkSceneObject;
};
class hknpWorld {
public:
  char m_header[0x20];
  hknpBody *m_bodies;
  char m_managers[0x150 - 0x28];
  hknpModifierManager *m_modifierManager;
  char m_worldData[0x690 - 0x158];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  void castShape(const hknpShapeCastQuery &, const hkRotationf &, hknpCollisionQueryCollector *,
                 hknpCollisionQueryCollector *) const;
  __forceinline hknpCollisionFilter *getCollisionFilter() const {
    ReadAccess lock(m_threadSafetyCheck);
    hknpCollisionFilter *filter = m_modifierManager->m_collisionFilter;
    return filter;
  }
  __forceinline const hknpBody &getBody(hknpBodyId id) const {
    ReadAccess lock(m_threadSafetyCheck);
    return m_bodies[static_cast<int>(id.value())];
  }
};
class hknpBSWorld : public hknpWorld {};
class bhkWorld {
public:
  char worldState[0x60];
  hkRefPtr<hknpBSWorld> spWorldNP;
};
extern void hknpBSWorld_markForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContextScope() { etMemContextS = previous; }
};
struct WorldReadLock {
  hknpBSWorld *world;
  int mode;
  WorldReadLock(bhkWorld *w) : mode(0) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = w->spWorldNP;
      if (world)
        hknpBSWorld_markForRead(world);
    } else {
      world = 0;
      mode = 2;
    }
  }
  ~WorldReadLock() {
    if (world) {
      if (mode == 0)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};
static inline float squaredLength(const NiPoint3 &p) { return p.Dot(p); }
class NiAVObject {
public:
  char objectData[0xbc];
  float worldBoundRadius;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern const float fBS2HkScaleSC_CameraCaster;
extern const float fActorFadeOutLimit_G_uValue_str;
extern const float fActorFadeOutBoundMax_uValue_str;
extern void GetCameraTargets(ObjectRefHandle &hrCameraTarget,
                             ObjectRefHandle &hrCameraTargetFurniture);
// The cast result adds no fields. The hit loop passes the address of the
// collector entry and the addresses of two handle copies made before the loop.
extern bool IsValidCollision(const hknpCollisionResult &arShapeCastResult, bhkWorld *apWorld,
                          NiAVObject *apAv, const ObjectRefHandle &ahCameraTarget,
                          const ObjectRefHandle &ahCameraTargetFurniture, Actor **apClosestActor,
                          NiAVObject **apClosestActorAV, NiPoint3 &aClosestActorCollisionPt);
static inline hkVector4f physicsPoint(const NiPoint3 &p) {
  hkVector4f v;
  v(0) = fBS2HkScaleSC_CameraCaster * p.x;
  v(1) = fBS2HkScaleSC_CameraCaster * p.y;
  v(2) = fBS2HkScaleSC_CameraCaster * p.z;
  v(3) = 0;
  return v;
}

namespace CameraCaster {
// src: PC_PDB_2019 0x140823130
bool Pick(bhkWorld *apWorld, const NiPoint3 &arFrom, NiPoint3 &arTo, Actor *&arCollidedActor,
          float afSphereRadius) {
  bool result = false;
  __declspec(align(16)) char shapeBuffer[256];
  hknpSphereShape *sphere = hknpSphereShape::createInPlace(
      hkVector4f::getZero(), fBS2HkScaleSC_CameraCaster * afSphereRadius, shapeBuffer);
  hkVector4f fromHk = physicsPoint(arFrom);
  hkVector4f toHk = physicsPoint(arTo);
  hknpShapeCastQuery shapeCastQuery(sphere, fromHk, toHk);
  shapeCastQuery.m_filterData.m_collisionFilterInfo = 0x90027;
  shapeCastQuery.m_filter = apWorld->spWorldNP->getCollisionFilter();
  hknpAllHitsCollector col;
  ObjectRefHandle hcameraTarget;
  ObjectRefHandle hcameraTargetFurniture(BSUntypedPointerHandle_21_5_hNull);
  GetCameraTargets(hcameraTarget, hcameraTargetFurniture);
  NiPoint3 dir = arTo - arFrom;
  float length = dir.UnitizeGetLength();
  float closest = length;
  NiPoint3 closestActorCollisionPt = NiPoint3::ZERO;
  Actor *pclosestActor = 0;
  float radius = fActorFadeOutLimit_G_uValue_str;
  Actor *hitActor = pclosestActor;
  NiAVObject *pclosestActorAV = 0;
  NiPoint3 hitPoint = closestActorCollisionPt;
  {
    MemoryContextScope context(0x33);
    WorldReadLock lock(apWorld);
    hkRotationf rot;
    rot.setIdentity();
    apWorld->spWorldNP->castShape(shapeCastQuery, rot, &col, 0);
    int i = 0;
    col.sortHits();
    if (col.getNumHits() > 0) {
      ObjectRefHandle furniture = hcameraTargetFurniture;
      ObjectRefHandle target = hcameraTarget;
      do {
        const hknpCollisionResult &hit = col.getHits()[i];
        const hknpBody &body = apWorld->spWorldNP->getBody(hit.getHitBodyId());
        bhkNPCollisionObject *object = reinterpret_cast<bhkNPCollisionObject *>(body.m_userData);
        NiAVObject *av = object ? object->m_pkSceneObject : 0;
        if (IsValidCollision(hit, apWorld, av, target, furniture, &hitActor, &pclosestActorAV,
                          hitPoint)) {
          float distance = length * hit.m_fraction;
          if (distance < closest) {
            closest = distance;
            result = true;
          }
        }
      } while (++i < col.getNumHits());
      pclosestActor = hitActor;
      closestActorCollisionPt.z = hitPoint.z;
      closestActorCollisionPt.y = hitPoint.y;
      closestActorCollisionPt.x = hitPoint.x;
    }
  }
  if (result)
    arTo = arFrom + dir * closest;
  if (pclosestActor) {
    if (pclosestActorAV) {
      float bound = pclosestActorAV->worldBoundRadius;
      const float cap = fActorFadeOutBoundMax_uValue_str;
      if (bound > cap)
        radius += cap;
      else
        radius += bound;
    }
    if (squaredLength(closestActorCollisionPt - arTo) < radius * radius) {
      arCollidedActor = pclosestActor;
      return result;
    }
  }
  arCollidedActor = 0;
  return result;
}
} // namespace CameraCaster
}   // namespace ns_CameraCaster_Pick
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
