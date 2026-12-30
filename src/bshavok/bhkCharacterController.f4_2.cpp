// Functions of bshavok/bhkCharacterController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "types/ScrapHeap.h"

// @f4 0x141d9ab20  bshavok/bhkCharacterController.cpp:2572
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

struct hkcdRay {
  hkVector4f m_origin, m_direction, m_invDirection;
  void setOriginDirection(const hkVector4f &start, const hkVector4f &direction,
                          const hkSimdFloat32 &fraction) {
    hkVector4f dir;
    dir.setXYZ_W(direction, fraction);
    dir.m_quad =
        _mm_andnot_ps(_mm_cmpeq_ps(_mm_setzero_ps(), dir.m_quad), dir.m_quad);
    hkVector4f inv;
    inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
    inv.setInt24W(int(
        dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    m_direction = dir;
    m_invDirection = inv;
    m_origin = start;
  }
};
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

extern const hkVector4f xmm_3f8000003f8000003f8000003f800000;

struct TimerRecord {
  const char *name;
  unsigned ticks;
};
struct Monitor {
  void *start;
  char *end;
  void *capacity;
  char *limit;
  void timer(const char *name) {
    char *cursor = end;
    char *cap = limit;
    TimerRecord *command = reinterpret_cast<TimerRecord *>(cursor);
    if (cursor < cap) {
      command->name = name;
      const unsigned ticks = static_cast<unsigned>(__rdtsc());
      command->ticks = ticks;
      end = reinterpret_cast<char *>(command + 1);
    }
  }
};

struct hknpQueryFilterData {
  hknpQueryFilterData()
      : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
  unsigned short m_materialId;
  unsigned m_collisionFilterInfo;
  void *m_userData;
};
class hknpCollisionFilter;
struct hknpCollisionQuery {
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
  const hknpCollisionFilter* m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
struct hknpShape;
struct hknpShapeKeyPath {
  hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
  unsigned m_key;
  unsigned m_size;
};
struct hknpShapeQueryInfo {
  hknpShapeQueryInfo() : m_body(0), m_rootShape(0), m_shapeToWorld(0) {
    m_parentShape = 0;
    m_shapeKeyMask = 0;
    m_shapeIsScaled = 0;
    m_shapeScaleMode = 0;
    m_shapeConvexRadius = 0.0f;
    m_shapeScale = xmm_3f8000003f8000003f8000003f800000;
    m_shapeScaleOffset.setZero();
  }
  hkPadSpu<const void *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const void *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
  hkVector4f m_shapeScale, m_shapeScaleOffset;
};
struct hknpCollisionResult {
  struct BodyInfo {
    unsigned m_bodyId;
    unsigned short m_shapeMaterialId;
    unsigned m_shapeKey;
    unsigned m_shapeCollisionFilterInfo;
    unsigned __int64 m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  unsigned m_hitResult;
};
class hknpCollisionQueryCollector {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
  hknpClosestHitCollector() {
    m_hints = 0;
    reset();
  }
  void reset() {
    m_hit.m_queryType = 0;
    m_hit.m_hitResult = 0;
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    m_hit.m_position.setZero();
    m_hit.m_normal.setZero();
    m_hit.m_fraction = 3.40282e38f;
    m_hit.m_queryBodyInfo.m_bodyId = 0x7fffffff;
    m_hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
    m_hit.m_queryBodyInfo.m_shapeMaterialId = 0xffff;
    m_hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hit.m_queryBodyInfo.m_shapeUserData = 0;
    m_hit.m_hitBodyInfo.m_bodyId = 0x7fffffff;
    m_hit.m_hitBodyInfo.m_shapeKey = 0xffffffff;
    m_hit.m_hitBodyInfo.m_shapeMaterialId = 0xffff;
    m_hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hit.m_hitBodyInfo.m_shapeUserData = 0;
    m_hasHit = false;
  }
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery() : m_flags(0) {}
  void setEndPoints(const hkVector4f &start, const hkVector4f &end) {
    hkVector4f direction;
    direction.setSub(end, start);
    m_ray.setOriginDirection(start, direction,
                             hkSimdFloat32::getConstant<HK_QUADREAL_1>());
  }
};
class hknpInplaceTriangleShape {
  __declspec(align(16)) unsigned char m_buffer[240];

public:
  hknpInplaceTriangleShape(float radius);
  hkReferencedObject *getTriangle() {
    return reinterpret_cast<hkReferencedObject *>(m_buffer);
  }
};
struct hknpCollisionQueryContext {
  const hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
  hkReferencedObject *m_queryTriangle, *m_targetTriangle;
  unsigned m_externallyAllocatedTriangles;
  ~hknpCollisionQueryContext() {
    if (!m_externallyAllocatedTriangles) {
      m_queryTriangle->removeReference();
      m_targetTriangle->removeReference();
    }
  }
  hknpCollisionQueryContext(hkReferencedObject *target)
      : m_dispatcher(0), m_shapeTagCodec(0), m_queryTriangle(0),
        m_targetTriangle(target), m_externallyAllocatedTriangles(1) {}
};
extern const char str_TtCastRay[];
struct hknpShape {
  void **m_methods;
  char shapeData[12];
  float m_convexRadius;
  int getType() const {
    typedef int (*Fn)(const hknpShape *);
    return reinterpret_cast<Fn>(m_methods[4])(this);
  }
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
};
class BSScrapArrayAllocator {
public:
  ScrapHeap* scrapHeap;
  const hknpBody **data;
  unsigned capacity;
};
struct ScrapBodyArray : BSScrapArrayAllocator {
  BSTArrayBase base;
  ScrapBodyArray(unsigned);
  ~ScrapBodyArray();
  const hknpBody *operator[](unsigned i) const { return data[i]; }
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned, unsigned);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
extern const void *const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
inline ScrapBodyArray::ScrapBodyArray(unsigned capacityToReserve) {
  scrapHeap = 0;
  data = 0;
  capacity = 0;
  BSTArrayBase_ctor(&base);
  struct Allocation {
    const void *methods;
    BSScrapArrayAllocator *allocator;
  } f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
  BSTArrayBase_InitialReserve(&base, &f, capacityToReserve, sizeof(*data));
}
inline ScrapBodyArray::~ScrapBodyArray() {
  if (data) {
    BSScrapArrayAllocator_Deallocate(this);
    base.size = 0;
  }
  BSTArrayBase_dtor(&base);
}
extern void hkVector4f_setRotatedDir_hkMatrix3f(hkVector4f *, const hkMatrix3f &, const hkVector4f &);
extern void hkVector4f_setTransformedInversePos_hkTransformf(hkVector4f *, const hkTransformf &,
                          const hkVector4f &);
extern float fCheckDistanceSC;

class bhkCharacterController {
public:
  void **methods;
  char controllerState[0x348 - 8];
  float fActorHeight;
  char shapeState[0x360 - 0x34c];
  hknpShape *spShapes[2];
  float fRadius;
  bool CheckInsideOfObject();
  bool GetCurrentCollisionsImpl(ScrapBodyArray &cols) {
    typedef bool (*Fn)(bhkCharacterController *, ScrapBodyArray &);
    return reinterpret_cast<Fn>(methods[0x45])(this, cols);
  }
  void GetPositionImpl(hkVector4f &pos, bool center) {
    typedef void (*Fn)(bhkCharacterController *, hkVector4f &, bool);
    reinterpret_cast<Fn>(methods[0x33])(this, pos, center);
  }
  void GetTransformImpl(hkTransformf &t) {
    typedef void (*Fn)(bhkCharacterController *, hkTransformf &);
    reinterpret_cast<Fn>(methods[0x37])(this, t);
  }
};
// src: PC_PDB_2019 0x141d9ab20
bool bhkCharacterController::CheckInsideOfObject() {
  ScrapBodyArray colA(20);
  GetCurrentCollisionsImpl(colA);
  float heightAdjustment = 0.25f * fActorHeight;
  hkTransformf charTransf;
  GetTransformImpl(charTransf);
  float radius = fRadius;
  if (spShapes[0] && spShapes[0]->getType() == 3)
    radius = spShapes[0]->m_convexRadius;
  hkVector4f posOffset;
  posOffset.set(0, fCheckDistanceSC + radius, 0, 0);
  hkVector4f_setRotatedDir_hkMatrix3f(&posOffset, charTransf.getRotation(), posOffset);
  hkVector4f worldStart, worldEnd;
  GetPositionImpl(worldStart, true);
  worldEnd.setAdd(worldStart, posOffset);
  bool inside = false;
  for (unsigned i = 0; i < colA.base.size && !inside; ++i) {
    if (!colA[i])
      continue;
    bool testLayer = true;
    switch (static_cast<int>(colA[i]->m_collisionFilterInfo & 0x7f)) {
    case 2:
    case 10:
      testLayer = (colA[i]->m_flags & 5) != 0;
      break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 11:
    case 12:
    case 16:
    case 17:
    case 22:
    case 23:
    case 24:
    case 29:
    case 30:
    case 32:
      testLayer = false;
      break;
    }
    if (!testLayer)
      continue;
    hkVector4f from, to;
    hkVector4f_setTransformedInversePos_hkTransformf(&from, colA[i]->m_transform, worldStart);
    hkVector4f_setTransformedInversePos_hkTransformf(&to, colA[i]->m_transform, worldEnd);
    hknpRayCastQuery query;
    query.setEndPoints(from, to);
    hknpClosestHitCollector collector;
    bool hit = false;
    for (unsigned j = 0; j < 3 && !hit; ++j) {
      collector.reset();
      from(2) += heightAdjustment;
      to(2) += heightAdjustment;
      query.setEndPoints(from, to);
      {
        const hknpBody *body = colA[i];
        const hknpShape *shape = body->m_shape;
        Monitor *monitor = static_cast<Monitor *>(TlsGetValue(hkMonitorStream_m_instance));
        monitor->timer(str_TtCastRay);
        {
          hknpInplaceTriangleShape triangle(0.0f);
          hknpCollisionQueryContext context(triangle.getTriangle());
          hknpQueryFilterData filter;
          hknpShapeQueryInfo info;
          info.m_shapeToWorld = &body->m_transform;
          collector.m_earlyOutThreshold.setMin(
              collector.m_earlyOutThreshold,
              query.m_ray.m_direction.getComponent<3>());
          typedef void (*Fn)(
              const hknpShape *, hknpCollisionQueryContext *,
              const hknpRayCastQuery &, const hknpQueryFilterData &,
              const hknpShapeQueryInfo &, hknpClosestHitCollector *);
          reinterpret_cast<Fn>(shape->m_methods[22])(shape, &context, query,
                                                     filter, info, &collector);
        }
        monitor->timer(str_Et);
      }
      hit = collector.m_hasHit;
    }
    hkVector4f_setTransformedInversePos_hkTransformf(&from, colA[i]->m_transform, worldEnd);
    hkVector4f_setTransformedInversePos_hkTransformf(&to, colA[i]->m_transform, worldStart);
    if (!hit) {
      for (unsigned j = 0; j < 3 && !inside; ++j) {
        collector.reset();
        from(2) += heightAdjustment;
        to(2) += heightAdjustment;
        query.setEndPoints(from, to);
        {
          const hknpBody *body = colA[i];
          const hknpShape *shape = body->m_shape;
          Monitor *monitor = static_cast<Monitor *>(TlsGetValue(hkMonitorStream_m_instance));
          monitor->timer(str_TtCastRay);
          {
            hknpInplaceTriangleShape triangle(0.0f);
            hknpCollisionQueryContext context(triangle.getTriangle());
            hknpQueryFilterData filter;
            hknpShapeQueryInfo info;
            info.m_shapeToWorld = &body->m_transform;
            collector.m_earlyOutThreshold.setMin(
                collector.m_earlyOutThreshold,
                query.m_ray.m_direction.getComponent<3>());
            typedef void (*Fn)(
                const hknpShape *, hknpCollisionQueryContext *,
                const hknpRayCastQuery &, const hknpQueryFilterData &,
                const hknpShapeQueryInfo &, hknpClosestHitCollector *);
            reinterpret_cast<Fn>(shape->m_methods[22])(
                shape, &context, query, filter, info, &collector);
          }
          monitor->timer(str_Et);
        }
        inside = collector.m_hasHit;
      }
    }
  }
  return inside;
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
