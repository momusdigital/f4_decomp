#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <float.h>
#include <intrin.h>
#include "NiPointer.h"
#include "hknpCollisionTypes.h"
#include "NiAVObject.h"

class hknpCollisionFilter;
struct hknpQueryFilterData {
  hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(
            hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()),
        m_collisionFilterInfo(0), m_userData(0) {}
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
struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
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
    void reset()
    {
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
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  __forceinline hknpAllHitsCollector() { reset(); }
  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
  }
};
struct hknpAabbQuery : hknpCollisionQuery {
  hkAabb m_aabb;
};
struct hknpThreadSafetyCheck {
  void acquireReadAccess();
  void releaseReadAccess();
};
struct ReadAccess {
  hknpThreadSafetyCheck &check;
  ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
  ~ReadAccess() { check.releaseReadAccess(); }
};
class hknpWorld {
public:
  char m_managers[0x150];
  hknpModifierManager *m_modifierManager;
  char m_worldData[0x690 - 0x158];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  void queryAabb(const hknpAabbQuery &, hknpCollisionQueryCollector *) const;
  __forceinline hknpCollisionFilter *getCollisionFilter() const {
    ReadAccess lock(m_threadSafetyCheck);
    hknpCollisionFilter *filter = m_modifierManager->m_collisionFilter;

    return filter;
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

extern const NiPoint3 NiPoint3_UNIT_ALL;
extern const float fBS2HkScaleSC_Explosion;
// The SIMD loads and stores require 16-byte alignment.
struct __declspec(align(16)) QueryPoint : NiPoint3A {
    QueryPoint(const NiPoint3& p) : NiPoint3A(p) {}
    QueryPoint(__m128 v) { _mm_store_ps(&x, v); }
};
static inline QueryPoint minCorner(const NiPoint3A& center, const QueryPoint& extent) {
    return _mm_sub_ps(_mm_load_ps(&center.x), _mm_load_ps(&extent.x));
}
static inline QueryPoint maxCorner(const NiPoint3A& center, const QueryPoint& extent) {
    return _mm_add_ps(_mm_load_ps(&center.x), _mm_load_ps(&extent.x));
}
static inline hkVector4f physicsPoint(const NiPoint3 &p) {
  hkVector4f v;
  v(0) = p.x * fBS2HkScaleSC_Explosion;
  v(1) = p.y * fBS2HkScaleSC_Explosion;
  v(2) = p.z * fBS2HkScaleSC_Explosion;
  v(3) = 0;
  return v;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectRefHandle;
class TESObjectCELL : public TESForm {
public:
    bool GetWaterHeight(const NiPoint3&, float&, ObjectRefHandle*);
    bhkWorld* GetbhkWorld() const;
};
struct BGSExplosion { char explosionData[0x134]; unsigned flags; };
// FindReferenceFor3D takes only the scene object and returns a raw reference.
extern TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* apAVObjectIn);
class Explosion : public TESObjectREFR {
public:
    char explosionState[0x53c - 0x110];
    float fOuterRadius;
    char effects[0x5f8 - 0x540];
    unsigned uiFlags;
    bool TestExplosionUnderWater();
};

namespace bhkUtilFunctions { NiAVObject *GetAVObjectFromBodyID(const hknpBSWorld&, hknpBodyId); }

extern const float fExplosionWaterRadiusRatio_uValue_str;

// src: PC_PDB_2019 0x140fb00a0
bool Explosion::TestExplosionUnderWater() {
    BGSExplosion *explosion = reinterpret_cast<BGSExplosion*>(data.pObjectReference);
    bool underWater = false;
    TESObjectCELL *cell = pParentCell;
    const float heightFraction = fExplosionWaterRadiusRatio_uValue_str;
    if (cell && !(static_cast<unsigned char>(cell->iFormFlags >> 13) & 1) &&
        (!explosion || !(static_cast<unsigned char>(explosion->flags >> 10) & 1))) {
        float fwaterHeight = -FLT_MAX;
        if (cell->GetWaterHeight(data.Location, fwaterHeight, 0) &&
                !(data.Location.z + heightFraction * fOuterRadius >= fwaterHeight))
            underWater = true;
        else {
            bhkWorld *world = cell->GetbhkWorld();
            const NiPoint3A lo = minCorner(data.Location, NiPoint3_UNIT_ALL);
            const NiPoint3A hi = maxCorner(data.Location, NiPoint3_UNIT_ALL);
            hkAabb aabb;
            aabb.m_min = physicsPoint(lo);
            aabb.m_max = physicsPoint(hi);
            hknpAllHitsCollector collector;
            hknpAabbQuery query;
            query.m_aabb = aabb;
            query.m_filter = world->spWorldNP->getCollisionFilter();
            {
                WorldReadLock lock(world);
                world->spWorldNP->queryAabb(query, &collector);
            }
            for (int i = 0; !underWater && i < collector.getNumHits(); ++i) {
                const hknpCollisionResult& hit = collector.getHits()[i];
                NiAVObject* object = bhkUtilFunctions::GetAVObjectFromBodyID(*world->spWorldNP, hit.getHitBodyId());
                NiPointer<TESObjectREFR> ref(TESObjectREFR_FindReferenceFor3D(object));
                if (ref) {
                    if (ref->IsWater() &&
                        !(data.Location.z + heightFraction * fOuterRadius >= ref->data.Location.z))
                        underWater = true;
                }
            }
        }
    }
    if (static_cast<bool>((uiFlags >> 5) & 1) | underWater)
        uiFlags |= 32;
    else
        uiFlags &= ~32u;
    uiFlags |= 0x100;
    return underWater;
}
