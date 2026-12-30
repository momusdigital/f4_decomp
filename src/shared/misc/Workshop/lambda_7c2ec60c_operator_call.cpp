#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include <new>
#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"

#include "havok_base.h"
#include "types/BGSKeyword.h"
#include "types/ExtraDataList.h"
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
class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  hkReal m_convexRadius;
  hkUlong m_userData;
  class hkRefCountedProperties *m_properties;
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
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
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
  hknpSphereShape(const hkVector4f &center, float radius)
      : hknpConvexShape(4, radius) {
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
  static __forceinline hknpSphereShape *
  createInPlace(const hkVector4f &center, float radius, void *buffer) {
    hknpSphereShape *sphere = new (buffer) hknpSphereShape(center, radius);
    sphere->setMemorySizeAndFlags(0);
    return sphere;
  }
};
class hknpCollisionFilter : public hkReferencedObject {
public:
  unsigned char m_type;
};
class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
public:
  hkUlong CollideAgainstLayers;
  unsigned CustomFilter;
  bool IgnoreNoCollisionFlag;
  hknpBSCustomCollisionFilter() {
    m_type = 4;
    CollideAgainstLayers = 0x37c16777eULL;
    CustomFilter = 0;
    IgnoreNoCollisionFlag = false;
  }
};

class hknpBody;
struct hknpClosestPointsQuery : hknpCollisionQuery {
  const hknpShape *m_shape;
  float m_maxDistance;
  const hknpBody* m_body;
  hknpClosestPointsQuery(const hknpShape *shape)
      : m_shape(shape), m_maxDistance(0), m_body(0) {}
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
  typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
      Base;
  hknpBodyId() {}
  explicit hknpBodyId(unsigned v) : Base(v) {}
  static hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }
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
    m_queryBodyInfo.m_shapeMaterialId =
        m_queryBodyInfo.m_shapeMaterialId.invalid();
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
class hknpWorld;
class hknpBSWorld;
extern void hknpBSWorld_markForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);

extern void hknpWorld_getClosestPoints(const hknpWorld *, const hknpClosestPointsQuery &,
                          const hkTransformf &, hknpCollisionQueryCollector *);
class hknpWorld : public hkReferencedObject {};
class hknpBSWorld : public hknpWorld {};
extern unsigned hknpBSCustomCollisionFilter_QueryFilterValueSC;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
class bhkWorldReadGuard {
  hknpBSWorld *world;
  int mode;

public:
  explicit bhkWorldReadGuard(hknpBSWorld *w) : world(w), mode(0) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      if (world)
        hknpBSWorld_markForRead(world);
    } else {
      world = 0;
      mode = 2;
    }
  }
  ~bhkWorldReadGuard() {
    if (world) {
      if (mode == 0)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};

#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "ActorValue.h"

extern BGSKeyword *PowerUtils_PowerConnectionKeyword_pForm;
extern const float real_3dcccccd, real_3f800000;
extern const NiTransform NiTransform_IDENTITY;
extern const __m128 vBS2HkScaleSC_Workshop;
namespace DirectX {
struct XMVECTORI32 {
  __m128 v;
};
struct XMVECTORF32 {
  __m128 v;
};
extern const XMVECTORI32 g_XMMask3;
extern const XMVECTORF32 g_XMIdentityR3;
} // namespace DirectX

namespace TESHavokUtilities {
TESObjectREFR *FindBodyIdRef(const hknpBSWorld &world, hknpBodyId body);
}
// The keyword interface calls its second virtual entry with a keyword and a
// null instance.
struct KeywordQueries {
  virtual ~KeywordQueries();
  virtual bool HasKeyword(const BGSKeyword *keyword,
                          const void *instance) const;
};

// The closure captures the world pointer by reference and the connection object
// by reference.
struct lambda_7c2ec60caa6c4cd46aa73dd0e48fa526 {
  hknpBSWorld *&world;
  TESObjectREFR &connection;
  TESObjectREFR *operator()(const NiPoint3 &arLocation) const;
};

// src: PC_PDB_2019 0x1402195a0
TESObjectREFR *lambda_7c2ec60caa6c4cd46aa73dd0e48fa526::operator()(
    const NiPoint3 &arLocation) const {
  TESObjectREFR *linked = 0;
  __declspec(align(16)) char shapeBuffer[256];
  hknpSphereShape *sphere = hknpSphereShape::createInPlace(
      hkVector4f::getZero(), real_3dcccccd, shapeBuffer);
  hknpAllHitsCollector collector;
  hknpClosestPointsQuery query(sphere);
  hknpBSCustomCollisionFilter customFilter;
  customFilter.CollideAgainstLayers = 2;
  customFilter.IgnoreNoCollisionFlag = false;
  customFilter.CustomFilter = 6 << 16;
  query.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
  query.m_filter = &customFilter;

  NiTransform ksnapPointTransform;
  ksnapPointTransform.m_fScale = real_3f800000;
  _mm_store_ps(&ksnapPointTransform.m_Translate.x,
               _mm_load_ps(&NiTransform_IDENTITY.m_Translate.x));
  ksnapPointTransform.m_Rotate = NiTransform_IDENTITY.m_Rotate;
  ksnapPointTransform.m_Translate = arLocation;
  hkTransformf kqueryTransformHK;
  kqueryTransformHK.getColumn(0).m_quad =
      _mm_and_ps(_mm_load_ps(ksnapPointTransform.m_Rotate.m_pEntry[0].m_pt),
                 DirectX::g_XMMask3.v);
  kqueryTransformHK.getColumn(1).m_quad =
      _mm_and_ps(_mm_load_ps(ksnapPointTransform.m_Rotate.m_pEntry[1].m_pt),
                 DirectX::g_XMMask3.v);
  kqueryTransformHK.getColumn(2).m_quad =
      _mm_and_ps(_mm_load_ps(ksnapPointTransform.m_Rotate.m_pEntry[2].m_pt),
                 DirectX::g_XMMask3.v);
  _mm_store_si128(
      reinterpret_cast<__m128i *>(&kqueryTransformHK.getTranslation()),
      _mm_or_si128(
          _mm_castps_si128(_mm_mul_ps(
              _mm_load_ps(&ksnapPointTransform.m_Translate.x), vBS2HkScaleSC_Workshop)),
          _mm_castps_si128(DirectX::g_XMIdentityR3.v)));
  {
    bhkWorldReadGuard guard(world);
    hknpWorld_getClosestPoints(world, query, kqueryTransformHK, &collector);
  }
  const hkArrayBase<hknpCollisionResult> &hits = collector.m_hits;
  for (int i = 0; i < hits.getSize(); ++i) {
    TESObjectREFR *hit =
        TESHavokUtilities::FindBodyIdRef(*world, hits[i].getHitBodyId());
    if (!hit)
      continue;
    ActorValueInfo *power = ActorValue::QInstance().pWORKSHOP_POWER_CONNECTION;
    if (hit->GetActorValue(*power) == 0.0f &&
        !reinterpret_cast<KeywordQueries *>(
             static_cast<IKeywordFormBase *>(hit))
             ->HasKeyword(PowerUtils_PowerConnectionKeyword_pForm, 0))
      continue;
    ExtraDataList *links = connection.spExtraList.pPtr;
    if (!links->IsPowerLink(hit->GetFormID())) {
      linked = hit;
      connection.spExtraList.pPtr->AddPowerLink(*hit, 0);
      connection.AddChange(0x200);
      if (!hit->spExtraList.pPtr->IsPowerLink(connection.GetFormID())) {
        hit->spExtraList.pPtr->AddPowerLink(connection, 0);
        hit->AddChange(0x200);
      }
      break;
    }
  }
  return linked;
}
