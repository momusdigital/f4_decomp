// Functions of Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include "hkAabb16.h"
#include <tmmintrin.h>
#include <nmmintrin.h>
#include "hkcdRay.h"
#include <cstdint>
#include <new>
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "shared/DispatchField.h"
#include "shared/DispatchSource.h"
#include "types/hkRefCountedProperties.h"
#include "shared/HeapAlloc.h"
#include "shared/hkArr.h"
#include "shared/HashSlot.h"
#include "shared/ValueBuffer.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "types/hknpCollisionQueryDispatcherBase.h"

// @f4 0x14165d190  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hknpExternMeshShape(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x14165d1b0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
extern __m128 hkMath_hkSse_floatThree;
extern __m128 hkMath_hkSse_floatHalf;

__m128 hkMath_quadReciprocalSquareRoot_hknpExternMeshShape(const __m128& r)
{
    __m128 e = _mm_rsqrt_ps(r);
    __m128 he = _mm_mul_ps(r, e);
    he = _mm_mul_ps(he, e);
    __m128 ree = _mm_sub_ps(hkMath_hkSse_floatThree, he);
    __m128 scaledE = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
    return _mm_mul_ps(ree, scaledE);
}

// @f4 0x14165d1e0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:691
namespace ns_hkMath_quadFabs_hknpExternMeshShape {
// Quad of four floats the engine's math helpers work on.
typedef __m128 hkQuad;

namespace hkMath
{
hkQuad quadFabs(const hkQuad& q);
}

// src: PC_PDB_2019 0x14165d1e0
hkQuad hkMath::quadFabs(const hkQuad& v)
{
    __m128i i = _mm_castps_si128(v);
    i = _mm_slli_epi32(i, 1);
    i = _mm_srli_epi32(i, 1);
    return _mm_castsi128_ps(i);
}
}   // namespace ns_hkMath_quadFabs_hknpExternMeshShape

// @f4 0x14165d200  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:823
int hkMath_max2_int_int_hknpExternMeshShape(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}

// @f4 0x14165d210  Havok/common/internal/math/hkvector4utilinternal.inl:11
__m128* hkVector4UtilInternal_surfaceArea(__m128* out, const __m128* points)
{
    __m128 diff = _mm_sub_ps(points[1], points[0]);
    __m128 squared = _mm_mul_ps(_mm_shuffle_ps(diff, diff, 0xc9), diff);

    __m128 y = _mm_shuffle_ps(squared, squared, 0x55);
    __m128 x = _mm_shuffle_ps(squared, squared, 0);
    __m128 z = _mm_shuffle_ps(squared, squared, 0xaa);

    __m128 sum = _mm_add_ps(y, x);
    sum = _mm_add_ps(sum, z);

    *out = sum;
    return out;
}

// @f4 0x14165dd70  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape.cpp:166
namespace ns_hknpExternMeshShape_swapRebuildBuffers {
class hknpExternMeshShapeData;
struct hknpExternMeshShape
{
    uint8_t unk00[0x68];
    hknpExternMeshShapeData* m_boundingVolumeData;
    void swapRebuildBuffers();
};

struct Child
{
    uint8_t unk00[0x58];
    void* state;
};

extern "C" void hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_swap(void* first, void* second);
void hkSignal1_unsigned_char_fire(void* state, uint8_t mode);

void hknpExternMeshShape::swapRebuildBuffers()
{
    Child* data = (Child*)m_boundingVolumeData;
    hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_swap((uint8_t*)data + 0x48, (uint8_t*)data->state + 0x38);
    Child* again = (Child*)m_boundingVolumeData;
    return hkSignal1_unsigned_char_fire((uint8_t*)again->state + 0x48, 3);
}
}   // namespace ns_hknpExternMeshShape_swapRebuildBuffers

// @f4 0x14165ddb0  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape.cpp:174
namespace ns_hknpExternMeshShape_getMutationSignals {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpShapeSignals
{
    uint8_t unknown000[0x48];
};

struct hknpExternMeshShapeBuildContext
{
    uint8_t unknown000[0x48];
    hknpShapeSignals m_signals;
};

struct hknpExternMeshShapeData
{
    uint8_t unknown000[0x58];
    hknpExternMeshShapeBuildContext* m_buildContext;
};

struct hknpExternMeshShape
{
    uint8_t unknown000[0x68];
    hknpExternMeshShapeData* m_boundingVolumeData;
};

hknpShapeSignals* hknpExternMeshShape_getMutationSignals(hknpExternMeshShape* object)
{
    hknpExternMeshShapeData* data = object->m_boundingVolumeData;
    hknpExternMeshShapeBuildContext* holder = data->m_buildContext;
    if (holder != NULL)
        return &holder->m_signals;
    return NULL;
}
}   // namespace ns_hknpExternMeshShape_getMutationSignals

// @f4 0x14165ddd0  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape.cpp:282
namespace ns_hknpExternMeshShape_getShapeKeys {
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
struct hknpShapeKeyMask : hkBaseObject {
  virtual void setShapeKeyEnabled(unsigned, bool);
  virtual bool commitChanges();
  virtual bool isShapeKeyEnabled(unsigned) const;
};
struct hknpShapeKeyPath {
  unsigned m_key;
  int m_size;
  unsigned appended(unsigned key, unsigned char bits) const {
    return (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]) |
           (((key + 1) << (hkUlong(32) - (m_size + bits))) - 1);
  }
};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  class hkRefCountedProperties *m_properties;
  struct GetShapeKeysConfig {
    hknpShapeKeyPath m_parentShapeKeyPath;
    const hknpShapeKeyMask *m_mask;
    int m_levelOfDetail;
  };
};
class hknpCompositeShape : public hknpShape {
  char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};
class hknpExternMeshShapeGeometry : public hkReferencedObject {
public:
  virtual int getNumTriangles() const = 0;
};
namespace hkcdStaticTree {
struct Codec3Axis6 {
  hkUint8 m_xyz[3];
  hkUint8 m_hiData;
  hkUint16 m_loData;
  bool isInternal() const { return (m_hiData & 0x80) != 0; }
  unsigned getData() const { return (m_hiData << 16) | m_loData; }
};
struct DefaultTreeStorage6 {
  hkArray<Codec3Axis6> m_nodes;
  hkAabb m_domain;
  int getNextLeafIndex(int node) const {
    for (int i = node + 1; i < m_nodes.getSize(); ++i)
      if (!m_nodes[i].isInternal())
        return i;
    return -1;
  }
  int findLeaf(unsigned key) const {
    int i = 0;
    for (; i < m_nodes.getSize(); ++i)
      if (!m_nodes[i].isInternal() && m_nodes[i].getData() == key)
        break;
    return i;
  }
};
} // namespace hkcdStaticTree
struct hkcdSimdTree : hkBaseObject {
  struct Node;
  hkArray<Node> m_nodes;
};
struct hknpExternMeshShapeData : hkReferencedObject {
  hkcdStaticTree::DefaultTreeStorage6 m_aabbTree;
  hkcdSimdTree m_simdTree;
  struct hknpExternMeshShapeBuildContext *m_buildContext;
};
class hknpExternMeshShape : public hknpCompositeShape {
  const hknpExternMeshShapeGeometry *m_geometry;
  const hknpExternMeshShapeData *m_boundingVolumeData;

public:
  virtual int getShapeKeys(unsigned *, int, unsigned,
                           const GetShapeKeysConfig &) const;
};

// src: PC_PDB_2019 0x14165ddd0
int hknpExternMeshShape::getShapeKeys(unsigned *shapeKeysOut, int capacity,
                                      unsigned previousKey,
                                      const GetShapeKeysConfig &config) const {
  const hknpExternMeshShapeData *data = m_boundingVolumeData;
  if (data->m_buildContext) {
    const int numTriangles = m_geometry->getNumTriangles();
    if (!numTriangles)
      return 0;
    int numKeys = 0;
    int currentTriangle;
    if (previousKey != ~0u)
      currentTriangle = (previousKey >> (hkUlong(32) - m_numShapeKeyBits)) + 1;
    else
      currentTriangle = 0;
    for (; currentTriangle < numTriangles && numKeys < capacity;
         ++currentTriangle) {
      if (!config.m_mask || config.m_mask->isShapeKeyEnabled(
                                ((unsigned(currentTriangle) + 1)
                                 << (hkUlong(32) - m_numShapeKeyBits)) -
                                1))
        shapeKeysOut[numKeys++] = config.m_parentShapeKeyPath.appended(
            currentTriangle, m_numShapeKeyBits);
    }
    return numKeys;
  }
  int numKeysInBuffer = 0;
  const hkcdStaticTree::DefaultTreeStorage6 &tree = data->m_aabbTree;
  int leafNodeIndex;
  if (previousKey == ~0u)
    leafNodeIndex = tree.getNextLeafIndex(-1);
  else {
    const unsigned previousLeafNodeKey =
        previousKey >> (hkUlong(32) - m_numShapeKeyBits);
    leafNodeIndex = tree.getNextLeafIndex(tree.findLeaf(previousLeafNodeKey));
  }
  while (leafNodeIndex >= 0) {
    const unsigned leafNodeKey = tree.m_nodes[leafNodeIndex].getData();
    if (!config.m_mask ||
        config.m_mask->isShapeKeyEnabled(
            ((leafNodeKey + 1) << (hkUlong(32) - m_numShapeKeyBits)) - 1)) {
      *shapeKeysOut =
          config.m_parentShapeKeyPath.appended(leafNodeKey, m_numShapeKeyBits);
      if (++numKeysInBuffer == capacity)
        return capacity;
      ++shapeKeysOut;
    }
    leafNodeIndex = tree.getNextLeafIndex(leafNodeIndex);
  }
  return numKeysInBuffer;
}
}   // namespace ns_hknpExternMeshShape_getShapeKeys

// @f4 0x14165e4e0  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape.cpp:397
namespace ns_hknpExternMeshShape_castRayImpl {
struct hknpExternMeshShape;
struct hknpCollisionQueryContext;
struct hknpExternMeshShapeData;
struct hknpRayCastQuery;
struct Object5;
struct hknpCollisionQueryCollector;

struct hknpExternMeshShape
{
    uint8_t pad0[0x68];
    hknpExternMeshShapeData* m_boundingVolumeData; // +0x68
};

class hknpShapeTagCodec;
struct hknpCollisionQueryContext
{
    uint8_t pad0[0x8];
    hknpShapeTagCodec* m_shapeTagCodec; // +0x8
};

struct hknpExternMeshShapeData
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x2f];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    Object5* m_simdTree_m_nodes_m_data; // +0x48
};

struct hknpRayCastQuery
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    uint8_t pad0[0x70];
    __m128 m70; // +0x70
    __m128 m80; // +0x80
};

struct hknpCollisionQueryCollector
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
};


void hkcdSimdTree_rayCast_hknpExternMeshShapeInternals_RayCastQuery(void*, void*, void*, uint8_t, int);
void hkcdTreeQueries_rayCastExternal_hkcdStaticTree(void*, void*, void*, void*);

void hknpExternMeshShape_castRayImpl(hknpExternMeshShape* apThis, hknpCollisionQueryContext* queryContext, hknpRayCastQuery* query, void* targetShapeFilterData, void* targetShapeInfo, hknpCollisionQueryCollector* collector)
{
    StackObj30 emsQuery;
    emsQuery.m0 = apThis;
    hknpExternMeshShapeData* bvData = apThis->m_boundingVolumeData;
    emsQuery.m20 = targetShapeInfo;
    void* value2 = queryContext->m_shapeTagCodec;
    emsQuery.m28 = targetShapeFilterData;
    emsQuery.m10 = query;
    emsQuery.m8 = queryContext;
    emsQuery.m18 = value2;
    emsQuery.m30 = collector;
    __m128 value3 = _mm_cmple_ps(bvData->m_simdTree_m_nodes_m_data->m70, bvData->m_simdTree_m_nodes_m_data->m80);
    if (_mm_movemask_ps(value3) != 0)
    {
        hkcdSimdTree_rayCast_hknpExternMeshShapeInternals_RayCastQuery(&bvData->m40, &query->m20, &emsQuery, collector->m8 & 1, 1);
        return;
    }
    hkcdTreeQueries_rayCastExternal_hkcdStaticTree(&bvData->m10, &query->m20, &emsQuery, collector);
}
}   // namespace ns_hknpExternMeshShape_castRayImpl

// @f4 0x14165ec10  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape.cpp:381
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpExternMeshShape_getAabb {
#define g_vectorfConstants g_vectorfConstants_2

class hknpShape : public hkReferencedObject {
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    // Shape state following the key width.
    hkUint8 m_shapeState[0x1d];
};

class hknpCompositeShape : public hknpShape {
    // Composite shape state preceding the geometry reference.
    hkUint8 m_compositeShapeState[0x30];
};

class hkcdSimdTree : public hkBaseObject {
public:
    struct Node {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkUint32 m_data[4];

        __forceinline void getAabb(hkAabb& aabb) const
        {
            aabb.m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(),
                           hkSimdFloat32::getConstant<HK_QUADREAL_0>());
            aabb.m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(),
                           hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        }
    };

    hkArray<Node> m_nodes;
};

namespace hkcdStaticTree {
    class DefaultTreeStorage6;
}

struct hknpExternMeshShapeData : hkReferencedObject {
    hkArray<hkUint32> m_shapeTags;
    hkAabb m_aabb;
    hkcdSimdTree m_simdTree;
    hkcdStaticTree::DefaultTreeStorage6* m_tree;
};

class hknpExternMeshShapeGeometry;
class hknpExternMeshShape : public hknpCompositeShape {
protected:
    void getAabb(hkAabb* __restrict aabb) const;

private:
    const hknpExternMeshShapeGeometry* m_geometry;
    const hknpExternMeshShapeData* m_data;
};

// src: PC_PDB_2019 0x14165ec10
void hknpExternMeshShape::getAabb(hkAabb* __restrict aabb) const
{
    if (m_data->m_tree)
        m_data->m_simdTree.m_nodes[1].getAabb(*aabb);
    else
        *aabb = m_data->m_aabb;
}
}   // namespace ns_hknpExternMeshShape_getAabb
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14165ed20  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:151
struct hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

void notImplementedClosestPoints_hknpExternMeshShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
}

// @f4 0x14165ed30  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:162
struct hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

void nopClosestPoints_hknpExternMeshShape(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
}

// @f4 0x14165ed40  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:173
// A shape cast that does nothing.
// src: PC_PDB_2019 0x14165ed40
extern "C" void notImplementedShapeCast_hknpExternMeshShape()
{
}

// @f4 0x14165ed50  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:184
// A shape cast that does nothing.
// src: PC_PDB_2019 0x14165ed50
extern "C" void nopShapeCast_hknpExternMeshShape()
{
}

// @f4 0x14165ed60  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:450
namespace ns_hknpClosestPointFuncs_convexVsConvex_hknpExternMeshShape {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    hkRefCountedProperties* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void init()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void hkDeallocateStack(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_38_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_3_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_33_m128_f32_0;
extern "C" const float real_3fb33333;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x14165ed60
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexTargetShape = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexTargetShape->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexTargetShape->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_38_m128_f32_0);
        hkVector4f hi; hi.setXYZ_W(g_vectorfConstants_3_m128_f32_0, g_vectorfConstants_33_m128_f32_0);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f q0; q0.setSubMul(d0, e0, t.getComponent<0>());
            hkVector4f q1; q1.setSubMul(d1, e1, t.getComponent<1>());
            hkVector4f q2; q2.setSubMul(d2, e2, t.getComponent<2>());

            hkSimdFloat32 l1 = q1.dot<3>(q1);
            hkSimdFloat32 l0 = q0.dot<3>(q0);
            hkVector4f q01; q01.setSelect(l0.less(l1), q0, q1);
            hkSimdFloat32 lb = q01.dot<3>(q01);
            hkSimdFloat32 l2 = q2.dot<3>(q2);
            q01.setSelect(lb.less(l2), q01, q2);
            closest.m_quad = _mm_sub_ps((&p.m_quad)[0], q01.m_quad);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = real_3fb33333;
        input.m_coreCollisionTolerance.m_real = g_vectorfConstants_33_m128_f32_0.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.init();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        hkDeallocateStack(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        hkDeallocateStack(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon
}   // namespace ns_hknpClosestPointFuncs_convexVsConvex_hknpExternMeshShape

// @f4 0x14165f7c0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:588
namespace ns_hknpClosestPointFuncs_externMeshVsShape_hknpExternMeshShape {
class hknpCollisionQueryCollector;
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct hknpShapeKeyPath
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void appendSubKey(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// A collection of child shapes.
struct hknpExternMeshShapeGeometry
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int GetCount();
    virtual void GetChild(int index, void* child);
    virtual unsigned short GetChildKey(int index);
};

// A shape whose children are walked.
struct Shape
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    hknpExternMeshShapeGeometry* children;    // 0x60
};

// The shape a child is unpacked into.
struct hknpTriangleShape
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
class hknpCollisionFilter;
class hknpBody;
struct hknpClosestPointsQuery
{
    hknpCollisionFilter* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    hknpBody* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
class hkTransformf;
class hknpShapeKeyMask;
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    hknpBody* unk00;                // 0x00
    hknpShape* unk08;                // 0x08
    hknpShape* unk10;                // 0x10
    hknpShapeKeyPath path;     // 0x18
    hkTransformf* unk20;                // 0x20
    hknpShapeKeyMask* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct hknpShape
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct hknpShapeTagCodec
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape* shape,
                         unsigned int key, hknpTriangleShape* child, void** queryData);
};

class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryContext
{
    hknpCollisionQueryDispatcherBase* dispatcher;                       // 0x00
    hknpShapeTagCodec* listener;      // 0x08
    hknpTriangleShape* childShape;       // 0x10
};

struct hkVector4f
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds
{
    hkVector4f lower;
    hkVector4f upper;
};

void hknpTriangleShape_setVertices(hknpTriangleShape* child, hkVector4f* data, hkVector4f* out0,
                   hkVector4f* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, hknpCollisionQueryContext* walker, hknpClosestPointsQuery* query, hknpShapeQueryInfo* context,
                   const hknpShape* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape_hknpExternMeshShape(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                   const hknpShape* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    Shape* queryEms = (Shape*)query.shape;
    hknpExternMeshShapeGeometry* queryEmsSource = queryEms->children;
    for (int i = 0; i < queryEmsSource->GetCount(); ++i)
    {
        hkVector4f triangleVertices;
        queryEmsSource->GetChild(i, &triangleVertices);
        hknpTriangleShape* queryTriangleShape = queryContext->childShape;
        ChildBounds bounds;
        hknpTriangleShape_setVertices(queryTriangleShape, &triangleVertices, &bounds.lower, &bounds.upper);
        queryTriangleShape->filterInfo = targetShape->filterInfo;

        hknpShapeQueryInfo triangleShapeInfo(queryShapeInfo);
        triangleShapeInfo.path.appendSubKey(i, queryEms->keyBits);

        hknpClosestPointsQuery childQuery = query;
        childQuery.shape = queryTriangleShape;

        if (queryContext->listener)
        {
            unsigned short queryEmsTriangleShapeTag = queryEmsSource->GetChildKey(i);
            queryContext->listener->OnChild(queryEmsTriangleShapeTag, 4, queryShapeInfo.unk00, queryShapeInfo.unk08, queryEms, triangleShapeInfo.path.key, queryTriangleShape,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext->dispatcher, queryContext, &childQuery, &triangleShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_hknpExternMeshShape

// @f4 0x14165fa00  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:635
namespace ns_hknpClosestPointFuncs_compoundVsShape_hknpExternMeshShape {
class hknpCollisionQueryCollector;
// sets the first transform to the one from the query space into the instance space (not bound yet)
extern void hkTransformf_setMul(hkTransformf* self, const hkTransformf& a, const hkTransformf& b);

// aTc = aTb * bTc
inline void _mulTransformTransform(hkTransformf& out, const hkTransformf& aTb, const hkTransformf& bTc)
{
    const __m128 c0 = aTb.getColumn(0).m_quad;
    const __m128 c1 = aTb.getColumn(1).m_quad;
    const __m128 c2 = aTb.getColumn(2).m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4f& b = bTc.getColumn(i);
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.getColumn(i).m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.getColumn(3).m_quad = _mm_add_ps(out.getColumn(3).m_quad, aTb.getColumn(3).m_quad);
}

extern const hkVector4f g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)
extern const hkVector4f g_vectorfConstants_35_m128_f32_0;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransformf m_transform;            // 00 (w of the first column holds flags)
    hkVector4f m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, int numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4f m_shapeScale;             // 40
    hkVector4f m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct hknpClosestPointsQuery {
    uint64_t m_filter;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t m_body;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void overrideInitialFilterData();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransformf& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape_hknpExternMeshShape(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const void* targetShapeFilterData, const void* targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    const hknpStaticCompoundShape* queryCmp = (const hknpStaticCompoundShape*)query.m_shape;
    for (hknpStaticCompoundShape::Iterator iter(*queryCmp); iter.isValid(); iter.next()) {
        const hknpShapeInstance& queryChild = queryCmp->m_instances[iter.getIndex()];

        hkTransformf queryChildToTarget;
        hkTransformf_setMul(&queryChildToTarget, queryToTarget, queryChild.m_transform);

        hkTransformf queryChildToWorld;
        _mulTransformTransform(queryChildToWorld, *queryShapeInfo.m_shapeToWorld, queryChild.m_transform);

        const hknpShape* childShape = queryChild.m_shape;
        hknpShapeQueryInfo instanceShapeInfo = queryShapeInfo;
        instanceShapeInfo.m_shapeKeyPath.appendSubKey(iter.getIndex(), queryCmp->m_numShapeKeyBits);
        instanceShapeInfo.m_shapeToWorld = &queryChildToWorld;
        instanceShapeInfo.m_shapeAabb = 0;
        instanceShapeInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 diff = _mm_sub_ps(queryChild.m_scale.m_quad, g_vectorfConstants_3_m128_f32_0.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        __m128 scale = queryChild.m_scale.m_quad;
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, g_vectorfConstants_35_m128_f32_0.m_quad)) & 7) != 7) {
            instanceShapeInfo.m_shapeIsScaled = 1;
            instanceShapeInfo.m_shapeHasFlippedFaces = ~(queryChild.m_transform.getColumn(0).m_quad.m128_u32[3] >> 5) & 1;
            instanceShapeInfo.m_shapeScale.m_quad = scale;
            instanceShapeInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        hknpClosestPointsQuery childQuery = query;
        childQuery.m_shape = childShape;
        if (queryContext->m_shapeTagCodec)
            queryContext->m_shapeTagCodec->decode(queryChild.m_shapeTag, 4, queryShapeInfo.m_body, queryShapeInfo.m_rootShape, queryCmp,
                instanceShapeInfo.m_shapeKeyPath.m_key, childShape, &childQuery.m_filterData);

        queryContext->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext, childQuery, instanceShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
            queryChildToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_hknpExternMeshShape

// @f4 0x14165fd40  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:694
namespace ns_hknpClosestPointFuncs_compoundVsCompound_hknpExternMeshShape {
struct hknpCollisionQueryContext;


void hknpClosestPointFuncs_getClosestPointsFlipped_hknpExternMeshShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_hknpExternMeshShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_hknpExternMeshShape(hknpCollisionQueryContext* queryContext, DispatchSource* query, void* queryShapeInfo, DispatchField* targetShape, uint64_t targetShapeFilterData, uint64_t targetShapeInfo, uint64_t queryToTarget, bool queryAndTargetSwapped, uint64_t collector)
{
    if (query->unknown020->unknown012 > targetShape->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_hknpExternMeshShape(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    else
        hknpClosestPointFuncs_compoundVsShape_hknpExternMeshShape(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_hknpExternMeshShape

// @f4 0x141661650  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:409
namespace ns_hkcdTreeQueries_aabbCastExternal_hkcdStaticTree {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_AabbCastWrapperExternal_hknpExternMeshShapeInternals_ShapeCastQueryUnscaled(const void* tree, void* stack, void* wrapper);
}

struct Elem {
    uint8_t raw[48];
};

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray {
    Elem* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem*>(cur);
        } else {
            mem = static_cast<Elem*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem)));
        }
    }
};

struct Ray {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper {
    void* collector;
    uint64_t pad08;
    Ray ray;
    __m128 halfExtents;
    uint32_t pad50;
};

// Allocates a LIFO-backed traversal stack and runs an AABB cast tree query.
// src: PC_PDB_2019 0x141661650
void hkcdTreeQueries_aabbCast(const void* tree, const Ray& ray, const __m128& halfExtents, void* query) {
    Wrapper masterQuery;
    masterQuery.collector = query;
    masterQuery.ray = ray;
    masterQuery.halfExtents = halfExtents;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_unary_AabbCastWrapperExternal_hknpExternMeshShapeInternals_ShapeCastQueryUnscaled(tree, &stack, &masterQuery);
}
}   // namespace ns_hkcdTreeQueries_aabbCastExternal_hkcdStaticTree

// @f4 0x1416617b0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:1185
void hkcdSimdTreeUtils_aabbOverlaps_Trampoline_hkArray();

void hkcdSimdTree_aabbOverlaps_hkArray_hkContainerHeapAllocator_TransposedAabb(void)
{
    hkcdSimdTreeUtils_aabbOverlaps_Trampoline_hkArray();
    return;
}

// @f4 0x1416617c0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:1177
namespace ns_hkcdSimdTree_aabbOverlaps_hkArray_hkContainerHeapAllocator_hkAabb {
struct hkAabb
{
    __m128 first;
    __m128 second;
};

struct BroadcastAxes
{
    __m128 x0;
    __m128 x1;
    __m128 y0;
    __m128 y1;
    __m128 z0;
    __m128 z1;
};

void hkcdSimdTree_aabbOverlaps_hkArray_hkContainerHeapAllocator_TransposedAabb(void* arg1, BroadcastAxes* axes, void* arg3, void* arg4);

void hkcdSimdTree_aabbOverlaps_hkArray_hkContainerHeapAllocator_hkAabb(void* self, hkAabb* aabb, void* query, void* root)
{
    BroadcastAxes aabbT;
    __m128 first = aabb->first;
    __m128 second = aabb->second;

    aabbT.x0 = _mm_shuffle_ps(first, first, 0);
    aabbT.y0 = _mm_shuffle_ps(first, first, 0x55);
    aabbT.z0 = _mm_shuffle_ps(first, first, 0xaa);

    aabbT.x1 = _mm_shuffle_ps(second, second, 0);
    aabbT.y1 = _mm_shuffle_ps(second, second, 0x55);
    aabbT.z1 = _mm_shuffle_ps(second, second, 0xaa);

    hkcdSimdTree_aabbOverlaps_hkArray_hkContainerHeapAllocator_TransposedAabb(self, &aabbT, query, root);
}
}   // namespace ns_hkcdSimdTree_aabbOverlaps_hkArray_hkContainerHeapAllocator_hkAabb

// @f4 0x141661820  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:1185
void hkcdSimdTreeUtils_aabbOverlaps_Trampoline_hknpCollisionQueryCollector();

void hkcdSimdTree_aabbOverlaps_hknpCollisionQueryCollector_TransposedAabb(void)
{
    hkcdSimdTreeUtils_aabbOverlaps_Trampoline_hknpCollisionQueryCollector();
    return;
}

// @f4 0x141661830  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:1177
namespace ns_hkcdSimdTree_aabbOverlaps_hknpCollisionQueryCollector_hkAabb {
struct hkAabb
{
    __m128 first;
    __m128 second;
};

struct BroadcastAxes
{
    __m128 x0;
    __m128 x1;
    __m128 y0;
    __m128 y1;
    __m128 z0;
    __m128 z1;
};

void hkcdSimdTree_aabbOverlaps_hknpCollisionQueryCollector_TransposedAabb(void* arg1, BroadcastAxes* axes, void* arg3, void* arg4);

void hkcdSimdTree_aabbOverlaps_hknpCollisionQueryCollector_hkAabb(void* self, hkAabb* aabb, void* query, void* root)
{
    BroadcastAxes aabbT;
    __m128 first = aabb->first;
    __m128 second = aabb->second;

    aabbT.x0 = _mm_shuffle_ps(first, first, 0);
    aabbT.y0 = _mm_shuffle_ps(first, first, 0x55);
    aabbT.z0 = _mm_shuffle_ps(first, first, 0xaa);

    aabbT.x1 = _mm_shuffle_ps(second, second, 0);
    aabbT.y1 = _mm_shuffle_ps(second, second, 0x55);
    aabbT.z1 = _mm_shuffle_ps(second, second, 0xaa);

    hkcdSimdTree_aabbOverlaps_hknpCollisionQueryCollector_TransposedAabb(self, &aabbT, query, root);
}
}   // namespace ns_hkcdSimdTree_aabbOverlaps_hknpCollisionQueryCollector_hkAabb

// @f4 0x1416665c0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:250
namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hkcdStaticTree_DefaultTreeStorage6_hknpExternMeshShapeInternals_hkArray {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[48]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* fastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void fastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)fastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    fastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

struct hkAabb {
    __m128 min;
    __m128 max;
    __forceinline void set(__m128 a, __m128 b) { min = a; max = b; }
};

struct AabbNearMissWrap {
    void* query;
    uint64_t unk08;
    hkAabb aabb;
    hkAabb nearMiss;
};

extern "C" void hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_hknpExternMeshShape(const void* tree, DynamicStack& stack, AabbNearMissWrap& wrap);

// src: PC_PDB_2019 0x1416665c0
void aabbOverlapsNearMiss(const void* tree, const hkAabb& aabb, void* query, hkAabb& nearMissAabb) {
    AabbNearMissWrap masterQuery;
    masterQuery.query = query;
    masterQuery.aabb = aabb;
    masterQuery.nearMiss = nearMissAabb;
    {
        DynamicStack stack(64);
        hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_hknpExternMeshShape(tree, stack, masterQuery);
    }
    nearMissAabb.set(masterQuery.nearMiss.min, masterQuery.nearMiss.max);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hkcdStaticTree_DefaultTreeStorage6_hknpExternMeshShapeInternals_hkArray

// @f4 0x141666740  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:250
namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpExternMeshShape {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[48]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* fastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void fastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)fastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    fastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

struct hkAabb {
    __m128 min;
    __m128 max;
    __forceinline void set(__m128 a, __m128 b) { min = a; max = b; }
};

struct AabbNearMissWrap {
    void* query;
    uint64_t unk08;
    hkAabb aabb;
    hkAabb nearMiss;
};

extern "C" void hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_hknpExternMeshShape_2(const void* tree, DynamicStack& stack, AabbNearMissWrap& wrap);

// src: PC_PDB_2019 0x141666740
void aabbOverlapsNearMiss(const void* tree, const hkAabb& aabb, void* query, hkAabb& nearMissAabb) {
    AabbNearMissWrap masterQuery;
    masterQuery.query = query;
    masterQuery.aabb = aabb;
    masterQuery.nearMiss = nearMissAabb;
    {
        DynamicStack stack(64);
        hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_hknpExternMeshShape_2(tree, stack, masterQuery);
    }
    nearMissAabb.set(masterQuery.nearMiss.min, masterQuery.nearMiss.max);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpExternMeshShape

// @f4 0x1416668c0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:240
namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpExternMeshShape {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[48]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* fastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void fastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)fastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    fastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct AabbWrap {
    void* query;
    uint64_t unk08;
    hkAabb aabb;
};

extern "C" void hkcdTreeQueries_unary_DefaultTreeStorage6_hknpExternMeshShapeInternals_hkArray(const void* tree, DynamicStack& stack, AabbWrap& wrap);

// src: PC_PDB_2019 0x1416668c0
void aabbOverlaps(const void* tree, const hkAabb& aabb, void* query) {
    AabbWrap masterQuery;
    masterQuery.query = query;
    masterQuery.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_DefaultTreeStorage6_hknpExternMeshShapeInternals_hkArray(tree, stack, masterQuery);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpExternMeshShape

// @f4 0x141666a00  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:240
namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpExternMeshShape_2 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[48]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* fastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void fastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)fastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    fastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct AabbWrap {
    void* query;
    uint64_t unk08;
    hkAabb aabb;
};

extern "C" void hkcdTreeQueries_unary_DefaultTreeStorage6_hknpExternMeshShapeInternals_hknpCollisionQueryCollector(const void* tree, DynamicStack& stack, AabbWrap& wrap);

// src: PC_PDB_2019 0x141666a00
void aabbOverlaps(const void* tree, const hkAabb& aabb, void* query) {
    AabbWrap masterQuery;
    masterQuery.query = query;
    masterQuery.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_DefaultTreeStorage6_hknpExternMeshShapeInternals_hknpCollisionQueryCollector(tree, stack, masterQuery);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpExternMeshShape_2

// @f4 0x1416684f0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:718
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Internal_hknpExternMeshShape {
// The game's Havok build has no copy constructor in its vector class.
// Q14: kept for the bytes; 13519 B with it (exact), 13509 B without it with 12072 bytes differing
#define HK_DISABLE_MATH_CONSTRUCTORS

// Tables the shared map does not name; the PDB's names stand beside them.
extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];       // hkcdSimdTreeUtils::Tables: how many bits are set in a four-lane mask
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[33];  // the leading bits of a shape key, by the number of bits in use

class hknpShape;
class hknpWorld;
struct hknpBodyIdPair;
class hknpTriangleShape;
class hknpExternMeshShapeData;
class hknpCollisionQueryDispatcherBase;
struct hknpShapeKeyMask;

// src: PDB 1.10.155
struct hknpCollisionQueryType
{
	enum Enum
	{
		UNDEFINED = 0,
		RAY_CAST = 1,
		SHAPE_CAST = 2,
		POINT_QUERY = 3,
		GET_CLOSEST_POINTS = 4,
		QUERY_AABB = 5
	};
};

// src: PDB 1.10.155 (struct and members)
struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
	// Q14: forced inline, kept for the bytes; 13519 B with it (exact), 13519 B with plain inline with 103 bytes differing
	__forceinline hknpMaterialId() {}
	// Q14: the member is assigned from the handle's value, kept for the bytes; 13519 B with it (exact), 13307 B built through the base constructor with 12060 bytes differing
	hknpMaterialId(const hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>& b) { m_value = b.valueUnchecked(); }
};

// src: PDB 1.10.155 (struct and members)
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
	enum Preset { INVALID = 0x7fffffff, PRESET_WORLD = 0, NUM_PRESETS = 1 };

	hknpBodyId() {}
	hknpBodyId(Preset p) { m_value = p; }
	// Q14: the member is assigned from the handle's value, kept for the bytes; 13519 B with it (exact), 13407 B built through the base constructor with 12053 bytes differing
	hknpBodyId(const hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>& b) { m_value = b.valueUnchecked(); }
};

// src: PDB 1.10.155
struct hknpMotionId : public hkHandle<hkUint32, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};

// src: PDB 1.10.155
struct hknpBodyQualityId : public hkHandle<hkUint8, 0xff, struct hknpBodyQualityIdBaseDiscriminant> {};

// src: PDB 1.10.155
struct hknpCollisionFlags : public hkFlags<void, int> {};

// src: PDB 1.10.155 (class and members)
class hknpBody
{
public:
	enum SpuFlagsEnum { FORCE_NARROW_PHASE_PPU = 1 };

	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	hkUint32 m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	hkUint32 m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	hkUint8 m_timAngle;
	hkUint16 m_maxTimDistance;
	hkUint16 m_maxContactDistance;
	hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<SpuFlagsEnum, hkUint8> m_spuFlags;
	hkUint8 m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	hkUint64 m_userData;
};

// src: PDB 1.10.155 (struct and members)
struct hknpQueryFilterData
{
	hknpQueryFilterData()
	{
		m_materialId = hknpMaterialId::invalid();
		m_collisionFilterInfo = 0;
		m_userData = 0;
	}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeKeyPath
{
	hkUint32 makeKey(hkUint32 subkey, int sizeInBits) const
	{
		const int size = m_size + sizeInBits;
		// Q14: the old key is masked before the new one is shifted, kept for the bytes; 13519 B with it (exact), 13507 B the other way round with 6330 bytes differing
		hkUint32 maskedOldKey = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
		hkUint32 shiftedSubkey = ((subkey + 1) << (8 * sizeof(hkUint32) - size)) - 1;
		return shiftedSubkey | maskedOldKey;
	}
	hkUint32 getKey() const { return m_key; }

	hkUint32 m_key;
	int m_size;
};

// src: PDB 1.10.155 (class and members)
// Q14: 16-byte alignment gives the PDB's size of 0x30, kept for the bytes; 13519 B with it (exact), 13519 B without it with 12 bytes differing
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
	hkUint8 getNumShapeKeyBits() const { return m_numShapeKeyBits; }

	hkUint16 m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	hkRefCountedProperties* m_properties;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4 m_shapeScale;
	hkVector4 m_shapeScaleOffset;
};

// src: PDB 1.10.155 (class and members)
class hknpCollisionFilter : public hkReferencedObject
{
public:
	// src: PDB 1.10.155 (struct and members)
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		const hknpBody* m_body;
		const hknpShape* m_rootShape;
		const hknpShape* m_parentShape;
		hkUint32 m_shapeKey;
		const hknpShape* m_shape;
	};

	virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hkUint8 layerIndex) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData, const hknpBody& body) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;

	hkUint8 m_type;
};

// src: PDB 1.10.155 (class and members)
class hknpShapeTagCodec : public hkReferencedObject
{
public:
	virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* rootShape, hknpQueryFilterData* filterDataOut) const;
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* rootShape,
		const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape, hknpQueryFilterData* decodedDataOut) const = 0;

	hkUint8 m_type;
};

// src: PDB 1.10.155 (class and members)
class hknpExternMeshShapeGeometry : public hkReferencedObject
{
public:
	virtual int getNumTriangles() const = 0;
	virtual void getTriangleVertices(int index, hkVector4* verticesOut) const = 0;
	virtual hkUint16 getTriangleShapeTag(int index) const = 0;
	virtual bool isMutable() const;
};

// src: PDB 1.10.155 (class and members, with the PDB's spelling)
template <typename ValueT>
class hknpSparseCompactMap
{
public:
	hkUint32 m_secondaryKeyMask;
	hkUint32 m_sencondaryKeyBits;
	hkArray<ValueT> m_primaryKeyToIndex;
	hkArray<ValueT> m_valueAndSecondaryKeys;
};

// src: PDB 1.10.155 (class and members)
class hknpCompositeShape : public hknpShape
{
public:
	hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
	hkUint32 m_shapeTagCodecInfo;
};

// src: PDB 1.10.155 (class and members)
class hknpExternMeshShape : public hknpCompositeShape
{
public:
	const hknpExternMeshShapeGeometry* getGeometry() const { return m_geometry; }

	const hknpExternMeshShapeGeometry* m_geometry;
	const hknpExternMeshShapeData* m_boundingVolumeData;
};

// src: PDB 1.10.155 (struct and members)
struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	hkUint32 m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (struct and members)
struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkUint8 m_levelOfDetail;
};

// src: PDB 1.10.155 (struct and members)
struct hknpAabbQuery : public hknpCollisionQuery
{
	hkAabb m_aabb;
};

// src: PDB 1.10.155 (struct and members)
struct hknpCollisionResult
{
	// src: PDB 1.10.155 (struct and members)
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hkUint32> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	// Q14: forced inline, kept for the bytes; 13519 B with it (exact), 10735 B with plain inline with 10304 bytes differing
	__forceinline hknpCollisionResult() { clear(); }

	// Q14: forced inline, kept for the bytes; 13519 B with it (exact), 10735 B with plain inline with 10304 bytes differing
	__forceinline void clear()
	{
		m_queryType = hknpCollisionQueryType::UNDEFINED;

		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;

		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;

		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;

		m_hitResult = 0;
	}

	hkVector4 m_position;
	hkVector4 m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

// src: PDB 1.10.155 (class and members)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	virtual void reset() = 0;
	virtual void addHit(const hknpCollisionResult& hit) = 0;
	virtual bool hasHit() const = 0;
	virtual int getNumHits() const = 0;
	virtual const hknpCollisionResult* getHits() const = 0;

	int m_hints;
	hkSimdReal m_earlyOutThreshold;
};

// src: PDB 1.10.155 (struct and members)
struct hknpAabbQueryUtil
{
	// Q14: forced inline, kept for the bytes; 13519 B with it (exact), 9022 B with plain inline with 8667 bytes differing
	// Q14: __restrict here and on the helpers below is part of the names of the game's copies; no byte depends on these
	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody, hkUint32 targetShapeKey, hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult result;
		result.m_queryType = hknpCollisionQueryType::QUERY_AABB;
		result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id : hknpBodyId::INVALID;
		result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId::INVALID;
		result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
		collector->addHit(result);
	}

	// Q14: forced inline, kept for the bytes; 13519 B with it (exact), 9261 B with plain inline with 8899 bytes differing
	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryShapeFilterData, const hknpBody* __restrict targetBody,
		hkUint32 targetShapeKey, const hknpQueryFilterData& targetShapeFilterData, hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult result;
		result.m_queryType = hknpCollisionQueryType::QUERY_AABB;
		result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id : hknpBodyId::INVALID;
		result.m_queryBodyInfo.m_shapeMaterialId = queryShapeFilterData.m_materialId;
		result.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryShapeFilterData.m_collisionFilterInfo;
		result.m_queryBodyInfo.m_shapeUserData = queryShapeFilterData.m_userData;
		result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId::INVALID;
		result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
		result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
		result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
		result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
		collector->addHit(result);
	}
};

namespace hknpExternMeshShapeInternals
{
	// src: PDB 1.10.155 (struct and members)
	struct BaseQuery
	{
		const hknpExternMeshShape* m_targetShape;
	};

	// src: PDB 1.10.155 (struct and members)
	template <typename ResultsT>
	struct AabbOverlaps : public BaseQuery
	{
		// Q14: forced inline, kept for the bytes; 13519 B with it (exact), 1728 B with plain inline with 1677 bytes differing
		__forceinline hkUint32 processLeaf(int leafShapeKey)
		{
			hkUint32 targetShapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(leafShapeKey, m_targetShape->getNumShapeKeyBits());

			if (m_queryContext->m_shapeTagCodec)
			{
				// The mesh has shape tags: decode the triangle's own filter data, then ask the collision filter.
				hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
				// Q14: the shape tag and its use have a block of their own, kept for the bytes; 13519 B with it (exact), 13409 B without it with 7272 bytes differing
				{
					hkUint16 targetShapeTag = m_targetShape->getGeometry()->getTriangleShapeTag(leafShapeKey);

					m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape,
						m_targetShape, targetShapeKey, 0, &targetChildShapeFilterData);
				}

				if (m_query->m_filter)
				{
					hknpCollisionFilter::FilterInput shapeFilterInputA;
					shapeFilterInputA.m_filterData = m_query->m_filterData;
					shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
					shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
					shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
					shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
					shapeFilterInputA.m_shape = 0;

					hknpCollisionFilter::FilterInput shapeFilterInputB;
					shapeFilterInputB.m_filterData = targetChildShapeFilterData;
					shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
					shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
					shapeFilterInputB.m_parentShape = m_targetShape;
					shapeFilterInputB.m_shapeKey = targetShapeKey;
					shapeFilterInputB.m_shape = 0;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, shapeFilterInputA, shapeFilterInputB))
					{
						return 1;
					}
				}

				hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_query->m_filterData, m_targetShapeInfo->m_body, targetShapeKey, targetChildShapeFilterData, m_collector);
			}
			else
			{
				hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_collector);
			}

			return 1;
		}

		// Q14: forced inline, kept for the bytes; 13519 B with it (exact), 1728 B with plain inline with 1676 bytes differing
		__forceinline void processSimdTreeLeaf(hkUint32 leafData)
		{
			processLeaf((int)leafData);
		}

		// Q14: forced inline, kept for the bytes; 13519 B with it (exact), 1621 B with plain inline with 1561 bytes differing
		__forceinline void processSimdTreeLeaves(const hkIntVector& leavesData, int numLeaves)
		{
			switch (numLeaves)
			{
				// every case also handles the ones below it
				case 4: processSimdTreeLeaf(leavesData.getU32<3>());
				case 3: processSimdTreeLeaf(leavesData.getU32<2>());
				case 2: processSimdTreeLeaf(leavesData.getU32<1>());
				case 1: processSimdTreeLeaf(leavesData.getU32<0>());
				default: break;
			}
		}

		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		ResultsT* m_collector;
	};
}

// src: PDB 1.10.155 (struct and members)
struct hkcdFourAabb
{
	hkVector4 m_lx, m_hx;
	hkVector4 m_ly, m_hy;
	hkVector4 m_lz, m_hz;
};

// src: PDB 1.10.155 (struct and members)
struct hkcdSimdTree : public hkBaseObject
{
	// src: PDB 1.10.155 (struct and members)
	struct TransposedAabb : public hkcdFourAabb {};

	// src: PDB 1.10.155 (struct and members)
	struct Node : public hkcdFourAabb
	{
		hkUint32 m_data[4];
	};

	hkArray<Node> m_nodes;
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkVectorSort.h
struct hkVectorSort
{
	template <hkMathSortDir kDirection>
	static hkVector4Comparison vectorCompareT(hkVector4Parameter a, hkVector4Parameter b)
	{
		return (kDirection == HK_SORT_ASCENDING) ? a.less(b) : b.less(a);
	}

	// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkVectorSort.inl
	// Q14: forced inline, kept for the bytes; 13519 B with it (exact), 10824 B with plain inline with 10391 bytes differing
	template <hkMathSortDir kDirection, typename KeyT, typename ValueT>
	static __forceinline void sort(const KeyT& keys, const ValueT& values, KeyT* __restrict keysOut, ValueT* __restrict valuesOut)
	{
		// Compare exchange [XY,ZW]
		ValueT yxwz_v; yxwz_v.template setPermutation<hkVectorPermutation::YXWZ>(values);
		KeyT yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(keys);
		KeyT yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(keys);
		KeyT xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(keys);

		hkVector4Comparison swapPairs = vectorCompareT<kDirection>(yyww, xxzz);

		KeyT k1; k1.setSelect(swapPairs, yxwz_k, keys);
		ValueT v1; v1.setSelect(swapPairs, yxwz_v, values);

		// Compare exchange [XZ,YW]
		ValueT zwxy_v; zwxy_v.template setPermutation<hkVectorPermutation::ZWXY>(v1);
		KeyT zwxy_k; zwxy_k.template setPermutation<hkVectorPermutation::ZWXY>(k1);
		KeyT zwzw; zwzw.template setPermutation<hkVectorPermutation::ZWZW>(k1);
		KeyT xyxy; xyxy.template setPermutation<hkVectorPermutation::XYXY>(k1);

		hkVector4Comparison swapHalves = vectorCompareT<kDirection>(zwzw, xyxy);

		KeyT k2; k2.setSelect(swapHalves, zwxy_k, k1);
		ValueT v2; v2.setSelect(swapHalves, zwxy_v, v1);

		// Compare exchange [YZ]
		ValueT xzyw_v; xzyw_v.template setPermutation<hkVectorPermutation::XZYW>(v2);
		KeyT xzyw_k; xzyw_k.template setPermutation<hkVectorPermutation::XZYW>(k2);
		KeyT xzzw; xzzw.template setPermutation<hkVectorPermutation::XZZW>(k2);
		KeyT xyyw; xyyw.template setPermutation<hkVectorPermutation::XYYW>(k2);

		hkVector4Comparison swapMiddle = vectorCompareT<kDirection>(xzzw, xyyw);

		KeyT k3; k3.setSelect(swapMiddle, xzyw_k, k2);
		ValueT v3; v3.setSelect(swapMiddle, xzyw_v, v2);

		// Store results.
		*keysOut = k3;
		*valuesOut = v3;
	}
};

namespace hkcdSimdTreeUtils
{
	// src: PDB 1.10.155
	inline hkVector4Comparison overlaps_aabb_1v4(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4Comparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4Comparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		hkVector4Comparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));

		hkVector4Comparison cxy; cxy.setAnd(cx, cy);
		hkVector4Comparison all; all.setAnd(cxy, cz);

		return all;
	}

	// src: PDB 1.10.155 (struct and members)
	struct CompactAndCount_GenericSimd
	{
		// Q14: forced inline, kept for the bytes; 13519 B with it (exact), 10518 B with plain inline with 10079 bytes differing
		static __forceinline int compactAndCount(hkVector4ComparisonParameter comp, const hkIntVector& vIn, hkIntVector* __restrict vOut)
		{
			hkVector4 keys = hkVector4::getConstant<HK_QUADREAL_8421>(); keys.zeroIfFalse(comp);
			hkVector4 sorted;
			hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vIn, &sorted, vOut);
			return hkcdSimdTreeUtils_Tables_g_maskToBitCount[comp.getMask()];
		}
	};

	// src: PDB 1.10.155 (struct and members)
	template <typename PackerT>
	struct processA_leaves
	{
		// Q14: forced inline, kept for the bytes; 13519 B with it (exact), 225 B with plain inline with 214 bytes differing
		template <typename QueryT>
		static __forceinline void process(const hkcdSimdTree::TransposedAabb& aabbT, const hkcdSimdTree::Node* nodes, const hkcdSimdTree::Node* node, QueryT& query, hkUint32* __restrict& stack)
		{
			hkIntVector data; data.load<4>(node->m_data);
			hkIntVector dataMasked; dataMasked.setShiftLeft32<31>(data);
			hkIntVector dataValues; dataValues.setShiftRight32<1>(data);

			hkVector4Comparison isInternal = dataMasked.equalZeroS32();
			hkVector4Comparison hits = overlaps_aabb_1v4(aabbT, *node);

			hkVector4Comparison validInternals; validInternals.setAnd(hits, isInternal);
			hkVector4Comparison validLeaves; validLeaves.setAndNot(hits, isInternal);

			// Children that are inner nodes go back on the stack.
			hkIntVector internalData;
			const int numInterals = PackerT::compactAndCount(validInternals, dataValues, &internalData);
			internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack);
			stack += numInterals;

			// Children that are leaves go to the query.
			hkIntVector leaves;
			const int count = PackerT::compactAndCount(validLeaves, dataValues, &leaves);
			query.processSimdTreeLeaves(leaves, count);
		}
	};

	// src: PDB 1.10.155 (struct and members)
	struct queryHasNoFlush
	{
		template <typename QueryT>
		static void flushIfNeeded(QueryT&) {}
	};

	template <typename PackerT, int kUnroll, int kMode, int kNearMiss, typename QueryT>
	void aabbOverlaps_Internal(const hkcdSimdTree::TransposedAabb& aabbT, const hkcdSimdTree::Node* nodes, QueryT& query, const hkUint32* stackBase, hkUint32* __restrict stack);

	// src: PC_PDB_2019 0x1416684f0
	// Q14: __restrict on the last parameter is part of the function's own name in the game, kept for the bytes; 13519 B with it (exact), 13509 B without it with 12054 bytes differing
	template <>
	void aabbOverlaps_Internal<CompactAndCount_GenericSimd, 1, 0, 0, hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >(
		const hkcdSimdTree::TransposedAabb& aabbT, const hkcdSimdTree::Node* nodes, hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>& query,
		const hkUint32* stackBase, hkUint32* __restrict stack)
	{
		hkUlong stackSize = hkUlong(stack - stackBase);
		if (stackSize)
		{
			// Two nodes per round while the stack holds two, then a single one.
			do
			{
				if (stackSize >= 2)
				{
					const hkcdSimdTree::Node* node0 = &nodes[stack[-2]];
					const hkcdSimdTree::Node* node1 = &nodes[stack[-1]];
					stack -= 2;
					processA_leaves<CompactAndCount_GenericSimd>::process(aabbT, nodes, node0, query, stack);
					processA_leaves<CompactAndCount_GenericSimd>::process(aabbT, nodes, node1, query, stack);
				}
				else
				{
					--stack;
					processA_leaves<CompactAndCount_GenericSimd>::process(aabbT, nodes, &nodes[*stack], query, stack);
				}
				stackSize = hkUlong(stack - stackBase);
				queryHasNoFlush::flushIfNeeded(query);
			} while (stackSize);
		}
	}
}
}   // namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Internal_hknpExternMeshShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14166cfe0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:718
namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Internal_CompactAndCount_SSE42_hknpExternMeshShapeInternals_hknpCollisionQueryCollector {
extern "C" {
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
    extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[32];
}

static __forceinline void decodeNodeData(const hkUint32* data, const hkIntVector& zero, hkIntVector& sh, hkVector4fComparison& isInt) {
    hkIntVector raw;
    raw.load<4>(data);
    sh.setShiftRight32<1>(raw);
    hkIntVector flag;
    flag.setShiftLeft32<31>(raw);
    isInt = flag.compareEqualS32(zero);
}
static __forceinline void splitOverlap(hkVector4fComparison ov, const hkVector4fComparison& isInt, hkVector4fComparison& ovInt, hkVector4fComparison& ovLeaf) {
    ovInt.setAnd(ov, isInt);
    ovLeaf.setAndNot(ov, isInt);
}
static __forceinline void storeIntVec(unsigned int* dst, hkIntVector v) {
    v.storeNotAligned<4>(dst);
}

struct hkcdSimdTree {
    struct Node {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkUint32 m_data[4];
    };
    struct TransposedAabb {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;

        __forceinline hkVector4fComparison overlaps_aabb_1v4(const hkcdSimdTree::Node& n) const {
            hkVector4fComparison oy, ox, oz;
            oy.setAnd(m_ly.lessEqual(n.m_hy), m_hy.greaterEqual(n.m_ly));
            ox.setAnd(m_lx.lessEqual(n.m_hx), n.m_lx.lessEqual(m_hx));
            oz.setAnd(m_lz.lessEqual(n.m_hz), n.m_lz.lessEqual(m_hz));
            oy.setAnd(oy, ox);
            oy.setAnd(oy, oz);
            return oy;
        }
    };
    void* m_alloc;
    const Node* m_nodes;
    int m_numNodes;
    int m_capacityAndFlags;
};

struct hknpBodyId {
    unsigned int m_serialAndIndex;
    __forceinline hknpBodyId() {}
    __forceinline explicit hknpBodyId(unsigned int v) : m_serialAndIndex(v) {}
};

struct hknpBody {
    unsigned char m_fields[0x60];
    hknpBodyId m_id;
};

struct hknpExternMeshShapeGeometry {
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void u3();
    virtual void u4();
    virtual void u5();
    virtual unsigned short getMaterialId(unsigned int leafIdx);
};

struct hknpExternMeshShape {
    unsigned char m_header[0x12];
    unsigned char m_numShapeKeyBits;
    unsigned char m_fields[0x4d];
    hknpExternMeshShapeGeometry* m_geometry;
};

struct hknpFilterInfo {
    void* m_unused;
    void* m_filter;
};

struct hknpCollisionFilterData {
    unsigned short m_materialId;
    unsigned short m_pad0;
    unsigned int m_collisionFilterInfo;
    unsigned long long m_userData;
};

struct hknpShapeTagCodec {
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void u3();
    virtual void u4();
    virtual void filter(unsigned short matId, int queryType, const hknpBody* body, const void* rootShape, const void* leafShape, unsigned int shapeKey, void* unused, hknpCollisionFilterData* outData);
};

struct hknpFilterInput {
    unsigned short m_materialId;
    unsigned short m_pad0;
    unsigned int m_collisionFilterInfo;
    unsigned long long m_userData;
    const hknpBody* m_body;
    const void* m_rootShape;
    const void* m_leafShape;
    unsigned int m_shapeKey;
    unsigned int m_pad1;
    void* m_extra;
    __forceinline hknpFilterInput() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};

struct hknpCollisionFilter {
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void u3();
    virtual void u4();
    virtual bool isCollisionEnabled(int queryType, bool flag, const hknpFilterInput* a, const hknpFilterInput* b);
};

struct hknpCollisionFilterContext {
    hknpCollisionFilter* m_filter;
    unsigned short m_materialId;
    unsigned short m_pad0;
    unsigned int m_collisionFilterInfo;
    unsigned long long m_userData;
};

struct hknpQueryTarget {
    const hknpBody* m_body;
    const void* m_rootShape;
    const void* m_leafShape;
    unsigned int m_key;
    int m_usedBits;
};

struct hknpCollisionResult {
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    unsigned int m_pad0;
    hknpBodyId m_queryBodyId;
    unsigned short m_queryMatId;
    unsigned short m_pad1;
    unsigned int m_queryShapeKey;
    unsigned int m_queryFilterInfo;
    unsigned long long m_queryUserData;
    hknpBodyId m_hitBodyId;
    unsigned short m_hitMatId;
    unsigned short m_pad2;
    unsigned int m_hitShapeKey;
    unsigned int m_hitFilterInfo;
    unsigned long long m_hitUserData;
    unsigned long long m_queryType;

    __forceinline hknpCollisionResult() {
        m_position.m_quad = _mm_setzero_ps();
        m_normal.m_quad = _mm_setzero_ps();
    }
};

class hknpCollisionQueryCollector {
public:
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void addHit(const hknpCollisionResult& result);
};

namespace hknpExternMeshShapeInternals {
    template <typename COLLECTOR>
    struct AabbOverlaps {
        const hknpExternMeshShape* m_shape;
        const hknpFilterInfo* m_filterInfo;
        const hknpCollisionFilterContext* m_collisionFilter;
        const hknpQueryTarget* m_queryTarget;
        const hknpQueryTarget* m_hitTarget;
        hknpShapeTagCodec* m_materialFilter;
        const hknpCollisionFilterData* m_defaultFilterData;
        COLLECTOR* m_collector;

        static __forceinline hknpBodyId getBodyId(const hknpBody* body) {
            return body ? body->m_id : hknpBodyId(0x7fffffffu);
        }

        static __forceinline unsigned int composeShapeKeySizeof(unsigned int baseKey, int usedBits, unsigned int leafIdx, unsigned char numBits) {
            unsigned int totalBits = (unsigned int)numBits + (unsigned int)usedBits;
            return (((leafIdx + 1u) << ((sizeof(unsigned int) * 8) - (totalBits & 0xffu))) - 1u) | (baseKey & hknpShapeKeyPath_usedBitsMaskTable[usedBits]);
        }

        __forceinline void emitFilteredHit(
            const hknpQueryTarget* hitTgt,
            const hknpCollisionFilterContext* cf2,
            COLLECTOR* col,
            const hknpCollisionFilterData& fdata,
            unsigned int shapeKey)
        {
            hknpCollisionResult res;
            const hknpBody* hitBody = hitTgt->m_body;
            res.m_fraction = 3.40282e38f;
            const hknpBody* queryBody = m_queryTarget->m_body;
            res.m_queryShapeKey = 0xffffffffu;
            res.m_queryType = 5;
            res.m_queryBodyId = getBodyId(queryBody);
            res.m_queryMatId = cf2->m_materialId;
            res.m_queryFilterInfo = cf2->m_collisionFilterInfo;
            res.m_queryUserData = cf2->m_userData;
            res.m_hitBodyId = getBodyId(hitBody);
            res.m_hitMatId = fdata.m_materialId;
            res.m_hitFilterInfo = fdata.m_collisionFilterInfo;
            res.m_hitUserData = fdata.m_userData;
            res.m_hitShapeKey = shapeKey;
            col->addHit(res);
        }

        static __forceinline void emitUnfilteredBody(
            COLLECTOR* col,
            const hknpBody* hitBody,
            const hknpQueryTarget* qTgt,
            unsigned int shapeKey)
        {
            hknpCollisionResult res;
            const hknpBody* queryBody = qTgt->m_body;
            res.m_fraction = 3.40282e38f;
            res.m_queryShapeKey = 0xffffffffu;
            res.m_queryMatId = 0xffff;
            res.m_queryFilterInfo = 0;
            res.m_queryUserData = 0;
            res.m_hitMatId = 0xffff;
            res.m_hitFilterInfo = 0;
            res.m_hitUserData = 0;
            res.m_queryType = 5;
            res.m_queryBodyId = getBodyId(queryBody);
            res.m_hitBodyId = getBodyId(hitBody);
            res.m_hitShapeKey = shapeKey;
            col->addHit(res);
        }

        __forceinline void processLeaf(unsigned int leafIdx) {            unsigned int shapeKey = composeShapeKeySizeof(m_hitTarget->m_key, m_hitTarget->m_usedBits, leafIdx, m_shape->m_numShapeKeyBits);

            if (m_filterInfo->m_filter != 0) {
                hknpCollisionFilterData fdata = *m_defaultFilterData;
                unsigned short matId = m_shape->m_geometry->getMaterialId(leafIdx);
                m_materialFilter->filter(matId, 5, m_hitTarget->m_body, m_hitTarget->m_rootShape, m_shape, shapeKey, 0, &fdata);

                if (m_collisionFilter->m_filter != 0) {
                    hknpFilterInput inA;
                    const hknpCollisionFilterContext* cf = m_collisionFilter;
                    inA.m_materialId = cf->m_materialId;
                    inA.m_collisionFilterInfo = cf->m_collisionFilterInfo;
                    inA.m_userData = cf->m_userData;
                    inA.m_body = m_queryTarget->m_body;
                    inA.m_rootShape = m_queryTarget->m_rootShape;
                    inA.m_leafShape = m_queryTarget->m_leafShape;
                    inA.m_shapeKey = m_queryTarget->m_key;
                    inA.m_extra = 0;

                    hknpFilterInput inB;
                    inB.m_materialId = fdata.m_materialId;
                    inB.m_collisionFilterInfo = fdata.m_collisionFilterInfo;
                    inB.m_userData = fdata.m_userData;
                    inB.m_body = m_hitTarget->m_body;
                    inB.m_rootShape = m_hitTarget->m_rootShape;
                    inB.m_leafShape = m_shape;
                    inB.m_shapeKey = shapeKey;
                    inB.m_extra = 0;

                    if (!m_collisionFilter->m_filter->isCollisionEnabled(5, true, &inA, &inB)) {
                        return;
                    }
                }

                emitFilteredHit(m_hitTarget, m_collisionFilter, m_collector, fdata, shapeKey);
            } else {
                emitUnfilteredBody(m_collector, m_hitTarget->m_body, m_queryTarget, shapeKey);
            }
        }
    };
}

namespace hkcdSimdTreeUtils {
    struct CompactAndCount_SSE42 {
        static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector& valsOut) {
            int m = mask.getMask();
            int cnt = (int)_mm_popcnt_u32((unsigned int)m);
            valsOut.m_quad = _mm_shuffle_epi8(vals.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);
            return cnt;
        }
    };

    template <typename QUERY>
    static __forceinline void emitLeaves(QUERY& query, const hkIntVector& leafIds, int nLeaf) {
        switch (nLeaf) {
            case 4: query.processLeaf((unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(leafIds.m_quad, 0xff)));
            case 3: query.processLeaf((unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(leafIds.m_quad, 0xaa)));
            case 2: query.processLeaf((unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(leafIds.m_quad, 0x55)));
            case 1: query.processLeaf((unsigned int)_mm_cvtsi128_si32(leafIds.m_quad));
            default: break;
        }
    }

    template <typename COMPACT, int UNROLL2, int B1, int B2, typename QUERY>
    void aabbOverlaps_Internal(
        const hkcdSimdTree::TransposedAabb& aabb,
        const hkcdSimdTree::Node* nodes,
        QUERY& query,
        const unsigned int* stack,
        unsigned int* __restrict top);

    // src: PC_PDB_2019 0x14166cfe0
    template <>
    void aabbOverlaps_Internal<CompactAndCount_SSE42, 1, 0, 0, hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >(
        const hkcdSimdTree::TransposedAabb& aabb,
        const hkcdSimdTree::Node* nodes,
        hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>& query,
        const unsigned int* stack,
        unsigned int* __restrict top)
    {
        long long count = top - stack;
        if (count != 0) {
            do {
                hkIntVector zero;
                zero.setZero();
                if ((unsigned long long)count >= 2) {
                    const hkcdSimdTree::Node& n0 = nodes[top[-2]];
                    const hkcdSimdTree::Node& n1 = nodes[top[-1]];

                    hkIntVector sh0;
                    hkVector4fComparison isInt0;
                    decodeNodeData(n0.m_data, zero, sh0, isInt0);
                    hkVector4fComparison ov0 = aabb.overlaps_aabb_1v4(n0);
                    hkVector4fComparison ovInt0, ovLeaf0;
                    splitOverlap(ov0, isInt0, ovInt0, ovLeaf0);
                    hkIntVector intIds0;
                    int nInt0 = CompactAndCount_SSE42::compactAndCount(ovInt0, sh0, intIds0);
                    storeIntVec(top - 2, intIds0);
                    top = (top + nInt0) - 2;
                    hkIntVector leafIds0;
                    int nLeaf0 = CompactAndCount_SSE42::compactAndCount(ovLeaf0, sh0, leafIds0);
                    emitLeaves(query, leafIds0, nLeaf0);

                    hkIntVector sh1;
                    hkVector4fComparison isInt1;
                    decodeNodeData(n1.m_data, zero, sh1, isInt1);
                    hkVector4fComparison ov1 = aabb.overlaps_aabb_1v4(n1);
                    hkVector4fComparison ovInt1, ovLeaf1;
                    splitOverlap(ov1, isInt1, ovInt1, ovLeaf1);
                    hkIntVector intIds1;
                    int nInt1 = CompactAndCount_SSE42::compactAndCount(ovInt1, sh1, intIds1);
                    storeIntVec(top, intIds1);
                    top += nInt1;
                    hkIntVector leafIds1;
                    int nLeaf1 = CompactAndCount_SSE42::compactAndCount(ovLeaf1, sh1, leafIds1);
                    emitLeaves(query, leafIds1, nLeaf1);
                } else {
                    const hkcdSimdTree::Node& n0 = nodes[*--top];
                    hkIntVector sh0;
                    hkVector4fComparison isInt0;
                    decodeNodeData(n0.m_data, zero, sh0, isInt0);
                    hkVector4fComparison ov0 = aabb.overlaps_aabb_1v4(n0);
                    hkVector4fComparison ovInt0, ovLeaf0;
                    splitOverlap(ov0, isInt0, ovInt0, ovLeaf0);
                    hkIntVector intIds0;
                    int nInt0 = CompactAndCount_SSE42::compactAndCount(ovInt0, sh0, intIds0);
                    storeIntVec(top, intIds0);
                    top += nInt0;
                    hkIntVector leafIds0;
                    int nLeaf0 = CompactAndCount_SSE42::compactAndCount(ovLeaf0, sh0, leafIds0);
                    emitLeaves(query, leafIds0, nLeaf0);
                }
                count = top - stack;
            } while (count != 0);
        }
    }
}
}   // namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Internal_CompactAndCount_SSE42_hknpExternMeshShapeInternals_hknpCollisionQueryCollector

// @f4 0x14167a690  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:123
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_call_AabbCastWrapperExternal_hknpExternMeshShapeInternals {
// src: PC_PDB_2019 0x14167a690
// ref: Havok 2014.1 treequeries (hkcdtreequeriesinternals.inl AabbCastWrapperExternal::processChildren), hkcdIntersectRayAabb
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpCollisionQueryCollector
{
    void* vfptr;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct ShapeCastQueryUnscaled
{
    unsigned char pad[0x88];
    hknpCollisionQueryCollector* m_collector;
};

struct AabbCastWrapperExternal
{
    ShapeCastQueryUnscaled* m_query;
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    int m_selectResult;
};

struct NodeContext
{
    hkAabb m_aabb;
    int m_index;
    int pad[3];
    const void* m_node;
};

// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-39 (hkcdRayDirectionAabbIntersect), :59-75 (hkcdIntersectRayAabb); copied as plain inline (SDK marks them HK_FORCE_INLINE; not forced here, no SDK #include)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkVector4f dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;   dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, (hkSimdFloat32::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

int hkcdTreeQueries_IfProcessChildren_call_hknpExternMeshShapeInternals(AabbCastWrapperExternal& q, const NodeContext* c)
{
    hkAabb e0, e1;
    e0.m_min.setSub(c[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(c[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(c[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(c[1].m_aabb.m_max, q.m_halfExtent);

    hkSimdFloat32 fraction0 = q.m_query->m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query->m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_AabbCastWrapperExternal_hknpExternMeshShapeInternals
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14167a7e0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:123
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpExternMeshShapeInternals_hkArray {
struct NodeCtx {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx& ctx);
};

// src: PC_PDB_2019 0x14167a7e0
int Query::Call(const NodeCtx& c) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(c.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(c.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpExternMeshShapeInternals_hkArray

// @f4 0x14167a8d0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:123
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpExternMeshShapeInternals_hknpCollisionQueryCollector {
struct NodeCtx {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx& ctx);
};

// src: PC_PDB_2019 0x14167a8d0
int Query::Call(const NodeCtx& c) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(c.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(c.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpExternMeshShapeInternals_hknpCollisionQueryCollector

// @f4 0x14167aeb0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:132
namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpExternMeshShape {
struct NodeCtx {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    hkBool32 Check(const hkAabb& box) {
        return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(box, smallestNonHitAabb);
    }

    int Call(NodeCtx& ctx);
};

// src: PC_PDB_2019 0x14167aeb0
int Query::Call(NodeCtx& children) {
    hkBool32 h0 = Check(children.child0);
    hkBool32 h1 = Check(children.child1);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpExternMeshShape

// @f4 0x14167af90  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:132
namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpExternMeshShape_2 {
struct NodeCtx {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    hkBool32 Check(const hkAabb& box) {
        return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(box, smallestNonHitAabb);
    }

    int Call(NodeCtx& ctx);
};

// src: PC_PDB_2019 0x14167af90
int Query::Call(NodeCtx& children) {
    hkBool32 h0 = Check(children.child0);
    hkBool32 h1 = Check(children.child1);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpExternMeshShape_2

// @f4 0x14167b1e0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpExternMeshShapeInternals_ShapeCastQueryUnscaled {
// twin propagate: copied from matched 0x14167a690 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x14167a690
// ref: Havok 2014.1 treequeries (hkcdtreequeriesinternals.inl AabbCastWrapperExternal::processChildren), hkcdIntersectRayAabb
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpCollisionQueryCollector
{
    void* vfptr;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct ShapeCastQueryUnscaled
{
    unsigned char pad[0x88];
    hknpCollisionQueryCollector* m_collector;
};

struct AabbCastWrapperExternal
{
    ShapeCastQueryUnscaled* m_query;
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    int m_selectResult;
};

struct NodeContext
{
    hkAabb m_aabb;
    int m_index;
    int pad[3];
    const void* m_node;
};

// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-39 (hkcdRayDirectionAabbIntersect), :59-75 (hkcdIntersectRayAabb); copied as plain inline (SDK marks them HK_FORCE_INLINE; not forced here, no SDK #include)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkVector4f dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;   dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, (hkSimdFloat32::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

int hkcdTreeQueries_IfProcessChildren_Member_call_hknpExternMeshShapeInternals(AabbCastWrapperExternal& q, const NodeContext* children)
{
    hkAabb e0, e1;
    e0.m_min.setSub(children[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(children[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(children[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(children[1].m_aabb.m_max, q.m_halfExtent);

    hkSimdFloat32 fraction0 = q.m_query->m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query->m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpExternMeshShapeInternals_ShapeCastQueryUnscaled
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14167b330  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpExternMeshShapeInternals_RayCastQuery {
// src: PC_PDB_2019 0x14167b330
// hkcdTreeQueries<Dynamic,64,0>::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0>>
// ::processChildren, reached through IfProcessChildren<...>::call / ::Member::call (all forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

namespace hknpExternMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x30) is read here.
    struct RayCastQuery
    {
        hkUint8 m_pad0[0x30];
        hknpCollisionQueryCollector* m_collector;
    };
}

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class Codec3Axis6;

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };


    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6>
    {
    };
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct RayCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            const hkSimdReal& earlyOut = this->m_query->m_collector->m_earlyOutHitFraction;
            hkSimdReal entry0, entry1;
            hkVector4 tMax0, tMax1;
            hkcdRayAabbEntryStandIn(m_ray, children[0].m_aabb, entry0, tMax0);
            hkcdRayAabbEntryStandIn(m_ray, children[1].m_aabb, entry1, tMax1);
            hkSimdReal ex[2];
            ex[1].setMin(tMax1.horizontalMin<3>(), earlyOut);
            ex[0].setMin(tMax0.horizontalMin<3>(), earlyOut);
            const bool hit0 = entry0.isLessEqual(ex[0]);
            const bool hit1 = entry1.isLessEqual(ex[1]);
            const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
            if (result == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return result;
        }

        hkcdRay m_ray;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery> RayCastWrapperExt;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext6;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<RayCastWrapperExt, hkcdStaticTree::DefaultTreeStorage6>::Member::call<NodeContext6>(
    RayCastWrapperExt& q, const NodeContext6* c)
{
    return q.processChildren<hkcdStaticTree::DefaultTreeStorage6>(c);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpExternMeshShapeInternals_RayCastQuery
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14167b440  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpExternMeshShapeInternals_ShapeCastQueryScaled {
// Port of the matched Compressed-mesh sibling 0x1415957b0 (itself built on an earlier contributor draft and a prior
// breakthrough: one exit fraction variable reused for both children, second early-out read into a local). Extern mesh
// query layout: collector at +0x88, ray at +0xa0.
// src: PC_PDB_2019 0x14167b440
// hkcdTreeQueries<Dynamic,64,0>::IfProcessChildren<...>::Member::call (processChildren forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS


// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;

    __forceinline const hkSimdReal& getEarlyOutHitFraction() const { return m_earlyOutHitFraction; }
};

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
}

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

class hkcdStaticTree
{
public:
    class Codec3Axis6;

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };

    class DefaultTreeStorage6 : public DynamicStorage6
    {
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };
};

namespace hknpExternMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x88) is read here.
    struct ShapeCastQueryBase
    {
        hkUint8 m_pad0[0x88];
        hknpCollisionQueryCollector* m_collector;
        hkUint8 m_pad90[0x10];
    };

    // Private stand-in: the scaled shape cast query (not full size); only the members read here are laid out.
    struct ShapeCastQueryScaled : public ShapeCastQueryBase
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children)
        {
            hkAabb local[2];
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[0].m_aabb, local[0]);
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[1].m_aabb, local[1]);
            hkAabb aabbs[2];
            aabbs[0].m_min.setSub(local[0].m_min, m_halfExtent);
            aabbs[0].m_max.setAdd(local[0].m_max, m_halfExtent);
            aabbs[1].m_min.setSub(local[1].m_min, m_halfExtent);
            aabbs[1].m_max.setAdd(local[1].m_max, m_halfExtent);

            hkSimdReal entry0, entry1;
            hkVector4 tMax0, tMax1;
            hkcdRayAabbEntryStandIn(m_ray, aabbs[0], entry0, tMax0);
            hkcdRayAabbEntryStandIn(m_ray, aabbs[1], entry1, tMax1);
            hkSimdReal exitFraction;
            exitFraction.setMin(tMax1.horizontalMin<3>(), m_collector->m_earlyOutHitFraction);
            const bool hit1 = entry1.isLessEqual(exitFraction) != 0;
            int mask = hit1 ? 2 : 0;
            const hkSimdReal early0 = m_collector->m_earlyOutHitFraction;
            exitFraction.setMin(tMax0.horizontalMin<3>(), early0);
            const bool hit0 = entry0.isLessEqual(exitFraction) != 0;
            mask |= (int)hit0;
            if (mask == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return mask;
        }

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
        hkTransformf m_targetToWorldWithScale;
        int m_selectResult;
    };
}

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<hknpExternMeshShapeInternals::ShapeCastQueryScaled, hkcdStaticTree::DefaultTreeStorage6>::Member::call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(
    hknpExternMeshShapeInternals::ShapeCastQueryScaled& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext* c)
{
    return q.processChildren<hkcdStaticTree::DefaultTreeStorage6>(c);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpExternMeshShapeInternals_ShapeCastQueryScaled
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14167c180  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_DynamicStorage32_SAHBin {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct Inner_14167c180b {
    uint32_t* data;
    uint32_t size;
    uint32_t capacity;
};

struct Item_14167c180b {
    Inner_14167c180b inner;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_destruct_DynamicStorage32_SAHBin(Item_14167c180b* t, uint32_t n)
{
    hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    int i = (int)n - 1;
    while (i >= 0) {
        Inner_14167c180b& item = t[i].inner;
        uint32_t capacity = item.capacity;
        item.size = 0;
        if ((int)capacity >= 0)
            allocator->unk20(item.data, (capacity & 0x3fffffff) * 4);
        item.data = 0;
        item.capacity = 0x80000000;
        --i;
    }
}
}   // namespace ns_hkArrayUtil_destruct_DynamicStorage32_SAHBin

// @f4 0x14167c200  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_DynamicStorage32_SAHTask {
// addr: 0x14005d530
// src: public symbol name, PC_PDB_2019 0x14005d530

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {
    };
    static hkMemoryAllocator& getAllocator();
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct hkArrayUint32 {
    uint32_t* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline ~hkArrayUint32()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator::getAllocator().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * 4);
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct MinMaxLevel {
    hkArrayUint32 m_minMaxData;
    uint16_t m_xRes;
    uint16_t m_zRes;
};

void hkArrayUtil_destruct_DynamicStorage32_SAHTask(MinMaxLevel* t, int n)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~MinMaxLevel();
}
}   // namespace ns_hkArrayUtil_destruct_DynamicStorage32_SAHTask

// @f4 0x14167c5c0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpExternMeshShape {
// src: PC_PDB_2019 0x14167c5c0

class hkVector4f {
public:
    __m128 m_quad;
    hkVector4f() {}
    hkVector4f(const hkVector4f& o) : m_quad(o.m_quad) {}
    hkVector4f& operator=(const hkVector4f& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& o) : m_real(o.m_real) {}
    hkSimdFloat32& operator=(const hkSimdFloat32& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf {
public:
    hkMatrix3f m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128i z = _mm_setzero_si128();
        __m128i s = _mm_insert_epi16(z, 0x8000, 1);
        __m128 c0 = t.m_rotation.m_col0.m_quad;
        __m128 c1 = t.m_rotation.m_col1.m_quad;
        __m128 c2 = t.m_rotation.m_col2.m_quad;
        __m128 r2 = _mm_unpackhi_ps(c0, c1);
        __m128 r0 = _mm_unpacklo_ps(c0, c1);
        __m128 row2 = _mm_shuffle_ps(r2, c2, _MM_SHUFFLE(3, 2, 1, 0));
        m_rotation.m_col2.m_quad = row2;
        __m128 row0 = _mm_movelh_ps(r0, c2);
        __m128 row1 = _mm_shuffle_ps(_mm_movehl_ps(row0, r0), c2, _MM_SHUFFLE(3, 1, 1, 0));
        m_rotation.m_col0.m_quad = row0;
        m_rotation.m_col1.m_quad = row1;
        __m128 negT = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(s, 0)), t.m_translation.m_quad);
        __m128 tx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 ty = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 tz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(ty, row1), _mm_mul_ps(tx, row0)), _mm_mul_ps(tz, row2));
    }
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

class hknpCollisionFilter;
struct hknpCollisionQuery {
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape;
class hknpBody;
class hknpTriangleShape;

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    const hknpShape* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody* m_body;
};

struct hknpShapeQueryInfo {
    uint8_t unk00[0x60];
};

class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32 m_earlyOutThreshold;

    hknpCollisionQueryCollector() {
        m_hints = 0;
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
    }
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    virtual void vf00();
    hknpCollisionQueryCollector* m_childCollector;

    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
};

extern "C" void hknpClosestPointFuncs_compoundVsShape_hknpExternMeshShape(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void swap(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void hknpClosestPointFuncs_getClosestPointsFlipped_hknpExternMeshShape(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    targetToQuery.setInverse(queryToTarget);

    hknpClosestPointsQuery flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    hknpClosestPointFuncs_compoundVsShape_hknpExternMeshShape(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        targetToQuery,
        !queryAndTargetSwapped,
        &flippedCollector);

    swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpExternMeshShape

// @f4 0x14167cad0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h:107
namespace ns_hkcdDynamicTree_AnisotropicMetric_metricSelect_CodecRawUint {
// src: Havok (hkBool32: zero = false, anything else = true)
typedef unsigned int hkBool32;

// src: Havok (hkSimdReal, SSE)
class hkSimdReal
{
public:
    __forceinline hkSimdReal operator*(const hkSimdReal& r) const { hkSimdReal s; s.m_real = _mm_mul_ps(m_real, r.m_real); return s; }
    __forceinline hkBool32 operator>(const hkSimdReal& r) const { return _mm_ucomigt_ss(m_real, r.m_real); }

    __m128 m_real;
};

// src: Havok (hkVector4f, SSE)
class hkVector4
{
public:
    __forceinline void setAdd(const hkVector4& a, const hkVector4& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4& a, const hkVector4& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }
    __forceinline void add(const hkVector4& a) { m_quad = _mm_add_ps(m_quad, a.m_quad); }
    __forceinline void sub(const hkVector4& a) { m_quad = _mm_sub_ps(m_quad, a.m_quad); }

    __forceinline hkSimdReal horizontalAdd() const
    {
        const __m128 x = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 y = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 z = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        hkSimdReal s;
        s.m_real = _mm_add_ps(_mm_add_ps(x, y), z);
        return s;
    }

    __forceinline hkSimdReal lengthSquared3() const
    {
        hkVector4 sq;
        sq.m_quad = _mm_mul_ps(m_quad, m_quad);
        return sq.horizontalAdd();
    }

    __m128 m_quad;
};

// src: Havok (hkAabb)
struct Aabb
{
    __forceinline void getCenter2(hkVector4& c) const { c.setAdd(m_min, m_max); }
    __forceinline void getExtents(hkVector4& e) const { e.setSub(m_max, m_min); }

    hkVector4 m_min;    // 00
    hkVector4 m_max;    // 10
};

// src: PC_PDB_2019 (hkcdDynamicTree)
struct hkcdDynamicTree
{
    // src: PC_PDB_2019 (hkcdDynamicTree::CodecRaw<T>: a plain box plus parent and children links)
    template <class T>
    struct CodecRaw
    {
        __forceinline void getAabb(Aabb& aabb) const { aabb = m_aabb; }

        Aabb m_aabb;    // 00
        T m_parent;              // 20
        T m_children[2];         // 28
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::CodecRawUint)
    struct CodecRawUint : CodecRaw<unsigned int>
    {
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::AnisotropicMetric)
    struct AnisotropicMetric
    {
        struct MetricData
        {
            hkVector4 m_center;    // 00
            hkVector4 m_extent;    // 10
        };

        template <class CODEC>
        int metricSelect(const MetricData& metricData, const CODEC* __restrict x, const CODEC* __restrict y) const;
    };
};

// src: PC_PDB_2019 0x14167cad0
// Picks the child whose box (grown by the query extent, weighted by its squared distance from the query centre)
// costs more: 1 for x, 0 for y.
template <class CODEC>
int hkcdDynamicTree::AnisotropicMetric::metricSelect(const MetricData& metricData, const CODEC* __restrict x, const CODEC* __restrict y) const
{
    Aabb xAabb; x->getAabb(xAabb);
    Aabb yAabb; y->getAabb(yAabb);

    hkVector4 cx; xAabb.getCenter2(cx);
    cx.sub(metricData.m_center);
    hkVector4 cy; yAabb.getCenter2(cy);
    cy.sub(metricData.m_center);
    hkVector4 ex; xAabb.getExtents(ex);
    ex.add(metricData.m_extent);
    hkVector4 ey; yAabb.getExtents(ey);
    ey.add(metricData.m_extent);

    return (cx.lengthSquared3() * ex.horizontalAdd()) > (cy.lengthSquared3() * ey.horizontalAdd()) ? 1 : 0;
}

template int hkcdDynamicTree::AnisotropicMetric::metricSelect<hkcdDynamicTree::CodecRawUint>(const MetricData& metricData, const hkcdDynamicTree::CodecRawUint* __restrict x, const hkcdDynamicTree::CodecRawUint* __restrict y) const;
}   // namespace ns_hkcdDynamicTree_AnisotropicMetric_metricSelect_CodecRawUint

// @f4 0x14167f510  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:1133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_AabbCastWrapperExternal_processChildren_hknpExternMeshShapeInternals {
// twin propagate: copied from matched 0x14167a690 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x14167a690
// ref: Havok 2014.1 treequeries (hkcdtreequeriesinternals.inl AabbCastWrapperExternal::processChildren), hkcdIntersectRayAabb
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpCollisionQueryCollector
{
    void* vfptr;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct ShapeCastQueryUnscaled
{
    unsigned char pad[0x88];
    hknpCollisionQueryCollector* m_collector;
};

struct AabbCastWrapperExternal
{
    ShapeCastQueryUnscaled* m_query;
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    int m_selectResult;
};

struct NodeContext
{
    hkAabb m_aabb;
    int m_index;
    int pad[3];
    const void* m_node;
};

// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-39 (hkcdRayDirectionAabbIntersect), :59-75 (hkcdIntersectRayAabb); copied as plain inline (SDK marks them HK_FORCE_INLINE; not forced here, no SDK #include)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkVector4f dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;   dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, (hkSimdFloat32::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

int hkcdTreeQueries_AabbCastWrapperExternal_processChildren_hknpExternMeshShapeInternals(AabbCastWrapperExternal& q, const NodeContext* nodes)
{
    hkAabb e0, e1;
    e0.m_min.setSub(nodes[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(nodes[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(nodes[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(nodes[1].m_aabb.m_max, q.m_halfExtent);

    hkSimdFloat32 fraction0 = q.m_query->m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query->m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace ns_hkcdTreeQueries_AabbCastWrapperExternal_processChildren_hknpExternMeshShapeInternals
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14167f660  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:854
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_RayCastWrapperExternal_processChildren_hknpExternMeshShapeInternals {
// src: PC_PDB_2019 0x14167f660
// hkcdTreeQueries<Dynamic,64,0>::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0>>
// ::processChildren, reached through IfProcessChildren<...>::call / ::Member::call (all forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

namespace hknpExternMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x30) is read here.
    struct RayCastQuery
    {
        hkUint8 m_pad0[0x30];
        hknpCollisionQueryCollector* m_collector;
    };
}

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

// Private stand-in for the body of RayCastWrapperExternal::processChildren: slab-test the ray against both child
// AABBs (bit i of the result: child i hit) and remember which child is nearer when both are hit.
template <typename WRAPPER, typename NODE_CONTEXT>
__forceinline int hkcdRayCastProcessChildrenStandIn(const WRAPPER& w, const NODE_CONTEXT* children)
{
    const hkSimdReal& earlyOut = w.m_query->m_collector->m_earlyOutHitFraction;
    hkSimdReal entry0, entry1;
    hkVector4 tMax0, tMax1;
    hkcdRayAabbEntryStandIn(w.m_ray, children[0].m_aabb, entry0, tMax0);
    hkcdRayAabbEntryStandIn(w.m_ray, children[1].m_aabb, entry1, tMax1);
    hkSimdReal ex[2];
    ex[1].setMin(tMax1.horizontalMin<3>(), earlyOut);
    ex[0].setMin(tMax0.horizontalMin<3>(), earlyOut);
    const bool hit0 = entry0.isLessEqual(ex[0]);
    const bool hit1 = entry1.isLessEqual(ex[1]);
    const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (result == 3)
    {
    w.m_selectResult = (bool)entry1.isLess(entry0);
}
    return result;
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class Codec3Axis6;

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };


    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6>
    {
    };
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct RayCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* nodes) const
        {
            return hkcdRayCastProcessChildrenStandIn(*this, nodes);
        }

        hkcdRay m_ray;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery> RayCastWrapperExt;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext6;

template <>
template <>
template <>
int RayCastWrapperExt::processChildren<hkcdStaticTree::DefaultTreeStorage6, NodeContext6>(const NodeContext6* children) const
{
    return hkcdRayCastProcessChildrenStandIn(*this, children);
}
}   // namespace ns_hkcdTreeQueries_RayCastWrapperExternal_processChildren_hknpExternMeshShapeInternals
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14167f770  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:587
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpExternMeshShapeInternals_ShapeCastQueryScaled_processChildren {
// Port of the matched Compressed-mesh sibling 0x1415957b0 (itself built on an earlier contributor draft and a prior
// breakthrough: one exit fraction variable reused for both children, second early-out read into a local). Extern mesh
// query layout: collector at +0x88, ray at +0xa0.
// src: PC_PDB_2019 0x14167f770
// hknpExternMeshShapeInternals::ShapeCastQueryScaled::processChildren<DefaultTreeStorage6, NodeContext> (out of line, explicit instantiation).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS


// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;

    __forceinline const hkSimdReal& getEarlyOutHitFraction() const { return m_earlyOutHitFraction; }
};

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
}

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

class hkcdStaticTree
{
public:
    class Codec3Axis6;

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };

    class DefaultTreeStorage6 : public DynamicStorage6
    {
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };
};

namespace hknpExternMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x88) is read here.
    struct ShapeCastQueryBase
    {
        hkUint8 m_pad0[0x88];
        hknpCollisionQueryCollector* m_collector;
        hkUint8 m_pad90[0x10];
    };

    // Private stand-in: the scaled shape cast query (not full size); only the members read here are laid out.
    struct ShapeCastQueryScaled : public ShapeCastQueryBase
    {
        template <typename TREE, typename NODE_CONTEXT>
        int processChildren(const NODE_CONTEXT* nodes)
        {
            hkAabb targetAabb0Ws[2];
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, nodes[0].m_aabb, targetAabb0Ws[0]);
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, nodes[1].m_aabb, targetAabb0Ws[1]);
            hkAabb aabbs[2];
            aabbs[0].m_min.setSub(targetAabb0Ws[0].m_min, m_halfExtent);
            aabbs[0].m_max.setAdd(targetAabb0Ws[0].m_max, m_halfExtent);
            aabbs[1].m_min.setSub(targetAabb0Ws[1].m_min, m_halfExtent);
            aabbs[1].m_max.setAdd(targetAabb0Ws[1].m_max, m_halfExtent);

            hkSimdReal entry0, entry1;
            hkVector4 tMax0, tMax1;
            hkcdRayAabbEntryStandIn(m_ray, aabbs[0], entry0, tMax0);
            hkcdRayAabbEntryStandIn(m_ray, aabbs[1], entry1, tMax1);
            hkSimdReal exitFraction;
            exitFraction.setMin(tMax1.horizontalMin<3>(), m_collector->m_earlyOutHitFraction);
            const bool hit1 = entry1.isLessEqual(exitFraction) != 0;
            int ret = hit1 ? 2 : 0;
            const hkSimdReal early0 = m_collector->m_earlyOutHitFraction;
            exitFraction.setMin(tMax0.horizontalMin<3>(), early0);
            const bool hit0 = entry0.isLessEqual(exitFraction) != 0;
            ret |= (int)hit0;
            if (ret == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return ret;
        }

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
        hkTransformf m_targetToWorldWithScale;
        int m_selectResult;
    };
}

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

template int hknpExternMeshShapeInternals::ShapeCastQueryScaled::processChildren<hkcdStaticTree::DefaultTreeStorage6, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext* nodes);
}   // namespace ns_hknpExternMeshShapeInternals_ShapeCastQueryScaled_processChildren
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14167f900  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.inl:300
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkcdStaticTree_Tree_processLeaf_hknpExternMeshShape {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    __forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ac;
        ac.setSub(c, a);
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f normal;
        normal.setCross(ab, ac);
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST
    };
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
struct ShapeCastQueryUnscaled
{
    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        const hkUint32 triangleIndex = leaf.m_node->getData();
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hkVector4f vertices[3];
        m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);

        hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
        targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
        targetTriangleShape->m_convexRadius = m_shape->m_convexRadius;

        hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
        targetChildShapeInfo.m_parentShape = m_shape;
        targetChildShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
                m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_shape, shapeKey, targetTriangleShape,
                &targetChildShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = m_query->m_shape;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = targetTriangleShape;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return;
                }
            }
        }

        m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetTriangleShape,
            targetChildShapeFilterData, targetChildShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector,
            m_startCollector);
    }

    const hknpExternMeshShape* m_shape;
    void* m_pad08;
    hkTransformf m_queryToTarget;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x14167f900
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled> >
void hkcdStaticTree_Tree_processLeaf_AabbCastWrapperExternal(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>* tree,
    hkcdTreeQueriesDynamic64::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled>& q,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    tree->processLeaf(q, leaf);
}
}   // namespace ns_hkcdStaticTree_Tree_processLeaf_hknpExternMeshShape
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14167fd20  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.inl:300
namespace ns_hkcdStaticTree_Tree_processLeaf_AabbOverlapsNearMissAabbWrapper_hknpExternMeshShapeInternals_hkArray {
// src: PC_PDB_2019 0x14167fd20

extern "C" const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];
class hkMemoryAllocator;
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <typename T, typename Allocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void push_back(const T& val) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        m_data[m_size++] = val;
    }
};

struct hkContainerHeapAllocator {};

namespace hkcdStaticTree {
    struct Codec3Axis6 {
        uint8_t pad[3];
        uint8_t m_keyHi;
        uint16_t m_keyLo;
    };

    class DynamicStorage6;

    template <typename Storage>
    class Tree;

    template <>
    class Tree<DynamicStorage6> {
    public:
        struct NodeContext {
            char pad[48];
            const Codec3Axis6* m_node;
        };

        template <typename Query>
        void processLeaf(Query& q, const NodeContext& leaf) const;
    };
}

class hknpExternMeshShapeGeometry {
public:
    virtual ~hknpExternMeshShapeGeometry();
    virtual void __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();
    virtual void unk1();
    virtual int getNumTriangles() const;
    virtual void getTriangleVertices(int triangleIndex, void* verticesOut) const;
    virtual unsigned short getTriangleShapeTag(int triangleIndex) const;
};

class hknpShape {
public:
    char pad[0x12];
    uint8_t m_numShapeKeyBits;
    char pad2[0x60 - 0x13];
    const hknpExternMeshShapeGeometry* m_geometry;
};

struct hknpBody;

struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    char pad[0x18 - 0x10];
    uint32_t m_parentShapeKey;
    int32_t m_parentShapeKeyNumBits;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;

    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};

class hknpShapeTagCodec {
public:
    virtual ~hknpShapeTagCodec();
    virtual void __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();
    virtual void unk1();
    virtual void overrideInitialFilterData();
    virtual void decode(
        unsigned short shapeTag,
        int queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* shape,
        unsigned int shapeKey,
        const hknpShape* parentShape,
        hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionFilter {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_shape;
        unsigned int m_shapeKey;
        int pad;
        const hknpShape* m_parentShape;
    };

    virtual ~hknpCollisionFilter();
    virtual void __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();
    virtual void unk1();
    virtual void filterBodyPairs();
    virtual bool isCollisionEnabled(
        int queryType,
        bool isQuery,
        const FilterInput& queryInput,
        const FilterInput& targetInput) const;
};

struct FilterHolder {
    const hknpCollisionFilter* m_collisionFilter;
    hknpQueryFilterData m_filterData;
};

struct QueryInputHolder {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_shape;
    unsigned int m_shapeKey;
};

struct ExternMeshShapeData {
    char pad[8];
    const void* m_shapeTagCodecInfo;
};

namespace hknpExternMeshShapeInternals {
    template <typename OutputArray>
    struct AabbOverlaps {
        const hknpShape* m_shape;
        const ExternMeshShapeData* m_shapeData;
        const FilterHolder* m_filterHolder;
        const QueryInputHolder* m_queryInput;
        const hknpShapeQueryInfo* m_queryInfo;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpQueryFilterData* m_filterData;
        OutputArray* m_hits;
    };
}

namespace hkcdTreeQueriesStacks {
    struct Dynamic;
}

template <typename Stack, int A, int B>
struct hkcdTreeQueries {
    template <typename Child>
    struct AabbOverlapsNearMissAabbWrapper {
        Child* m_query;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNearMissAabbWrapper<
    hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> >
> QueryType;

template <>
void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<QueryType>(
    QueryType& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf) const
{
    auto query = q.m_query;
    unsigned int primitiveKey = ((unsigned int)leaf.m_node->m_keyHi << 16) | leaf.m_node->m_keyLo;
    int parentBits = query->m_queryInfo->m_parentShapeKeyNumBits;
    int rawSum = query->m_shape->m_numShapeKeyBits + parentBits;
    struct Bits { unsigned int lo : 8; }; Bits b; b.lo = rawSum;
    unsigned short shift = 32 - b.lo;
    unsigned int shapeKey = (((primitiveKey + 1) << shift) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[parentBits] & (query->m_queryInfo->m_parentShapeKey | (rawSum & 0)));

    if (query->m_shapeData->m_shapeTagCodecInfo != 0) {
        hknpQueryFilterData filterData = *query->m_filterData;
        unsigned short shapeTag = query->m_shape->m_geometry->getTriangleShapeTag(primitiveKey);
        query->m_shapeTagCodec->decode(shapeTag, 5, query->m_queryInfo->m_body, query->m_queryInfo->m_rootShape, query->m_shape, shapeKey, nullptr, &filterData);

        if (query->m_filterHolder->m_collisionFilter != 0) {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData.m_materialId = query->m_filterHolder->m_filterData.m_materialId;
            queryInput.m_filterData.m_collisionFilterInfo = query->m_filterHolder->m_filterData.m_collisionFilterInfo;
            queryInput.m_filterData.m_userData = query->m_filterHolder->m_filterData.m_userData;
            queryInput.m_body = query->m_queryInput->m_body;
            queryInput.m_rootShape = query->m_queryInput->m_rootShape;
            queryInput.m_shape = query->m_queryInput->m_shape;
            queryInput.m_shapeKey = query->m_queryInput->m_shapeKey;
            queryInput.m_parentShape = nullptr;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData.m_materialId = filterData.m_materialId;
            targetInput.m_filterData.m_collisionFilterInfo = filterData.m_collisionFilterInfo;
            targetInput.m_filterData.m_userData = filterData.m_userData;
            targetInput.m_body = query->m_queryInfo->m_body;
            targetInput.m_rootShape = query->m_queryInfo->m_rootShape;
            targetInput.m_shape = query->m_shape;
            targetInput.m_shapeKey = shapeKey;
            targetInput.m_parentShape = nullptr;

            if (!query->m_filterHolder->m_collisionFilter->isCollisionEnabled(5, true, queryInput, targetInput)) {
                return;
            }
        }
        query->m_hits->push_back(shapeKey);
    } else {
        query->m_hits->push_back(shapeKey);
    }
}
}   // namespace ns_hkcdStaticTree_Tree_processLeaf_AabbOverlapsNearMissAabbWrapper_hknpExternMeshShapeInternals_hkArray

// @f4 0x14167ff30  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.inl:300
namespace ns_hkcdStaticTree_Tree_processLeaf_hknpExternMeshShape_2 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x14167ff30
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > >
void hkcdStaticTree_Tree_processLeaf_AabbOverlapsNearMissAabbWrapper_hknpExternMeshShapeInternals(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>* tree,
    hkcdTreeQueriesDynamic64::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& q,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    tree->processLeaf(q, leaf);
}
}   // namespace ns_hkcdStaticTree_Tree_processLeaf_hknpExternMeshShape_2

// @f4 0x141680470  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.inl:300
namespace ns_hkcdStaticTree_Tree_processLeaf_hknpExternMeshShape_3 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x141680470
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > >
void hkcdStaticTree_Tree_processLeaf_AabbOverlapsNoEarlyExitWrapper_hknpExternMeshShapeInternals(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>* tree,
    hkcdTreeQueriesDynamic64::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& q,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    tree->processLeaf(q, leaf);
}
}   // namespace ns_hkcdStaticTree_Tree_processLeaf_hknpExternMeshShape_3

// @f4 0x1416807a0  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.inl:300
namespace ns_hkcdStaticTree_Tree_processLeaf_RayCastWrapperExternal_hknpExternMeshShapeInternals_RayCastQuery {
class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>
    hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpCollisionResult {
  struct BodyInfo {
    BodyInfo() {
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  virtual bool hasHit() const;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType {
enum Enum { RAY_CAST = 1 };
}
struct hknpShapeKeyPath {

  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const class hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
  class hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
};
struct __declspec(align(16)) hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
template <class T> class hkRelArray {
public:
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
  hkUint16 m_size;
  hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUlong m_userData;
  class hkRefCountedProperties *m_properties;
};
class hkcdVertex : public hkVector4f {};
class hknpConvexShape : public hknpShape {
protected:
  __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
protected:
  hkRelArray<hkVector4f> m_planes;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:
  hkVector4f *getVertices() { return m_vertices.begin(); }
  hkVector4f *getPlanes() { return m_planes.begin(); }

  __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b,
                                  const hkVector4f &c) {
    hkVector4f *vertices = getVertices();
    hkVector4f *planes = getPlanes();
    hkVector4f normal;
    hkVector4Util::setNormalOfTriangle(normal, a, b, c);
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
    plane.mul(invLength);
    vertices[0] = a;
    vertices[1] = b;
    vertices[2] = c;
    vertices[3] = a;
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);
    vertices[3].setInt24W(0);
    planes[0] = plane;
    planes[1].setNeg<4>(plane);
    planes[2] = plane;
    planes[3] = plane;
  }
};

struct hknpExternMeshShapeGeometry : hkReferencedObject {
  virtual int getNumTriangles() const;
  virtual void getTriangleVertices(int index, hkVector4f *vertices) const;
  virtual unsigned short getTriangleShapeTag(int index) const;
};
class hknpExternMeshShape : public hknpShape {
public:
  char m_compositeData[0x38];
  const hknpExternMeshShapeGeometry *m_geometry;
};
namespace hkcdRayQueryFlags {
enum Enum { DEFAULT = 0 };
}
struct hkcdRayCastResult {
  unsigned m_value;
  hkcdRayCastResult(unsigned value) : m_value(value) {}
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  hkFlags<hkcdRayQueryFlags::Enum, unsigned> m_flags;
};
namespace hkcdRayCastTriangle {
hkcdRayCastResult safeUsingDynamicTolerance(
    const hkcdRay &, const hkVector4f &, const hkVector4f &, const hkVector4f &,
    hkFlags<hkcdRayQueryFlags::Enum, unsigned>, hkSimdFloat32 &, hkVector4f &);
}
// The rotation call passes the destination vector as its first argument.
extern void hkVector4f_setRotatedDir_hkMatrix3f(hkVector4f *, const hkMatrix3f &, const hkVector4f &);
// The position transform passes the destination vector as its first argument.
extern void hkVector4f_setTransformedPos_hkTransformf(hkVector4f *, const hkTransformf &,
                          const hkVector4f &);
extern const float real_7f7fffee;
namespace hkcdStaticTree {
struct Codec3Axis6 {
  hkUint8 m_xyz[3], m_hiData;
  hkUint16 m_loData;
  unsigned getData() const { return (unsigned(m_hiData) << 16) | m_loData; }
};
class DynamicStorage6;
template <class Storage> struct Tree {
  struct NodeContext {
    hkAabb m_bounds;
    hkVector4f m_extent;
    const Codec3Axis6 *m_node;
  };
  template <class Query>
  void processLeaf(Query &query, const NodeContext &leaf) const;
};
} // namespace hkcdStaticTree
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext
    LeafContext;

namespace hknpExternMeshShapeInternals {
struct BaseQuery {
  const hknpExternMeshShape *m_targetShape;
};
struct RayCastQuery : BaseQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpRayCastQuery *m_query;
  const hknpShapeTagCodec *m_shapeTagCodec;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hknpCollisionQueryCollector *m_collector;
  __forceinline void processLeaf(const LeafContext &leaf, const hkcdRay &ray);
};
} // namespace hknpExternMeshShapeInternals
__forceinline void
hknpExternMeshShapeInternals::RayCastQuery::processLeaf(const LeafContext &leaf,
                                                        const hkcdRay &ray) {
  const unsigned leafData = leaf.m_node->getData();
  const hknpShapeKeyPath &path = m_targetShapeInfo->m_shapeKeyPath;
  const int bits = path.m_size + m_targetShape->m_numShapeKeyBits;
  const unsigned targetShapeKey =
      (((unsigned(leafData) + 1) << (sizeof(path.m_key) * 8 - bits)) - 1) |
      (hknpShapeKeyPath_usedBitsMaskTable[path.m_size] & path.m_key);
  struct TriangleVertices {
    hkVector4f points[3];
  };
  TriangleVertices triangle;
  m_targetShape->m_geometry->getTriangleVertices(leafData, triangle.points);
  hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
  if (m_queryContext->m_shapeTagCodec) {
    hknpTriangleShape *targetTriangleShape = m_queryContext->m_targetTriangle;
    targetTriangleShape->_setVertices(triangle.points[0], triangle.points[1],
                                      triangle.points[2]);
    const hknpExternMeshShape &meshShape = *m_targetShape;
    const float &radius = meshShape.m_convexRadius;
    targetTriangleShape->m_convexRadius = radius;
    const hknpExternMeshShapeGeometry *mesh = meshShape.m_geometry;
    unsigned short targetShapeTag = mesh->getTriangleShapeTag(leafData);
    m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::RAY_CAST,
                            m_targetShapeInfo->m_body,
                            m_targetShapeInfo->m_rootShape, m_targetShape,
                            targetShapeKey, targetTriangleShape,
                            &targetChildShapeFilterData);
    if (m_query->m_filter) {
      hknpCollisionFilter::FilterInput shapeFilterInputA;
      shapeFilterInputA.m_filterData = m_query->m_filterData;
      shapeFilterInputA.m_body = 0;
      shapeFilterInputA.m_rootShape = 0;
      shapeFilterInputA.m_parentShape = 0;
      shapeFilterInputA.m_shapeKey = ~0u;
      shapeFilterInputA.m_shape = 0;
      hknpCollisionFilter::FilterInput shapeFilterInputB;
      shapeFilterInputB.m_filterData = targetChildShapeFilterData;
      shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
      shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
      shapeFilterInputB.m_parentShape = m_targetShape;
      shapeFilterInputB.m_shapeKey = targetShapeKey;
      shapeFilterInputB.m_shape = targetTriangleShape;
      if (!m_query->m_filter->isCollisionEnabled(
              hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA,
              shapeFilterInputB))
        return;
    }
  }
  hkSimdFloat32 fraction = m_collector->m_earlyOutThreshold;
  hkVector4f normal;
  hkcdRayCastResult hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
      ray, triangle.points[0], triangle.points[1], triangle.points[2],
      m_query->m_flags, fraction, normal);
  if (hitResult.m_value) {
    normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    hknpCollisionResult result;
    result.m_position.setZero();
    result.m_normal.setZero();
    result.m_fraction = real_7f7fffee;
    result.m_queryType = hknpCollisionQueryType::RAY_CAST;
    result.m_hitResult = 0;
    result.m_queryBodyInfo.m_shapeMaterialId =
        m_query->m_filterData.m_materialId;
    result.m_queryBodyInfo.m_shapeCollisionFilterInfo =
        m_query->m_filterData.m_collisionFilterInfo;
    result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
    result.m_hitBodyInfo.m_shapeMaterialId =
        targetChildShapeFilterData.m_materialId;
    result.m_hitBodyInfo.m_shapeCollisionFilterInfo =
        targetChildShapeFilterData.m_collisionFilterInfo;
    result.m_hitBodyInfo.m_shapeUserData =
        targetChildShapeFilterData.m_userData;
    result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body
                                        ? m_targetShapeInfo->m_body->m_id
                                        : hknpBodyId();
    hkVector4f rayEnd;
    rayEnd.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.m_direction,
                     fraction);
    hkVector4f_setRotatedDir_hkMatrix3f(&result.m_normal,
                  m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
    hkVector4f_setTransformedPos_hkTransformf(&result.m_position, *m_targetShapeInfo->m_shapeToWorld,
                  rayEnd);
    result.m_fraction = fraction.getReal();
    result.m_hitResult = hitResult.m_value;
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    m_collector->addHit(result);
  }
}

namespace hkcdTreeQueriesStacks {
template <int Capacity, class Slot> struct Dynamic;
}
template <template <int, class> class Stack, int Capacity, int Options>
struct hkcdTreeQueries {
  template <class Query> struct RayCastWrapperExternal {
    Query *m_query;
    hkcdRay m_ray;
    template <class Context>
    __forceinline void processLeaf(const Context &leaf) const {
      m_query->processLeaf(leaf, m_ray);
    }
  };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::
    RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery>
        RayWrapper;

template <class Storage>
template <class Query>
void hkcdStaticTree::Tree<Storage>::processLeaf(Query &query,
                                                const NodeContext &leaf) const {
  query.processLeaf(leaf);
}
// src: SYMBOL 0x1416807a0
template void
hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<RayWrapper>(
    RayWrapper &, const LeafContext &) const;
}   // namespace ns_hkcdStaticTree_Tree_processLeaf_RayCastWrapperExternal_hknpExternMeshShapeInternals_RayCastQuery

// @f4 0x141680c60  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:1129
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkcdTreeQueries_AabbCastWrapperExternal_processLeaf_hknpExternMeshShapeInternals {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    __forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f ac;
        ac.setSub(c, a);
        // normal.setCross(ab, ac), written out: the original's scheduling here takes the second product first
        hkVector4f normal;
        const __m128 cross1 = _mm_mul_ps(ac.m_quad, _mm_shuffle_ps(ab.m_quad, ab.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 cross0 = _mm_mul_ps(ab.m_quad, _mm_shuffle_ps(ac.m_quad, ac.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 diff = _mm_sub_ps(cross0, cross1);
        normal.m_quad = _mm_shuffle_ps(diff, diff, _MM_SHUFFLE(3, 0, 2, 1));
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST
    };
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
struct ShapeCastQueryUnscaled
{
    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        const hkUint32 triangleIndex = leaf.m_node->getData();
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hkVector4f vertices[3];
        m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);

        hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
        targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
        targetTriangleShape->m_convexRadius = m_shape->m_convexRadius;

        hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
        targetChildShapeInfo.m_parentShape = m_shape;
        targetChildShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
                m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_shape, shapeKey, targetTriangleShape,
                &targetChildShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = m_query->m_shape;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = targetTriangleShape;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return;
                }
            }
        }

        m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetTriangleShape,
            targetChildShapeFilterData, targetChildShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector,
            m_startCollector);
    }

    const hknpExternMeshShape* m_shape;
    void* m_pad08;
    hkTransformf m_queryToTarget;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x141680c60
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled>
//     ::processLeaf<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>
void hkcdTreeQueries_AabbCastWrapperExternal_processLeaf(const hkcdTreeQueriesDynamic64::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled>* self, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    self->processLeaf(leaf);
}
}   // namespace ns_hkcdTreeQueries_AabbCastWrapperExternal_processLeaf_hknpExternMeshShapeInternals
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141681080  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:576
namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processLeaf_hknpExternMeshShapeInternals_hkArray {
// Stand-ins for the Havok tree/query types; fields sit at the original offsets.

struct Codec3Axis6
{
    unsigned char reserved[3];   // 0x00
    unsigned char keyHigh;       // 0x03
    unsigned short keyLow;       // 0x04
};

struct NodeSlot
{
    unsigned char reserved[0x30];
};

struct NodeContext
{
    NodeSlot slot;               // 0x00
    const Codec3Axis6* node;     // 0x30
};

extern "C" const int hknpShapeKeyPath_usedBitsMaskTable[];

extern void hkArrayUtil_reserveMore(hkMemoryAllocator& mem, void* array, int sizeElem);
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ResultArray
{
    unsigned int* data;          // 0x00
    int size;                    // 0x08
    int capacityAndFlags;        // 0x0c
};

// Object at query+0x20.
class hknpBody;
class hknpShape;
struct hknpShapeQueryInfo
{
    hknpBody* m_body;                 // 0x00
    hknpShape* m_rootShape;                // 0x08
    unsigned char reserved[0x18 - 0x10];
    unsigned int m_shapeKeyPath_m_key;           // 0x18
    int m_shapeKeyPath_m_size;               // 0x1c
};

// Object reached through query+0x00; virtual slot 6 decodes a triangle.
struct hknpExternMeshShapeGeometry
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual unsigned int v06(unsigned int key);
};

// Object at query+0x00.
struct hknpExternMeshShape
{
    void* vtable;                // 0x00
    unsigned char reserved0[0x12 - 0x08];
    unsigned char m_numShapeKeyBits;         // 0x12
    unsigned char reserved1[0x60 - 0x13];
    hknpExternMeshShapeGeometry* m_geometry;      // 0x60
};

// 16-byte compressed AABB read from query+0x30.
struct hknpQueryFilterData
{
    unsigned short m_materialId;       // 0x00
    unsigned int m_collisionFilterInfo;        // 0x04
    unsigned long long extent;   // 0x08
};

struct hknpCollisionQueryContext
{
    unsigned long long reserved; // 0x00
    unsigned long long present;  // 0x08
};

// Virtual slot 5 of the object at query+0x28.
struct hknpShapeTagCodec
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05(unsigned short triangle, int count, void* first, void* second,
                     hknpExternMeshShape* state, int key, void* unused, const hknpQueryFilterData* aabb);
};

// Virtual slot 5 of the callback held by the object at query+0x10.
struct LeafInfo
{
    unsigned short short0;       // 0x00
    unsigned int int4;           // 0x04
    unsigned long long qword8;   // 0x08
    unsigned long long qword10;  // 0x10
    unsigned long long qword18;  // 0x18
    unsigned long long qword20;  // 0x20
    unsigned int int28;          // 0x28
    void* ptr30;                 // 0x30

};

struct AabbInfo
{
    unsigned short short0;       // 0x00
    unsigned int int4;           // 0x04
    unsigned long long qword8;   // 0x08
    unsigned long long qword10;  // 0x10
    unsigned long long qword18;  // 0x18
    unsigned long long qword20;  // 0x20
    unsigned int int28;          // 0x28
    void* ptr30;                 // 0x30
};

struct CombinedInfo
{
    LeafInfo info;               // 0x00
    AabbInfo aabbInfo;           // 0x38
};

struct hknpCollisionFilter
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual bool v05(int count, bool earlyOut, const LeafInfo& info, const AabbInfo& aabbInfo);
};

struct hknpAabbQuery
{
    hknpCollisionFilter* m_filter;      // 0x00
    unsigned short m_filterData_m_materialId;       // 0x08
    unsigned int m_filterData_m_collisionFilterInfo;           // 0x0c
    void* m_filterData_m_userData;                 // 0x10
};

struct SourceData
{
    unsigned long long qword0;   // 0x00
    unsigned long long qword8;   // 0x08
    unsigned long long qword10;  // 0x10
    unsigned int int18;          // 0x18
};

struct QueryObject
{
    hknpExternMeshShape* state;           // 0x00
    hknpCollisionQueryContext* holder;         // 0x08
    hknpAabbQuery* callbacks;   // 0x10
    SourceData* source;          // 0x18
    hknpShapeQueryInfo* mesh;              // 0x20
    hknpShapeTagCodec* calls;      // 0x28
    hknpQueryFilterData* aabb;        // 0x30
    ResultArray* results;        // 0x38
};

struct Wrapper
{
    QueryObject* object;         // 0x00
    void hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processLeaf_hkArray(NodeContext const& leaf);
};

// src: PC_PDB_2019 0x141681080
void Wrapper::hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processLeaf_hkArray(NodeContext const& leaf)
{
    QueryObject* s = object;
    const Codec3Axis6* node = leaf.node;
    unsigned int key = ((unsigned int)node->keyHigh << 16) | (unsigned int)node->keyLow;
    int base = s->mesh->m_shapeKeyPath_m_size;
unsigned int sum = (unsigned int)s->state->m_numShapeKeyBits + (unsigned int)base;
    unsigned __int64 shift = 0x20ull - sum;
    unsigned int leafKey = ((key + 1) << shift) - 1;
    leafKey |= (unsigned int)hknpShapeKeyPath_usedBitsMaskTable[base] & s->mesh->m_shapeKeyPath_m_key;

    if (s->holder->present != 0)
    {
        void* zero = nullptr;
        hknpQueryFilterData aabb = *s->aabb;
        unsigned int triangle = s->state->m_geometry->v06(key);
        s->calls->v05((unsigned short)triangle, 5, s->mesh->m_body,
                             s->mesh->m_rootShape, s->state, (int)leafKey, zero, &aabb);

        hknpAabbQuery* holder = s->callbacks;
        hknpCollisionFilter* cb = holder->m_filter;
        if (cb == nullptr) goto mainAppend;
        CombinedInfo combined;
        LeafInfo& info = combined.info;
        AabbInfo& aabbInfo = combined.aabbInfo;
        info.int4 = 0;
        info.qword8 = 0;
        info.short0 = 0xffff;
        info.short0 = holder->m_filterData_m_materialId;
        info.int4 = holder->m_filterData_m_collisionFilterInfo;
        info.qword8 = (unsigned long long)holder->m_filterData_m_userData;
        info.qword10 = s->source->qword0;
        info.qword18 = s->source->qword8;
        info.qword20 = s->source->qword10;
        info.int28 = s->source->int18;
        info.ptr30 = zero;

        aabbInfo.short0 = aabb.m_materialId;
        aabbInfo.int4 = aabb.m_collisionFilterInfo;
        aabbInfo.qword8 = aabb.extent;
        aabbInfo.qword10 = (unsigned long long)s->mesh->m_body;
        aabbInfo.qword18 = (unsigned long long)s->mesh->m_rootShape;
        aabbInfo.qword20 = (unsigned long long)s->state;
        aabbInfo.int28 = (unsigned int)leafKey;
        aabbInfo.ptr30 = zero;

        if (cb->v05((int)(unsigned long long)zero + 5, true, info, aabbInfo))
        {
        mainAppend:
            ResultArray* results = s->results;
            if (results->size == (results->capacityAndFlags & 0x3fffffff))
                hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, results, 4);
            results->data[results->size] = leafKey;
            ++results->size;
        }
        return;
    }

    ResultArray* results = s->results;
    if (results->size == (results->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, results, 4);
    results->data[results->size] = leafKey;
    ++results->size;
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processLeaf_hknpExternMeshShapeInternals_hkArray

// @f4 0x141681290  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:576
namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processLeaf_hknpExternMeshShapeInternals {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x141681290
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<
//     hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >::processLeaf<
//     hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>
void hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processLeaf_hknpExternMeshShapeInternals(
    hkcdTreeQueriesDynamic64::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& q,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    q.processLeaf(leaf);
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processLeaf_hknpExternMeshShapeInternals

// @f4 0x1416815c0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:555
namespace ns_hkcdTreeQueries_AabbOverlapsNoEarlyExitWrapper_processLeaf_hknpExternMeshShapeInternals_hkArray {
// src: PC_PDB_2019 0x1416815c0
// Stand-ins for the Havok tree/query types; fields sit at the original offsets.

struct Codec3Axis6
{
    unsigned char reserved[3];   // 0x00
    unsigned char keyHigh;       // 0x03
    unsigned short keyLow;       // 0x04
};

struct NodeSlot
{
    unsigned char reserved[0x30];
};

struct NodeContext
{
    NodeSlot slot;               // 0x00
    const Codec3Axis6* node;     // 0x30
};

extern "C" const int hknpShapeKeyPath_usedBitsMaskTable[];

class hkMemoryAllocator
{
};
class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct ResultArray
{
    unsigned int* data;          // 0x00
    int size;                    // 0x08
    int capacityAndFlags;        // 0x0c
};

// Object at query+0x20.
class hknpBody;
class hknpShape;
struct hknpShapeQueryInfo
{
    hknpBody* m_body;                 // 0x00
    hknpShape* m_rootShape;                // 0x08
    unsigned char reserved[0x18 - 0x10];
    unsigned int m_shapeKeyPath_m_key;           // 0x18
    int m_shapeKeyPath_m_size;               // 0x1c
};

// Object reached through query+0x00; virtual slot 6 decodes a triangle.
struct hknpExternMeshShapeGeometry
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual unsigned int v06(unsigned int key);
};

// Object at query+0x00.
struct hknpExternMeshShape
{
    void* vtable;                // 0x00
    unsigned char reserved0[0x12 - 0x08];
    unsigned char m_numShapeKeyBits;         // 0x12
    unsigned char reserved1[0x60 - 0x13];
    hknpExternMeshShapeGeometry* m_geometry;      // 0x60
};

// 16-byte compressed AABB read from query+0x30.
struct hknpQueryFilterData
{
    unsigned short m_materialId;       // 0x00
    unsigned int m_collisionFilterInfo;        // 0x04
    unsigned long long extent;   // 0x08
};

struct hknpCollisionQueryContext
{
    unsigned long long reserved; // 0x00
    unsigned long long present;  // 0x08
};

// Virtual slot 5 of the object at query+0x28.
struct hknpShapeTagCodec
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05(unsigned short triangle, int count, void* first, void* second,
                     hknpExternMeshShape* state, int key, void* unused, const hknpQueryFilterData* aabb);
};

// Virtual slot 5 of the callback held by the object at query+0x10.
struct LeafInfo
{
    unsigned short short0;       // 0x00
    unsigned int int4;           // 0x04
    unsigned long long qword8;   // 0x08
    unsigned long long qword10;  // 0x10
    unsigned long long qword18;  // 0x18
    unsigned long long qword20;  // 0x20
    unsigned int int28;          // 0x28
    void* ptr30;                 // 0x30

};

struct AabbInfo
{
    unsigned short short0;       // 0x00
    unsigned int int4;           // 0x04
    unsigned long long qword8;   // 0x08
    unsigned long long qword10;  // 0x10
    unsigned long long qword18;  // 0x18
    unsigned long long qword20;  // 0x20
    unsigned int int28;          // 0x28
    void* ptr30;                 // 0x30
};

struct CombinedInfo
{
    LeafInfo info;               // 0x00
    AabbInfo aabbInfo;           // 0x38
};

struct hknpCollisionFilter
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual bool v05(int count, bool earlyOut, const LeafInfo& info, const AabbInfo& aabbInfo);
};

struct hknpAabbQuery
{
    hknpCollisionFilter* m_filter;      // 0x00
    unsigned short m_filterData_m_materialId;       // 0x08
    unsigned int m_filterData_m_collisionFilterInfo;           // 0x0c
    void* m_filterData_m_userData;                 // 0x10
};

struct SourceData
{
    unsigned long long qword0;   // 0x00
    unsigned long long qword8;   // 0x08
    unsigned long long qword10;  // 0x10
    unsigned int int18;          // 0x18
};

struct QueryObject
{
    hknpExternMeshShape* state;           // 0x00
    hknpCollisionQueryContext* holder;         // 0x08
    hknpAabbQuery* callbacks;   // 0x10
    SourceData* source;          // 0x18
    hknpShapeQueryInfo* mesh;              // 0x20
    hknpShapeTagCodec* calls;      // 0x28
    hknpQueryFilterData* aabb;        // 0x30
    ResultArray* results;        // 0x38
};

struct Wrapper
{
    QueryObject* object;         // 0x00
    void hkcdTreeQueries_AabbOverlapsNoEarlyExitWrapper_processLeaf_hkArray(NodeContext const& leaf);
};

void Wrapper::hkcdTreeQueries_AabbOverlapsNoEarlyExitWrapper_processLeaf_hkArray(NodeContext const& leaf)
{
    QueryObject* s = object;
    const Codec3Axis6* node = leaf.node;
    unsigned int key = ((unsigned int)node->keyHigh << 16) | (unsigned int)node->keyLow;
    int base = s->mesh->m_shapeKeyPath_m_size;
unsigned int sum = (unsigned int)s->state->m_numShapeKeyBits + (unsigned int)base;
    unsigned __int64 shift = 0x20ull - sum;
    unsigned int leafKey = ((key + 1) << shift) - 1;
    leafKey |= (unsigned int)hknpShapeKeyPath_usedBitsMaskTable[base] & s->mesh->m_shapeKeyPath_m_key;

    if (s->holder->present != 0)
    {
        void* zero = nullptr;
        hknpQueryFilterData aabb = *s->aabb;
        unsigned int triangle = s->state->m_geometry->v06(key);
        s->calls->v05((unsigned short)triangle, 5, s->mesh->m_body,
                             s->mesh->m_rootShape, s->state, (int)leafKey, zero, &aabb);

        hknpAabbQuery* holder = s->callbacks;
        hknpCollisionFilter* cb = holder->m_filter;
        if (cb == nullptr) goto mainAppend;
        CombinedInfo combined;
        LeafInfo& info = combined.info;
        AabbInfo& aabbInfo = combined.aabbInfo;
        info.int4 = 0;
        info.qword8 = 0;
        info.short0 = 0xffff;
        info.short0 = holder->m_filterData_m_materialId;
        info.int4 = holder->m_filterData_m_collisionFilterInfo;
        info.qword8 = (unsigned long long)holder->m_filterData_m_userData;
        info.qword10 = s->source->qword0;
        info.qword18 = s->source->qword8;
        info.qword20 = s->source->qword10;
        info.int28 = s->source->int18;
        info.ptr30 = zero;

        aabbInfo.short0 = aabb.m_materialId;
        aabbInfo.int4 = aabb.m_collisionFilterInfo;
        aabbInfo.qword8 = aabb.extent;
        aabbInfo.qword10 = (unsigned long long)s->mesh->m_body;
        aabbInfo.qword18 = (unsigned long long)s->mesh->m_rootShape;
        aabbInfo.qword20 = (unsigned long long)s->state;
        aabbInfo.int28 = (unsigned int)leafKey;
        aabbInfo.ptr30 = zero;

        if (cb->v05((int)(unsigned long long)zero + 5, true, info, aabbInfo))
        {
        mainAppend:
            ResultArray* results = s->results;
            if (results->size == (results->capacityAndFlags & 0x3fffffff))
                hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, results, 4);
            results->data[results->size] = leafKey;
            ++results->size;
        }
        return;
    }

    ResultArray* results = s->results;
    if (results->size == (results->capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, results, 4);
    results->data[results->size] = leafKey;
    ++results->size;
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsNoEarlyExitWrapper_processLeaf_hknpExternMeshShapeInternals_hkArray

// @f4 0x1416817d0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:555
namespace ns_hkcdTreeQueries_AabbOverlapsNoEarlyExitWrapper_processLeaf_hknpExternMeshShapeInternals {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x1416817d0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<
//     hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >::processLeaf<
//     hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>
void hkcdTreeQueries_AabbOverlapsNoEarlyExitWrapper_processLeaf_hknpExternMeshShapeInternals(
    hkcdTreeQueriesDynamic64::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& q,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    q.processLeaf(leaf);
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsNoEarlyExitWrapper_processLeaf_hknpExternMeshShapeInternals

// @f4 0x141681b00  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:883
namespace ns_hkcdTreeQueries_RayCastWrapperExternal_processLeaf_hknpExternMeshShapeInternals {
class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>
    hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpCollisionResult {
  struct BodyInfo {
    BodyInfo() {
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  virtual bool hasHit() const;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType {
enum Enum { RAY_CAST = 1 };
}
struct hknpShapeKeyPath {

  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const class hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
  class hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
};
struct __declspec(align(16)) hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
template <class T> class hkRelArray {
public:
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
  hkUint16 m_size;
  hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUlong m_userData;
  class hkRefCountedProperties *m_properties;
};
class hkcdVertex : public hkVector4f {};
class hknpConvexShape : public hknpShape {
protected:
  __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
protected:
  hkRelArray<hkVector4f> m_planes;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:
  hkVector4f *getVertices() { return m_vertices.begin(); }
  hkVector4f *getPlanes() { return m_planes.begin(); }

  __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b,
                                  const hkVector4f &c) {
    hkVector4f *vertices = getVertices();
    hkVector4f *planes = getPlanes();
    hkVector4f normal;
    hkVector4Util::setNormalOfTriangle(normal, a, b, c);
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
    plane.mul(invLength);
    vertices[0] = a;
    vertices[1] = b;
    vertices[2] = c;
    vertices[3] = a;
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);
    vertices[3].setInt24W(0);
    planes[0] = plane;
    planes[1].setNeg<4>(plane);
    planes[2] = plane;
    planes[3] = plane;
  }
};

struct hknpExternMeshShapeGeometry : hkReferencedObject {
  virtual int getNumTriangles() const;
  virtual void getTriangleVertices(int index, hkVector4f *vertices) const;
  virtual unsigned short getTriangleShapeTag(int index) const;
};
class hknpExternMeshShape : public hknpShape {
public:
  char m_compositeData[0x38];
  const hknpExternMeshShapeGeometry *m_geometry;
};
namespace hkcdRayQueryFlags {
enum Enum { DEFAULT = 0 };
}
struct hkcdRayCastResult {
  unsigned m_value;
  hkcdRayCastResult(unsigned value) : m_value(value) {}
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  hkFlags<hkcdRayQueryFlags::Enum, unsigned> m_flags;
};
namespace hkcdRayCastTriangle {
hkcdRayCastResult safeUsingDynamicTolerance(
    const hkcdRay &, const hkVector4f &, const hkVector4f &, const hkVector4f &,
    hkFlags<hkcdRayQueryFlags::Enum, unsigned>, hkSimdFloat32 &, hkVector4f &);
}
// The rotation call passes the destination vector as its first argument.
extern void hkVector4f_setRotatedDir_hkMatrix3f(hkVector4f *, const hkMatrix3f &, const hkVector4f &);
// The position transform passes the destination vector as its first argument.
extern void hkVector4f_setTransformedPos_hkTransformf(hkVector4f *, const hkTransformf &,
                          const hkVector4f &);
extern const float real_7f7fffee;
namespace hkcdStaticTree {
struct Codec3Axis6 {
  hkUint8 m_xyz[3], m_hiData;
  hkUint16 m_loData;
  unsigned getData() const { return (unsigned(m_hiData) << 16) | m_loData; }
};
class DynamicStorage6;
template <class Storage> struct Tree {
  struct NodeContext {
    hkAabb m_bounds;
    hkVector4f m_extent;
    const Codec3Axis6 *m_node;
  };
  template <class Query>
  void processLeaf(Query &query, const NodeContext &leaf) const;
};
} // namespace hkcdStaticTree
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext
    LeafContext;

namespace hknpExternMeshShapeInternals {
struct BaseQuery {
  const hknpExternMeshShape *m_targetShape;
};
struct RayCastQuery : BaseQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpRayCastQuery *m_query;
  const hknpShapeTagCodec *m_shapeTagCodec;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hknpCollisionQueryCollector *m_collector;
  __forceinline void processLeaf(const LeafContext &leaf, const hkcdRay &ray);
};
} // namespace hknpExternMeshShapeInternals
__forceinline void
hknpExternMeshShapeInternals::RayCastQuery::processLeaf(const LeafContext &leaf,
                                                        const hkcdRay &ray) {
  const unsigned leafData = leaf.m_node->getData();
  const hknpShapeKeyPath &path = m_targetShapeInfo->m_shapeKeyPath;
  const int bits = path.m_size + m_targetShape->m_numShapeKeyBits;
  const unsigned targetShapeKey =
      (((unsigned(leafData) + 1) << (sizeof(path.m_key) * 8 - bits)) - 1) |
      (hknpShapeKeyPath_usedBitsMaskTable[path.m_size] & path.m_key);
  struct TriangleVertices {
    hkVector4f points[3];
  };
  TriangleVertices triangle;
  m_targetShape->m_geometry->getTriangleVertices(leafData, triangle.points);
  hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
  if (m_queryContext->m_shapeTagCodec) {
    hknpTriangleShape *targetTriangleShape = m_queryContext->m_targetTriangle;
    targetTriangleShape->_setVertices(triangle.points[0], triangle.points[1],
                                      triangle.points[2]);
    const hknpExternMeshShape &meshShape = *m_targetShape;
    const float &radius = meshShape.m_convexRadius;
    targetTriangleShape->m_convexRadius = radius;
    const hknpExternMeshShapeGeometry *mesh = meshShape.m_geometry;
    unsigned short targetShapeTag = mesh->getTriangleShapeTag(leafData);
    m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::RAY_CAST,
                            m_targetShapeInfo->m_body,
                            m_targetShapeInfo->m_rootShape, m_targetShape,
                            targetShapeKey, targetTriangleShape,
                            &targetChildShapeFilterData);
    if (m_query->m_filter) {
      hknpCollisionFilter::FilterInput shapeFilterInputA;
      shapeFilterInputA.m_filterData = m_query->m_filterData;
      shapeFilterInputA.m_body = 0;
      shapeFilterInputA.m_rootShape = 0;
      shapeFilterInputA.m_parentShape = 0;
      shapeFilterInputA.m_shapeKey = ~0u;
      shapeFilterInputA.m_shape = 0;
      hknpCollisionFilter::FilterInput shapeFilterInputB;
      shapeFilterInputB.m_filterData = targetChildShapeFilterData;
      shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
      shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
      shapeFilterInputB.m_parentShape = m_targetShape;
      shapeFilterInputB.m_shapeKey = targetShapeKey;
      shapeFilterInputB.m_shape = targetTriangleShape;
      if (!m_query->m_filter->isCollisionEnabled(
              hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA,
              shapeFilterInputB))
        return;
    }
  }
  hkSimdFloat32 fraction = m_collector->m_earlyOutThreshold;
  hkVector4f normal;
  hkcdRayCastResult hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
      ray, triangle.points[0], triangle.points[1], triangle.points[2],
      m_query->m_flags, fraction, normal);
  if (hitResult.m_value) {
    normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    hknpCollisionResult result;
    result.m_position.setZero();
    result.m_normal.setZero();
    result.m_fraction = real_7f7fffee;
    result.m_queryType = hknpCollisionQueryType::RAY_CAST;
    result.m_hitResult = 0;
    result.m_queryBodyInfo.m_shapeMaterialId =
        m_query->m_filterData.m_materialId;
    result.m_queryBodyInfo.m_shapeCollisionFilterInfo =
        m_query->m_filterData.m_collisionFilterInfo;
    result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
    result.m_hitBodyInfo.m_shapeMaterialId =
        targetChildShapeFilterData.m_materialId;
    result.m_hitBodyInfo.m_shapeCollisionFilterInfo =
        targetChildShapeFilterData.m_collisionFilterInfo;
    result.m_hitBodyInfo.m_shapeUserData =
        targetChildShapeFilterData.m_userData;
    result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body
                                        ? m_targetShapeInfo->m_body->m_id
                                        : hknpBodyId();
    hkVector4f rayEnd;
    rayEnd.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.m_direction,
                     fraction);
    hkVector4f_setRotatedDir_hkMatrix3f(&result.m_normal,
                  m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
    hkVector4f_setTransformedPos_hkTransformf(&result.m_position, *m_targetShapeInfo->m_shapeToWorld,
                  rayEnd);
    result.m_fraction = fraction.getReal();
    result.m_hitResult = hitResult.m_value;
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    m_collector->addHit(result);
  }
}

namespace hkcdTreeQueriesStacks {
template <int Capacity, class Slot> struct Dynamic;
}
template <template <int, class> class Stack, int Capacity, int Options>
struct hkcdTreeQueries {
  template <class Query> struct RayCastWrapperExternal {
    Query *m_query;
    hkcdRay m_ray;
    template <class Context> void processLeaf(const Context &leaf) const {
      m_query->processLeaf(leaf, m_ray);
    }
  };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::
    RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery>
        RayWrapper;

// src: SYMBOL 0x141681b00
template void RayWrapper::processLeaf<LeafContext>(const LeafContext &) const;
}   // namespace ns_hkcdTreeQueries_RayCastWrapperExternal_processLeaf_hknpExternMeshShapeInternals

// @f4 0x141681fc0  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.inl:300
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkcdStaticTree_Tree_processLeaf_hknpExternMeshShapeInternals_ShapeCastQueryScaled {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    __forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ac;
        ac.setSub(c, a);
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f normal;
        normal.setCross(ab, ac);
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST
    };
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
struct ShapeCastQueryScaled
{
    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        const hkUint32 triangleIndex = leaf.m_node->getData();
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hkVector4f vertices[3];
        m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);

        hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
        targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
        targetTriangleShape->m_convexRadius = m_shape->m_convexRadius;

        hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
        targetChildShapeInfo.m_parentShape = m_shape;
        targetChildShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
                m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_shape, shapeKey, targetTriangleShape,
                &targetChildShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = m_query->m_shape;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = targetTriangleShape;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return;
                }
            }
        }

        m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetTriangleShape,
            targetChildShapeFilterData, targetChildShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector,
            m_startCollector);
    }

    const hknpExternMeshShape* m_shape;
    void* m_pad08;
    hkTransformf m_queryToTarget;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x141681fc0
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hknpExternMeshShapeInternals::ShapeCastQueryScaled>
void hkcdStaticTree_Tree_processLeaf_ShapeCastQueryScaled(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>* tree,
    hknpExternMeshShapeInternals::ShapeCastQueryScaled& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    tree->processLeaf(q, leaf);
}
}   // namespace ns_hkcdStaticTree_Tree_processLeaf_hknpExternMeshShapeInternals_ShapeCastQueryScaled
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416823e0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    __forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f ac;
        ac.setSub(c, a);
        // normal.setCross(ab, ac), written out: the original's scheduling here takes the second product first
        hkVector4f normal;
        const __m128 cross1 = _mm_mul_ps(ac.m_quad, _mm_shuffle_ps(ab.m_quad, ab.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 cross0 = _mm_mul_ps(ab.m_quad, _mm_shuffle_ps(ac.m_quad, ac.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 diff = _mm_sub_ps(cross0, cross1);
        normal.m_quad = _mm_shuffle_ps(diff, diff, _MM_SHUFFLE(3, 0, 2, 1));
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST
    };
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
struct ShapeCastQueryUnscaled
{
    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        const hkUint32 triangleIndex = leaf.m_node->getData();
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hkVector4f vertices[3];
        m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);

        hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
        targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
        targetTriangleShape->m_convexRadius = m_shape->m_convexRadius;

        hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
        targetChildShapeInfo.m_parentShape = m_shape;
        targetChildShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
                m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_shape, shapeKey, targetTriangleShape,
                &targetChildShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = m_query->m_shape;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = targetTriangleShape;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return;
                }
            }
        }

        m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetTriangleShape,
            targetChildShapeFilterData, targetChildShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector,
            m_startCollector);
    }

    const hknpExternMeshShape* m_shape;
    void* m_pad08;
    hkTransformf m_queryToTarget;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

namespace hkcdStaticTree
{
class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
};
}

// src: PC_PDB_2019 0x1416823e0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>
//     ::processLeaf<hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64,Tree<DynamicStorage6>::Slot>,
//     AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled> >
void hkcdTreeQueries_UnaryTrampoline_processLeaf_AabbCastWrapperExternal(const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stack,
    hkcdTreeQueriesDynamic64::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled>& query, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141682800  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_2 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            m_collector->pushBack(shapeKey);
        }
        else
        {
            m_collector->pushBack(shapeKey);
        }
        return 1;
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

namespace hkcdStaticTree
{
class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
};
}

// src: PC_PDB_2019 0x141682800
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<
//     hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> > > >
void hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape(const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stack,
    hkcdTreeQueriesDynamic64::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> > >& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_2

// @f4 0x141682a10  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_3 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

namespace hkcdStaticTree
{
class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
};
}

// src: PC_PDB_2019 0x141682a10
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<
//     hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > >
void hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_2(const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stack,
    hkcdTreeQueriesDynamic64::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_3

// @f4 0x141682d40  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_4 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            m_collector->pushBack(shapeKey);
        }
        else
        {
            m_collector->pushBack(shapeKey);
        }
        return 1;
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

namespace hkcdStaticTree
{
class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
};
}

// src: PC_PDB_2019 0x141682d40
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<
//     hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> > > >
void hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_3(const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stack,
    hkcdTreeQueriesDynamic64::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> > >& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_4

// @f4 0x141682f50  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_5 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

namespace hkcdStaticTree
{
class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
};
}

// src: PC_PDB_2019 0x141682f50
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<
//     hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > >
void hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_4(const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stack,
    hkcdTreeQueriesDynamic64::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_5

// @f4 0x141683280  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_6 {
class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>
    hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpCollisionResult {
  struct BodyInfo {
    BodyInfo() {
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  virtual bool hasHit() const;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType {
enum Enum { RAY_CAST = 1 };
}
struct hknpShapeKeyPath {

  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const class hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
  class hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
};
struct __declspec(align(16)) hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
template <class T> class hkRelArray {
public:
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
  hkUint16 m_size;
  hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUlong m_userData;
  class hkRefCountedProperties *m_properties;
};
class hknpTriangleShape : public hknpShape {
public:
  hkVector4f *getVertices() { return m_vertices.begin(); }
  hkVector4f *getPlanes() { return m_planes.begin(); }

  __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b,
                                  const hkVector4f &c) {
    hkVector4f *vertices = getVertices();
    hkVector4f *planes = getPlanes();
    const hkVector4f origin = a;
    hkVector4f normal;
    hkVector4Util::setNormalOfTriangle(normal, origin, b, c);
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    hkVector4f plane;
    plane.setXYZ_W(normal, -origin.dot<3>(normal));
    plane.mul(invLength);
    vertices[0] = a;
    vertices[1] = b;
    vertices[2] = c;
    vertices[3] = a;
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);
    vertices[3].setInt24W(0);
    planes[0] = plane;
    planes[1].setNeg<4>(plane);
    planes[2] = plane;
    planes[3] = plane;
  }

  char m_convexData[8];
  hkRelArray<hkVector4f> m_vertices;
  char m_polytopeData[0xc];
  hkRelArray<hkVector4f> m_planes;
};

struct hknpExternMeshShapeGeometry : hkReferencedObject {
  virtual int getNumTriangles() const;
  virtual void getTriangleVertices(int index, hkVector4f *vertices) const;
  virtual unsigned short getTriangleShapeTag(int index) const;
};
class hknpExternMeshShape : public hknpShape {
public:
  char m_compositeData[0x38];
  const hknpExternMeshShapeGeometry *m_geometry;
};
namespace hkcdRayQueryFlags {
enum Enum { DEFAULT = 0 };
}
struct hkcdRayCastResult {
  unsigned m_value;
  hkcdRayCastResult(unsigned value) : m_value(value) {}
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  hkFlags<hkcdRayQueryFlags::Enum, unsigned> m_flags;
};
namespace hkcdRayCastTriangle {
hkcdRayCastResult safeUsingDynamicTolerance(
    const hkcdRay &, const hkVector4f &, const hkVector4f &, const hkVector4f &,
    hkFlags<hkcdRayQueryFlags::Enum, unsigned>, hkSimdFloat32 &, hkVector4f &);
}
// The rotation call passes the destination vector as its first argument.
extern void hkVector4f_setRotatedDir_hkMatrix3f(hkVector4f *, const hkMatrix3f &, const hkVector4f &);
// The position transform passes the destination vector as its first argument.
extern void hkVector4f_setTransformedPos_hkTransformf(hkVector4f *, const hkTransformf &,
                          const hkVector4f &);
extern const float real_7f7fffee;
namespace hkcdStaticTree {
struct Codec3Axis6 {
    hkUint8 m_xyz[3], m_hiData;
    hkUint16 m_loData;
    unsigned getData() const { return (unsigned(m_hiData) << 16) | m_loData; }
};
class DefaultTreeStorage6;
class DynamicStorage6;
template<class Storage> struct Tree {
    struct Slot;
    struct NodeContext {
        hkAabb m_bounds;
        hkVector4f m_extent;
        const Codec3Axis6* m_node;
    };
};
}
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext LeafContext;

namespace hknpExternMeshShapeInternals {
struct BaseQuery {
  const hknpExternMeshShape *m_targetShape;
};
struct RayCastQuery : BaseQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpRayCastQuery *m_query;
  const hknpShapeTagCodec *m_shapeTagCodec;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hknpCollisionQueryCollector *m_collector;
  __forceinline void processLeaf(const LeafContext& leaf, const hkcdRay &ray);
};
} // namespace hknpExternMeshShapeInternals
__forceinline void hknpExternMeshShapeInternals::RayCastQuery::processLeaf(
    const LeafContext& leaf, const hkcdRay &ray) {
  const unsigned leafData = leaf.m_node->getData();
  {
    const hknpShapeKeyPath &path = m_targetShapeInfo->m_shapeKeyPath;
    const int bits = path.m_size + m_targetShape->m_numShapeKeyBits;
    const unsigned targetShapeKey =
        (((unsigned(leafData) + 1) << (sizeof(path.m_key) * 8 - bits)) - 1) |
        (hknpShapeKeyPath_usedBitsMaskTable[path.m_size] & path.m_key);
    struct TriangleVertices { hkVector4f points[3]; };
    TriangleVertices triangle;
    m_targetShape->m_geometry->getTriangleVertices(leafData, triangle.points);
    hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
    if (m_queryContext->m_shapeTagCodec) {
      hknpTriangleShape *targetTriangleShape = m_queryContext->m_targetTriangle;
      targetTriangleShape->_setVertices(triangle.points[0], triangle.points[1], triangle.points[2]);
      const hknpExternMeshShape& meshShape = *m_targetShape;
      const float& radius = meshShape.m_convexRadius;
      targetTriangleShape->m_convexRadius = radius;
      const hknpExternMeshShapeGeometry* mesh = meshShape.m_geometry;
      unsigned short targetShapeTag = mesh->getTriangleShapeTag(leafData);
      m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::RAY_CAST,
                              m_targetShapeInfo->m_body,
                              m_targetShapeInfo->m_rootShape, m_targetShape,
                              targetShapeKey, targetTriangleShape,
                              &targetChildShapeFilterData);
      if (m_query->m_filter) {
        hknpCollisionFilter::FilterInput shapeFilterInputA;
        shapeFilterInputA.m_filterData = m_query->m_filterData;
        shapeFilterInputA.m_body = 0;
        shapeFilterInputA.m_rootShape = 0;
        shapeFilterInputA.m_parentShape = 0;
        shapeFilterInputA.m_shapeKey = ~0u;
        shapeFilterInputA.m_shape = 0;
        hknpCollisionFilter::FilterInput shapeFilterInputB;
        shapeFilterInputB.m_filterData = targetChildShapeFilterData;
        shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
        shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
        shapeFilterInputB.m_parentShape = m_targetShape;
        shapeFilterInputB.m_shapeKey = targetShapeKey;
        shapeFilterInputB.m_shape = targetTriangleShape;
        if (!m_query->m_filter->isCollisionEnabled(
                hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA,
                shapeFilterInputB))
          return;
      }
    }
    hkSimdFloat32 fraction = m_collector->m_earlyOutThreshold;
    hkVector4f normal;
    hkcdRayCastResult hitResult =
        hkcdRayCastTriangle::safeUsingDynamicTolerance(
            ray, triangle.points[0], triangle.points[1], triangle.points[2], m_query->m_flags,
            fraction, normal);
    if (hitResult.m_value) {
      normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
      hknpCollisionResult result;
      result.m_position.setZero();
      result.m_normal.setZero();
      result.m_fraction = real_7f7fffee;
      result.m_queryType = hknpCollisionQueryType::RAY_CAST;
      result.m_hitResult = 0;
      result.m_queryBodyInfo.m_shapeMaterialId =
          m_query->m_filterData.m_materialId;
      result.m_queryBodyInfo.m_shapeCollisionFilterInfo =
          m_query->m_filterData.m_collisionFilterInfo;
      result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
      result.m_hitBodyInfo.m_shapeMaterialId =
          targetChildShapeFilterData.m_materialId;
      result.m_hitBodyInfo.m_shapeCollisionFilterInfo =
          targetChildShapeFilterData.m_collisionFilterInfo;
      result.m_hitBodyInfo.m_shapeUserData =
          targetChildShapeFilterData.m_userData;
      result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body
                                          ? m_targetShapeInfo->m_body->m_id
                                          : hknpBodyId();
      hkVector4f rayEnd;
      rayEnd.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.m_direction,
                       fraction);
      hkVector4f_setRotatedDir_hkMatrix3f(&result.m_normal,
                    m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
      hkVector4f_setTransformedPos_hkTransformf(&result.m_position, *m_targetShapeInfo->m_shapeToWorld,
                    rayEnd);
      result.m_fraction = fraction.getReal();
      result.m_hitResult = hitResult.m_value;
      result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
      m_collector->addHit(result);
    }
  }

}

namespace hkcdTreeQueriesStacks {
template<int Capacity, class Slot> struct Dynamic;
}

template<template<int, class> class Stack, int Capacity, int Options>
struct hkcdTreeQueries {
    template<class Query> struct RayCastWrapperExternal {
        Query* m_query;
        hkcdRay m_ray;
        __forceinline void processLeaf(const LeafContext& leaf) {
            m_query->processLeaf(leaf, m_ray);
        }
    };
    template<class Traversal, int Mode> struct UnaryTrampoline {
        template<class Tree, class SlotStack, class Query>
        static void processLeaf(const Tree&, SlotStack&, Query& query, const LeafContext& context) {
            query.processLeaf(context);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> SlotStack;
typedef Queries::RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery> RayWrapper;

// src: PC_PDB_2019 0x141683280
template void Queries::UnaryTrampoline<Queries, 0>::processLeaf(
    const hkcdStaticTree::DefaultTreeStorage6&, SlotStack&, RayWrapper&, const LeafContext&);
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_6

// @f4 0x141683740  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShapeInternals_ShapeCastQueryScaled {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    __forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f ac;
        ac.setSub(c, a);
        // normal.setCross(ab, ac), written out: the original's scheduling here takes the second product first
        hkVector4f normal;
        const __m128 cross1 = _mm_mul_ps(ac.m_quad, _mm_shuffle_ps(ab.m_quad, ab.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 cross0 = _mm_mul_ps(ab.m_quad, _mm_shuffle_ps(ac.m_quad, ac.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 diff = _mm_sub_ps(cross0, cross1);
        normal.m_quad = _mm_shuffle_ps(diff, diff, _MM_SHUFFLE(3, 0, 2, 1));
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST
    };
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
struct ShapeCastQueryScaled
{
    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        const hkUint32 triangleIndex = leaf.m_node->getData();
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hkVector4f vertices[3];
        m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);

        hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
        targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
        targetTriangleShape->m_convexRadius = m_shape->m_convexRadius;

        hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
        targetChildShapeInfo.m_parentShape = m_shape;
        targetChildShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
                m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_shape, shapeKey, targetTriangleShape,
                &targetChildShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = m_query->m_shape;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = targetTriangleShape;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return;
                }
            }
        }

        m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetTriangleShape,
            targetChildShapeFilterData, targetChildShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector,
            m_startCollector);
    }

    const hknpExternMeshShape* m_shape;
    void* m_pad08;
    hkTransformf m_queryToTarget;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

namespace hkcdStaticTree
{
class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
};
}

// src: PC_PDB_2019 0x141683740
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>
//     ::processLeaf<hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64,Tree<DynamicStorage6>::Slot>,
//     hknpExternMeshShapeInternals::ShapeCastQueryScaled>
void hkcdTreeQueries_UnaryTrampoline_processLeaf_ShapeCastQueryScaled(const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stack,
    hknpExternMeshShapeInternals::ShapeCastQueryScaled& query, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShapeInternals_ShapeCastQueryScaled
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141683bf0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:567
// src: reasoned (segment clip against a four-vector bound pair)
//
// Two inclusive range tests build the two masks, then each of the two stored
// bound vectors is blended between "keep" and "clamp", and the caller learns
// whether all three axes overlapped.
__declspec(align(16)) struct Bounds
{
    char pad0[0x10];
    __m128 loA;    // +0x10
    __m128 hiA;    // +0x20
    __m128 loB;    // +0x30
    __m128 hiB;    // +0x40
};

__declspec(align(16)) struct Input
{
    __m128 low;    // +0
    __m128 high;   // +0x10
};

uint32_t hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpExternMeshShapeInternals(Bounds *self, Input *in)
{
    __m128 maskHigh;
    auto t1 = self->loA;
    maskHigh = _mm_cmple_ps((t1), (in->high));
    __m128 maskLow;
    auto t2 = in->low;
    maskLow = _mm_cmple_ps((t2), self->hiA);

    __m128 upper = _mm_or_ps(_mm_and_ps(self->loB, maskHigh),
                             _mm_andnot_ps(maskHigh, _mm_max_ps(self->loB, in->high)));
    __m128 lower = _mm_or_ps(_mm_andnot_ps(maskLow, _mm_min_ps(self->hiB, in->low)), _mm_and_ps(self->hiB, maskLow));

    self->loB = upper;
    self->hiB = lower;

    return (7 & _mm_movemask_ps(_mm_and_ps(maskLow, maskHigh))) == 7;
}

// @f4 0x141683c60  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:567
namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpExternMeshShapeInternals_hknpCollisionQueryCollector {
// src: PC_PDB_2019 0x141683c60
// hkcdTreeQueries<Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<...>>
//     ::processNode<DefaultTreeStorage6, Tree<DynamicStorage6>::NodeContext>(const NodeContext& node)
// (Havok/Physics/Physics/Collide/Shape/Composite/Mesh/Extern/hknpExternMeshShape.cpp): tests the node box against
// the query box and, on the axes where it misses, pulls the near-miss box in to the node.

// src: Havok (hkVector4fComparison)
class hkVector4fComparison
{
public:
    void setAnd(const hkVector4fComparison& a, const hkVector4fComparison& b) { m_mask = _mm_and_ps(a.m_mask, b.m_mask); }
    bool allAreSet() const { return (_mm_movemask_ps(m_mask) & 7) == 7; }

    __m128 m_mask;
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    hkVector4fComparison lessEqual(const hkVector4f& a) const
    {
        hkVector4fComparison cmp;
        cmp.m_mask = _mm_cmple_ps(m_quad, a.m_quad);
        return cmp;
    }

    void setMin(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_min_ps(a.m_quad, b.m_quad); }
    void setMax(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_max_ps(a.m_quad, b.m_quad); }

    void setSelect(const hkVector4fComparison& comp, const hkVector4f& trueValue, const hkVector4f& falseValue)
    {
        m_quad = _mm_or_ps(_mm_and_ps(comp.m_mask, trueValue.m_quad), _mm_andnot_ps(comp.m_mask, falseValue.m_quad));
    }

    __m128 m_quad;
};

// src: Havok (hkAabb)
class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdStaticTree
{
    class DynamicStorage6;
    class DefaultTreeStorage6;

    // src: PC_PDB_2019 (hkcdStaticTree::Tree<STORAGE>)
    template <class STORAGE>
    class Tree
    {
    public:
        // src: PC_PDB_2019 (Tree::NodeContext, the decoded node box of its Slot base)
        struct NodeContext
        {
            hkAabb m_aabb;   // 00
        };
    };
}

class hknpCollisionQueryCollector;

namespace hknpExternMeshShapeInternals
{
    // src: PC_PDB_2019 (hknpExternMeshShapeInternals::AabbOverlaps<COLLECTOR>)
    template <class COLLECTOR>
    struct AabbOverlaps;
}

namespace hkcdTreeQueriesStacks
{
    struct Dynamic;
}

// src: PC_PDB_2019 (hkcdTreeQueries<STACK, STACK_SIZE, FLAGS>)
template <class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    // src: PC_PDB_2019 (hkcdTreeQueries::BaseWrapper<QUERY>)
    template <class QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;   // 00
    };

    // src: PC_PDB_2019 (hkcdTreeQueries::AabbOverlapsNearMissAabbWrapper<QUERY>)
    template <class QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <class TREE, class NODE>
        unsigned int processNode(const NODE& node)
        {
            hkVector4fComparison minCmp = m_aabb.m_min.lessEqual(node.m_aabb.m_max);
            hkVector4fComparison maxCmp = node.m_aabb.m_min.lessEqual(m_aabb.m_max);

            hkVector4f nearMin; nearMin.setMax(m_nearMissAabb.m_min, node.m_aabb.m_max);
            hkVector4f nearMax; nearMax.setMin(m_nearMissAabb.m_max, node.m_aabb.m_min);
            m_nearMissAabb.m_min.setSelect(minCmp, m_nearMissAabb.m_min, nearMin);
            m_nearMissAabb.m_max.setSelect(maxCmp, m_nearMissAabb.m_max, nearMax);

            hkVector4fComparison both;
            both.setAnd(maxCmp, minCmp);
            return both.allAreSet();
        }

        hkAabb m_aabb;            // 10
        hkAabb m_nearMissAabb;    // 30
    };
};

template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>
    ::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >
    ::processNode<hkcdStaticTree::DefaultTreeStorage6, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(
        const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& node);
}   // namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpExternMeshShapeInternals_hknpCollisionQueryCollector

// @f4 0x141683db0  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:605
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpExternMeshShapeInternals_ShapeCastQueryScaled_processNode {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdStaticTree {
    class DefaultTreeStorage6;
    class DynamicStorage6;
    struct Codec3Axis6;
    template<class Storage> class Tree {
    public:
        struct Slot { hkAabb m_aabb; hkPadSpu<int> m_index; };
        struct NodeContext : Slot { const Codec3Axis6* m_node; };
    };
}
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpExternMeshShapeInternals {
    struct ShapeCastQueryBase {
        // The bytes preceding m_collector belong to the base query.
        unsigned char queryFields[136];
        hknpCollisionQueryCollector* m_collector;
        unsigned char remainingBaseFields[16];
    };
    struct ShapeCastQueryScaled : ShapeCastQueryBase {
        template<class Tree, class Node> unsigned int processNode(const Node& node) const;
        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        hkTransformf m_targetToWorldWithScale;
        int m_selectResult;
    };
};
namespace hkAabbUtil {
    void calcAabb(const hkTransformf& transform, const hkAabb& bounds, hkAabb& result);
}

// Test the query ray against the node bounds expanded by the swept shape's half extent.
// src: PC_PDB_2019 0x141683db0
template<> unsigned int hknpExternMeshShapeInternals::ShapeCastQueryScaled::processNode<hkcdStaticTree::DefaultTreeStorage6, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& node) const
{
	hkSimdFloat32 fraction;
	fraction = m_collector->m_earlyOutThreshold;
	hkAabb targetAabbWs;
	hkAabbUtil::calcAabb(m_targetToWorldWithScale, node.m_aabb, targetAabbWs);
	hkAabb extAabb;
	extAabb.m_min.setSub(targetAabbWs.m_min, m_halfExtent);
	extAabb.m_max.setAdd(targetAabbWs.m_max, m_halfExtent);
	hkVector4f d0;
	d0.setSub(extAabb.m_min, m_ray.m_origin);
	hkVector4f d1 = extAabb.m_max;
	d1.setSub(d1, m_ray.m_origin);
	hkVector4f t0 = d0;
	t0.setMul(t0, m_ray.m_invDirection);
	hkVector4f t1 = d1;
	t1.setMul(t1, m_ray.m_invDirection);
	hkVector4f tmin;
	tmin.setMin(t0, t1);
	hkVector4f tmax;
	tmax.setMax(t0, t1);
	hkSimdFloat32 entry = tmin.horizontalMax<3>();
	entry.setMax(entry, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	hkSimdFloat32 exit = tmax.horizontalMin<3>();
	hkSimdFloat32 limit = fraction;
	exit.setMin(exit, limit);
	return entry.isLessEqual(exit);
}
}   // namespace ns_hknpExternMeshShapeInternals_ShapeCastQueryScaled_processNode
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141684850  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:342
namespace ns_hkcdTreeQueries_rayCastExternal_hkcdStaticTree {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_RayCastWrapperExternal_hknpExternMeshShapeInternals_RayCastQuery(const void* tree, void* stack, void* wrapper);
}

struct Elem {
    uint8_t raw[48];
};

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray {
    Elem* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem*>(cur);
        } else {
            mem = static_cast<Elem*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem)));
        }
    }
};

struct Ray {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper {
    void* collector;
    uint64_t pad08;
    Ray ray;
    uint32_t pad40;
};

// Allocates a LIFO-backed traversal stack and runs a ray cast tree query.
// src: PC_PDB_2019 0x141684850
void hkcdTreeQueries_rayCast(const void* tree, const Ray& ray, void* query) {
    Wrapper masterQuery;
    masterQuery.collector = query;
    masterQuery.ray = ray;
    masterQuery.pad40 = 0xffffffffu;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_unary_RayCastWrapperExternal_hknpExternMeshShapeInternals_RayCastQuery(tree, &stack, &masterQuery);
}
}   // namespace ns_hkcdTreeQueries_rayCastExternal_hkcdStaticTree

// @f4 0x141684c60  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_AabbCastWrapperExternal {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[48]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* fastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void fastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)fastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    fastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

extern "C" void hkcdTreeQueries_unary_AabbCastWrapperExternal_hknpExternMeshShapeInternals_ShapeCastQueryUnscaled(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x141684c60
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_AabbCastWrapperExternal_hknpExternMeshShapeInternals_ShapeCastQueryUnscaled(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_AabbCastWrapperExternal

// @f4 0x141684d90  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpExternMeshShape {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[48]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* fastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void fastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)fastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    fastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

extern "C" void hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_hknpExternMeshShape(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x141684d90
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_hknpExternMeshShape(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpExternMeshShape

// @f4 0x141684ec0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpExternMeshShape_2 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[48]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* fastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void fastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)fastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    fastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

extern "C" void hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_hknpExternMeshShape_2(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x141684ec0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_hknpExternMeshShape_2(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpExternMeshShape_2

// @f4 0x141685120  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpExternMeshShape_4 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[48]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* fastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void fastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)fastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    fastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

extern "C" void hkcdTreeQueries_unary_DefaultTreeStorage6_hknpExternMeshShapeInternals_hknpCollisionQueryCollector(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x141685120
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_DefaultTreeStorage6_hknpExternMeshShapeInternals_hknpCollisionQueryCollector(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpExternMeshShape_4

// @f4 0x141685250  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_DynamicStorage6_Slot_AabbCastWrapperExternal {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1: hknpExternMeshShape.cpp (Physics/Collide/Shape/Composite/Mesh/Extern) queries.

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    __forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

namespace hkcdTriangleUtil
{
__forceinline void calcNonUnitNormal(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC,
    hkVector4f& normalOut)
{
    hkVector4f vAB;
    vAB.setSub(vB, vA);
    hkVector4f vAC;
    vAC.setSub(vC, vA);
    normalOut.setCross(vAB, vAC);
}
}

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f normal;
        hkcdTriangleUtil::calcNonUnitNormal(a, b, c, normal);
        const hkSimdFloat32 invLength = normal.lengthInverse<3>();
        normal.setPlaneConstant(a);
        normal.mul(invLength);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = normal;
        planes[1].setNeg<4>(normal);
        planes[2] = normal;
        planes[3] = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;

// An index into the world's material library.
struct hknpMaterialId : public hknpMaterialIdBase
{
    __forceinline hknpMaterialId() {}
    __forceinline explicit hknpMaterialId(hkUint16 i) : hknpMaterialIdBase(i) {}
    __forceinline hknpMaterialId(hknpMaterialIdBase b) : hknpMaterialIdBase(b.value()) {}
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED,
        RAY_CAST,
        SHAPE_CAST,
        GET_CLOSEST_POINTS
    };
};

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

// A body's index in the world's body array.
struct hknpBodyId : public hknpBodyIdBase
{
    __forceinline hknpBodyId() {}
    __forceinline explicit hknpBodyId(hkUint32 i) : hknpBodyIdBase(i) {}
    __forceinline hknpBodyId(hknpBodyIdBase b) : hknpBodyIdBase(b.value()) {}
};

class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_aabb[0x10];
    hknpBodyId m_id;
};


class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};


struct hkcdRayQueryFlags
{
    enum Enum
    {
        NO_FLAGS = 0
    };
};

struct hkcdRayCastResult
{
    __forceinline hkcdRayCastResult() {}
    __forceinline hkBool32 isHit() const { return m_value; }

    int m_value;
};

namespace hkcdRayCastTriangle
{
hkcdRayCastResult safeUsingDynamicTolerance(const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB,
    const hkVector4f& vC, hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags, hkSimdFloat32& fractionInOut,
    hkVector4f& nonUnitNormalOut);
}

struct hknpRayCastQuery : hknpCollisionQuery
{
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, hkUint32> m_flags;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId(hknpBodyId::invalid());
}

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkReal m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;

    __forceinline const hkSimdFloat32& getEarlyOutHitFraction() const { return m_earlyOutHitFraction; }

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    hkRefPtr<const Mesh> m_mesh;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkVector4f m_origin;
    hkVector4f m_direction;
};

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startPointCollector) const;
};
template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 6 bytes: 4 bits per side and axis relative to the parent, plus 24 bits of data.
	struct Aabb6BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline hkUint32 getLeafData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 16) | m_loData; }

		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}


		hkUint8 m_xyz[3];
		hkUint8 m_hiData;
		hkUint16 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis6 : public hkcdCompressedAabbCodecs::Aabb6BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_aabb = this->m_domain;
			context.m_index = 0;
			context.m_node = this->m_nodes.begin();
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset() * 2;
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->m_nodes.begin() + slot.m_index;
			context.m_aabb = slot.m_aabb;
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6>
	{
	};
}

namespace hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const int size = getSize();
			const T& value = m_stack.begin()[size - 1];
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

namespace hknpExternMeshShapeInternals
{
struct ShapeCastQueryBase
{
    __forceinline void processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hkcdVertex vertices[3];
        m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);

        hknpTriangleShape* triangleShape = m_queryContext->m_targetTriangle;
        triangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
        triangleShape->m_convexRadius = m_shape->m_convexRadius;

        hknpShapeQueryInfo targetShapeInfo(*m_targetShapeInfo);
        targetShapeInfo.m_parentShape = m_shape;
        targetShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::SHAPE_CAST, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, triangleShape, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = m_query->m_shape;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = triangleShape;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return;
                }
            }
        }

        m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, triangleShape,
            targetShapeFilterData, targetShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector,
            m_startPointCollector);
    }

    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        processLeaf(leaf.m_node->getLeafData());
    }

    const hknpExternMeshShape* m_shape;
    hkTransformf m_queryToTarget;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startPointCollector;
};
}

namespace hknpExternMeshShapeInternals
{
struct ShapeCastQueryUnscaled : public ShapeCastQueryBase
{
    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, const hkcdRay& ray)
    {
        ShapeCastQueryBase::processLeaf(leaf);
    }

    // Per-child node filter the cast wrappers apply after their slab test; every node is enabled here.
    template <typename NODE_CONTEXT>
    __forceinline hkBool32 isNodeEnabled(const NODE_CONTEXT& node) const
    {
        return true;
    }
};
}

namespace hknpExternMeshShapeInternals
{
struct RayCastQuery
{
    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf,
        const hkcdRay& ray)
    {
        processLeaf(leaf.m_node->getLeafData(), ray);
    }

    __forceinline void processLeaf(int leafShapeKey, const hkcdRay& ray)
    {
        const int triangleIndex = leafShapeKey;
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hkVector4f vertices[3];
        m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);

        hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpTriangleShape* triangleShape = m_queryContext->m_targetTriangle;
            triangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
            triangleShape->m_convexRadius = m_shape->m_convexRadius;

            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, triangleShape, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = 0;
                shapeFilterInputA.m_rootShape = 0;
                shapeFilterInputA.m_parentShape = 0;
                shapeFilterInputA.m_shapeKey = 0xffffffff;
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = triangleShape;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA,
                        shapeFilterInputB))
                {
                    return;
                }
            }
        }

        hkSimdFloat32 fraction = m_collector->getEarlyOutHitFraction();
        hkVector4f normal;
        const hkcdRayCastResult rayResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(ray, vertices[0],
            vertices[1], vertices[2], m_query->m_flags, fraction, normal);
        if (rayResult.isHit())
        {
            normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();

            hknpCollisionResult result;
            result.m_queryType = hknpCollisionQueryType::RAY_CAST;
            result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
            result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
            result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;

            result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
            result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
            result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
            result.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(m_targetShapeInfo->m_body);

            hkVector4f position;
            position.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.m_direction, fraction);
            result.m_normal.setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
            result.m_position.setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
            result.m_hitResult = rayResult.m_value;
            result.m_fraction = fraction.getReal();
            result.m_hitBodyInfo.m_shapeKey = shapeKey;

            m_collector->addHit(result);
        }
    }

    // Per-child node filter of the tree wrappers; every node is enabled here.
    template <typename NODE_CONTEXT>
    __forceinline hkBool32 isNodeEnabled(const NODE_CONTEXT& node) const
    {
        return true;
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpRayCastQuery* m_query;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    hknpCollisionQueryCollector* m_collector;
};
}


// Ray against AABB (slab test in ray space): true when the ray enters the box before *hitFractionInOut,
// which then receives the entry fraction.
__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* hitFractionInOut)
{
	const hkSimdReal fraction = *hitFractionInOut;
	hkAabb local; local.m_max.setSub(aabb.m_max, ray.m_origin); local.m_min.setSub(aabb.m_min, ray.m_origin);
	hkVector4 t0; t0.setMul(ray.m_invDirection, local.m_min);
	hkVector4 t1; t1.setMul(ray.m_invDirection, local.m_max);
	hkVector4 tMin; tMin.setMin(t0, t1);
	hkVector4 tMax; tMax.setMax(t0, t1);
	hkSimdReal tNear; tNear.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
	hkSimdReal tFar; tFar.setMin(tMax.horizontalMin<3>(), fraction);
	*hitFractionInOut = tNear;
	return tNear.isLessEqual(tFar);
}

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Member
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children) { return query.template processChildren<TREE>(children); }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Member::call(query, children); }
	};

	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		hkPadSpu<QUERY*> m_query;
	};

	// Sweeps an AABB (m_ray.m_origin, grown by m_halfExtents) along the ray; visits the nodes it hits, the nearer child first.
	template <typename QUERY>
	struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkVector4 halfExtents = m_halfExtents;
			hkAabb expanded; expanded.m_min.setSub(context.m_aabb.m_min, halfExtents); expanded.m_max.setAdd(context.m_aabb.m_max, halfExtents);
			hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
			return hkcdIntersectRayAabb(m_ray, expanded, &fraction);
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children) const
		{
			hkAabb expanded0; expanded0.m_min.setSub(children[0].m_aabb.m_min, m_halfExtents); expanded0.m_max.setAdd(children[0].m_aabb.m_max, m_halfExtents);
			const hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
			hkAabb expanded1; expanded1.m_min.setSub(children[1].m_aabb.m_min, m_halfExtents); expanded1.m_max.setAdd(children[1].m_aabb.m_max, m_halfExtents);
			hkSimdReal t0 = fraction;
			hkSimdReal t1 = fraction;
			const int mask = ((hkcdIntersectRayAabb(m_ray, expanded0, &t0) && this->m_query->isNodeEnabled(children[0])) ? 1 : 0) | ((hkcdIntersectRayAabb(m_ray, expanded1, &t1) && this->m_query->isNodeEnabled(children[1])) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = t1.isLess(t0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		hkVector4 m_halfExtents;
		mutable int m_selectResult;
	};

	// Casts m_ray through the tree; visits the nodes it hits, the nearer child first.
	template <typename QUERY>
	struct RayCastWrapperExternal : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
			return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction);
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children) const
		{
			const hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
			hkSimdReal t0 = fraction;
			hkSimdReal t1 = fraction;
			const int mask = (hkcdIntersectRayAabb(m_ray, children[0].m_aabb, &t0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, children[1].m_aabb, &t1) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = t1.isLess(t0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		mutable int m_selectResult;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> hkcdStaticTreeDynamic6;

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	const int stackBase = stackInstance.getSize();
	NodeContext context;
	tree.getRootContext(context);
	if (!query.template processNode<TREE>(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;	// neither child is hit before the current best: take the next slot from the stack
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = query.m_selectResult;
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, 0>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:

		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

// src: PC_PDB_2019 0x141685250
template void hkcdTreeQueriesDynamic64::unary<hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTreeDynamic6::Slot>, hkcdTreeQueriesDynamic64::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled> >(const hkcdStaticTree::DefaultTreeStorage6& tree, hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTreeDynamic6::Slot>& stackInstance, hkcdTreeQueriesDynamic64::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled>& query);
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_DynamicStorage6_Slot_AabbCastWrapperExternal
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141685aa0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_hknpExternMeshShape {
// src: PC_PDB_2019 0x141685aa0
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" {
    extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[33];
    extern __declspec(align(16)) const unsigned int hkcdStaticTree_Codec3Axis_v_mask[4];
}

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& leftNode, const Codec3Axis& rightNode, hkAabb& leftOut, hkAabb& rightOut)
		{
			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(hkcdStaticTree_Codec3Axis_v_mask);

			hkIntVector v0; v0.loadNotAligned<1>((const hkUint32*)leftNode.m_xyz);
			v0.setSplit8To32(v0);
			hkIntVector hi0; hi0.setShiftRight32<4>(v0);
			hkIntVector lo0; lo0.setAnd(v0, mask);

			hkIntVector v1; v1.loadNotAligned<1>((const hkUint32*)rightNode.m_xyz);
			v1.setSplit8To32(v1);
			hkIntVector hi1; hi1.setShiftRight32<4>(v1);
			hkIntVector lo1; lo1.setAnd(v1, mask);

			hkVector4f fLo0, fHi0, fLo1, fHi1;
			hi0.convertS32ToF32(fHi0);
			lo0.convertS32ToF32(fLo0);
			hi1.convertS32ToF32(fHi1);
			lo1.convertS32ToF32(fLo1);

			fLo0.mul(fLo0); fHi0.mul(fHi0); fLo1.mul(fLo1); fHi1.mul(fHi1);
			leftOut.m_min.setAddMul(parent.m_min, fHi0, scale);
			leftOut.m_max.setSubMul(parent.m_max, fLo0, scale);
			rightOut.m_min.setAddMul(parent.m_min, fHi1, scale);
			rightOut.m_max.setSubMul(parent.m_max, fLo1, scale);
		}
	};

	struct Codec3Axis6 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint16 m_loData;
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = slot.m_aabb;
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context;
		}
		__forceinline const Slot& slotFromContext(const NodeContext& context) const { return context; }
		__forceinline NodeContext contextFromSlot(const Slot& slot) const
		{
			NodeContext c;
			setContextFromSlot(slot, c);
			return c;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int leftIdx = (int)parent.m_index + 1;
			const int rightIdx = (int)parent.m_index + parent.m_node->getDelta() * 2;
			children[0].m_index = leftIdx;
			children[1].m_index = rightIdx;
			const Codec* left = this->getNode(leftIdx, prefetch);
			const Codec* right = this->getNode(rightIdx, prefetch);
			children[0].m_node = left;
			children[1].m_node = right;
			Codec3Axis::unpack(parent.m_aabb, *left, *right, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_localMemory = hkAllocateStack<T>(capacity);
		m_initialCapacity = capacity;
		this->m_data = m_localMemory;
		this->m_size = 0;
		this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

// Physics stubs matching Fallout 4 PDB exact layouts
struct hknpCollisionQueryType { enum Enum { AABB_OVERLAPS = 5 }; };
struct hknpCollisionDispatchType { enum Enum {}; };
struct hknpShapeType { enum Enum {}; };
class hkRefCountedProperties;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
struct hknpBodyIdPair;
class hknpWorld;
class hknpCollisionFilter;
struct hknpShapeTagCodec;
struct hknpExternMeshShapeBuildContext;
struct hknpBodyId
{
	hkUint32 m_serialAndIndex;
	__forceinline hknpBodyId() {}
	__forceinline explicit hknpBodyId(hkUint32 v) : m_serialAndIndex(v) {}
	__forceinline void setInvalid() { m_serialAndIndex = 0x7fffffff; }
	__forceinline static hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }
};
struct hknpMaterialId
{
	hkUint16 m_value;
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId& operator=(const hknpMaterialId& o) { m_value = o.m_value; return *this; }
};
struct hknpCollisionFlags { hkUint32 m_flags; };
struct hknpMotionId { hkUint32 m_value; };
struct hknpBodyQualityId { hkUint8 m_value; };
struct hkAabb16 { hkUint16 m_min[4]; hkUint16 m_max[4]; };
struct hkcdSimdTree { hkUint64 m_pad[3]; };

template <typename T>
struct hknpSparseCompactMap
{
	hkUint32 m_secondaryKeyMask;
	hkUint32 m_sencondaryKeyBits;
	hkArray<hkUint16, hkContainerHeapAllocator> m_primaryKeyToIndex;
	hkArray<hkUint16, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<FlagsEnum, hkUint16> m_flags;
	hkUint8 m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
	hkFloat32 m_convexRadius;
	hkUint64 m_userData;
	hkRefCountedProperties* m_properties;
	__forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }
};

class hknpCompositeShape : public hknpShape
{
public:
	hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
	hkUint32 m_shapeTagCodecInfo;
};

struct hknpShapeKeyPath
{
	hkUint32 m_key;
	int m_size;
	__forceinline hkUint32 makeKey(hkUint32 subKey, int numBits) const
	{
		int newSize = numBits + m_size;
		hkUint32 parent = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
		hkUint32 shifted = ((subKey + 1) << (sizeof(hkUint32) * 8 - newSize)) - 1;
		return parent | shifted;
	}
};

struct hknpShapeQueryInfo
{
	hkPadSpu<const class hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

struct hknpQueryFilterData
{
	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
	__forceinline hknpQueryFilterData()
	{
		m_materialId.m_value = 0xffff;
		m_collisionFilterInfo = 0;
		m_userData = 0;
	}
};

struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkUint8 m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
	hkAabb m_aabb;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	hkUint32 m_externallyAllocatedTriangles;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hkUint32> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};
	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;

	__forceinline hknpCollisionResult() { clear(); }
	__forceinline void clear()
	{
		m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e38f;
		m_hitResult = 0;
	}
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
	virtual void reset() = 0;
	virtual void addHit(const hknpCollisionResult& result) = 0;
	virtual bool hasHit() const = 0;
	virtual int getNumHits() const = 0;
	virtual const hknpCollisionResult* getHits() const = 0;
};

class __declspec(align(16)) hknpBody
{
public:
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	hkUint32 m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	hkUint32 m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	hkUint8 m_timAngle;
	hkUint16 m_maxTimDistance;
	hkUint16 m_maxContactDistance;
	hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hkUint8, hkUint8> m_spuFlags;
	hkUint8 m_shapeSizeDiv16;
	hkUint64 m_motionToBodyRotation;
	hkUint64 m_userData;
	__forceinline hknpBodyId getId() const { return m_id; }
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		const hknpBody* m_body;
		const hknpShape* m_rootShape;
		const hknpShape* m_parentShape;
		hkUint32 m_shapeKey;
		const hknpShape* m_shape;
	};
	hkUint8 m_type;
	virtual int filterBodyPairs(const hknpWorld&, hknpBodyIdPair*, int) = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hkUint8) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const = 0;
};

struct hknpShapeTagCodec : public hkReferencedObject
{
	hkUint8 m_type;
	virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*, hknpQueryFilterData*) const = 0;
	virtual void decode(hkUint16, hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*, const hknpShape*, hkUint32, const hknpShape*, hknpQueryFilterData*) const = 0;
};

class hknpExternMeshShapeGeometry : public hkReferencedObject
{
public:
	virtual int getNumTriangles() const = 0;
	virtual void getTriangleVertices(int, hkVector4f*) const = 0;
	virtual hkUint16 getTriangleShapeTag(int) const = 0;
	virtual bool isMutable() const = 0;
};

struct hknpExternMeshShapeData : public hkReferencedObject
{
	hkcdStaticTree::DefaultTreeStorage6 m_aabbTree;
	hkcdSimdTree m_simdTree;
	hknpExternMeshShapeBuildContext* m_buildContext;
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
	const hknpExternMeshShapeGeometry* m_geometry;
	const hknpExternMeshShapeData* m_boundingVolumeData;
	__forceinline const hknpExternMeshShapeGeometry* getGeometry() const { return m_geometry; }
};

struct hknpAabbQueryUtil
{
	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody, hkUint32 targetShapeKey, hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult result;
		result.m_queryType = hknpCollisionQueryType::AABB_OVERLAPS;
		result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->getId() : hknpBodyId::invalid();
		result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->getId() : hknpBodyId::invalid();
		result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
		collector->addHit(result);
	}
	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryShapeFilterData, const hknpBody* __restrict targetBody, hkUint32 targetShapeKey, const hknpQueryFilterData& targetShapeFilterData, hkArray<hkUint32, hkContainerHeapAllocator>* results)
	{
		(void)queryBody; (void)queryShapeFilterData; (void)targetBody; (void)targetShapeFilterData;
		results->pushBack(targetShapeKey);
	}
	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody, hkUint32 targetShapeKey, hkArray<hkUint32, hkContainerHeapAllocator>* results)
	{
		(void)queryBody; (void)targetBody;
		results->pushBack(targetShapeKey);
	}
	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryShapeFilterData, const hknpBody* __restrict targetBody, hkUint32 targetShapeKey, const hknpQueryFilterData& targetShapeFilterData, hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult result;
		result.m_queryType = hknpCollisionQueryType::AABB_OVERLAPS;
		result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->getId() : hknpBodyId::invalid();
		result.m_queryBodyInfo.m_shapeMaterialId = queryShapeFilterData.m_materialId;
		result.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryShapeFilterData.m_collisionFilterInfo;
		result.m_queryBodyInfo.m_shapeUserData = queryShapeFilterData.m_userData;
		result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->getId() : hknpBodyId::invalid();
		result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
		result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
		result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
		result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
		collector->addHit(result);
	}
};

namespace hknpExternMeshShapeInternals
{
	struct BaseQuery
	{
		const hknpExternMeshShape* m_targetShape;
	};

	template <typename COLLECTOR>
	struct AabbOverlaps : public BaseQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		COLLECTOR* m_collector;

		__forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context)
		{
			const hkUint32 triIdx = context.m_node->getData();
			const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triIdx, m_targetShape->getNumShapeKeyBits());
			if (m_queryContext->m_shapeTagCodec)
			{
				hknpQueryFilterData targetFilterData = *m_targetShapeFilterData;
				const hkUint16 tag = m_targetShape->getGeometry()->getTriangleShapeTag(triIdx);
				m_shapeTagCodec->decode(tag, hknpCollisionQueryType::AABB_OVERLAPS, m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, 0, &targetFilterData);
				if (m_query->m_filter)
				{
					hknpCollisionFilter::FilterInput inputA;
					inputA.m_filterData = m_query->m_filterData;
					inputA.m_body = m_queryShapeInfo->m_body;
					inputA.m_rootShape = m_queryShapeInfo->m_rootShape;
					inputA.m_parentShape = m_queryShapeInfo->m_parentShape;
					inputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.m_key;
					inputA.m_shape = 0;

					hknpCollisionFilter::FilterInput inputB;
					inputB.m_filterData = targetFilterData;
					inputB.m_body = m_targetShapeInfo->m_body;
					inputB.m_rootShape = m_targetShapeInfo->m_rootShape;
					inputB.m_parentShape = m_targetShape;
					inputB.m_shapeKey = shapeKey;
					inputB.m_shape = 0;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::AABB_OVERLAPS, true, inputA, inputB))
					{
						return;
					}
				}
				hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_query->m_filterData, m_targetShapeInfo->m_body, shapeKey, targetFilterData, m_collector);
			}
			else
			{
				hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
			}
		}
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
	};

	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_aabb.overlaps(context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 call(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 call(const NODE_CONTEXT* children)
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBase = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		tree.initializeRootContext(context);
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					const hkUint32 mask = query.call(children);
					if (mask)
					{
						switch (mask)
						{
						case 1:
							context = children[0];
							continue;
						case 2:
							context = children[1];
							continue;
						case 3:
							{
								const int order = query.select();
								tree.setSlotFromContext(children[1 - order], stackInstance.push());
								context = children[order];
								continue;
							}
						default:
							break;
						}
					}
				}
				else
				{
					tree.processLeaf(context, query);
				}
				if (stackInstance.m_stack.getSize() <= stackBase)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdStaticTree::DefaultTreeStorage6,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > >
>(
    const hkcdStaticTree::DefaultTreeStorage6&,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > >&
);
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_hknpExternMeshShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416866b0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_hknpExternMeshShape_3 {
// src: PC_PDB_2019 0x1416866b0
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" {
    extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[33];
    extern __declspec(align(16)) const unsigned int hkcdStaticTree_Codec3Axis_v_mask[4];
}

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& leftNode, const Codec3Axis& rightNode, hkAabb& leftOut, hkAabb& rightOut)
		{
			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(hkcdStaticTree_Codec3Axis_v_mask);

			hkIntVector v0; v0.loadNotAligned<1>((const hkUint32*)leftNode.m_xyz);
			v0.setSplit8To32(v0);
			hkIntVector hi0; hi0.setShiftRight32<4>(v0);
			hkIntVector lo0; lo0.setAnd(v0, mask);

			hkIntVector v1; v1.loadNotAligned<1>((const hkUint32*)rightNode.m_xyz);
			v1.setSplit8To32(v1);
			hkIntVector hi1; hi1.setShiftRight32<4>(v1);
			hkIntVector lo1; lo1.setAnd(v1, mask);

			hkVector4f fLo0, fHi0, fLo1, fHi1;
			hi0.convertS32ToF32(fHi0);
			lo0.convertS32ToF32(fLo0);
			hi1.convertS32ToF32(fHi1);
			lo1.convertS32ToF32(fLo1);

			fLo0.mul(fLo0); fHi0.mul(fHi0); fLo1.mul(fLo1); fHi1.mul(fHi1);
			leftOut.m_min.setAddMul(parent.m_min, fHi0, scale);
			leftOut.m_max.setSubMul(parent.m_max, fLo0, scale);
			rightOut.m_min.setAddMul(parent.m_min, fHi1, scale);
			rightOut.m_max.setSubMul(parent.m_max, fLo1, scale);
		}
	};

	struct Codec3Axis6 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint16 m_loData;
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = slot.m_aabb;
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context;
		}
		__forceinline const Slot& slotFromContext(const NodeContext& context) const { return context; }
		__forceinline NodeContext contextFromSlot(const Slot& slot) const
		{
			NodeContext c;
			setContextFromSlot(slot, c);
			return c;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int leftIdx = (int)parent.m_index + 1;
			const int rightIdx = (int)parent.m_index + parent.m_node->getDelta() * 2;
			children[0].m_index = leftIdx;
			children[1].m_index = rightIdx;
			const Codec* left = this->getNode(leftIdx, prefetch);
			const Codec* right = this->getNode(rightIdx, prefetch);
			children[0].m_node = left;
			children[1].m_node = right;
			Codec3Axis::unpack(parent.m_aabb, *left, *right, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_localMemory = hkAllocateStack<T>(capacity);
		m_initialCapacity = capacity;
		this->m_data = m_localMemory;
		this->m_size = 0;
		this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

// Physics stubs matching Fallout 4 PDB exact layouts
struct hknpCollisionQueryType { enum Enum { AABB_OVERLAPS = 5 }; };
struct hknpCollisionDispatchType { enum Enum {}; };
struct hknpShapeType { enum Enum {}; };
class hkRefCountedProperties;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
struct hknpBodyIdPair;
class hknpWorld;
class hknpCollisionFilter;
struct hknpShapeTagCodec;
struct hknpExternMeshShapeBuildContext;
struct hknpBodyId
{
	hkUint32 m_serialAndIndex;
	__forceinline hknpBodyId() {}
	__forceinline explicit hknpBodyId(hkUint32 v) : m_serialAndIndex(v) {}
	__forceinline void setInvalid() { m_serialAndIndex = 0x7fffffff; }
	__forceinline static hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }
};
struct hknpMaterialId
{
	hkUint16 m_value;
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId& operator=(const hknpMaterialId& o) { m_value = o.m_value; return *this; }
};
struct hknpCollisionFlags { hkUint32 m_flags; };
struct hknpMotionId { hkUint32 m_value; };
struct hknpBodyQualityId { hkUint8 m_value; };
struct hkAabb16 { hkUint16 m_min[4]; hkUint16 m_max[4]; };
struct hkcdSimdTree { hkUint64 m_pad[3]; };

template <typename T>
struct hknpSparseCompactMap
{
	hkUint32 m_secondaryKeyMask;
	hkUint32 m_sencondaryKeyBits;
	hkArray<hkUint16, hkContainerHeapAllocator> m_primaryKeyToIndex;
	hkArray<hkUint16, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<FlagsEnum, hkUint16> m_flags;
	hkUint8 m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
	hkFloat32 m_convexRadius;
	hkUint64 m_userData;
	hkRefCountedProperties* m_properties;
	__forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }
};

class hknpCompositeShape : public hknpShape
{
public:
	hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
	hkUint32 m_shapeTagCodecInfo;
};

struct hknpShapeKeyPath
{
	hkUint32 m_key;
	int m_size;
	__forceinline hkUint32 makeKey(hkUint32 subKey, int numBits) const
	{
		int newSize = numBits + m_size;
		hkUint32 parent = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
		hkUint32 shifted = ((subKey + 1) << (sizeof(hkUint32) * 8 - newSize)) - 1;
		return parent | shifted;
	}
};

struct hknpShapeQueryInfo
{
	hkPadSpu<const class hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

struct hknpQueryFilterData
{
	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
	__forceinline hknpQueryFilterData()
	{
		m_materialId.m_value = 0xffff;
		m_collisionFilterInfo = 0;
		m_userData = 0;
	}
};

struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkUint8 m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
	hkAabb m_aabb;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	hkUint32 m_externallyAllocatedTriangles;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hkUint32> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};
	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;

	__forceinline hknpCollisionResult() { clear(); }
	__forceinline void clear()
	{
		m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e38f;
		m_hitResult = 0;
	}
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
	virtual void reset() = 0;
	virtual void addHit(const hknpCollisionResult& result) = 0;
	virtual bool hasHit() const = 0;
	virtual int getNumHits() const = 0;
	virtual const hknpCollisionResult* getHits() const = 0;
};

class __declspec(align(16)) hknpBody
{
public:
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	hkUint32 m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	hkUint32 m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	hkUint8 m_timAngle;
	hkUint16 m_maxTimDistance;
	hkUint16 m_maxContactDistance;
	hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hkUint8, hkUint8> m_spuFlags;
	hkUint8 m_shapeSizeDiv16;
	hkUint64 m_motionToBodyRotation;
	hkUint64 m_userData;
	__forceinline hknpBodyId getId() const { return m_id; }
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		const hknpBody* m_body;
		const hknpShape* m_rootShape;
		const hknpShape* m_parentShape;
		hkUint32 m_shapeKey;
		const hknpShape* m_shape;
	};
	hkUint8 m_type;
	virtual int filterBodyPairs(const hknpWorld&, hknpBodyIdPair*, int) = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hkUint8) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const = 0;
};

struct hknpShapeTagCodec : public hkReferencedObject
{
	hkUint8 m_type;
	virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*, hknpQueryFilterData*) const = 0;
	virtual void decode(hkUint16, hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*, const hknpShape*, hkUint32, const hknpShape*, hknpQueryFilterData*) const = 0;
};

class hknpExternMeshShapeGeometry : public hkReferencedObject
{
public:
	virtual int getNumTriangles() const = 0;
	virtual void getTriangleVertices(int, hkVector4f*) const = 0;
	virtual hkUint16 getTriangleShapeTag(int) const = 0;
	virtual bool isMutable() const = 0;
};

struct hknpExternMeshShapeData : public hkReferencedObject
{
	hkcdStaticTree::DefaultTreeStorage6 m_aabbTree;
	hkcdSimdTree m_simdTree;
	hknpExternMeshShapeBuildContext* m_buildContext;
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
	const hknpExternMeshShapeGeometry* m_geometry;
	const hknpExternMeshShapeData* m_boundingVolumeData;
	__forceinline const hknpExternMeshShapeGeometry* getGeometry() const { return m_geometry; }
};

struct hknpAabbQueryUtil
{
	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody, hkUint32 targetShapeKey, hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult result;
		result.m_queryType = hknpCollisionQueryType::AABB_OVERLAPS;
		result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->getId() : hknpBodyId::invalid();
		result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->getId() : hknpBodyId::invalid();
		result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
		collector->addHit(result);
	}
	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryShapeFilterData, const hknpBody* __restrict targetBody, hkUint32 targetShapeKey, const hknpQueryFilterData& targetShapeFilterData, hkArray<hkUint32, hkContainerHeapAllocator>* results)
	{
		(void)queryBody; (void)queryShapeFilterData; (void)targetBody; (void)targetShapeFilterData;
		results->pushBack(targetShapeKey);
	}
	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody, hkUint32 targetShapeKey, hkArray<hkUint32, hkContainerHeapAllocator>* results)
	{
		(void)queryBody; (void)targetBody;
		results->pushBack(targetShapeKey);
	}
	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryShapeFilterData, const hknpBody* __restrict targetBody, hkUint32 targetShapeKey, const hknpQueryFilterData& targetShapeFilterData, hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult result;
		result.m_queryType = hknpCollisionQueryType::AABB_OVERLAPS;
		result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->getId() : hknpBodyId::invalid();
		result.m_queryBodyInfo.m_shapeMaterialId = queryShapeFilterData.m_materialId;
		result.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryShapeFilterData.m_collisionFilterInfo;
		result.m_queryBodyInfo.m_shapeUserData = queryShapeFilterData.m_userData;
		result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->getId() : hknpBodyId::invalid();
		result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
		result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
		result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
		result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
		collector->addHit(result);
	}
};

namespace hknpExternMeshShapeInternals
{
	struct BaseQuery
	{
		const hknpExternMeshShape* m_targetShape;
	};

	template <typename COLLECTOR>
	struct AabbOverlaps : public BaseQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		COLLECTOR* m_collector;

		__forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context)
		{
			const hkUint32 triIdx = context.m_node->getData();
			const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triIdx, m_targetShape->getNumShapeKeyBits());
			if (m_queryContext->m_shapeTagCodec)
			{
				hknpQueryFilterData targetFilterData = *m_targetShapeFilterData;
				const hkUint16 tag = m_targetShape->getGeometry()->getTriangleShapeTag(triIdx);
				m_shapeTagCodec->decode(tag, hknpCollisionQueryType::AABB_OVERLAPS, m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, 0, &targetFilterData);
				if (m_query->m_filter)
				{
					hknpCollisionFilter::FilterInput inputA;
					inputA.m_filterData = m_query->m_filterData;
					inputA.m_body = m_queryShapeInfo->m_body;
					inputA.m_rootShape = m_queryShapeInfo->m_rootShape;
					inputA.m_parentShape = m_queryShapeInfo->m_parentShape;
					inputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.m_key;
					inputA.m_shape = 0;

					hknpCollisionFilter::FilterInput inputB;
					inputB.m_filterData = targetFilterData;
					inputB.m_body = m_targetShapeInfo->m_body;
					inputB.m_rootShape = m_targetShapeInfo->m_rootShape;
					inputB.m_parentShape = m_targetShape;
					inputB.m_shapeKey = shapeKey;
					inputB.m_shape = 0;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::AABB_OVERLAPS, true, inputA, inputB))
					{
						return;
					}
				}
				hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_query->m_filterData, m_targetShapeInfo->m_body, shapeKey, targetFilterData, m_collector);
			}
			else
			{
				hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
			}
		}
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
	};

	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkVector4fComparison mincomp = m_aabb.m_min.lessEqual(context.m_aabb.m_max);
			hkVector4fComparison maxcomp = context.m_aabb.m_min.lessEqual(m_aabb.m_max);
			mincomp.setAnd(maxcomp, mincomp);
			return mincomp.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 call(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 call(const NODE_CONTEXT* children)
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBase = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		tree.initializeRootContext(context);
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					const hkUint32 mask = query.call(children);
					if (mask)
					{
						switch (mask)
						{
						case 1:
							context = children[0];
							continue;
						case 2:
							context = children[1];
							continue;
						case 3:
							{
								const int order = query.select();
								tree.setSlotFromContext(children[1 - order], stackInstance.push());
								context = children[order];
								continue;
							}
						default:
							break;
						}
					}
				}
				else
				{
					tree.processLeaf(context, query);
				}
				if (stackInstance.m_stack.getSize() <= stackBase)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdStaticTree::DefaultTreeStorage6,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > >
>(
    const hkcdStaticTree::DefaultTreeStorage6&,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > >&
);
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_hknpExternMeshShape_3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141686b20  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_hknpExternMeshShape_4 {
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" {
extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[33];
}
#define g_vectorfConstants g_vectorfConstants_2
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdStaticTree {
struct Codec3Axis {
  hkUint8 m_xyz[3];
  hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
  static __forceinline void unpack(const hkAabb &parent,
                                   const Codec3Axis &leftNode,
                                   const Codec3Axis &rightNode, hkAabb &leftOut,
                                   hkAabb &rightOut) {
    hkVector4f scale;
    scale.setSub(parent.m_max, parent.m_min);
    scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

    const hkIntVector &mask = hkcdStaticTree_Codec3Axis_v_mask;

    hkIntVector v0;
    v0.loadNotAligned<1>((const hkUint32 *)leftNode.m_xyz);
    v0.setSplit8To32(v0);
    hkIntVector hi0;
    hi0.setShiftRight32<4>(v0);
    hkIntVector lo0;
    lo0.setAnd(v0, mask);

    hkIntVector v1;
    v1.loadNotAligned<1>((const hkUint32 *)rightNode.m_xyz);
    v1.setSplit8To32(v1);
    hkIntVector hi1;
    hi1.setShiftRight32<4>(v1);
    hkIntVector lo1;
    lo1.setAnd(v1, mask);

    hkVector4f fLo0, fHi0, fLo1, fHi1;
    hi0.convertS32ToF32(fHi0);
    lo0.convertS32ToF32(fLo0);
    hi1.convertS32ToF32(fHi1);
    lo1.convertS32ToF32(fLo1);

    fLo0.mul(fLo0);
    fHi0.mul(fHi0);
    fLo1.mul(fLo1);
    fHi1.mul(fHi1);
    leftOut.m_min.setAddMul(parent.m_min, fHi0, scale);
    leftOut.m_max.setSubMul(parent.m_max, fLo0, scale);
    rightOut.m_min.setAddMul(parent.m_min, fHi1, scale);
    rightOut.m_max.setSubMul(parent.m_max, fLo1, scale);
  }
};

struct Codec3Axis6 : Codec3Axis {
  hkUint8 m_hiData;
  hkUint16 m_loData;
  hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
  __forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
  __forceinline int getDelta() const {
    return m_loData | ((m_hiData & 0x7F) << 16);
  }
  __forceinline int getData() const {
    return (unsigned(m_hiData) << 16) | unsigned(m_loData);
  }
};

template <typename CODEC> struct DynamicStorage {
  typedef CODEC Codec;
  typedef int Handle;
  hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
  __forceinline int getNumNodes() const { return m_nodes.getSize(); }
  __forceinline const CODEC *getNode(int i, bool prefetch = true) const {
    (void)prefetch;
    return &m_nodes[i];
  }
};

class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

template <typename STORAGE> class Tree : public STORAGE {
public:
  typedef typename STORAGE::Codec Codec;
  struct Slot {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    hkAabb m_aabb;
    hkPadSpu<int> m_index;
  };
  struct NodeContext : Slot {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    const Codec *m_node;
  };
  hkAabb m_domain;
  __forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
  __forceinline void initializeRootContext(NodeContext &context,
                                           bool prefetch = true) const {
    context.m_aabb = m_domain;
    context.m_node = this->getNode(0, prefetch);
    context.m_index = 0;
  }
  __forceinline hkBool32 isInternal(const NodeContext &context) const {
    return context.m_node->isInternal();
  }
  __forceinline void setContextFromSlot(const Slot &slot, NodeContext &context,
                                        bool prefetch = true) const {
    context.m_aabb = slot.m_aabb;
    context.m_index = slot.m_index;
    context.m_node = this->getNode(slot.m_index, prefetch);
  }
  __forceinline void setSlotFromContext(const NodeContext &context,
                                        Slot &slot) const {
    slot = context;
  }
  __forceinline void fetchChildren(const NodeContext &parent,
                                   NodeContext *children,
                                   bool prefetch = true) const {
    const int leftIdx = (int)parent.m_index + 1;
    const int rightIdx = (int)parent.m_index + parent.m_node->getDelta() * 2;
    children[0].m_index = leftIdx;
    children[1].m_index = rightIdx;
    const Codec *left = this->getNode(leftIdx, prefetch);
    const Codec *right = this->getNode(rightIdx, prefetch);
    children[0].m_node = left;
    children[1].m_node = right;
    Codec3Axis::unpack(parent.m_aabb, *left, *right, children[0].m_aabb,
                       children[1].m_aabb);
  }
  template <typename QUERY>
  __forceinline void processLeaf(const NodeContext &context,
                                 QUERY &query) const {
    query.processLeaf(context);
  }
};

class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
} // namespace hkcdStaticTree

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
  T *m_localMemory;
  int m_initialCapacity;
};

struct hkcdTreeQueriesStacks {
  template <int N, typename T> struct Dynamic {
    __forceinline T &push() { return m_stack.expandOne(); }
    __forceinline const T &pop() {
      const int s = m_stack.getSize() - 1;
      const T &top = *(m_stack.begin() + s);
      m_stack.popBack();
      return top;
    }
    hkLocalArray<T> m_stack;
  };
};

struct hknpCollisionQueryType {
  enum Enum { AABB_OVERLAPS = 5 };
};
struct hknpCollisionDispatchType {
  enum Enum {};
};
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
struct hknpBodyIdPair;
class hknpWorld;
class hknpCollisionFilter;
struct hknpShapeTagCodec;
struct hknpBodyId {
  hkUint32 m_serialAndIndex;
  __forceinline hknpBodyId() {}
  __forceinline explicit hknpBodyId(hkUint32 v) : m_serialAndIndex(v) {}
  __forceinline void setInvalid() { m_serialAndIndex = 0x7fffffff; }
  __forceinline static hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }
};
struct hknpMaterialId {
  hkUint16 m_value;
  __forceinline hknpMaterialId() {}
  __forceinline hknpMaterialId &operator=(const hknpMaterialId &o) {
    m_value = o.m_value;
    return *this;
  }
};
struct hknpCollisionFlags {
  hkUint32 m_flags;
};

template <typename T> struct hknpSparseCompactMap {
  hkUint32 m_secondaryKeyMask;
  hkUint32 m_sencondaryKeyBits;
  hkArray<hkUint16, hkContainerHeapAllocator> m_primaryKeyToIndex;
  hkArray<hkUint16, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  enum FlagsEnum {};
  hkFlags<FlagsEnum, hkUint16> m_flags;
  hkUint8 m_numShapeKeyBits;
  hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
  hkFloat32 m_convexRadius;
  hkUint64 m_userData;
  hkRefCountedProperties *m_properties;
  __forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }
};

class hknpCompositeShape : public hknpShape {
public:
  hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
  hkUint32 m_shapeTagCodecInfo;
};

struct hknpShapeKeyPath {
  hkUint32 m_key;
  int m_size;
  __forceinline hkUint32 makeKey(hkUint32 subKey, int numBits) const {
    int newSize = numBits + m_size;
    hkUint32 parent = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
    hkUint32 shifted = ((subKey + 1) << (sizeof(hkUint32) * 8 - newSize)) - 1;
    return parent | shifted;
  }
};

struct hknpShapeQueryInfo {
  hkPadSpu<const class hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<hkUint32> m_shapeIsScaled;
  hkPadSpu<hkUint32> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<hkUint32> m_collisionFilterInfo;
  hkPadSpu<hkUint64> m_userData;
  __forceinline hknpQueryFilterData() {
    m_materialId.m_value = 0xffff;
    m_collisionFilterInfo = 0;
    m_userData = 0;
  }
};

struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery {
  hkAabb m_aabb;
};

struct hknpCollisionQueryContext {
  const hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
  hknpTriangleShape *m_queryTriangle;
  hknpTriangleShape *m_targetTriangle;
  hkUint32 m_externallyAllocatedTriangles;
};

struct hknpCollisionResult {
  struct BodyInfo {
    void reset() {
      m_shapeKey = ~0u;
      m_shapeMaterialId.m_value = 0xffff;
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<hkUint32> m_shapeKey;
    hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUint64> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  hknpCollisionQueryType::Enum m_queryType;
  hkPadSpu<hkUint32> m_hitResult;

  __forceinline hknpCollisionResult() { clear(); }
  __forceinline void clear() {
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.reset();
    m_hitBodyInfo.reset();
    m_queryType = (hknpCollisionQueryType::Enum)0;
    m_hitResult = 0;
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  int m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  virtual void reset() = 0;
  virtual void addHit(const hknpCollisionResult &result) = 0;
  virtual bool hasHit() const = 0;
  virtual int getNumHits() const = 0;
  virtual const hknpCollisionResult *getHits() const = 0;
};

class __declspec(align(16)) hknpBody {
public:
  hkTransformf m_transform;
  hknpCollisionFlags m_flags;
  hkUint32 m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
  __forceinline hknpBodyId getId() const { return m_id; }
};

class hknpCollisionFilter : public hkReferencedObject {
public:
  struct FilterInput {
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    hkUint32 m_shapeKey;
    const hknpShape *m_shape;
  };
  hkUint8 m_type;
  virtual int filterBodyPairs(const hknpWorld &, hknpBodyIdPair *, int) = 0;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum,
                                  hkUint8) const = 0;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum,
                                  const hknpQueryFilterData &,
                                  const hknpBody &) const = 0;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId,
                                  hknpBodyId) const = 0;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool,
                                  const FilterInput &,
                                  const FilterInput &) const = 0;
};

struct hknpShapeTagCodec : public hkReferencedObject {
  hkUint8 m_type;
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const = 0;
  virtual void decode(hkUint16, hknpCollisionQueryType::Enum, const hknpBody *,
                      const hknpShape *, const hknpShape *, hkUint32,
                      const hknpShape *, hknpQueryFilterData *) const = 0;
};

class hknpExternMeshShapeGeometry : public hkReferencedObject {
public:
  virtual int getNumTriangles() const = 0;
  virtual void getTriangleVertices(int, hkVector4f *) const = 0;
  virtual hkUint16 getTriangleShapeTag(int) const = 0;
  virtual bool isMutable() const = 0;
};

class hknpExternMeshShape : public hknpCompositeShape {
public:
  const hknpExternMeshShapeGeometry *m_geometry;
  __forceinline const hknpExternMeshShapeGeometry *getGeometry() const {
    return m_geometry;
  }
};

struct hknpAabbQueryUtil {
  static __forceinline void addHit(const hknpBody *__restrict queryBody,
                                   const hknpBody *__restrict targetBody,
                                   hkUint32 targetShapeKey,
                                   hknpCollisionQueryCollector *collector) {
    hknpCollisionResult result;
    result.m_queryType = hknpCollisionQueryType::AABB_OVERLAPS;
    result.m_queryBodyInfo.m_bodyId =
        queryBody ? queryBody->getId() : hknpBodyId::invalid();
    result.m_hitBodyInfo.m_bodyId =
        targetBody ? targetBody->getId() : hknpBodyId::invalid();
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    collector->addHit(result);
  }
  static __forceinline void
  addHit(const hknpBody *__restrict queryBody,
         const hknpQueryFilterData &queryShapeFilterData,
         const hknpBody *__restrict targetBody, hkUint32 targetShapeKey,
         const hknpQueryFilterData &targetShapeFilterData,
         hknpCollisionQueryCollector *collector) {
    hknpCollisionResult result;
    result.m_queryType = hknpCollisionQueryType::AABB_OVERLAPS;
    result.m_queryBodyInfo.m_bodyId =
        queryBody ? queryBody->getId() : hknpBodyId::invalid();
    result.m_queryBodyInfo.m_shapeMaterialId =
        queryShapeFilterData.m_materialId;
    result.m_queryBodyInfo.m_shapeCollisionFilterInfo =
        queryShapeFilterData.m_collisionFilterInfo;
    result.m_queryBodyInfo.m_shapeUserData = queryShapeFilterData.m_userData;
    result.m_hitBodyInfo.m_bodyId =
        targetBody ? targetBody->getId() : hknpBodyId::invalid();
    result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
    result.m_hitBodyInfo.m_shapeCollisionFilterInfo =
        targetShapeFilterData.m_collisionFilterInfo;
    result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    collector->addHit(result);
  }
};

namespace hknpExternMeshShapeInternals {
struct BaseQuery {
  const hknpExternMeshShape *m_targetShape;
};

template <typename COLLECTOR> struct AabbOverlaps : public BaseQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpAabbQuery *m_query;
  const hknpShapeQueryInfo *m_queryShapeInfo;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpShapeTagCodec *m_shapeTagCodec;
  const hknpQueryFilterData *m_targetShapeFilterData;
  COLLECTOR *m_collector;

  __forceinline hkUint32 processLeaf(
      const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext
          &context) {
    const hkUint32 triIdx = context.m_node->getData();
    return processLeaf((int)triIdx);
  }
  __forceinline hkUint32 processLeaf(int leafShapeKey) {
    const int triIdx = leafShapeKey;
    const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(
        triIdx, m_targetShape->getNumShapeKeyBits());
    if (m_queryContext->m_shapeTagCodec) {
      hknpQueryFilterData targetFilterData = *m_targetShapeFilterData;
      const hkUint16 tag =
          m_targetShape->getGeometry()->getTriangleShapeTag(triIdx);
      m_shapeTagCodec->decode(tag, hknpCollisionQueryType::AABB_OVERLAPS,
                              m_targetShapeInfo->m_body,
                              m_targetShapeInfo->m_rootShape, m_targetShape,
                              shapeKey, 0, &targetFilterData);
      if (m_query->m_filter) {
        hknpCollisionFilter::FilterInput inputA;
        inputA.m_filterData = m_query->m_filterData;
        inputA.m_body = m_queryShapeInfo->m_body;
        inputA.m_rootShape = m_queryShapeInfo->m_rootShape;
        inputA.m_parentShape = m_queryShapeInfo->m_parentShape;
        inputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.m_key;
        inputA.m_shape = 0;

        hknpCollisionFilter::FilterInput inputB;
        inputB.m_filterData = targetFilterData;
        inputB.m_body = m_targetShapeInfo->m_body;
        inputB.m_rootShape = m_targetShapeInfo->m_rootShape;
        inputB.m_parentShape = m_targetShape;
        inputB.m_shapeKey = shapeKey;
        inputB.m_shape = 0;

        if (!m_query->m_filter->isCollisionEnabled(
                hknpCollisionQueryType::AABB_OVERLAPS, true, inputA, inputB)) {
          return 1;
        }
      }
      hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_query->m_filterData,
                                m_targetShapeInfo->m_body, shapeKey,
                                targetFilterData, m_collector);
    } else {
      hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body,
                                m_targetShapeInfo->m_body, shapeKey,
                                m_collector);
    }
    return 1;
  }
};
} // namespace hknpExternMeshShapeInternals

template <template <int, typename> class STACK_TYPE, int N_SIZE,
          int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries {
  template <typename QUERY> struct BaseWrapper {
    QUERY &m_query;
    __forceinline BaseWrapper(QUERY &q) : m_query(q) {}
  };

  template <typename QUERY>
  struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY> {
    hkAabb m_aabb;
    template <typename NODE_CONTEXT>
    __forceinline hkBool32 processNode(const NODE_CONTEXT &context) const {
      return context.m_aabb.overlaps(m_aabb);
    }
    template <typename NODE_CONTEXT>
    __forceinline void processLeaf(const NODE_CONTEXT &context) {
      this->m_query.processLeaf(context);
    }
    template <typename NODE_CONTEXT>
    __forceinline hkUint32 call(const NODE_CONTEXT *children) const {
      return (processNode(children[0]) ? 1 : 0) |
             (processNode(children[1]) ? 2 : 0);
    }
    __forceinline int select() const { return 0; }
  };

  template <typename TREE, typename STACK, typename QUERY>
  static void unary(const TREE &tree, STACK &stackInstance, QUERY &query);
};

template <template <int, typename> class STACK_TYPE, int N_SIZE,
          int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(
    const TREE &tree, STACK &stackInstance, QUERY &query) {
  if (!tree.isEmpty()) {
    const int stackBase = stackInstance.m_stack.getSize();
    typename TREE::NodeContext context;
    tree.initializeRootContext(context);
    if (query.processNode(context)) {
      while (true) {
        if (tree.isInternal(context)) {
          typename TREE::NodeContext children[2];
          tree.fetchChildren(context, children);
          const hkUint32 mask = query.call(children);
          if (mask) {
            switch (mask) {
            case 1:
              context = children[0];
              continue;
            case 2:
              context = children[1];
              continue;
            case 3: {
              const int order = query.select();
              tree.setSlotFromContext(children[1 - order],
                                      stackInstance.push());
              context = children[order];
              continue;
            }
            default:
              break;
            }
          }
        } else {
          tree.processLeaf(context, query);
        }
        if (stackInstance.m_stack.getSize() <= stackBase) {
          break;
        }
        tree.setContextFromSlot(stackInstance.pop(), context);
      }
    }
  }
}

// src: PC_PDB_2019 0x141686b20
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdStaticTree::DefaultTreeStorage6,
    hkcdTreeQueriesStacks::Dynamic<
        64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::
        AabbOverlapsNoEarlyExitWrapper<
            hknpExternMeshShapeInternals::AabbOverlaps<
                hknpCollisionQueryCollector>>>(
    const hkcdStaticTree::DefaultTreeStorage6 &,
    hkcdTreeQueriesStacks::Dynamic<
        64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> &,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::
        AabbOverlapsNoEarlyExitWrapper<
            hknpExternMeshShapeInternals::AabbOverlaps<
                hknpCollisionQueryCollector>> &);
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_hknpExternMeshShape_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416870e0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_DynamicStorage6_Slot_RayCastWrapperExternal {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1: hknpExternMeshShape.cpp (Physics/Collide/Shape/Composite/Mesh/Extern) queries.

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    __forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

namespace hkcdTriangleUtil
{
__forceinline void calcNonUnitNormal(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC,
    hkVector4f& normalOut)
{
    hkVector4f vAB;
    vAB.setSub(vB, vA);
    hkVector4f vAC;
    vAC.setSub(vC, vA);
    normalOut.setCross(vAB, vAC);
}
}

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f normal;
        hkcdTriangleUtil::calcNonUnitNormal(a, b, c, normal);
        const hkSimdFloat32 invLength = normal.lengthInverse<3>();
        normal.setPlaneConstant(a);
        normal.mul(invLength);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = normal;
        planes[1].setNeg<4>(normal);
        planes[2] = normal;
        planes[3] = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData()
    {
        m_materialId.m_value = 0xffff;
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED,
        RAY_CAST,
        SHAPE_CAST,
        GET_CLOSEST_POINTS
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_aabb[0x10];
    hknpBodyId m_id;
};


class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};


struct hkcdRayQueryFlags
{
    enum Enum
    {
        NO_FLAGS = 0
    };
};

struct hkcdRayCastResult
{
    __forceinline hkcdRayCastResult() {}
    __forceinline hkBool32 isHit() const { return m_value; }

    int m_value;
};

namespace hkcdRayCastTriangle
{
hkcdRayCastResult safeUsingDynamicTolerance(const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB,
    const hkVector4f& vC, hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags, hkSimdFloat32& fractionInOut,
    hkVector4f& nonUnitNormalOut);
}

struct hknpRayCastQuery : hknpCollisionQuery
{
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, hkUint32> m_flags;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkReal m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;

    __forceinline const hkSimdFloat32& getEarlyOutHitFraction() const { return m_earlyOutHitFraction; }

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    hkRefPtr<const Mesh> m_mesh;
};
template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 6 bytes: 4 bits per side and axis relative to the parent, plus 24 bits of data.
	struct Aabb6BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline hkUint32 getLeafData() const { return hkUint32(m_hiData << 16) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 16) | m_loData; }

		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}


		hkUint8 m_xyz[3];
		hkUint8 m_hiData;
		hkUint16 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis6 : public hkcdCompressedAabbCodecs::Aabb6BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_aabb = this->m_domain;
			context.m_index = 0;
			context.m_node = this->m_nodes.begin();
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset() * 2;
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6>
	{
	};
}

namespace hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

namespace hknpExternMeshShapeInternals
{
struct RayCastQuery
{
    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf,
        const hkcdRay& ray)
    {
        processLeaf(leaf.m_node->getLeafData(), ray);
    }

    __forceinline void processLeaf(int leafShapeKey, const hkcdRay& ray)
    {
        const int triangleIndex = leafShapeKey;
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hkVector4f vertices[3];
        m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);

        hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpTriangleShape* triangleShape = m_queryContext->m_targetTriangle;
            triangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
            triangleShape->m_convexRadius = m_shape->m_convexRadius;

            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, triangleShape, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = 0;
                shapeFilterInputA.m_rootShape = 0;
                shapeFilterInputA.m_parentShape = 0;
                shapeFilterInputA.m_shapeKey = 0xffffffff;
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = triangleShape;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA,
                        shapeFilterInputB))
                {
                    return;
                }
            }
        }

        hkSimdFloat32 fraction = m_collector->getEarlyOutHitFraction();
        hkVector4f normal;
        const hkcdRayCastResult rayResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(ray, vertices[0],
            vertices[1], vertices[2], m_query->m_flags, fraction, normal);
        if (rayResult.isHit())
        {
            normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();

            hknpCollisionResult result;
            result.m_queryType = hknpCollisionQueryType::RAY_CAST;
            result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
            result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
            result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;

            result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
            result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
            result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
            result.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(m_targetShapeInfo->m_body);

            hkVector4f position;
            position.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.m_direction, fraction);
            result.m_normal.setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
            result.m_position.setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
            result.m_hitResult = rayResult.m_value;
            result.m_fraction = fraction.getReal();
            result.m_hitBodyInfo.m_shapeKey = shapeKey;

            m_collector->addHit(result);
        }
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpRayCastQuery* m_query;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    hknpCollisionQueryCollector* m_collector;
};
}


// Ray against AABB (slab test in ray space): true when the ray enters the box before *hitFractionInOut,
// which then receives the entry fraction.
__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* hitFractionInOut)
{
	const hkSimdReal fraction = *hitFractionInOut;
	hkAabb local; local.m_min.setSub(aabb.m_min, ray.m_origin); local.m_max.setSub(aabb.m_max, ray.m_origin);
	hkVector4 t0; t0.setMul(ray.m_invDirection, local.m_min);
	hkVector4 t1; t1.setMul(ray.m_invDirection, local.m_max);
	hkVector4 tMin; tMin.setMin(t0, t1);
	hkVector4 tMax; tMax.setMax(t0, t1);
	hkSimdReal tNear; tNear.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
	hkSimdReal tFar; tFar.setMin(tMax.horizontalMin<3>(), fraction);
	*hitFractionInOut = tNear;
	return tNear.isLessEqual(tFar);
}

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Member
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children) { return query.template processChildren<TREE>(children); }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Member::call(query, children); }
	};

	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		hkPadSpu<QUERY*> m_query;
	};

	// Casts m_ray through the tree; visits the nodes it hits, the nearer child first.
	template <typename QUERY>
	struct RayCastWrapperExternal : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
			return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction);
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children) const
		{
			const hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
			hkSimdReal t0 = fraction;
			hkSimdReal t1 = fraction;
			const int mask = (hkcdIntersectRayAabb(m_ray, children[0].m_aabb, &t0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, children[1].m_aabb, &t1) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = t1.isLess(t0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		mutable int m_selectResult;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> hkcdStaticTreeDynamic6;

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	const int stackBase = stackInstance.getSize();
	NodeContext context;
	tree.getRootContext(context);
	if (!query.template processNode<TREE>(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;	// neither child is hit before the current best: take the next slot from the stack
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = query.m_selectResult;
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, 0>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:

		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

// src: PC_PDB_2019 0x1416870e0
template void hkcdTreeQueriesDynamic64::unary<hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTreeDynamic6::Slot>, hkcdTreeQueriesDynamic64::RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery> >(const hkcdStaticTree::DefaultTreeStorage6& tree, hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTreeDynamic6::Slot>& stackInstance, hkcdTreeQueriesDynamic64::RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery>& query);
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_DynamicStorage6_Slot_RayCastWrapperExternal
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141687980  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_hknpExternMeshShape_5 {
// src: PC_PDB_2019 0x141687980 (hknpExternMeshShape.obj, names/layouts/methods); kit headers f4_common.h, hkPlanarPrelude.h, hkcdRay.h; Havok 2014.1.0 SDK hkcdIntersectRayAabb.inl, hkRelArray.h/inl, hkcdVertex.h, hkTraitIsPod.h
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;
extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// src: Havok 2014.1.0 SDK Common/Base/Container/RelArray/hkRelArray.h:12, hkRelArray.inl:53-62 (no SDK #include)
template<typename T>
class hkRelArray
{
public:
    __forceinline const T* begin() const
    {
        return (reinterpret_cast<const char*>(this) + m_offset);
    }
    __forceinline T* begin()
    {
        return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset);
    }
protected:
    hkUint16 m_size;
    hkUint16 m_offset;
};

// src: Havok 2014.1.0 SDK Geometry/Internal/Types/hkcdVertex.h:14-28 (no SDK #include)
class hkcdVertex : public hkVector4f
{
public:
    __forceinline const hkcdVertex& operator=(const hkcdVertex& p) { assign(p); return *this; }
    __forceinline void assign(hkVector4fParameter p) { m_quad = p.m_quad; }
    __forceinline int getId() const { return getInt16W(); }
};

// src: Havok 2014.1.0 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-75 (HK_FORCE_INLINE in SDK)
__forceinline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut)
{
    hkVector4f dNearTemp; dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;  dFarTemp.setMul(aabb.m_max, rayInvDirection);

    hkVector4f dNear; dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;  dFar.setMax(dNearTemp, dFarTemp);

    const hkSimdFloat32 fraction = *fractionInOut;

    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();

    nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farMin.setMin(farMin, fraction);

    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

namespace hkAabbUtil {
    void calcAabb(hkTransformf const& BvToWorld, hkAabb const& aabb, hkAabb& aabbOut);
}

// src: PC_PDB_2019 (hkLocalArray, hkcdTreeQueriesStacks layout/methods)
template<class T0> class hkLocalArray : public hkArray<T0, hkContainerHeapAllocator>
{
public:
    T0* m_localMemory;
    int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic
    {
        hkLocalArray<T1> m_stack;

        __forceinline int getSize() const { return m_stack.getSize(); }
        __forceinline T1& push() { return m_stack.expandOne(); }
        __forceinline const T1& pop()
        {
            const T1& v = m_stack[m_stack.getSize() - 1];
            m_stack.popBack();
            return v;
        }
    };
};

namespace hkcdStaticTree {
    // src: PC_PDB_2019 (hkcdstatictreecodecs.h:32, size 0x3)
    struct Codec3Axis
    {
        unsigned char m_xyz[3];

        static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& nodeA, const Codec3Axis& nodeB, hkAabb& aabbA, hkAabb& aabbB)
        {
            hkVector4f extent;
            extent.setSub(parent.m_max, parent.m_min);
            extent.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

            hkIntVector bitsA; bitsA.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(&nodeA));
            bitsA.setSplit8To32(bitsA);
            hkIntVector bitsB; bitsB.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(&nodeB));
            bitsB.setSplit8To32(bitsB);

            hkIntVector iminA; iminA.setShiftRight32<4>(bitsA);
            hkIntVector iminB; iminB.setShiftRight32<4>(bitsB);
            hkIntVector imaxA; imaxA.setAnd(bitsA, hkcdStaticTree_Codec3Axis_v_mask);
            hkIntVector imaxB; imaxB.setAnd(bitsB, hkcdStaticTree_Codec3Axis_v_mask);

            hkVector4f minA; iminA.convertS32ToF32(minA); minA.mul(minA);
            hkVector4f maxA; imaxA.convertS32ToF32(maxA); maxA.mul(maxA);
            hkVector4f minB; iminB.convertS32ToF32(minB); minB.mul(minB);
            hkVector4f maxB; imaxB.convertS32ToF32(maxB); maxB.mul(maxB);

            aabbA.m_min.setAddMul(parent.m_min, extent, minA);
            aabbA.m_max.setSubMul(parent.m_max, extent, maxA);
            aabbB.m_min.setAddMul(parent.m_min, extent, minB);
            aabbB.m_max.setSubMul(parent.m_max, extent, maxB);
        }
    };

    // src: PC_PDB_2019 (hkcdstatictreecodecs.h:247, size 0x6)
    struct Codec3Axis6 : public Codec3Axis
    {
        unsigned char m_hiData;
        unsigned short m_loData;

        __forceinline hkBool32 isInternal() const { return m_hiData & 0x80; }
        __forceinline int getDelta() const { return ((m_hiData & 0x7f) << 16) | m_loData; }
        __forceinline int getData() const { return (m_hiData << 16) | m_loData; }
    };

    template<class T0> struct DynamicStorage
    {
        typedef T0 Codec;
        hkArray<T0, hkContainerHeapAllocator> m_nodes;

        __forceinline const T0* getNode(int index, bool) const { return &m_nodes[index]; }
    };

    class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

    template<class Storage> class Tree : public Storage
    {
    public:
        typedef typename Storage::Codec Codec;
        struct Slot
        {
            // src: Havok 2014.1.0 SDK Common/Base/Types/Traits/hkTraitIsPod.h:56 (HK_DECLARE_POD_TYPE)
            hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
            __forceinline const Slot& operator=(const Slot& other)
            {
                m_aabb.m_min = other.m_aabb.m_min;
                m_aabb.m_max = other.m_aabb.m_max;
                m_index = other.m_index;
                return *this;
            }
        };
        struct NodeContext : public Slot
        {
            const Codec* m_node;
            __forceinline const Codec* operator->() const { return m_node; }
            __forceinline const NodeContext& operator=(const NodeContext& other)
            {
                m_aabb = other.m_aabb;
                m_index = other.m_index;
                m_node = other.m_node;
                return *this;
            }
        };
        hkAabb m_domain;

        __forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

        __forceinline void initializeRootContext(NodeContext& context, bool) const
        {
            context.m_aabb = m_domain;
            context.m_node = this->getNode(0, false);
            context.m_index = 0;
        }

        __forceinline void fetchChildren(const NodeContext& context, NodeContext* children, bool) const
        {
            const int idx = context.m_index;
            children[0].m_index = idx + 1;
            children[1].m_index = idx + context->getDelta() * 2;
            children[0].m_node = this->getNode(children[0].m_index, false);
            children[1].m_node = this->getNode(children[1].m_index, false);
            Codec::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
        }

        __forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool) const
        {
            context.m_index = slot.m_index;
            context.m_node = this->getNode(slot.m_index, false);
            context.m_aabb = slot.m_aabb;
        }

        __forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
        {
            slot = context;
        }

        template<class Query>
        __forceinline void processLeaf(Query& query, const NodeContext& context) const
        {
            query.processLeaf(context);
        }
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

// src: PC_PDB_2019 (hknp types, layouts, and member methods)
class hkRefCountedProperties;
class hknpBody;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
class hknpShape;
class hknpTriangleShape;
class hknpCollisionFilter;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpCollisionQueryCollector;
struct hknpExternMeshShapeData;

struct hknpCollisionQueryType
{
    enum Enum { CAST_RAY = 0, CLOSEST_POINTS = 1, SHAPE_CAST = 2 };
};

struct hknpCollisionDispatchType { enum Enum {}; };
struct hknpShapeType { enum Enum {}; };

class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};
    virtual ~hknpShape();
    virtual void getType();
    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char pad_0028[0x8];

    // @f4-second-body 0x140068fa0
    __forceinline unsigned char getNumShapeKeyBits() const { return m_numShapeKeyBits; }
};

class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
    __forceinline hkRelArray<hkcdVertex>& accessVertices() { return m_vertices; }
    unsigned char pad_0034[0xc];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face;
    hkRelArray<hkVector4f> m_planes;
    __forceinline hkRelArray<hkVector4f>& accessPlanes() { return m_planes; }
    hkRelArray<Face> m_faces;
    hkRelArray<unsigned char> m_indices;
    unsigned char pad_004c[0x4];
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    // src: PC_PDB_2019 (hknptriangleshape.inl:53)
    // @f4-second-body 0x1414f9010
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* __restrict verts = accessVertices().begin();   // src: PC_PDB_2019 0x1414f9010 listing (a, b, c loaded once before the vertex stores: Havok HK_RESTRICT local)
        hkVector4f* planes = accessPlanes().begin();

        hkVector4f normal;
        hkVector4UtilImpl<float>::setNormalOfTriangle(normal, a, b, c);
        const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();
        normal.setXYZ_W(normal, -a.dot<3>(normal));
        normal.mul(invNormalLen);

        verts[0].assign(a);
        verts[1].assign(b);
        verts[2].assign(c);
        verts[3].assign(a);
        verts[0].setInt24W(0);
        verts[1].setInt24W(1);
        verts[2].setInt24W(2);
        verts[3].setInt24W(0);

        planes[0] = normal;
        planes[1].setNeg<4>(normal);
        planes[2] = normal;
        planes[3] = normal;
    }
};

template<class T0> class hknpSparseCompactMap
{
public:
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<T0, hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<T0, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;
    unsigned char pad_005c[0x4];
};

class hknpExternMeshShapeGeometry : public hkReferencedObject
{
public:
    virtual ~hknpExternMeshShapeGeometry();
    virtual int getNumTriangles() const = 0;
    virtual void getTriangleVertices(int triangleIndex, hkVector4f* verticesOut) const = 0;
    virtual unsigned short getTriangleShapeTag(int triangleIndex) const = 0;
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    const hknpExternMeshShapeGeometry* m_geometry;
    const hknpExternMeshShapeData* m_boundingVolumeData;

    __forceinline const hknpExternMeshShapeGeometry* getGeometry() const { return m_geometry; }
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    // @f4-second-body 0x14001fa20
    __forceinline hknpMaterialId() {}
    // @f4-second-body 0x140237970
    explicit __forceinline hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(static_cast<unsigned short>(value)) {}
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    // @f4-second-body 0x14001fa30
    __forceinline hknpQueryFilterData()
    {
        m_materialId = hknpMaterialId(65535);
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }
};

struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;

    // @f4-second-body 0x1400650c0
    __forceinline hknpShapeKeyPath() { reset(); }
    __forceinline int getKeySize() const { return m_size; }
    __forceinline void reset() { m_key = 0xffffffffu; m_size = 0; }

    // @f4-second-body 0x140069570
    __forceinline unsigned int makeKey(unsigned int subKey, int numBits) const
    {
        const int size = getKeySize() + numBits;
        const unsigned int shiftedSubkey = ((subKey + 1u) << (sizeof(unsigned int) * 8 - (unsigned int)size)) - 1u;
        const unsigned int maskedOldKey = m_key & hknpShapeKeyPath_usedBitsMaskTable[getKeySize()];
        return maskedOldKey | shiftedSubkey;
    }

    // @f4-second-body 0x140067bf0
    __forceinline void appendSubKey(unsigned int subKey, int numBits)
    {
        m_key = makeKey(subKey, numBits);
        m_size += numBits;
    }
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    // @f4-second-body 0x1400650e0
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo* info)
    {
        setFromInfo(*info);
    }

    // @f4-second-body 0x140069810
    __forceinline void setFromInfo(const hknpShapeQueryInfo& info)
    {
        m_body = info.m_body;
        m_rootShape = info.m_rootShape;
        m_parentShape = info.m_parentShape;
        m_shapeKeyPath = info.m_shapeKeyPath;
        m_shapeToWorld = info.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = info.m_shapeIsScaled;
        m_shapeScaleMode = info.m_shapeScaleMode;
        m_shapeScale = info.m_shapeScale;
        m_shapeScaleOffset = info.m_shapeScaleOffset;
        m_shapeConvexRadius = info.m_shapeConvexRadius;
    }
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type {};
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape* m_shape;
    };
    virtual ~hknpCollisionFilter();
    virtual void filterBodyPairs() = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool queryAndTargetSwapped, const FilterInput& inputA, const FilterInput& inputB) const = 0;
    hkEnum<Type, unsigned char> m_type;
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};
    virtual ~hknpShapeTagCodec();
    virtual void overrideInitialFilterData() = 0;
    virtual void decode(unsigned short shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, unsigned int shapeKey, const hknpShape* shape, hknpQueryFilterData* filterDataOut) const = 0;
    hkEnum<Type, unsigned char> m_type;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
    // @f4-second-body 0x140068e80
    __forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }
};

struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpExternMeshShapeInternals : public hknpExternMeshShape
{
    struct BaseQuery
    {
        const hknpExternMeshShape* m_targetShape;
    };

    struct ShapeCastQueryBase : public BaseQuery
    {
        hkTransformf m_queryToMesh;
        hknpCollisionQueryContext* m_queryContext;
        const hknpShapeCastQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;
        hknpCollisionQueryCollector* m_startCollector;

        __forceinline hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }

        // @f4-second-body 0x1416918b0
        __forceinline void processLeaf(int triangleIndex)
        {
            const unsigned int targetShapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_targetShape->getNumShapeKeyBits());
            hkcdVertex vertices[3];
            m_targetShape->getGeometry()->getTriangleVertices(triangleIndex, vertices);
            vertices[0].setInt24W(0);
            vertices[1].setInt24W(1);
            vertices[2].setInt24W(2);

            hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
            targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
            targetTriangleShape->m_convexRadius = m_targetShape->m_convexRadius;

            hknpShapeQueryInfo targetShapeInfo(m_targetShapeInfo);
            targetShapeInfo.m_parentShape = m_targetShape;
            targetShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_targetShape->getNumShapeKeyBits());

            hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
            if (m_queryContext->m_shapeTagCodec)
            {
                const unsigned short targetShapeTag = m_targetShape->getGeometry()->getTriangleShapeTag(triangleIndex);
                m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
                    m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_targetShape,
                    targetShapeKey, targetTriangleShape, &targetChildShapeFilterData);

                if (m_query->m_filter != 0)
                {
                    hknpCollisionFilter::FilterInput shapeFilterInputA;
                    shapeFilterInputA.m_filterData = m_query->m_filterData;
                    shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                    shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                    shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                    shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.m_key;
                    shapeFilterInputA.m_shape = m_query->m_shape;

                    hknpCollisionFilter::FilterInput shapeFilterInputB;
                    shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                    shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                    shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                    shapeFilterInputB.m_parentShape = m_targetShape;
                    shapeFilterInputB.m_shapeKey = targetShapeKey;
                    shapeFilterInputB.m_shape = targetTriangleShape;

                    if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped, shapeFilterInputA, shapeFilterInputB))
                    {
                        return;
                    }
                }
            }

            m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo,
                targetTriangleShape, targetChildShapeFilterData, targetShapeInfo,
                m_queryToMesh, m_queryAndTargetSwapped, m_collector, m_startCollector);
        }

        // @f4-second-body 0x141691490
        __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context)
        {
            processLeaf(context->getData());
        }
    };

    struct ShapeCastQueryScaled : public ShapeCastQueryBase
    {
        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        hkTransformf m_targetToWorldWithScale;
        int m_selectResult;

        template<class NodeContext>
        __forceinline hkBool32 processNode(const NodeContext& context) const
        {
            hkSimdFloat32 fraction = getFraction();
            hkAabb targetAabbWs;
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, context.m_aabb, targetAabbWs);
            hkAabb extAabb;
            extAabb.m_min.setSub(targetAabbWs.m_min, m_halfExtent);
            extAabb.m_max.setAdd(targetAabbWs.m_max, m_halfExtent);
            return hkcdIntersectRayAabb(m_ray, extAabb, &fraction);
        }

        template<class NodeContext>
        __forceinline int processChildren(const NodeContext* children)
        {
            hkAabb targetAabb0Ws, targetAabb1Ws;
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[0].m_aabb, targetAabb0Ws);
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[1].m_aabb, targetAabb1Ws);

            hkAabb ext0, ext1;
            ext0.m_min.setSub(targetAabb0Ws.m_min, m_halfExtent);
            ext0.m_max.setAdd(targetAabb0Ws.m_max, m_halfExtent);
            ext1.m_min.setSub(targetAabb1Ws.m_min, m_halfExtent);
            ext1.m_max.setAdd(targetAabb1Ws.m_max, m_halfExtent);

            hkSimdFloat32 f0 = getFraction();
            hkSimdFloat32 f1 = f0;
            const int ret = (hkcdIntersectRayAabb(m_ray, ext0, &f0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, ext1, &f1) ? 2 : 0);
            if (ret == 3)
            {
                m_selectResult = (f1 < f0) ? 1 : 0;
            }
            return ret;
        }
    };
};

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries
{
    enum IfProcessChildrenResult { IPC_NONE = 0, IPC_LEFT = 1, IPC_RIGHT = 2, IPC_BOTH = 3 };

    template<class Q> struct IfGetFront
    {
        struct Default
        {
            template<class T, class NC> static __forceinline void call(Q&, int, const T& t, NC& c) { t.initializeRootContext(c, false); }
        };
        template<class T, class NC> static __forceinline void call(Q& q, int i, const T& t, NC& c) { Default::call(q, i, t, c); }
    };

    template<class Q, class T> struct IfProcessChildren
    {
        struct Member
        {
            template<class NC> static __forceinline int call(Q& q, const NC* c) { return q.processChildren(c); }
        };
        template<class NC> static __forceinline IfProcessChildrenResult call(Q& q, const NC* c) { return static_cast<IfProcessChildrenResult>(Member::call(q, c)); }
    };

    template<class TQ, int V> struct UnaryTrampoline
    {
        template<class T, class S, class Q, class NC> static __forceinline void processLeaf(const T& t, S&, Q& q, const NC& c)
        {
            t.processLeaf(q, c);
        }
    };

    template<class TreeT, class StackT, class QueryT>
    static void unary(const TreeT& tree, StackT& stackInstance, QueryT& query)
    {
        if (!tree.isEmpty())
        {
            typename TreeT::NodeContext context;
            const int stackBase = stackInstance.getSize();
            IfGetFront<QueryT>::call(query, 0, tree, context);
            if (query.processNode(context))
            {
                for (;;)
                {
                    if (context->isInternal())
                    {
                        typename TreeT::NodeContext children[2];
                        tree.fetchChildren(context, children, false);
                        switch (IfProcessChildren<QueryT, TreeT>::call(query, children))
                        {
                        case IPC_LEFT:
                            context = children[0];
                            continue;
                        case IPC_RIGHT:
                            context = children[1];
                            continue;
                        case IPC_BOTH:
                            {
                                const int first = query.m_selectResult;
                                tree.setSlotFromContext(children[1 - first], stackInstance.push());
                                context = children[first];
                            }
                            continue;
                        case IPC_NONE:
                            goto pop_label;
                        }
                    }
                    else
                    {
                        UnaryTrampoline<hkcdTreeQueries, V2>::processLeaf(tree, stackInstance, query, context);
                    }
                    pop_label:
                    if (stackInstance.getSize() <= stackBase)
                    {
                        return;
                    }
                    tree.setContextFromSlot(stackInstance.pop(), context, false);
                }
            }
        }
    }
};

typedef hkcdStaticTree::DefaultTreeStorage6 Tree6T;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> Stack6T;
typedef hknpExternMeshShapeInternals::ShapeCastQueryScaled Query6T;

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<Tree6T, Stack6T, Query6T>(
    const Tree6T&, Stack6T&, Query6T&);
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_hknpExternMeshShape_5
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141688270  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_RayCastWrapperExternal {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[48]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* fastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void fastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)fastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    fastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

extern "C" void hkcdTreeQueries_unary_RayCastWrapperExternal_hknpExternMeshShapeInternals_RayCastQuery(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x141688270
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_RayCastWrapperExternal_hknpExternMeshShapeInternals_RayCastQuery(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_RayCastWrapperExternal

// @f4 0x1416883a0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_hknpExternMeshShapeInternals_ShapeCastQueryScaled {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[48]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* fastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void fastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)fastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    fastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

extern "C" void hkcdTreeQueries_unary_hknpExternMeshShapeInternals_ShapeCastQueryScaled(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x1416883a0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpExternMeshShapeInternals_ShapeCastQueryScaled(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_hknpExternMeshShapeInternals_ShapeCastQueryScaled

// @f4 0x14168d310  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:109
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_ctor {
// src: PC_PDB_2019 0x14168d310

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static inline hkMemoryAllocator& get() {
        return hkContainerHeapAllocator_s_alloc;
    }
};

template <typename T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    enum {
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    inline hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    inline void clearAndDeallocate() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

namespace hkcdDynamicTree {

    struct Codec32 {
        char pad[48];
    };

    struct DynamicStorage32 {
        hkArray<Codec32> m_nodes;
        unsigned int m_firstFree;

        inline DynamicStorage32() : m_firstFree(0) {}

        inline void clear() {
            m_nodes.clearAndDeallocate();
            m_firstFree = 0;
        }
    };

    template <typename Storage>
    struct Tree : public Storage {
        unsigned int m_numLeaves;
        unsigned int m_root;
        unsigned int m_path;
        unsigned int m_pad;

        Tree();
        inline void clear() {
            Storage::clear();
            m_path = 0;
            m_root = 0;
            m_numLeaves = 0;
        }
    };

    template <>
    Tree<DynamicStorage32>::Tree() {
        clear();
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_ctor

// @f4 0x14168d400  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_hkAabb_hkContainerTempAllocator_ctor_hknpExternMeshShape {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerTempAllocator_s_alloc;
}

struct hkAabb {
    char bytes[0x20];
};

struct Array {
    hkAabb* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x14168d400 (hkArray<hkAabb,hkContainerTempAllocator>::hkArray<hkAabb,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array* hkArray_hkAabb_hkContainerTempAllocator_ctor(Array* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    hkAabb* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(hkAabb);
        data = (hkAabb*)getAllocator().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(hkAabb);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace ns_hkArray_hkAabb_hkContainerTempAllocator_ctor_hknpExternMeshShape

// @f4 0x14168d5e0
namespace ns_hknpExternMeshShapeBuildContext_ctor {
struct hknpExternMeshShapeBuildContext;
struct Object2;

class hkVector4f;
struct hknpExternMeshShapeBuildContext
{
    void* m0; // +0x0
    void* m_parallel; // +0x8
    __int64 m10; // +0x10
    int m_singlePassThreshold; // +0x18
    unsigned char m_refitOnly; // +0x1c
    uint8_t pad1d[0x3];
    hkVector4f* m_points_m_data; // +0x20
    int m_points_m_size; // +0x28
    unsigned int m_points_m_capacityAndFlags; // +0x2c
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    void* m_signals_m_shapeMutated; // +0x48
    void* m_signals_m_shapeDestroyed; // +0x50
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int m14; // +0x14
};

extern unsigned char hkcdSimdTree_vftable[];
extern unsigned char hknpExternMeshShapeBuildContext_vftable[];
void hkcdSimdTree_clear(Object2*);

hknpExternMeshShapeBuildContext* hknpExternMeshShapeBuildContext_ctor(hknpExternMeshShapeBuildContext* apArg1)
{
    apArg1->m10 = 1;
    (&apArg1->m_singlePassThreshold)[0] = 0x20;
    apArg1->m_parallel = 0;
    apArg1->m_refitOnly = 0;
    apArg1->m_points_m_data = 0;
    apArg1->m_points_m_size = 0;
    (&apArg1->m_points_m_capacityAndFlags)[0] = 0x80000000;
    apArg1->m0 = hknpExternMeshShapeBuildContext_vftable;
    Object2* sub = (Object2*)&apArg1->m30;
    sub->m0 = hkcdSimdTree_vftable;
    sub->m8 = 0;
    sub->m10 = 0;
    sub->m14 = 0x80000000;
    hkcdSimdTree_clear(sub);
    apArg1->m_signals_m_shapeMutated = 0;
    apArg1->m_signals_m_shapeDestroyed = 0;
    return apArg1;
}
}   // namespace ns_hknpExternMeshShapeBuildContext_ctor

// @f4 0x14168d6f0
namespace ns_hkcdDynamicTree_DefaultDynamicStorage_hkcdDynamicTree_CodecRawUint_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168d6f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkcdDynamicTree_DefaultDynamicStorage_hkcdDynamicTree_CodecRawUint_dtor

// @f4 0x14168d750
namespace ns_hkcdDynamicTree_DynamicStorage_dtor_CodecRawUint {

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

namespace hkcdDynamicTree
{
struct AnisotropicMetric
{
};

struct CodecRawUint
{
    unsigned int bits[12];
};

template <int N, typename Metric, typename Codec>
struct DynamicStorage;

template <typename T, typename A>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <>
struct DynamicStorage<0, AnisotropicMetric, CodecRawUint> : public AnisotropicMetric
{
    ~DynamicStorage();

    hkArray<CodecRawUint, hkContainerHeapAllocator> m_nodes;
    unsigned int m_firstFree;
};
}

// src: PC_PDB_2019 0x14168d750
hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::~DynamicStorage()
{
    m_nodes.m_size = 0;
    if (m_nodes.m_capacityAndFlags >= 0) {
        hkContainerHeapAllocator::Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(m_nodes.m_data, (m_nodes.m_capacityAndFlags & 0x3fffffff) * 48);
    }
    m_nodes.m_data = nullptr;
    m_nodes.m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_dtor_CodecRawUint

// @f4 0x14168d7b0
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168d7b0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_dtor

// @f4 0x14168d810  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168d810)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_dtor

// @f4 0x14168d870  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_DynamicStorage32_SAHBin {
// src: PC_PDB_2019 0x141572400 (twin 0x14168d870)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree() = 0;
    virtual void bufAlloc() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    uint32_t f10;
    uint32_t f14;
    uint32_t f18;
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
    uint32_t f30;
    uint32_t f34;
    uint32_t f38;
    uint32_t f3c;

    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_DynamicStorage32_SAHBin

// @f4 0x14168d930  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_DynamicStorage32_SAHTask {
// src: PC_PDB_2019 0x14168d930
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem
{
	hkArray<int, hkContainerHeapAllocator> m_nodes;
	char m_pad[8];
};

template <typename T, typename A>
class hkArrOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrOut();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x14168d930
template <typename T, typename A>
void hkArrOut<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x14168d930
template <typename T, typename A>
hkArrOut<T, A>::~hkArrOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArrOut<Elem, hkContainerHeapAllocator>::~hkArrOut();
}   // namespace ns_hkArray_dtor_DynamicStorage32_SAHTask

// @f4 0x14168d9f0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkAabb_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14168d9f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkAabb_hkContainerTempAllocator_dtor

// @f4 0x14168da80  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_unsigned_int_64_hkContainerHeapAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


// Frees the buffer's block and marks the buffer empty.
void hkInplaceArray_unsigned_int_64_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_unsigned_int_64_hkContainerHeapAllocator_dtor

// @f4 0x14168dae0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.h:183
namespace ns_hkcdSimdTree_BuildContext_dtor {
struct BuildContext;
struct hkMemoryAllocator;

struct BuildContext
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkcdSimdTree_BuildContext_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkcdSimdTree_BuildContext_dtor(BuildContext* apArg1)
{
    apArg1->m0 = hkcdSimdTree_BuildContext_vftable;
    int value = (&apArg1->m2c)[0];
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value & 0x3fffffff) * 0x10);
        apArg1->m20 = 0;
        apArg1->m2c = 0x80000000;
        return;
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
}
}   // namespace ns_hkcdSimdTree_BuildContext_dtor

// @f4 0x14168db50
namespace ns_hkcdDynamicTree_DynamicStorage32_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168db50)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkcdDynamicTree_DynamicStorage32_dtor

// @f4 0x14168dbb0
namespace ns_hkcdDynamicTree_Tree_SAHBin_dtor_DynamicStorage32 {
// src: PC_PDB_2019 0x140060630 (twin 0x14168dbb0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkcdDynamicTree_Tree_SAHBin_dtor_DynamicStorage32

// @f4 0x14168dc10
namespace ns_hkcdDynamicTree_Tree_SAHTask_dtor_DynamicStorage32 {
// src: PC_PDB_2019 0x140060630 (twin 0x14168dc10)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkcdDynamicTree_Tree_SAHTask_dtor_DynamicStorage32

// @f4 0x14168dcf0  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:50
namespace ns_hknpExternMeshShapeData_dtor {
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkcdSimdTree_vftable[];
extern unsigned char hknpExternMeshShapeData_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

struct hknpExternMeshShapeBuildContext
{
    virtual void vf0(int);
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct hkBaseObject
{
    void* vftable;

    void destroyBase()
    {
        ((void**)this)[0] = hkBaseObject_vftable;
    }
};

template<int Stride>
struct hkArray
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    void destroy()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->vf4(m_data, (m_capacityAndFlags & 0x3fffffff) * Stride);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkcdSimdTree : hkBaseObject
{
    hkArray<0x70> m_nodes;

    void destroy()
    {
        ((void**)this)[0] = hkcdSimdTree_vftable;
        m_nodes.destroy();
        destroyBase();
    }
};

struct hknpExternMeshShapeData : hkBaseObject
{
    uint8_t pad08[0x8];
    hkArray<6> m_triangles;
    uint8_t pad20[0x20];
    hkcdSimdTree m_tree;
    hknpExternMeshShapeBuildContext* m_mesh;

    void hknpExternMeshShapeData_dtor();
};

void hknpExternMeshShapeData::hknpExternMeshShapeData_dtor()
{
    ((void**)this)[0] = hknpExternMeshShapeData_vftable;
    if (m_mesh != 0)
    {
        m_mesh->vf0(1);
    }
    m_tree.destroy();
    m_triangles.destroy();
    destroyBase();
}
}   // namespace ns_hknpExternMeshShapeData_dtor

// @f4 0x14168ddc0  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:29
namespace ns_hknpExternMeshShapeBuildContext_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpExternMeshShapeBuildContext_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x58));
  return;
}
}   // namespace ns_hknpExternMeshShapeBuildContext_operator_new

// @f4 0x14168ddf0  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:45
namespace ns_hknpExternMeshShapeData_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hknpExternMeshShapeData_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hknpExternMeshShapeData_operator_new

// @f4 0x14168de20  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.h:177
namespace ns_hkcdSimdTree_BuildContext_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdSimdTree_BuildContext_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x30));
  }
  return;
}
}   // namespace ns_hkcdSimdTree_BuildContext_operator_delete

// @f4 0x14168de60  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:425
namespace ns_hkcdDynamicTree_Tree_SAHBin_operator_delete_DynamicStorage32 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdDynamicTree_Tree_SAHBin_operator_delete_DynamicStorage32(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x40));
  }
  return;
}
}   // namespace ns_hkcdDynamicTree_Tree_SAHBin_operator_delete_DynamicStorage32

// @f4 0x14168dea0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:405
namespace ns_hkcdDynamicTree_Tree_SAHTask_operator_delete_DynamicStorage32 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_Tree_SAHTask_operator_delete_DynamicStorage32(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_SAHTask_operator_delete_DynamicStorage32

// @f4 0x14168dee0  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:29
namespace ns_hknpExternMeshShapeBuildContext_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void *imp_TlsGetValue;

struct DeferredTask
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct ThreadContext
{
    uint8_t unk00[0x58];
    DeferredTask* unk58;
};

void hknpExternMeshShapeBuildContext_operator_delete(DeferredTask* p)
{
    if (p == 0)
        return;
    void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    ThreadContext* context = (ThreadContext*)tls;
    DeferredTask* queue = context->unk58;
    reinterpret_cast<hkMemoryAllocator*>(queue)->blockFree(p, 0x58);
}
}   // namespace ns_hknpExternMeshShapeBuildContext_operator_delete

// @f4 0x14168df20  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:45
namespace ns_hknpExternMeshShapeData_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct hkMemoryAllocator;

struct ThreadData
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* handler;
};

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpExternMeshShapeData_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hknpExternMeshShapeData_operator_delete

// @f4 0x14168df70  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_operator_assign {
// Havok container allocator: a hkMemoryAllocator with buffer helpers.
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& ContainerHeapAllocator() { return hkContainerHeapAllocator_s_alloc; }

template <typename T>
inline void copy(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}

struct hkArrayUint {
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    unsigned int* m_data;       // +0x00
    int m_size;                 // +0x08
    int m_capacityAndFlags;     // +0x0c

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkArrayUint& hkArray_unsigned_int_hkContainerHeapAllocator_operator_assign(const hkArrayUint& a);
};

// src: PC_PDB_2019 0x14168df70
// hkArray<unsigned int, hkContainerHeapAllocator>::operator=
hkArrayUint& hkArrayUint::hkArray_unsigned_int_hkContainerHeapAllocator_operator_assign(const hkArrayUint& a)
{
    const int capacity = getCapacity();
    if (capacity < a.m_size) {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            ContainerHeapAllocator().bufFree(m_data, capacity * sizeof(unsigned int));
        }
        int n = a.m_size * sizeof(unsigned int);
        m_data = static_cast<unsigned int*>(ContainerHeapAllocator().bufAlloc(n));
        m_capacityAndFlags = n / (int)sizeof(unsigned int);
    }
    m_size = a.m_size;
    copy(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_operator_assign

// @f4 0x14168e020
namespace ns_hkcdDynamicTree_Tree_SAHTask_operator_assign_DynamicStorage32 {
class LocalObject;

extern LocalObject hkContainerHeapAllocator_s_alloc;

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int32_t* byteSize);
    virtual void unk20(void* block, int32_t byteSize);
};

static inline hkMemoryAllocator* GlobalAllocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

struct Object {
    uint32_t* data;
    int32_t count;
    int32_t capacity;
    int32_t unk10;
    int32_t unk14;
};

Object* hkcdDynamicTree_Tree_SAHTask_operator_assign_DynamicStorage32(Object* destination, const Object* source)
{
    int32_t available = destination->capacity & 0x3fffffff;
    if (available < source->count) {
        if (destination->capacity >= 0)
            GlobalAllocator()->unk20(destination->data, available * 4);

        int32_t byteSize = source->count * 4;
        destination->data = static_cast<uint32_t*>(GlobalAllocator()->unk18(&byteSize));
        destination->capacity = byteSize / 4;
    }

    int32_t count = source->count;
    uint32_t* destinationData = destination->data;
    destination->count = count;
    uint32_t* sourceData = source->data;
    for (int32_t i = 0; i < count; ++i)
        destinationData[i] = sourceData[i];
    destination->unk10 = source->unk10;
    destination->unk14 = source->unk14;
    return destination;
}
}   // namespace ns_hkcdDynamicTree_Tree_SAHTask_operator_assign_DynamicStorage32

// @f4 0x14168e1a0
namespace ns_hkcdSimdTree_BuildContext_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdSimdTree_BuildContext_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkcdSimdTree_BuildContext_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace ns_hkcdSimdTree_BuildContext_scalar_deleting_dtor

// @f4 0x14168e1f0
namespace ns_hkcdDynamicTree_Tree_SAHBin_scalar_deleting_dtor_DynamicStorage32 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x40);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_Tree_SAHBin_scalar_deleting_dtor_DynamicStorage32

// @f4 0x14168e270
namespace ns_hkcdDynamicTree_Tree_SAHTask_scalar_deleting_dtor_DynamicStorage32 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;


extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};


hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_Tree_SAHTask_scalar_deleting_dtor_DynamicStorage32

// @f4 0x14168e2f0
namespace ns_hknpExternMeshShapeBuildContext_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpExternMeshShapeBuildContext_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hknpExternMeshShapeBuildContext_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x58);
    }
    return self;
}
}   // namespace ns_hknpExternMeshShapeBuildContext_scalar_deleting_dtor

// @f4 0x14168e340
namespace ns_hknpExternMeshShapeData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpExternMeshShapeData_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpExternMeshShapeData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpExternMeshShapeData_scalar_deleting_dtor

// @f4 0x14168e3a0  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_unsigned_int_append {

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    template<typename T>
    static void constructWithArray(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // src: PC_PDB_2019 0x14168e3a0
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkArrayUtil::constructWithArray<T>(m_data + m_size, a, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<unsigned int>::_append(hkMemoryAllocator& alloc, const unsigned int* a, int numtoinsert);
}   // namespace ns_hkArrayBase_unsigned_int_append

// @f4 0x14168e440  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_hkcdSimdTree_Node_append {
// src: PDB 1.10.155

struct hkResult {
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

struct hkcdSimdTree { struct __declspec(align(16)) Node { float m[28]; }; };

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    void append(hkMemoryAllocator& alloc, const T* t, int numtoinsert);
};

template <>
void hkArrayBase<hkcdSimdTree::Node>::append(hkMemoryAllocator& alloc, const hkcdSimdTree::Node* a, int numtoinsert) {
    int newsize = m_size + numtoinsert;
    if (newsize > getCapacity()) {
        _reserve(alloc, newsize);
    }
    hkcdSimdTree::Node* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        ::new (dst + i) hkcdSimdTree::Node(a[i]);
    }
    m_size = newsize;
}
}   // namespace ns_hkArrayBase_hkcdSimdTree_Node_append

// @f4 0x14168e520  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUint_clearAndDeallocate {
// src: PC_PDB_2019 0x14168e520

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUint_clearAndDeallocate

// @f4 0x14168e570  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_DynamicStorage32_SAHBin {
// src: PC_PDB_2019 0x141571400 (twin 0x14168e570)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree() = 0;
    virtual void bufAlloc() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    uint64_t f[6];

    ~Elem() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase {
    Elem* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_clearAndDeallocate_DynamicStorage32(hkMemoryAllocator& alloc) {
        Elem* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call(hkArrayBase* a, hkMemoryAllocator& alloc) {
    a->hkArrayBase_clearAndDeallocate_DynamicStorage32(alloc);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_DynamicStorage32_SAHBin

// @f4 0x14168e640  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_DynamicStorage32_SAHTask {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;




class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x14168e640
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};



class hkbEventPayload : public hkReferencedObject
{
};



struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};


namespace hkcdDynamicTree
{
    struct DynamicStorage16
    {
        typedef unsigned short Index;
    };

    struct DynamicStorage32
    {
        typedef unsigned int Index;
    };

    template<typename DynamicStorage32AGE>
    struct Tree : public DynamicStorage32AGE
    {
        typedef typename DynamicStorage32AGE::Index Index;

        // A pending node of the surface-area-heuristic build.
        struct SAHTask
        {
            hkArray<Index, hkContainerHeapAllocator> m_indices;
            unsigned int                             unk10;
            unsigned int                             unk14;
        };
    };
}

template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_clearAndDeallocate_DynamicStorage32_SAHTask

// @f4 0x14168e710  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUint_expandBy {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x14168e710
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdDynamicTree {
struct CodecRawUint
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
}

template hkcdDynamicTree::CodecRawUint* hkArrayBase<hkcdDynamicTree::CodecRawUint>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUint_expandBy

// @f4 0x14168e780  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_pushBack_hkcdStaticTree {
class hkMemoryAllocator;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

namespace hkcdStaticTree
{
    struct DynamicStorage6;
    struct Codec3Axis6;

    template <class Storage>
    struct Tree
    {
        typedef __m128 Vec16;

        __declspec(align(16)) struct NodeContext
        {
            Vec16 m_part0;
            Vec16 m_part1;
            unsigned int m_e;
            __declspec(align(16)) const Codec3Axis6* m_node;
        };
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    void _pushBack(hkMemoryAllocator& alloc, const Element& t);
};

// src: PC_PDB_2019 0x14168e780
template <>
void hkArrayBase<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>::_pushBack(hkMemoryAllocator& alloc, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& t)
{
    typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext;
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(NodeContext));
    }
    NodeContext* dest = m_data + m_size;
    dest->m_part0 = t.m_part0;
    dest->m_part1 = t.m_part1;
    dest->m_e = t.m_e;
    dest->m_node = t.m_node;
    ++m_size;
}
}   // namespace ns_hkArrayBase_pushBack_hkcdStaticTree

// @f4 0x14168e7f0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUint_reserve {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    int m0; // +0x0
};

void hkArrayUtil_reserve(void*, void*, Object*, int, int);

void* hkArrayBase_hkcdDynamicTree_CodecRawUint_reserve(Object* apArg1, Object2* apArg2, void* alloc, int n)
{
    if (((int)(apArg1->mc & 0x3fffffff)) < n)
    {
        hkArrayUtil_reserve(apArg2, alloc, apArg1, (n < ((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : n), 0x30);
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUint_reserve

// @f4 0x14168e840  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_DynamicStorage32_SAHBin {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14168e840
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int cap2 = 2 * capacity;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_reserve_DynamicStorage32_SAHBin

// @f4 0x14168e890  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_DynamicStorage32_SAHTask {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14168e890
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int cap2 = 2 * capacity;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_reserve_DynamicStorage32_SAHTask

// @f4 0x14168e8e0  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUint_reserveExactly {

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkcdDynamicTree_CodecRawUint_reserveExactly(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        hkArrayUtil_reserve(slot, alloc, table, n, 0x30);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUint_reserveExactly

// @f4 0x14168ea70  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:190
namespace ns_hkcdDynamicTree_DynamicStorage_allocateNode_CodecRawUint {
namespace hkcdDynamicTree {

struct AnisotropicMetric {};

struct CodecRawUint {
    uint32_t m_next;
    uint32_t m_pad[11];
};

template <class T, class Allocator>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacity;
};

template <int N, class Metric, class Codec>
struct DynamicStorage;

template <>
struct DynamicStorage<0, AnisotropicMetric, CodecRawUint> : AnisotropicMetric {
    hkArray<CodecRawUint, int> m_nodes;
    uint32_t m_firstFree;

    uint32_t allocateNode();
};

}

struct hkResult {
    int m_value;
};

extern "C" hkResult hkcdDynamicTree_DynamicStorage_reserveNodes_CodecRawUint(hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>* storage, hkResult* result, int count);

// src: PC_PDB_2019 0x14168ea70
uint32_t hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::allocateNode()
{
    hkResult reserveResult;
    if (m_firstFree == 0)
        hkcdDynamicTree_DynamicStorage_reserveNodes_CodecRawUint(this, &reserveResult, 1);

    int newNode = static_cast<int>(m_firstFree);
    m_firstFree = m_nodes.m_data[newNode].m_next;
    return static_cast<uint32_t>(newNode);
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_allocateNode_CodecRawUint

// @f4 0x14168eb90  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:126
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_clear {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct RecordBuffer {
    void* data;
    uint32_t field08;
    int32_t count;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
    uint32_t unk1c;
    uint32_t field20;
};

void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_clear(RecordBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 48;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->field10 = 0;
    *(uint64_t*)&buffer->unk1c = 0;
    buffer->field18 = 0;
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_clear

// @f4 0x14168ec00  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_clear_DynamicStorage32_SAHBin {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x14168ec00
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdDynamicTree
{
    struct DynamicStorage16
    {
        typedef unsigned short Index;
    };

    struct DynamicStorage32
    {
        typedef unsigned int Index;
    };

    struct DynamicStoragePtr
    {
        typedef unsigned __int64 Index;
    };

    template<typename DynamicStorage32AGE>
    struct Tree : public DynamicStorage32AGE
    {
        typedef typename DynamicStorage32AGE::Index Index;

        // A bin of the surface-area-heuristic build.
        struct SAHBin
        {
            hkArray<Index, hkContainerHeapAllocator> m_indices;
            hkAabb                                   m_aabb;
            uint64_t                                 unk30;
            uint64_t                                 unk38;
        };
    };
}

template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>::clear();
}   // namespace ns_hkArrayBase_clear_DynamicStorage32_SAHBin

// @f4 0x14168eca0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_clear_DynamicStorage32_SAHTask {
// src: PC_PDB_2019 0x14168eca0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct MinMaxLevel
{
	hkArray<int, hkContainerHeapAllocator> m_nodes;
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14168eca0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<MinMaxLevel>;
}   // namespace ns_hkArrayBase_clear_DynamicStorage32_SAHTask

// @f4 0x14168ed30  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_CodecRawUint {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168ed30)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_CodecRawUint

// @f4 0x14168ed90  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_DynamicStorage32_SAHBin {
// src: PC_PDB_2019 0x141572400 (twin 0x14168ed90)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree() = 0;
    virtual void bufAlloc() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    uint32_t f10;
    uint32_t f14;
    uint32_t f18;
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
    uint32_t f30;
    uint32_t f34;
    uint32_t f38;
    uint32_t f3c;

    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_DynamicStorage32_SAHBin

// @f4 0x14168ee50  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_DynamicStorage32_SAHTask {
// src: PC_PDB_2019 0x14168ee50
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem
{
	hkArray<int, hkContainerHeapAllocator> m_nodes;
	char m_pad[8];
};

template <typename T, typename A>
class hkArrOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrOut();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x14168ee50
template <typename T, typename A>
void hkArrOut<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x14168ee50
template <typename T, typename A>
hkArrOut<T, A>::~hkArrOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArrOut<Elem, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_DynamicStorage32_SAHTask

// @f4 0x14168ef10  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkAabb_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x14168ef10)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkAabb_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x14168ef70  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:495
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdSimdTreeUtils_CompactAndCount_GenericSimd_compactAndCount_hknpExternMeshShape {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Number of bits set in a 4-bit comparison mask.
extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];

namespace hkcdSimdTreeUtils
{
	// Sorts the keys in decreasing order and applies the same permutation to the values.
	__forceinline void sort(hkVector4f& keys, hkIntVectorParameter vIn, hkIntVector* __restrict vOut)
	{
		{
			hkVector4f a; a.setPermutation<hkVectorPermutation::XXZZ>(keys);
			hkVector4f b; b.setPermutation<hkVectorPermutation::YYWW>(keys);
			const hkVector4fComparison swap = a.less(b);
			hkVector4f sk; sk.setPermutation<hkVectorPermutation::YXWZ>(keys);
			hkIntVector sv; sv.setPermutation<hkVectorPermutation::YXWZ>(vIn);
			keys.setSelect(swap, sk, keys);
			vOut->setSelect(swap, sv, vIn);
		}
		{
			hkVector4f a; a.setPermutation<hkVectorPermutation::XYXY>(keys);
			hkVector4f b; b.setPermutation<hkVectorPermutation::ZWZW>(keys);
			const hkVector4fComparison swap = a.less(b);
			hkVector4f sk; sk.setPermutation<hkVectorPermutation::ZWXY>(keys);
			hkIntVector sv; sv.setPermutation<hkVectorPermutation::ZWXY>(*vOut);
			keys.setSelect(swap, sk, keys);
			vOut->setSelect(swap, sv, *vOut);
		}
		{
			hkVector4f a; a.setPermutation<hkVectorPermutation::XYYW>(keys);
			hkVector4f b; b.setPermutation<hkVectorPermutation::XZZW>(keys);
			const hkVector4fComparison swap = a.less(b);
			hkVector4f sk; sk.setPermutation<hkVectorPermutation::XZYW>(keys);
			hkIntVector sv; sv.setPermutation<hkVectorPermutation::XZYW>(*vOut);
			keys.setSelect(swap, sk, keys);
			vOut->setSelect(swap, sv, *vOut);
		}
	}

	struct CompactAndCount_GenericSimd
	{
		static int compactAndCount(hkVector4fComparisonParameter comp, hkIntVectorParameter vIn, hkIntVector* __restrict vOut);
	};
}

// Moves the selected lanes of vIn to the front of vOut, keeping their order, and returns how many there are.
// src: PC_PDB_2019 0x14168ef70
int hkcdSimdTreeUtils::CompactAndCount_GenericSimd::compactAndCount(hkVector4fComparisonParameter comp, hkIntVectorParameter vIn, hkIntVector* __restrict vOut)
{
	hkVector4f keys = hkVector4f::getConstant<HK_QUADREAL_8421>();
	keys.zeroIfFalse(comp);
	sort(keys, vIn, vOut);
	return hkcdSimdTreeUtils_Tables_g_maskToBitCount[comp.getMask()];
}
}   // namespace ns_hkcdSimdTreeUtils_CompactAndCount_GenericSimd_compactAndCount_hknpExternMeshShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14168f090  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:820
// rewrite: shlmul (insights R1800)

// src: PC_PDB_2019 0x14168f090 (declaration types; members are read and written at byte offsets)

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkcdDynamicTree_Tree_copyTo_DynamicStorage32(uint8_t*, uint8_t*);
void hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_swap(uint8_t*, uint8_t*);

void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_compactIndices(uint8_t* self)
{
    uint64_t l38[6];
    uint32_t t0;
    uint32_t t1;
    if ((*(uint32_t*)(self + 0x20) != 0)) {
        *(uint32_t*)((uint8_t*)l38 + 0x8) = 0;
        *(uint64_t*)(l38) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l38 + 0x10) = 0;
        *(uint64_t*)((uint8_t*)l38 + 0x1c) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l38 + 0x18) = 0;
        *(uint32_t*)((uint8_t*)l38 + 0xc) = 0x80000000u;
        hkcdDynamicTree_Tree_copyTo_DynamicStorage32(self, ((uint8_t*)l38));
        hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_swap(((uint8_t*)l38), self);
        t0 = *(uint32_t*)((uint8_t*)l38 + 0x10);
        *(uint32_t*)((uint8_t*)l38 + 0x10) = ((uint32_t*)(self + 0x10))[0];
        t1 = *(uint32_t*)((uint8_t*)l38 + 0xc);
        *(uint32_t*)(self + 0x10) = t0;
        *(uint32_t*)((uint8_t*)l38 + 0x8) = 0;
        *(uint32_t*)(self + 0x20) = 1;
        if (((int32_t)t1 >= 0)) {
            ((void (*)(uint8_t*, uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)hkContainerHeapAllocator_s_alloc + 0x20))(hkContainerHeapAllocator_s_alloc, *(uint64_t*)(l38), (((t1 & 0x3fffffff) + ((t1 & 0x3fffffff) * 2)) * 16));
        }
    }
}

// @f4 0x14168f160  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_unsigned_int_copyFromArray {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x14168f160
template <>
hkArrayBase<unsigned int>& hkArrayBase<unsigned int>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
{
    if (getCapacity() < a.m_size)
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<unsigned int>(m_data, getCapacity());
        int n = a.m_size;
        m_data = alloc._bufAlloc<unsigned int>(n);
        m_capacityAndFlags = n;
    }
    m_size = a.m_size;
    hkArrayUtil::copy<unsigned int>(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace ns_hkArrayBase_unsigned_int_copyFromArray

// @f4 0x14168f2b0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:146
extern void hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_swap(void);

void hkcdDynamicTree_DynamicStorage_exchange_CodecRawUint(int64_t self,int64_t other)
{
  uint32_t value1;

  hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_swap();
  value1 = *(uint32_t *)(self + 0x10);
  *(uint32_t *)(self + 0x10) = *(uint32_t *)(other + 0x10);
  *(uint32_t *)(other + 0x10) = value1;
  return;
}

// @f4 0x14168f2e0  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_expandBy {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdDynamicTree {
struct CodecRawUint
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
}

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14168f2e0
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdDynamicTree::CodecRawUint* hkArray<hkcdDynamicTree::CodecRawUint, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_expandBy

// @f4 0x14168fc50  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1075
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_internalInsert_hkAabb {
namespace hkcdDynamicTree
{
	template <typename T>
	struct CodecRaw
	{
		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_min = m_aabb.m_min; aabb.m_max = m_aabb.m_max; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }
		__forceinline hkBool32 isInternal() const { return m_children[0]; }
		__forceinline void setParent(const T& i) { m_parent = i; }
		__forceinline void setChild(int i, const T& c) { m_children[i] = c; }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : public CodecRaw<unsigned int>
	{
	};

	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(MetricData& metricData, const hkAabb& aabb) const
		{
			aabb.getCenter2(metricData.m_center);
			aabb.getExtents(metricData.m_extent);
		}

		template <typename NODE>
		inline int metricSelect(const MetricData& metricData, const NODE* __restrict x, const NODE* __restrict y) const
		{
			hkAabb ax; x->getAabb(ax);
			hkAabb ay; y->getAabb(ay);
			hkVector4 cx; ax.getCenter2(cx); cx.sub(metricData.m_center);
			hkVector4 cy; ay.getCenter2(cy); cy.sub(metricData.m_center);
			hkVector4 ex; ax.getExtents(ex); ex.add(metricData.m_extent);
			hkVector4 ey; ay.getExtents(ey); ey.add(metricData.m_extent);
			return (cx.dot<3>(cx) * ex.horizontalAdd<3>()).isGreater(cy.dot<3>(cy) * ey.horizontalAdd<3>()) ? 1 : 0;
		}
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;

		hkResult reserveNodes(int numNodes);

		__forceinline Node& getNode(unsigned int i) { return m_nodes.begin()[i]; }
		__forceinline unsigned int getIndex(const Node* n) const { return (unsigned int)(n - m_nodes.begin()); }
		__forceinline unsigned int allocateNode()
		{
			if (!m_firstFree) reserveNodes(1);
			const unsigned int newNode = m_firstFree;
			m_firstFree = *reinterpret_cast<const unsigned int*>(&m_nodes[newNode]);
			return newNode;
		}

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		unsigned int m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStorage32 : public DefaultDynamicStorage<CodecRawUint>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		__forceinline void replaceChild(unsigned int parent, unsigned int child, unsigned int newChild)
		{
			this->getNode(parent).setChild(this->getNode(parent).m_children[1] == child, newChild);
		}
	protected:
		void internalInsert(unsigned int leafIndex, unsigned int insertionPoint, const hkAabb& leafAabb);

	public:
		unsigned int m_numLeaves;
		unsigned int m_path;
		unsigned int m_root;
	};

	// src: PC_PDB_2019 0x14168fc50
	template <>
	void Tree<DynamicStorage32>::internalInsert(unsigned int leafIndex, unsigned int insertionPoint, const hkAabb& leafAabb)
	{
		if (insertionPoint)
		{
			Node* newParent = &getNode(allocateNode());
			Node* sibling = &getNode(insertionPoint);
			if (sibling->isInternal())
			{
				AnisotropicMetric::MetricData metric; metricInitialize(metric, leafAabb);
				do
				{
					Node* children[2] = { &getNode(sibling->m_children[0]), &getNode(sibling->m_children[1]) };
					sibling->include(leafAabb);
					sibling = children[metricSelect(metric, children[0], children[1])];
				} while (sibling->isInternal());
			}
			const unsigned int newParentIndex = getIndex(newParent);
			if (sibling->m_parent)
			{
				replaceChild(sibling->m_parent, getIndex(sibling), newParentIndex);
			}
			else
			{
				m_root = newParentIndex;
			}
			newParent->setParent(sibling->m_parent);
			newParent->setChild(0, getIndex(sibling));
			newParent->setChild(1, leafIndex);
			sibling->setParent(newParentIndex);
			getNode(leafIndex).setParent(newParentIndex);
			hkAabb aabb; sibling->getAabb(aabb);
			newParent->merge(aabb, leafAabb);
		}
		else
		{
			m_root = leafIndex;
			getNode(leafIndex).setParent(0);
		}
	}
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_internalInsert_hkAabb

// @f4 0x141690020  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.h:187
namespace ns_hkcdSimdTree_BuildContext_onBuildHierarchy {
// src: PC_PDB_2019 (hkcdSimdTree), 48-byte build context
class hkcdSimdTree {
public:
    class BuildContext {
    public:
        virtual void onBuildHierarchy(bool multithreaded, int numBranches, int reservedNodes);
    };
};

// src: PC_PDB_2019 0x141690020
void hkcdSimdTree::BuildContext::onBuildHierarchy(bool multithreaded, int numBranches, int reservedNodes)
{
}
}   // namespace ns_hkcdSimdTree_BuildContext_onBuildHierarchy

// @f4 0x141690030  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:479
// src: reasoned
struct Boxes4 {
    __m128 minX, maxX, minY, maxY, minZ, maxZ;  // src: reasoned
};

// src: reasoned
struct Mask4 {
    __m128 mask;  // src: reasoned
};

// src: reasoned
Mask4 hkcdSimdTreeUtils_overlaps_aabb_1v4(const Boxes4& a, const Boxes4& b) {
    __m128 x = _mm_and_ps(_mm_cmple_ps(a.minX,b.maxX), _mm_cmple_ps(b.minX,a.maxX));
    __m128 y = _mm_and_ps(_mm_cmple_ps(a.minY,b.maxY), _mm_cmpge_ps(a.maxY,b.minY));
    __m128 z = _mm_and_ps(_mm_cmple_ps(a.minZ,b.maxZ), _mm_cmpge_ps(a.maxZ,b.minZ));
    Mask4 r;
    r.mask = _mm_and_ps(_mm_and_ps(x, y), z);
    return r;
}

// @f4 0x141690080  Havok/common/base/container/array/hkarray.inl:266
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
void hkArrayBase_unsigned_int_popBack(UnknownRecord* record, int value)
{
    record->unk08 -= value;
}

// @f4 0x141690090  Havok/common/base/container/array/hkarray.inl:266
namespace ns_hkArrayBase_popBack_DynamicStorage32 {
class hkMemoryAllocator
{
public:
    virtual void allocatorFn0();
    virtual void allocatorFn1();
    virtual void allocatorFn2();
    virtual void allocatorFn3();
    virtual void deallocate(void* ptr, int numBytes);
};

extern char hkContainerHeapAllocator_s_alloc[8];

template <class Element, class Allocator>
class hkArray
{
public:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0)
        {
            ((hkMemoryAllocator*)(void*)hkContainerHeapAllocator_s_alloc)->deallocate(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(Element));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace hkcdDynamicTree
{
    struct DynamicStorage32
    {
    };

    template <class Storage>
    class Tree
    {
    public:
        struct SAHTask
        {
            hkArray<int, DynamicStorage32> m_children;
            char m_padding[8];
        };
    };
}

namespace hkArrayUtil
{
    template <class T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    void popBack(int numToRemove);
};

// src: PC_PDB_2019 0x141690090
template <>
void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::popBack(int numToRemove)
{
    typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask SAHTask;
    hkArrayUtil::destruct(m_data + m_size - numToRemove, numToRemove);
    m_size -= numToRemove;
}
}   // namespace ns_hkArrayBase_popBack_DynamicStorage32

// @f4 0x141690860  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:102
namespace ns_hknpExternMeshShapeInternals_AabbOverlaps_processLeaf_hknpCollisionQueryCollector_int {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};


struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    hkUint32 processLeaf(int triangleIndex);

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

// src: PC_PDB_2019 0x141690860
template <>
hkUint32 hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::processLeaf(int triangleIndex)
{
    const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

    if (m_queryContext->m_shapeTagCodec)
    {
        hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
        const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
        m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
            m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

        if (m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput shapeFilterInputA;
            shapeFilterInputA.m_filterData = m_query->m_filterData;
            shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
            shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
            shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
            shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
            shapeFilterInputA.m_shape = 0;

            hknpCollisionFilter::FilterInput shapeFilterInputB;
            shapeFilterInputB.m_filterData = targetShapeFilterData;
            shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
            shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
            shapeFilterInputB.m_parentShape = m_shape;
            shapeFilterInputB.m_shapeKey = shapeKey;
            shapeFilterInputB.m_shape = 0;

            if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                    shapeFilterInputA, shapeFilterInputB))
            {
                return 1;
            }
        }

        addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
            targetShapeFilterData, m_collector);
    }
    else
    {
        addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
    }
    return 1;
}
}   // namespace ns_hknpExternMeshShapeInternals_AabbOverlaps_processLeaf_hknpCollisionQueryCollector_int

// @f4 0x141690b40  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:318
namespace ns_hknpExternMeshShapeInternals_RayCastQuery_processLeaf_hkcdStaticTree {
class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>
    hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpCollisionResult {
  struct BodyInfo {
    BodyInfo() {
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  virtual bool hasHit() const;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType {
enum Enum { RAY_CAST = 1 };
}
struct hknpShapeKeyPath {

  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const class hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
  class hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
};
struct __declspec(align(16)) hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
template <class T> class hkRelArray {
public:
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
  hkUint16 m_size;
  hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUlong m_userData;
  class hkRefCountedProperties *m_properties;
};
class hkcdVertex : public hkVector4f {};
class hknpConvexShape : public hknpShape {
protected:
  __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
protected:
  hkRelArray<hkVector4f> m_planes;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:
  hkVector4f *getVertices() { return m_vertices.begin(); }
  hkVector4f *getPlanes() { return m_planes.begin(); }

  __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b,
                                  const hkVector4f &c) {
    hkVector4f *vertices = getVertices();
    hkVector4f *planes = getPlanes();
    hkVector4f normal;
    hkVector4Util::setNormalOfTriangle(normal, a, b, c);
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
    plane.mul(invLength);
    vertices[0] = a;
    vertices[1] = b;
    vertices[2] = c;
    vertices[3] = a;
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);
    vertices[3].setInt24W(0);
    planes[0] = plane;
    planes[1].setNeg<4>(plane);
    planes[2] = plane;
    planes[3] = plane;
  }
};

struct hknpExternMeshShapeGeometry : hkReferencedObject {
  virtual int getNumTriangles() const;
  virtual void getTriangleVertices(int index, hkVector4f *vertices) const;
  virtual unsigned short getTriangleShapeTag(int index) const;
};
class hknpExternMeshShape : public hknpShape {
public:
  char m_compositeData[0x38];
  const hknpExternMeshShapeGeometry *m_geometry;
};
namespace hkcdRayQueryFlags {
enum Enum { DEFAULT = 0 };
}
struct hkcdRayCastResult {
  unsigned m_value;
  hkcdRayCastResult(unsigned value) : m_value(value) {}
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  hkFlags<hkcdRayQueryFlags::Enum, unsigned> m_flags;
};
namespace hkcdRayCastTriangle {
hkcdRayCastResult safeUsingDynamicTolerance(
    const hkcdRay &, const hkVector4f &, const hkVector4f &, const hkVector4f &,
    hkFlags<hkcdRayQueryFlags::Enum, unsigned>, hkSimdFloat32 &, hkVector4f &);
}
// The rotation call passes the destination vector as its first argument.
extern void hkVector4f_setRotatedDir_hkMatrix3f(hkVector4f *, const hkMatrix3f &, const hkVector4f &);
// The position transform passes the destination vector as its first argument.
extern void hkVector4f_setTransformedPos_hkTransformf(hkVector4f *, const hkTransformf &,
                          const hkVector4f &);
extern const float real_7f7fffee;
namespace hkcdStaticTree {
struct Codec3Axis6 {
  hkUint8 m_xyz[3], m_hiData;
  hkUint16 m_loData;
  unsigned getData() const { return (unsigned(m_hiData) << 16) | m_loData; }
};
class DynamicStorage6;
template <class Storage> struct Tree {
  struct NodeContext {
    hkAabb m_bounds;
    hkVector4f m_extent;
    const Codec3Axis6 *m_node;
  };
};
} // namespace hkcdStaticTree
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext
    LeafContext;

namespace hknpExternMeshShapeInternals {
struct BaseQuery {
  const hknpExternMeshShape *m_targetShape;
};
struct RayCastQuery : BaseQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpRayCastQuery *m_query;
  const hknpShapeTagCodec *m_shapeTagCodec;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hknpCollisionQueryCollector *m_collector;
  void processLeaf(const LeafContext &leaf, const hkcdRay &ray);
};
} // namespace hknpExternMeshShapeInternals
// src: PC_PDB_2019 0x141690b40
void hknpExternMeshShapeInternals::RayCastQuery::processLeaf(
    const LeafContext &leaf, const hkcdRay &ray) {
  const unsigned leafData = leaf.m_node->getData();
  const hknpShapeKeyPath &path = m_targetShapeInfo->m_shapeKeyPath;
  const int bits = path.m_size + m_targetShape->m_numShapeKeyBits;
  const unsigned targetShapeKey =
      (((unsigned(leafData) + 1) << (sizeof(path.m_key) * 8 - bits)) - 1) |
      (hknpShapeKeyPath_usedBitsMaskTable[path.m_size] & path.m_key);
  struct TriangleVertices {
    hkVector4f points[3];
  };
  TriangleVertices triangle;
  m_targetShape->m_geometry->getTriangleVertices(leafData, triangle.points);
  hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
  if (m_queryContext->m_shapeTagCodec) {
    hknpTriangleShape *targetTriangleShape = m_queryContext->m_targetTriangle;
    targetTriangleShape->_setVertices(triangle.points[0], triangle.points[1],
                                      triangle.points[2]);
    const hknpExternMeshShape &meshShape = *m_targetShape;
    const float &radius = meshShape.m_convexRadius;
    targetTriangleShape->m_convexRadius = radius;
    const hknpExternMeshShapeGeometry *mesh = meshShape.m_geometry;
    unsigned short targetShapeTag = mesh->getTriangleShapeTag(leafData);
    m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::RAY_CAST,
                            m_targetShapeInfo->m_body,
                            m_targetShapeInfo->m_rootShape, m_targetShape,
                            targetShapeKey, targetTriangleShape,
                            &targetChildShapeFilterData);
    if (m_query->m_filter) {
      hknpCollisionFilter::FilterInput shapeFilterInputA;
      shapeFilterInputA.m_filterData = m_query->m_filterData;
      shapeFilterInputA.m_body = 0;
      shapeFilterInputA.m_rootShape = 0;
      shapeFilterInputA.m_parentShape = 0;
      shapeFilterInputA.m_shapeKey = ~0u;
      shapeFilterInputA.m_shape = 0;
      hknpCollisionFilter::FilterInput shapeFilterInputB;
      shapeFilterInputB.m_filterData = targetChildShapeFilterData;
      shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
      shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
      shapeFilterInputB.m_parentShape = m_targetShape;
      shapeFilterInputB.m_shapeKey = targetShapeKey;
      shapeFilterInputB.m_shape = targetTriangleShape;
      if (!m_query->m_filter->isCollisionEnabled(
              hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA,
              shapeFilterInputB))
        return;
    }
  }
  hkSimdFloat32 fraction = m_collector->m_earlyOutThreshold;
  hkVector4f normal;
  hkcdRayCastResult hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
      ray, triangle.points[0], triangle.points[1], triangle.points[2],
      m_query->m_flags, fraction, normal);
  if (hitResult.m_value) {
    normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    hknpCollisionResult result;
    result.m_position.setZero();
    result.m_normal.setZero();
    result.m_fraction = real_7f7fffee;
    result.m_queryType = hknpCollisionQueryType::RAY_CAST;
    result.m_hitResult = 0;
    result.m_queryBodyInfo.m_shapeMaterialId =
        m_query->m_filterData.m_materialId;
    result.m_queryBodyInfo.m_shapeCollisionFilterInfo =
        m_query->m_filterData.m_collisionFilterInfo;
    result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
    result.m_hitBodyInfo.m_shapeMaterialId =
        targetChildShapeFilterData.m_materialId;
    result.m_hitBodyInfo.m_shapeCollisionFilterInfo =
        targetChildShapeFilterData.m_collisionFilterInfo;
    result.m_hitBodyInfo.m_shapeUserData =
        targetChildShapeFilterData.m_userData;
    result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body
                                        ? m_targetShapeInfo->m_body->m_id
                                        : hknpBodyId();
    hkVector4f rayEnd;
    rayEnd.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.m_direction,
                     fraction);
    hkVector4f_setRotatedDir_hkMatrix3f(&result.m_normal,
                  m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
    hkVector4f_setTransformedPos_hkTransformf(&result.m_position, *m_targetShapeInfo->m_shapeToWorld,
                  rayEnd);
    result.m_fraction = fraction.getReal();
    result.m_hitResult = hitResult.m_value;
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    m_collector->addHit(result);
  }
}
}   // namespace ns_hknpExternMeshShapeInternals_RayCastQuery_processLeaf_hkcdStaticTree

// @f4 0x141690ff0  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:236
namespace ns_hknpExternMeshShapeInternals_RayCastQuery_processLeaf_int {
class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>
    hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpCollisionResult {
  struct BodyInfo {
    BodyInfo() {
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  virtual bool hasHit() const;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType {
enum Enum { RAY_CAST = 1 };
}
struct hknpShapeKeyPath {

  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const class hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
  class hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
};
struct __declspec(align(16)) hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
template <class T> class hkRelArray {
public:
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
  hkUint16 m_size;
  hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUlong m_userData;
  class hkRefCountedProperties *m_properties;
};
class hkcdVertex : public hkVector4f {};
class hknpConvexShape : public hknpShape {
protected:
  __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
protected:
  hkRelArray<hkVector4f> m_planes;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:
  hkVector4f *getVertices() { return m_vertices.begin(); }
  hkVector4f *getPlanes() { return m_planes.begin(); }

  __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b,
                                  const hkVector4f &c) {
    hkVector4f *vertices = getVertices();
    hkVector4f *planes = getPlanes();
    hkVector4f normal;
    // The triangle normal, as hkVector4Util::setNormalOfTriangle computes it; the game's cross product multiplies
    // the shuffled second edge by the first (the shared header has the operands the other way round).
    hkVector4f ba; ba.setSub(b, a);
    hkVector4f ca; ca.setSub(c, a);
    {
      const hkQuadFloat32 cross0 = _mm_mul_ps(_mm_shuffle_ps(ca.m_quad, ca.m_quad, 0xc9), ba.m_quad);
      const hkQuadFloat32 cross1 = _mm_mul_ps(ca.m_quad, _mm_shuffle_ps(ba.m_quad, ba.m_quad, 0xc9));
      const hkQuadFloat32 diff = _mm_sub_ps(cross0, cross1);
      normal.m_quad = _mm_shuffle_ps(diff, diff, 0xc9);
    }
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
    plane.mul(invLength);
    vertices[0] = a;
    vertices[1] = b;
    vertices[2] = c;
    vertices[3] = a;
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);
    vertices[3].setInt24W(0);
    planes[0] = plane;
    planes[1].setNeg<4>(plane);
    planes[2] = plane;
    planes[3] = plane;
  }
};

struct hknpExternMeshShapeGeometry : hkReferencedObject {
  virtual int getNumTriangles() const;
  virtual void getTriangleVertices(int index, hkVector4f *vertices) const;
  virtual unsigned short getTriangleShapeTag(int index) const;
};
class hknpExternMeshShape : public hknpShape {
public:
  char m_compositeData[0x38];
  const hknpExternMeshShapeGeometry *m_geometry;
};
namespace hkcdRayQueryFlags {
enum Enum { DEFAULT = 0 };
}
struct hkcdRayCastResult {
  unsigned m_value;
  hkcdRayCastResult(unsigned value) : m_value(value) {}
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  hkFlags<hkcdRayQueryFlags::Enum, unsigned> m_flags;
};
namespace hkcdRayCastTriangle {
hkcdRayCastResult safeUsingDynamicTolerance(
    const hkcdRay &, const hkVector4f &, const hkVector4f &, const hkVector4f &,
    hkFlags<hkcdRayQueryFlags::Enum, unsigned>, hkSimdFloat32 &, hkVector4f &);
}
// The rotation call passes the destination vector as its first argument.
extern void hkVector4f_setRotatedDir_hkMatrix3f(hkVector4f *, const hkMatrix3f &, const hkVector4f &);
// The position transform passes the destination vector as its first argument.
extern void hkVector4f_setTransformedPos_hkTransformf(hkVector4f *, const hkTransformf &,
                          const hkVector4f &);
extern const float real_7f7fffee;
namespace hkcdStaticTree {
struct Codec3Axis6 {
  hkUint8 m_xyz[3], m_hiData;
  hkUint16 m_loData;
  unsigned getData() const { return (unsigned(m_hiData) << 16) | m_loData; }
};
class DynamicStorage6;
template <class Storage> struct Tree {
  struct NodeContext {
    hkAabb m_bounds;
    hkVector4f m_extent;
    const Codec3Axis6 *m_node;
  };
  template <class Query>
  void processLeaf(Query &query, const NodeContext &leaf) const;
};
} // namespace hkcdStaticTree
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext
    LeafContext;

namespace hknpExternMeshShapeInternals {
struct BaseQuery {
  const hknpExternMeshShape *m_targetShape;
};
struct RayCastQuery : BaseQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpRayCastQuery *m_query;
  const hknpShapeTagCodec *m_shapeTagCodec;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hknpCollisionQueryCollector *m_collector;
  void processLeaf(int leafShapeKey, const hkcdRay &ray);
};
} // namespace hknpExternMeshShapeInternals
// src: PC_PDB_2019 0x141690ff0
void hknpExternMeshShapeInternals::RayCastQuery::processLeaf(int leafShapeKey,
                                                             const hkcdRay &ray) {
  const unsigned leafData = leafShapeKey;
  const hknpShapeKeyPath &path = m_targetShapeInfo->m_shapeKeyPath;
  const int bits = path.m_size + m_targetShape->m_numShapeKeyBits;
  const unsigned targetShapeKey =
      (((unsigned(leafData) + 1) << (sizeof(path.m_key) * 8 - bits)) - 1) |
      (hknpShapeKeyPath_usedBitsMaskTable[path.m_size] & path.m_key);
  struct TriangleVertices {
    hkVector4f points[3];
  };
  TriangleVertices vertices;
  m_targetShape->m_geometry->getTriangleVertices(leafData, vertices.points);
  hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
  if (m_queryContext->m_shapeTagCodec) {
    hknpTriangleShape *targetTriangleShape = m_queryContext->m_targetTriangle;
    targetTriangleShape->_setVertices(vertices.points[0], vertices.points[1],
                                      vertices.points[2]);
    const hknpExternMeshShape &meshShape = *m_targetShape;
    const float &radius = meshShape.m_convexRadius;
    targetTriangleShape->m_convexRadius = radius;
    const hknpExternMeshShapeGeometry *mesh = meshShape.m_geometry;
    unsigned short targetShapeTag = mesh->getTriangleShapeTag(leafData);
    m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::RAY_CAST,
                            m_targetShapeInfo->m_body,
                            m_targetShapeInfo->m_rootShape, m_targetShape,
                            targetShapeKey, targetTriangleShape,
                            &targetChildShapeFilterData);
    if (m_query->m_filter) {
      hknpCollisionFilter::FilterInput shapeFilterInputA;
      shapeFilterInputA.m_filterData = m_query->m_filterData;
      shapeFilterInputA.m_body = 0;
      shapeFilterInputA.m_rootShape = 0;
      shapeFilterInputA.m_parentShape = 0;
      shapeFilterInputA.m_shapeKey = ~0u;
      shapeFilterInputA.m_shape = 0;
      hknpCollisionFilter::FilterInput shapeFilterInputB;
      shapeFilterInputB.m_filterData = targetChildShapeFilterData;
      shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
      shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
      shapeFilterInputB.m_parentShape = m_targetShape;
      shapeFilterInputB.m_shapeKey = targetShapeKey;
      shapeFilterInputB.m_shape = targetTriangleShape;
      if (!m_query->m_filter->isCollisionEnabled(
              hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA,
              shapeFilterInputB))
        return;
    }
  }
  hkSimdFloat32 fraction = m_collector->m_earlyOutThreshold;
  hkVector4f normal;
  hkcdRayCastResult hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
      ray, vertices.points[0], vertices.points[1], vertices.points[2],
      m_query->m_flags, fraction, normal);
  if (hitResult.m_value) {
    normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    hknpCollisionResult result;
    result.m_position.setZero();
    result.m_normal.setZero();
    result.m_fraction = real_7f7fffee;
    result.m_queryType = hknpCollisionQueryType::RAY_CAST;
    result.m_hitResult = 0;
    result.m_queryBodyInfo.m_shapeMaterialId =
        m_query->m_filterData.m_materialId;
    result.m_queryBodyInfo.m_shapeCollisionFilterInfo =
        m_query->m_filterData.m_collisionFilterInfo;
    result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
    result.m_hitBodyInfo.m_shapeMaterialId =
        targetChildShapeFilterData.m_materialId;
    result.m_hitBodyInfo.m_shapeCollisionFilterInfo =
        targetChildShapeFilterData.m_collisionFilterInfo;
    result.m_hitBodyInfo.m_shapeUserData =
        targetChildShapeFilterData.m_userData;
    result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body
                                        ? m_targetShapeInfo->m_body->m_id
                                        : hknpBodyId();
    hkVector4f rayEnd;
    rayEnd.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.m_direction,
                     fraction);
    hkVector4f_setRotatedDir_hkMatrix3f(&result.m_normal,
                  m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
    hkVector4f_setTransformedPos_hkTransformf(&result.m_position, *m_targetShapeInfo->m_shapeToWorld,
                  rayEnd);
    result.m_fraction = fraction.getReal();
    result.m_hitResult = hitResult.m_value;
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    m_collector->addHit(result);
  }
}
}   // namespace ns_hknpExternMeshShapeInternals_RayCastQuery_processLeaf_int

// @f4 0x141691490  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:524
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpExternMeshShapeInternals_ShapeCastQueryBase_processLeaf_hkcdStaticTree {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    __forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ac;
        ac.setSub(c, a);
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f normal;
        normal.setCross(ab, ac);
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST
    };
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
struct BaseQuery
{
    const hknpExternMeshShape* m_shape;
    void* m_pad08;
};

struct ShapeCastQueryBase : public BaseQuery
{
    void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf);

    hkTransformf m_queryToMesh;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
};
}

// src: PC_PDB_2019 0x141691490
void hknpExternMeshShapeInternals::ShapeCastQueryBase::processLeaf(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    const hkUint32 triangleIndex = leaf.m_node->getData();
    const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

    hkVector4f vertices[3];
    m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);

    hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
    targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
    targetTriangleShape->m_convexRadius = m_shape->m_convexRadius;

    hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
    targetChildShapeInfo.m_parentShape = m_shape;
    targetChildShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

    hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

    if (m_queryContext->m_shapeTagCodec)
    {
        const hkUint16 targetShapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
        m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
            m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_shape, shapeKey, targetTriangleShape,
            &targetChildShapeFilterData);

        if (m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput shapeFilterInputA;
            shapeFilterInputA.m_filterData = m_query->m_filterData;
            shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
            shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
            shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
            shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
            shapeFilterInputA.m_shape = m_query->m_shape;

            hknpCollisionFilter::FilterInput shapeFilterInputB;
            shapeFilterInputB.m_filterData = targetChildShapeFilterData;
            shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
            shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
            shapeFilterInputB.m_parentShape = m_shape;
            shapeFilterInputB.m_shapeKey = shapeKey;
            shapeFilterInputB.m_shape = targetTriangleShape;

            if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                    shapeFilterInputA, shapeFilterInputB))
            {
                return;
            }
        }
    }

    m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetTriangleShape,
        targetChildShapeFilterData, targetChildShapeInfo, m_queryToMesh, m_queryAndTargetSwapped, m_collector,
        m_startCollector);
}
}   // namespace ns_hknpExternMeshShapeInternals_ShapeCastQueryBase_processLeaf_hkcdStaticTree
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416918b0  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:465
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpExternMeshShapeInternals_ShapeCastQueryBase_processLeaf_int {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x1416918b0
class hknpBody;
class hknpShapeKeyMask;
class hkRefCountedProperties;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryType { enum Enum { SHAPE_CAST = 2 }; };
struct hknpCollisionDispatchType { enum Enum { CONVEX = 0 }; };
extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

template<class T> class hkRelArray {
public:
    unsigned short m_size;
    unsigned short m_offset;
    T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
};
class hkcdVertex : public hkVector4f {};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    enum FlagsEnum { IS_CONVEX = 1 };
    hkFlags<FlagsEnum,unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    int getNumShapeKeyBits() const { return m_numShapeKeyBits; }
};
class hknpConvexShape : public hknpShape {
public: __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
public:
    struct Face;
    __declspec(align(16)) hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<unsigned char> m_indices;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:

};
template<class T> class hknpSparseCompactMap {
public:
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<T,hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};
class hknpCompositeShape : public hknpShape {
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;
};
class hknpExternMeshShapeGeometry : public hkReferencedObject {
public:
    virtual bool isMutable() const;
    virtual void getTriangleVertices(int key,hkVector4f* vertices) const = 0;
    virtual unsigned short getTriangleShapeTag(int key) const = 0;
};
class hknpExternMeshShapeData;
class hknpExternMeshShape : public hknpCompositeShape {
public:
    const hknpExternMeshShapeGeometry* m_geometry;
    const hknpExternMeshShapeData* m_boundingVolumeData;
    const hknpExternMeshShapeGeometry* getGeometry() const { return m_geometry; }
};
struct hknpShapeKeyPath {
    unsigned int m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(0xffffffff),m_size(0) {}
    unsigned int makeKey(unsigned int key,int bits) const {
        return (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]) | (((key+1) << (sizeof(unsigned int)*8-(m_size+bits)))-1);
    }
    void appendSubKey(unsigned int key,int bits) {
        m_key = makeKey(key,bits);
        m_size += bits;
    }
};
struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
    void operator=(const hknpShapeQueryInfo& other) {
        m_body=other.m_body; m_rootShape=other.m_rootShape; m_parentShape=other.m_parentShape;
        m_shapeKeyPath=other.m_shapeKeyPath; m_shapeToWorld=other.m_shapeToWorld;
        m_shapeKeyMask=0; m_shapeIsScaled=other.m_shapeIsScaled; m_shapeScaleMode=other.m_shapeScaleMode;
        m_shapeScale=other.m_shapeScale; m_shapeScaleOffset=other.m_shapeScaleOffset;
        m_shapeConvexRadius=other.m_shapeConvexRadius;
    }
};
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant> { hknpMaterialId() : hkHandle(65535) {} };
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
    hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) {}
    void operator=(const hknpQueryFilterData& x) {
        m_materialId=x.m_materialId; m_collisionFilterInfo=x.m_collisionFilterInfo; m_userData=x.m_userData;
    }
};
class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape* m_shape;
    };
    virtual int filterBodyPairs(const class hknpWorld&,struct hknpBodyIdPair*,int) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum,bool,const FilterInput&,const FilterInput&) const = 0;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
struct hknpShapeCastQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
};
class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,const hknpBody*,const hknpShape*,hknpQueryFilterData*) const;
    virtual void decode(unsigned short,hknpCollisionQueryType::Enum,const hknpBody*,const hknpShape*,const hknpShape*,unsigned int,const hknpShape*,hknpQueryFilterData*) const = 0;
};
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase {
public:
    void castShape(hknpCollisionQueryContext*,const hknpShapeCastQuery&,const hknpShapeQueryInfo&,const hknpShape*,const hknpQueryFilterData&,const hknpShapeQueryInfo&,const hkTransformf&,bool,hknpCollisionQueryCollector*,hknpCollisionQueryCollector*) const;
};
struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};
namespace hknpExternMeshShapeInternals {
struct BaseQuery { const hknpExternMeshShape* m_targetShape; };
struct ShapeCastQueryBase : BaseQuery {
    hkTransformf m_queryToMesh;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
    void processLeaf(int leafShapeKey);
};
}
void hknpExternMeshShapeInternals::ShapeCastQueryBase::processLeaf(int leafShapeKey) {
    unsigned int targetShapeKey=m_targetShapeInfo->m_shapeKeyPath.makeKey(leafShapeKey,m_targetShape->getNumShapeKeyBits());
    hkVector4f vertices[3];
    m_targetShape->getGeometry()->getTriangleVertices(leafShapeKey,vertices);
    vertices[0].setInt24W(0); vertices[1].setInt24W(1); vertices[2].setInt24W(2);
    hknpTriangleShape* targetTriangleShape=m_queryContext->m_targetTriangle;
    {
        hkcdVertex* storedVertices = targetTriangleShape->m_vertices.begin();
        hkVector4f* planes = targetTriangleShape->m_planes.begin();
        hkVector4f ab, ac, plane;
        ab.setSub(vertices[1],vertices[0]);
        ac.setSub(vertices[2],vertices[0]);
        plane.setCross(ab,ac);
        hkSimdFloat32 inverseLength = plane.lengthInverse<3>();
        plane.setPlaneConstant(vertices[0]);
        plane.mul(inverseLength);
        static_cast<hkVector4f&>(storedVertices[0]) = vertices[0];
        static_cast<hkVector4f&>(storedVertices[1]) = vertices[1];
        static_cast<hkVector4f&>(storedVertices[2]) = vertices[2];
        static_cast<hkVector4f&>(storedVertices[3]) = vertices[0];
        storedVertices[0].setInt24W(0);
        storedVertices[1].setInt24W(1);
        storedVertices[2].setInt24W(2);
        storedVertices[3].setInt24W(0);
        planes[0] = plane;
        planes[2] = plane;
        planes[3] = plane;
        planes[1].setNeg<4>(plane);
    }
    targetTriangleShape->m_convexRadius=m_targetShape->m_convexRadius;
    hknpShapeQueryInfo targetShapeInfo;
    targetShapeInfo=*m_targetShapeInfo;
    targetShapeInfo.m_parentShape=m_targetShape;
    targetShapeInfo.m_shapeKeyPath.appendSubKey(leafShapeKey,m_targetShape->getNumShapeKeyBits());
    hknpQueryFilterData targetChildShapeFilterData=*m_targetShapeFilterData;
    if (m_queryContext->m_shapeTagCodec) {
        unsigned short targetShapeTag=m_targetShape->getGeometry()->getTriangleShapeTag(leafShapeKey);
        m_targetShapeTagCodec->decode(targetShapeTag,hknpCollisionQueryType::SHAPE_CAST,m_targetShapeInfo->m_body,m_targetShapeInfo->m_rootShape,m_targetShape,targetShapeKey,targetTriangleShape,&targetChildShapeFilterData);
        if (m_query->m_filter) {
            hknpCollisionFilter::FilterInput shapeFilterInputA;
            shapeFilterInputA.m_filterData=m_query->m_filterData;
            shapeFilterInputA.m_body=m_queryShapeInfo->m_body;
            shapeFilterInputA.m_rootShape=m_queryShapeInfo->m_rootShape;
            shapeFilterInputA.m_parentShape=m_queryShapeInfo->m_parentShape;
            shapeFilterInputA.m_shapeKey=m_queryShapeInfo->m_shapeKeyPath.m_key;
            shapeFilterInputA.m_shape=m_query->m_shape;
            hknpCollisionFilter::FilterInput shapeFilterInputB;
            shapeFilterInputB.m_filterData=targetChildShapeFilterData;
            shapeFilterInputB.m_body=m_targetShapeInfo->m_body;
            shapeFilterInputB.m_rootShape=m_targetShapeInfo->m_rootShape;
            shapeFilterInputB.m_parentShape=m_targetShape;
            shapeFilterInputB.m_shapeKey=targetShapeKey;
            shapeFilterInputB.m_shape=targetTriangleShape;
            if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST,!m_queryAndTargetSwapped,shapeFilterInputA,shapeFilterInputB)) return;
        }
    }
    m_queryContext->m_dispatcher->castShape(m_queryContext,*m_query,*m_queryShapeInfo,targetTriangleShape,targetChildShapeFilterData,targetShapeInfo,m_queryToMesh,m_queryAndTargetSwapped,m_collector,m_startCollector);
}

static_assert(sizeof(hknpShape)==48,"Shape size");
static_assert(sizeof(hknpConvexShape)==64,"Convex shape size");
static_assert(sizeof(hknpConvexPolytopeShape)==80,"Polytope shape size");
static_assert(sizeof(hknpTriangleShape)==80,"Triangle shape size");
static_assert(offsetof(hknpConvexShape,m_vertices)==48,"Vertices offset");
static_assert(offsetof(hknpConvexPolytopeShape,m_planes)==64,"Planes offset");
static_assert(sizeof(hknpCompositeShape)==96,"Composite shape size");
static_assert(sizeof(hknpExternMeshShape)==112,"Mesh shape size");
static_assert(offsetof(hknpExternMeshShape,m_geometry)==96,"Geometry offset");
static_assert(sizeof(hknpShapeKeyPath)==8,"Key path size");
static_assert(sizeof(hknpShapeQueryInfo)==96,"Shape query info size");
static_assert(sizeof(hknpQueryFilterData)==16,"Query filter data size");
static_assert(sizeof(hknpCollisionFilter::FilterInput)==56,"Filter input size");
static_assert(sizeof(hknpCollisionQueryContext)==40,"Query context size");
static_assert(offsetof(hknpShapeCastQuery,m_shape)==32,"Query shape offset");
static_assert(sizeof(hknpExternMeshShapeInternals::ShapeCastQueryBase)==160,"Leaf query size");
}   // namespace ns_hknpExternMeshShapeInternals_ShapeCastQueryBase_processLeaf_int
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141691cc0  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:545
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpExternMeshShapeInternals_ShapeCastQueryUnscaled_processLeaf {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    __forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ac;
        ac.setSub(c, a);
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f normal;
        normal.setCross(ab, ac);
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST
    };
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
struct BaseQuery
{
    const hknpExternMeshShape* m_shape;
    void* m_pad08;
};

struct ShapeCastQueryBase : public BaseQuery
{
    void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf);

    hkTransformf m_queryToMesh;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
};

struct ShapeCastQueryUnscaled : public ShapeCastQueryBase
{
    void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, const hkcdRay& ray);
};
}

// src: PC_PDB_2019 0x141691cc0
void hknpExternMeshShapeInternals::ShapeCastQueryUnscaled::processLeaf(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, const hkcdRay& ray)
{
    const hkUint32 triangleIndex = leaf.m_node->getData();
    const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

    hkVector4f vertices[3];
    m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);

    hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
    targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
    targetTriangleShape->m_convexRadius = m_shape->m_convexRadius;

    hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
    targetChildShapeInfo.m_parentShape = m_shape;
    targetChildShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

    hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

    if (m_queryContext->m_shapeTagCodec)
    {
        const hkUint16 targetShapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
        m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
            m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_shape, shapeKey, targetTriangleShape,
            &targetChildShapeFilterData);

        if (m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput shapeFilterInputA;
            shapeFilterInputA.m_filterData = m_query->m_filterData;
            shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
            shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
            shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
            shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
            shapeFilterInputA.m_shape = m_query->m_shape;

            hknpCollisionFilter::FilterInput shapeFilterInputB;
            shapeFilterInputB.m_filterData = targetChildShapeFilterData;
            shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
            shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
            shapeFilterInputB.m_parentShape = m_shape;
            shapeFilterInputB.m_shapeKey = shapeKey;
            shapeFilterInputB.m_shape = targetTriangleShape;

            if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                    shapeFilterInputA, shapeFilterInputB))
            {
                return;
            }
        }
    }

    m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetTriangleShape,
        targetChildShapeFilterData, targetChildShapeInfo, m_queryToMesh, m_queryAndTargetSwapped, m_collector,
        m_startCollector);
}
}   // namespace ns_hknpExternMeshShapeInternals_ShapeCastQueryUnscaled_processLeaf
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141692300  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:152
namespace ns_hknpExternMeshShapeInternals_AabbOverlaps_processLeafNmp_hknpCollisionQueryCollector {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    hkUint32 processLeafNmp(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, hkAabb* nmpAabb);

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

// src: PC_PDB_2019 0x141692300
template <>
hkUint32 hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::processLeafNmp(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, hkAabb* nmpAabb)
{
    return processLeaf(leaf);
}
}   // namespace ns_hknpExternMeshShapeInternals_AabbOverlaps_processLeafNmp_hknpCollisionQueryCollector

// @f4 0x141692840  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:164
namespace ns_hknpExternMeshShapeInternals_AabbOverlaps_processSimdTreeLeaf_hknpCollisionQueryCollector {
// Mask of the shape-key bits a key path of the given length has already used.
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;
class hknpShapeKeyMask;

// src: PDB 1.10.155
class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

// src: PDB 1.10.155
struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

// src: PDB 1.10.155
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;

// src: PDB 1.10.155
struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

// src: PDB 1.10.155
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        POINT_QUERY = 3,
        GET_CLOSEST_POINTS = 4,
        QUERY_AABB = 5
    };
};

// src: PDB 1.10.155
struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyId;

// The body members this query reads; the rest of the layout is not needed here.
// src: PDB 1.10.155
class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

// src: PDB 1.10.155
class hknpCollisionFilter : public hkReferencedObject
{
public:
    // Both filter inputs sit on 16-byte stack slots.
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

// src: PDB 1.10.155
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo,
        hknpMaterialId* materialId, hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

// src: PDB 1.10.155
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

// src: PDB 1.10.155
struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

// src: PDB 1.10.155
struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

// src: PDB 1.10.155
struct hknpCollisionResult
{
    // src: PDB 1.10.155
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

// src: PDB 1.10.155
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult* hit) = 0;
    virtual bool hasHit() = 0;
    virtual int getNumHits() = 0;
    virtual const hknpCollisionResult* getHits() = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155
template <typename TYPE>
struct hknpSparseCompactMap;

// src: PDB 1.10.155
template <>
struct hknpSparseCompactMap<hkUint16>
{
    hkUint32 m_secondaryKeyMask;
    hkUint32 m_sencondaryKeyBits;
    hkArray<hkUint16, hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<hkUint16, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

// src: PDB 1.10.155
class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};

// src: PDB 1.10.155
class hknpExternMeshShapeGeometry : public hkReferencedObject
{
public:
    virtual int getNumTriangles() const = 0;
    virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
    virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    virtual bool isMutable() const = 0;
};

// src: PDB 1.10.155
class hknpExternMeshShapeData;
class hknpExternMeshShape : public hknpCompositeShape
{
public:
    const hknpExternMeshShapeGeometry* m_geometry;
    const hknpExternMeshShapeData* m_boundingVolumeData;
};

namespace hknpExternMeshShapeInternals
{
// src: PDB 1.10.155
struct BaseQuery
{
    const hknpExternMeshShape* m_targetShape;
};

// src: PDB 1.10.155
template <typename COLLECTOR>
struct AabbOverlaps : BaseQuery
{
    void processSimdTreeLeaf(hkUint32 leafData);

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(&hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(&hit);
    }

    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

// src: PC_PDB_2019 0x141692840
template <>
void hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::processSimdTreeLeaf(hkUint32 leafData)
{
    const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(leafData, m_targetShape->m_numShapeKeyBits);

    if (m_queryContext->m_shapeTagCodec)
    {
        hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
        const hkUint16 shapeTag = m_targetShape->m_geometry->getTriangleShapeTag(leafData);
        m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
            m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, 0, &targetShapeFilterData);

        if (m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryFilterInput;
            queryFilterInput.m_filterData = m_query->m_filterData;
            queryFilterInput.m_body = m_queryShapeInfo->m_body;
            queryFilterInput.m_rootShape = m_queryShapeInfo->m_rootShape;
            queryFilterInput.m_parentShape = m_queryShapeInfo->m_parentShape;
            queryFilterInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryFilterInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetFilterInput;
            targetFilterInput.m_filterData = targetShapeFilterData;
            targetFilterInput.m_body = m_targetShapeInfo->m_body;
            targetFilterInput.m_rootShape = m_targetShapeInfo->m_rootShape;
            targetFilterInput.m_parentShape = m_targetShape;
            targetFilterInput.m_shapeKey = shapeKey;
            targetFilterInput.m_shape = 0;

            if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                    queryFilterInput, targetFilterInput))
            {
                return;
            }
        }

        addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
            targetShapeFilterData, m_collector);
    }
    else
    {
        addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
    }
}
}   // namespace ns_hknpExternMeshShapeInternals_AabbOverlaps_processSimdTreeLeaf_hknpCollisionQueryCollector

// @f4 0x141692b10  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:324
namespace ns_hknpExternMeshShapeInternals_RayCastQuery_processSimdTreeLeaf {
class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>
    hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpCollisionResult {
  struct BodyInfo {
    BodyInfo() {
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  virtual bool hasHit() const;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType {
enum Enum { RAY_CAST = 1 };
}
struct hknpShapeKeyPath {

  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const class hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
  class hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
};
struct __declspec(align(16)) hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
template <class T> class hkRelArray {
public:
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
  hkUint16 m_size;
  hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUlong m_userData;
  class hkRefCountedProperties *m_properties;
};
class hkcdVertex : public hkVector4f {};
class hknpConvexShape : public hknpShape {
protected:
  __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
protected:
  hkRelArray<hkVector4f> m_planes;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:
  hkVector4f *getVertices() { return m_vertices.begin(); }
  hkVector4f *getPlanes() { return m_planes.begin(); }

  __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b,
                                  const hkVector4f &c) {
    hkVector4f *vertices = getVertices();
    hkVector4f *planes = getPlanes();
    hkVector4f normal;
    // The triangle normal, as hkVector4Util::setNormalOfTriangle computes it; the game's cross product multiplies
    // the shuffled second edge by the first (the shared header has the operands the other way round).
    hkVector4f ba; ba.setSub(b, a);
    hkVector4f ca; ca.setSub(c, a);
    {
      const hkQuadFloat32 cross0 = _mm_mul_ps(_mm_shuffle_ps(ca.m_quad, ca.m_quad, 0xc9), ba.m_quad);
      const hkQuadFloat32 cross1 = _mm_mul_ps(ca.m_quad, _mm_shuffle_ps(ba.m_quad, ba.m_quad, 0xc9));
      const hkQuadFloat32 diff = _mm_sub_ps(cross0, cross1);
      normal.m_quad = _mm_shuffle_ps(diff, diff, 0xc9);
    }
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
    plane.mul(invLength);
    vertices[0] = a;
    vertices[1] = b;
    vertices[2] = c;
    vertices[3] = a;
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);
    vertices[3].setInt24W(0);
    planes[0] = plane;
    planes[1].setNeg<4>(plane);
    planes[2] = plane;
    planes[3] = plane;
  }
};

struct hknpExternMeshShapeGeometry : hkReferencedObject {
  virtual int getNumTriangles() const;
  virtual void getTriangleVertices(int index, hkVector4f *vertices) const;
  virtual unsigned short getTriangleShapeTag(int index) const;
};
class hknpExternMeshShape : public hknpShape {
public:
  char m_compositeData[0x38];
  const hknpExternMeshShapeGeometry *m_geometry;
};
namespace hkcdRayQueryFlags {
enum Enum { DEFAULT = 0 };
}
struct hkcdRayCastResult {
  unsigned m_value;
  hkcdRayCastResult(unsigned value) : m_value(value) {}
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  hkFlags<hkcdRayQueryFlags::Enum, unsigned> m_flags;
};
namespace hkcdRayCastTriangle {
hkcdRayCastResult safeUsingDynamicTolerance(
    const hkcdRay &, const hkVector4f &, const hkVector4f &, const hkVector4f &,
    hkFlags<hkcdRayQueryFlags::Enum, unsigned>, hkSimdFloat32 &, hkVector4f &);
}
// The rotation call passes the destination vector as its first argument.
extern void hkVector4f_setRotatedDir_hkMatrix3f(hkVector4f *, const hkMatrix3f &, const hkVector4f &);
// The position transform passes the destination vector as its first argument.
extern void hkVector4f_setTransformedPos_hkTransformf(hkVector4f *, const hkTransformf &,
                          const hkVector4f &);
extern const float real_7f7fffee;
namespace hkcdStaticTree {
struct Codec3Axis6 {
  hkUint8 m_xyz[3], m_hiData;
  hkUint16 m_loData;
  unsigned getData() const { return (unsigned(m_hiData) << 16) | m_loData; }
};
class DynamicStorage6;
template <class Storage> struct Tree {
  struct NodeContext {
    hkAabb m_bounds;
    hkVector4f m_extent;
    const Codec3Axis6 *m_node;
  };
  template <class Query>
  void processLeaf(Query &query, const NodeContext &leaf) const;
};
} // namespace hkcdStaticTree
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext
    LeafContext;

namespace hknpExternMeshShapeInternals {
struct BaseQuery {
  const hknpExternMeshShape *m_targetShape;
};
struct RayCastQuery : BaseQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpRayCastQuery *m_query;
  const hknpShapeTagCodec *m_shapeTagCodec;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hknpCollisionQueryCollector *m_collector;
  __forceinline void processLeaf(int leafShapeKey, const hkcdRay &ray);
  bool processSimdTreeLeaf(unsigned int leafData, const hkcdRay &ray);
};
} // namespace hknpExternMeshShapeInternals
__forceinline void hknpExternMeshShapeInternals::RayCastQuery::processLeaf(int leafShapeKey,
                                                             const hkcdRay &ray) {
  const unsigned leafData = leafShapeKey;
  const hknpShapeKeyPath &path = m_targetShapeInfo->m_shapeKeyPath;
  const int bits = path.m_size + m_targetShape->m_numShapeKeyBits;
  const unsigned targetShapeKey =
      (((unsigned(leafData) + 1) << (sizeof(path.m_key) * 8 - bits)) - 1) |
      (hknpShapeKeyPath_usedBitsMaskTable[path.m_size] & path.m_key);
  struct TriangleVertices {
    hkVector4f points[3];
  };
  TriangleVertices triangle;
  m_targetShape->m_geometry->getTriangleVertices(leafData, triangle.points);
  hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
  if (m_queryContext->m_shapeTagCodec) {
    hknpTriangleShape *targetTriangleShape = m_queryContext->m_targetTriangle;
    targetTriangleShape->_setVertices(triangle.points[0], triangle.points[1],
                                      triangle.points[2]);
    const hknpExternMeshShape &meshShape = *m_targetShape;
    const float &radius = meshShape.m_convexRadius;
    targetTriangleShape->m_convexRadius = radius;
    const hknpExternMeshShapeGeometry *mesh = meshShape.m_geometry;
    unsigned short targetShapeTag = mesh->getTriangleShapeTag(leafData);
    m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::RAY_CAST,
                            m_targetShapeInfo->m_body,
                            m_targetShapeInfo->m_rootShape, m_targetShape,
                            targetShapeKey, targetTriangleShape,
                            &targetChildShapeFilterData);
    if (m_query->m_filter) {
      hknpCollisionFilter::FilterInput shapeFilterInputA;
      shapeFilterInputA.m_filterData = m_query->m_filterData;
      shapeFilterInputA.m_body = 0;
      shapeFilterInputA.m_rootShape = 0;
      shapeFilterInputA.m_parentShape = 0;
      shapeFilterInputA.m_shapeKey = ~0u;
      shapeFilterInputA.m_shape = 0;
      hknpCollisionFilter::FilterInput shapeFilterInputB;
      shapeFilterInputB.m_filterData = targetChildShapeFilterData;
      shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
      shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
      shapeFilterInputB.m_parentShape = m_targetShape;
      shapeFilterInputB.m_shapeKey = targetShapeKey;
      shapeFilterInputB.m_shape = targetTriangleShape;
      if (!m_query->m_filter->isCollisionEnabled(
              hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA,
              shapeFilterInputB))
        return;
    }
  }
  hkSimdFloat32 fraction = m_collector->m_earlyOutThreshold;
  hkVector4f normal;
  hkcdRayCastResult hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
      ray, triangle.points[0], triangle.points[1], triangle.points[2],
      m_query->m_flags, fraction, normal);
  if (hitResult.m_value) {
    normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    hknpCollisionResult result;
    result.m_position.setZero();
    result.m_normal.setZero();
    result.m_fraction = real_7f7fffee;
    result.m_queryType = hknpCollisionQueryType::RAY_CAST;
    result.m_hitResult = 0;
    result.m_queryBodyInfo.m_shapeMaterialId =
        m_query->m_filterData.m_materialId;
    result.m_queryBodyInfo.m_shapeCollisionFilterInfo =
        m_query->m_filterData.m_collisionFilterInfo;
    result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
    result.m_hitBodyInfo.m_shapeMaterialId =
        targetChildShapeFilterData.m_materialId;
    result.m_hitBodyInfo.m_shapeCollisionFilterInfo =
        targetChildShapeFilterData.m_collisionFilterInfo;
    result.m_hitBodyInfo.m_shapeUserData =
        targetChildShapeFilterData.m_userData;
    result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body
                                        ? m_targetShapeInfo->m_body->m_id
                                        : hknpBodyId();
    hkVector4f rayEnd;
    rayEnd.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.m_direction,
                     fraction);
    hkVector4f_setRotatedDir_hkMatrix3f(&result.m_normal,
                  m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
    hkVector4f_setTransformedPos_hkTransformf(&result.m_position, *m_targetShapeInfo->m_shapeToWorld,
                  rayEnd);
    result.m_fraction = fraction.getReal();
    result.m_hitResult = hitResult.m_value;
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    m_collector->addHit(result);
  }
}


// src: PC_PDB_2019 0x141692b10
bool hknpExternMeshShapeInternals::RayCastQuery::processSimdTreeLeaf(unsigned int leafData, const hkcdRay &ray) {
  processLeaf(leafData, ray);
  return m_collector->hasHit();
}
}   // namespace ns_hknpExternMeshShapeInternals_RayCastQuery_processSimdTreeLeaf

// @f4 0x141692fc0  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:551
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpExternMeshShapeInternals_ShapeCastQueryUnscaled_processSimdTreeLeaf {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x1416918b0
class hknpBody;
class hknpShapeKeyMask;
class hkRefCountedProperties;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryType { enum Enum { SHAPE_CAST = 2 }; };
struct hknpCollisionDispatchType { enum Enum { CONVEX = 0 }; };
extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

template<class T> class hkRelArray {
public:
    unsigned short m_size;
    unsigned short m_offset;
    T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
};
class hkcdVertex : public hkVector4f {};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    enum FlagsEnum { IS_CONVEX = 1 };
    hkFlags<FlagsEnum,unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    int getNumShapeKeyBits() const { return m_numShapeKeyBits; }
};
class hknpConvexShape : public hknpShape {
public: __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
public:
    struct Face;
    __declspec(align(16)) hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<unsigned char> m_indices;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:

};
template<class T> class hknpSparseCompactMap {
public:
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<T,hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};
class hknpCompositeShape : public hknpShape {
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;
};
class hknpExternMeshShapeGeometry : public hkReferencedObject {
public:
    virtual bool isMutable() const;
    virtual void getTriangleVertices(int key,hkVector4f* vertices) const = 0;
    virtual unsigned short getTriangleShapeTag(int key) const = 0;
};
class hknpExternMeshShapeData;
class hknpExternMeshShape : public hknpCompositeShape {
public:
    const hknpExternMeshShapeGeometry* m_geometry;
    const hknpExternMeshShapeData* m_boundingVolumeData;
    const hknpExternMeshShapeGeometry* getGeometry() const { return m_geometry; }
};
struct hknpShapeKeyPath {
    unsigned int m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(0xffffffff),m_size(0) {}
    unsigned int makeKey(unsigned int key,int bits) const {
        return (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]) | (((key+1) << (sizeof(unsigned int)*8-(m_size+bits)))-1);
    }
    void appendSubKey(unsigned int key,int bits) {
        m_key = makeKey(key,bits);
        m_size += bits;
    }
};
struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
    void operator=(const hknpShapeQueryInfo& other) {
        m_body=other.m_body; m_rootShape=other.m_rootShape; m_parentShape=other.m_parentShape;
        m_shapeKeyPath=other.m_shapeKeyPath; m_shapeToWorld=other.m_shapeToWorld;
        m_shapeKeyMask=0; m_shapeIsScaled=other.m_shapeIsScaled; m_shapeScaleMode=other.m_shapeScaleMode;
        m_shapeScale=other.m_shapeScale; m_shapeScaleOffset=other.m_shapeScaleOffset;
        m_shapeConvexRadius=other.m_shapeConvexRadius;
    }
};
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant> { hknpMaterialId() : hkHandle(65535) {} };
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
    hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) {}
    void operator=(const hknpQueryFilterData& x) {
        m_materialId=x.m_materialId; m_collisionFilterInfo=x.m_collisionFilterInfo; m_userData=x.m_userData;
    }
};
class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape* m_shape;
    };
    virtual int filterBodyPairs(const class hknpWorld&,struct hknpBodyIdPair*,int) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum,bool,const FilterInput&,const FilterInput&) const = 0;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
struct hknpShapeCastQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
};
class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,const hknpBody*,const hknpShape*,hknpQueryFilterData*) const;
    virtual void decode(unsigned short,hknpCollisionQueryType::Enum,const hknpBody*,const hknpShape*,const hknpShape*,unsigned int,const hknpShape*,hknpQueryFilterData*) const = 0;
};
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase {
public:
    void castShape(hknpCollisionQueryContext*,const hknpShapeCastQuery&,const hknpShapeQueryInfo&,const hknpShape*,const hknpQueryFilterData&,const hknpShapeQueryInfo&,const hkTransformf&,bool,hknpCollisionQueryCollector*,hknpCollisionQueryCollector*) const;
};
struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};
namespace hknpExternMeshShapeInternals {
struct BaseQuery { const hknpExternMeshShape* m_targetShape; };
struct ShapeCastQueryBase : BaseQuery {
    hkTransformf m_queryToMesh;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
    void processLeaf(int leafShapeKey);
};
}
__forceinline void hknpExternMeshShapeInternals::ShapeCastQueryBase::processLeaf(int leafShapeKey) {
    unsigned int targetShapeKey=m_targetShapeInfo->m_shapeKeyPath.makeKey(leafShapeKey,m_targetShape->getNumShapeKeyBits());
    hkVector4f vertices[3];
    m_targetShape->getGeometry()->getTriangleVertices(leafShapeKey,vertices);
    vertices[0].setInt24W(0); vertices[1].setInt24W(1); vertices[2].setInt24W(2);
    hknpTriangleShape* targetTriangleShape=m_queryContext->m_targetTriangle;
    {
        hkcdVertex* storedVertices = targetTriangleShape->m_vertices.begin();
        hkVector4f* planes = targetTriangleShape->m_planes.begin();
        hkVector4f ab, ac, plane;
        ab.setSub(vertices[1],vertices[0]);
        ac.setSub(vertices[2],vertices[0]);
        plane.setCross(ab,ac);
        hkSimdFloat32 inverseLength = plane.lengthInverse<3>();
        plane.setPlaneConstant(vertices[0]);
        plane.mul(inverseLength);
        static_cast<hkVector4f&>(storedVertices[0]) = vertices[0];
        static_cast<hkVector4f&>(storedVertices[1]) = vertices[1];
        static_cast<hkVector4f&>(storedVertices[2]) = vertices[2];
        static_cast<hkVector4f&>(storedVertices[3]) = vertices[0];
        storedVertices[0].setInt24W(0);
        storedVertices[1].setInt24W(1);
        storedVertices[2].setInt24W(2);
        storedVertices[3].setInt24W(0);
        planes[0] = plane;
        planes[2] = plane;
        planes[3] = plane;
        planes[1].setNeg<4>(plane);
    }
    targetTriangleShape->m_convexRadius=m_targetShape->m_convexRadius;
    hknpShapeQueryInfo targetShapeInfo;
    targetShapeInfo=*m_targetShapeInfo;
    targetShapeInfo.m_parentShape=m_targetShape;
    targetShapeInfo.m_shapeKeyPath.appendSubKey(leafShapeKey,m_targetShape->getNumShapeKeyBits());
    hknpQueryFilterData targetChildShapeFilterData=*m_targetShapeFilterData;
    if (m_queryContext->m_shapeTagCodec) {
        unsigned short targetShapeTag=m_targetShape->getGeometry()->getTriangleShapeTag(leafShapeKey);
        m_targetShapeTagCodec->decode(targetShapeTag,hknpCollisionQueryType::SHAPE_CAST,m_targetShapeInfo->m_body,m_targetShapeInfo->m_rootShape,m_targetShape,targetShapeKey,targetTriangleShape,&targetChildShapeFilterData);
        if (m_query->m_filter) {
            hknpCollisionFilter::FilterInput shapeFilterInputA;
            shapeFilterInputA.m_filterData=m_query->m_filterData;
            shapeFilterInputA.m_body=m_queryShapeInfo->m_body;
            shapeFilterInputA.m_rootShape=m_queryShapeInfo->m_rootShape;
            shapeFilterInputA.m_parentShape=m_queryShapeInfo->m_parentShape;
            shapeFilterInputA.m_shapeKey=m_queryShapeInfo->m_shapeKeyPath.m_key;
            shapeFilterInputA.m_shape=m_query->m_shape;
            hknpCollisionFilter::FilterInput shapeFilterInputB;
            shapeFilterInputB.m_filterData=targetChildShapeFilterData;
            shapeFilterInputB.m_body=m_targetShapeInfo->m_body;
            shapeFilterInputB.m_rootShape=m_targetShapeInfo->m_rootShape;
            shapeFilterInputB.m_parentShape=m_targetShape;
            shapeFilterInputB.m_shapeKey=targetShapeKey;
            shapeFilterInputB.m_shape=targetTriangleShape;
            if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST,!m_queryAndTargetSwapped,shapeFilterInputA,shapeFilterInputB)) return;
        }
    }
    m_queryContext->m_dispatcher->castShape(m_queryContext,*m_query,*m_queryShapeInfo,targetTriangleShape,targetChildShapeFilterData,targetShapeInfo,m_queryToMesh,m_queryAndTargetSwapped,m_collector,m_startCollector);
}

struct hkcdRay;
class hknpCollisionQueryCollector {
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void reset();
    virtual void addHit(const void* hit);
    virtual bool hasHit() const;
    virtual bool getEarlyOut() const;
};
namespace hknpExternMeshShapeInternals {
struct ShapeCastQueryUnscaled : ShapeCastQueryBase {
    bool processSimdTreeLeaf(unsigned int leafData, const hkcdRay& ray, const hkVector4f& halfExtents);
};
}
// src: PC_PDB_2019 0x141692fc0
bool hknpExternMeshShapeInternals::ShapeCastQueryUnscaled::processSimdTreeLeaf(unsigned int leafData, const hkcdRay&, const hkVector4f&) {
    processLeaf(leafData);
    return m_collector->getEarlyOut();
}

static_assert(sizeof(hknpShape)==48,"Shape size");
static_assert(sizeof(hknpConvexShape)==64,"Convex shape size");
static_assert(sizeof(hknpConvexPolytopeShape)==80,"Polytope shape size");
static_assert(sizeof(hknpTriangleShape)==80,"Triangle shape size");
static_assert(offsetof(hknpConvexShape,m_vertices)==48,"Vertices offset");
static_assert(offsetof(hknpConvexPolytopeShape,m_planes)==64,"Planes offset");
static_assert(sizeof(hknpCompositeShape)==96,"Composite shape size");
static_assert(sizeof(hknpExternMeshShape)==112,"Mesh shape size");
static_assert(offsetof(hknpExternMeshShape,m_geometry)==96,"Geometry offset");
static_assert(sizeof(hknpShapeKeyPath)==8,"Key path size");
static_assert(sizeof(hknpShapeQueryInfo)==96,"Shape query info size");
static_assert(sizeof(hknpQueryFilterData)==16,"Query filter data size");
static_assert(sizeof(hknpCollisionFilter::FilterInput)==56,"Filter input size");
static_assert(sizeof(hknpCollisionQueryContext)==40,"Query context size");
static_assert(offsetof(hknpShapeCastQuery,m_shape)==32,"Query shape offset");
static_assert(sizeof(hknpExternMeshShapeInternals::ShapeCastQueryBase)==160,"Leaf query size");
}   // namespace ns_hknpExternMeshShapeInternals_ShapeCastQueryUnscaled_processSimdTreeLeaf
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416933e0  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:169
namespace ns_hknpExternMeshShapeInternals_AabbOverlaps_processSimdTreeLeaves_hkArray {
struct hknpQueryFilterData
{
    uint16_t unk00;
    uint32_t unk04;
    uint64_t unk08;

    hknpQueryFilterData() : unk00(0xffff), unk04(0), unk08(0) {}

    hknpQueryFilterData& operator=(const hknpQueryFilterData& other)
    {
        unk00 = other.unk00;
        unk04 = other.unk04;
        unk08 = other.unk08;
        return *this;
    }
};

class hknpShape;
struct hknpShapeQueryInfo
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;

    hknpShapeQueryInfo& operator=(const hknpShapeQueryInfo& other)
    {
        unk00 = other.unk00;
        unk08 = other.unk08;
        unk10 = other.unk10;
        unk18 = other.unk18;
        return *this;
    }
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    int unk1c;
};

struct HitInfo
{
    hknpQueryFilterData key;
    hknpShapeQueryInfo body;
    uint64_t unk30;

    HitInfo() {}

    HitInfo(const hknpQueryFilterData& hitKey, const Context* context, void* shape, uint32_t shapeKey)
    {
        key = hitKey;
        body.unk00 = context->unk00;
        body.unk08 = context->unk08;
        body.unk10 = shape;
        body.unk18 = shapeKey;
        unk30 = 0;
    }
};

struct hknpCollisionFilter
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual bool Accept(int type, bool flag, const HitInfo* first, const HitInfo* second);
};

struct hknpAabbQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData key;
};

struct hknpShapeTagCodec
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void AddHit(uint16_t material, int type, uint64_t context0, uint64_t context8, void* shape, uint32_t key,
                        void* extra, const hknpQueryFilterData* hitKey);
};

struct hknpExternMeshShapeGeometry
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint16_t GetMaterial(uint32_t index);
};

struct hknpExternMeshShape
{
    void* unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    uint32_t m_convexRadius;
    uint64_t unk18;
    uint64_t m_properties;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_edgeWeldingMap_m_primaryKeyToIndex_m_data;
    uint64_t unk40;
    uint64_t m_edgeWeldingMap_m_valueAndSecondaryKeys_m_data;
    uint64_t unk50;
    uint64_t unk58;
    hknpExternMeshShapeGeometry* m_geometry;
};

struct hknpCollisionQueryContext
{
    uint64_t unk00;
    uint64_t unk08;
};

struct KeyArray
{
    uint32_t* data;
    int size;
    int capacityAndFlags;
};

struct Captures
{
    hknpExternMeshShape* shape;
    hknpCollisionQueryContext* collector;
    hknpAabbQuery* filter;
    hknpShapeQueryInfo* body;
    Context* context;
    hknpShapeTagCodec* listener;
    hknpQueryFilterData* hitKey;
    KeyArray* keys;
};

extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void* allocator, KeyArray* array, int elementSize);

static __forceinline void AddKey(Captures* captures, uint32_t index)
{
    Context* context = captures->context;
    hknpExternMeshShape* shape = captures->shape;
    const int contextBits = context->unk1c;
    const int keyBits = shape->m_numShapeKeyBits + contextBits;
    uint32_t key = (((index + 1) << (sizeof(uint32_t) * 8 - keyBits)) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[contextBits] & context->unk18);
    if (captures->collector->unk08)
    {
        hknpQueryFilterData hitKey = *captures->hitKey;
        uint16_t material = captures->shape->m_geometry->GetMaterial(index);
        captures->listener->AddHit(material, 5, captures->context->unk00, captures->context->unk08, captures->shape, key, 0,
                                   &hitKey);
        hknpAabbQuery* filter = captures->filter;
        if (filter->m_filter)
        {
            HitInfo first;
            first.key = captures->filter->key;
            first.body = *captures->body;
            first.unk30 = 0;
            HitInfo second(hitKey, captures->context, captures->shape, key);
            if (!filter->m_filter->Accept(5, true, &first, &second))
                return;
        }
    }
    KeyArray* keys = captures->keys;
    if (keys->size == (keys->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, keys, 4);
    keys->data[keys->size] = key;
    keys->size++;
}

// Adds the keys of up to four hits, given as the lanes of an index vector, highest lane first.
void hknpExternMeshShapeInternals_AabbOverlaps_processSimdTreeLeaves(Captures* captures, const __m128i* leavesData, int numLeaves)
{
    switch (numLeaves)
    {
    case 4:
        AddKey(captures, _mm_cvtsi128_si32(_mm_shuffle_epi32(*leavesData, 0xff)));
    case 3:
        AddKey(captures, _mm_cvtsi128_si32(_mm_shuffle_epi32(*leavesData, 0xaa)));
    case 2:
        AddKey(captures, _mm_cvtsi128_si32(_mm_shuffle_epi32(*leavesData, 0x55)));
    case 1:
        AddKey(captures, _mm_cvtsi128_si32(*leavesData));
    }
}
}   // namespace ns_hknpExternMeshShapeInternals_AabbOverlaps_processSimdTreeLeaves_hkArray

// @f4 0x141693a80  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:169
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpExternMeshShapeInternals_AabbOverlaps_processSimdTreeLeaves_hknpCollisionQueryCollector {
// src: PC_PDB_2019 0x141693a80
// Reworked from F4Decomp packet nm_acebb7bf88ac441e81a5.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits,m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};
struct hknpBodyId : hkHandle<hkUint32,0x7fffffff,struct hknpBodyIdBaseDiscriminant> {
    __forceinline hknpBodyId() {}
    explicit __forceinline hknpBodyId(int id) : hkHandle(id) {}
};
struct hknpMaterialId : hkHandle<hkUint16,0xffff,struct hknpMaterialIdBaseDiscriminant> {
    __forceinline hknpMaterialId() {}
    explicit __forceinline hknpMaterialId(int id) : hkHandle(id) {}
};
struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags,m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 aabb[16];
    hknpBodyId m_id;
    hkUint8 other[44];
};
struct hknpShapeKeyPath { unsigned m_key; int m_size; };
class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape,m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled,m_shapeScaleMode;
    hkVector4f m_shapeScale,m_shapeScaleOffset;
};
struct hknpQueryFilterData {
    __forceinline hknpQueryFilterData() : m_materialId(0xffff),m_collisionFilterInfo(0),m_userData(0) {}
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};
struct hknpCollisionQueryType { enum Enum { AABB_QUERY=5 }; };
struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey,m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
        __forceinline BodyInfo() {}
        __forceinline void setFilterData(const hknpQueryFilterData& filter) {
            m_shapeMaterialId=filter.m_materialId;
            m_shapeCollisionFilterInfo=filter.m_collisionFilterInfo;
            m_shapeUserData=filter.m_userData;
        }
    };
    hkVector4f m_position,m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo,m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned> m_hitResult;
    __forceinline hknpCollisionResult(bool hasData) {
        m_position.setZero();
        m_normal.setZero();
        m_fraction=3.40282e+38f;
        m_queryBodyInfo.m_shapeKey=~0u;
        if (!hasData) {
            m_queryBodyInfo.setFilterData(hknpQueryFilterData());
            m_hitBodyInfo.setFilterData(hknpQueryFilterData());
        }
        m_queryType=hknpCollisionQueryType::AABB_QUERY;
        m_hitResult=0;
    }
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset()=0;
    virtual void addHit(const hknpCollisionResult&)=0;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
static_assert(sizeof(hknpShape)==48 && sizeof(hknpBody)==144 && sizeof(hknpShapeQueryInfo)==96,"inputs");
static_assert(sizeof(hknpQueryFilterData)==16 && sizeof(hknpCollisionResult)==96 && sizeof(hknpCollisionQueryCollector)==32,"query");


class hknpExternMeshShapeGeometry : public hkReferencedObject {
public:
    virtual void getNumTriangles()=0;
    virtual void getTriangleVertices()=0;
    virtual hkUint16 getShapeTag(unsigned) const=0;
};
class hknpCompositeShape : public hknpShape {
public:
    hkUint8 m_edgeWeldingMap[40];
    unsigned m_shapeTagCodecInfo;
};
class hknpExternMeshShapeData;
class hknpExternMeshShape : public hknpCompositeShape {
public:
    const hknpExternMeshShapeGeometry* m_geometry;
    const hknpExternMeshShapeData* m_boundingVolumeData;
};
class hknpShapeTagCodec : public hkReferencedObject {
    unsigned m_type;
public:
    virtual void overrideInitialFilterData()=0;
    virtual void decode(hkUint16,hknpCollisionQueryType::Enum,const hknpBody*,const hknpShape*,
                        const hknpShape*,unsigned,const hknpShape*,hknpQueryFilterData&) const=0;
};
class hknpCollisionFilter : public hkReferencedObject {
    unsigned m_type;
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned m_shapeKey;
        const hknpShape* m_shape;
    };
    virtual void filterBodyPairs()=0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum,bool,const FilterInput&,const FilterInput&) const=0;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};
struct hknpAabbQuery : public hknpCollisionQuery { hkAabb m_aabb; };
class hknpCollisionQueryDispatcher;
class hknpTriangleShape;
struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape *m_queryTriangle,*m_targetTriangle;
    bool m_externallyAllocatedTriangles;
};
static_assert(sizeof(hknpCollisionFilter::FilterInput)==56 && sizeof(hknpAabbQuery)==64 && sizeof(hknpExternMeshShape)==112,"input sizes");

namespace hknpExternMeshShapeInternals {
struct BaseQuery { const hknpExternMeshShape* m_targetShape; };
template<class T> struct AabbOverlaps : BaseQuery {
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    T* m_collector;
    void processSimdTreeLeaves(const hkIntVector& leavesData,int numLeaves);
    __forceinline void emitHit(const hknpShapeQueryInfo& query,T* collector,const hknpBody* targetBody,const hknpQueryFilterData& data,unsigned key) {
        const hknpQueryFilterData& filter=m_query->m_filterData;
        hknpCollisionResult result(true);
        result.m_queryBodyInfo.m_bodyId=query.m_body ? query.m_body->m_id : hknpBodyId(0x7fffffff);
        result.m_queryBodyInfo.setFilterData(filter);
        result.m_hitBodyInfo.m_bodyId=targetBody ? targetBody->m_id : hknpBodyId(0x7fffffff);
        result.m_hitBodyInfo.setFilterData(data);
        result.m_hitBodyInfo.m_shapeKey=key;
        collector->addHit(result);
    }
    __forceinline void emitHit(const hknpShapeQueryInfo& query,T* collector,const hknpBody* targetBody,unsigned key) {
        hknpCollisionResult result(false);
        result.m_queryBodyInfo.m_bodyId=query.m_body ? query.m_body->m_id : hknpBodyId(0x7fffffff);
        result.m_hitBodyInfo.m_bodyId=targetBody ? targetBody->m_id : hknpBodyId(0x7fffffff);
        result.m_hitBodyInfo.m_shapeKey=key;
        collector->addHit(result);
    }
    __forceinline void processSimdTreeLeaf(unsigned leafIndex) {
        const hknpShapeKeyPath& path=m_targetShapeInfo->m_shapeKeyPath;
        const unsigned bits=path.m_size+m_targetShape->m_numShapeKeyBits;
        const unsigned key=(((leafIndex+1) << (sizeof(unsigned)*8-(bits&255u)))-1)
                         | (path.m_key&hknpShapeKeyPath_usedBitsMaskTable[path.m_size]);
        const hknpCollisionQueryType::Enum type=hknpCollisionQueryType::AABB_QUERY;
        if (m_queryContext->m_shapeTagCodec) {
            hknpQueryFilterData data=*m_targetShapeFilterData;
            hkUint16 tag=m_targetShape->m_geometry->getShapeTag(leafIndex);
            m_shapeTagCodec->decode(tag,type,m_targetShapeInfo->m_body,m_targetShapeInfo->m_rootShape,
                                      m_targetShape,key,0,data);
            if (m_query->m_filter) {
                hknpCollisionFilter::FilterInput inA;
                inA.m_filterData=m_query->m_filterData;
                inA.m_body=m_queryShapeInfo->m_body;
                inA.m_rootShape=m_queryShapeInfo->m_rootShape;
                inA.m_parentShape=m_queryShapeInfo->m_parentShape;
                inA.m_shapeKey=m_queryShapeInfo->m_shapeKeyPath.m_key;
                inA.m_shape=0;
                hknpCollisionFilter::FilterInput inB;
                inB.m_filterData=data;
                inB.m_body=m_targetShapeInfo->m_body;
                inB.m_rootShape=m_targetShapeInfo->m_rootShape;
                inB.m_parentShape=m_targetShape;
                inB.m_shapeKey=key;
                inB.m_shape=0;
                if (!m_query->m_filter->isCollisionEnabled(type,true,inA,inB)) return;
            }
            {
                emitHit(*m_queryShapeInfo,m_collector,m_targetShapeInfo->m_body,data,key);
            }
        } else {
            emitHit(*m_queryShapeInfo,m_collector,m_targetShapeInfo->m_body,key);
        }
    }
};
static_assert(sizeof(AabbOverlaps<hknpCollisionQueryCollector>)==64,"query state");

template<> void AabbOverlaps<hknpCollisionQueryCollector>::processSimdTreeLeaves(const hkIntVector& leavesData,int numLeaves)
{
    switch (numLeaves) {
        case 4: processSimdTreeLeaf(leavesData.getU32<3>());
        case 3: processSimdTreeLeaf(leavesData.getU32<2>());
        case 2: processSimdTreeLeaf(leavesData.getU32<1>());
        case 1: processSimdTreeLeaf(leavesData.getU32<0>());
    }
}
}
}   // namespace ns_hknpExternMeshShapeInternals_AabbOverlaps_processSimdTreeLeaves_hknpCollisionQueryCollector
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141694540  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkcdStaticTree {
struct KeyArray;

struct Entry
{
    __m128 position;
    __m128 rotation;
    uint32_t flags;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct EntryArray
{
    Entry* data;
    int32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*,KeyArray*,int);

void hkArray_pushBack_hkcdStaticTree(EntryArray* array, const Entry* e)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (KeyArray*)array, 0x40);

    Entry* slot = array->data + array->size;
    slot->position = e->position;
    slot->rotation = e->rotation;
    slot->flags = e->flags;
    slot->unk30 = e->unk30;

    ++array->size;
}
}   // namespace ns_hkArray_pushBack_hkcdStaticTree

// @f4 0x141696970  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:344
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_rebuildSAH {
struct Owner {
    uint8_t unk00[0x20];
    uint32_t unk20;
};

struct Result {
    uint32_t value;
};

void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_rebuildBranchSAH(Owner* owner, uint32_t* found, uint32_t key, uint8_t flag, uint32_t arg1, uint32_t arg2);
void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_compactIndices(Owner* owner);

Result* hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_rebuildSAH(Owner* owner, Result* result, uint32_t flags, uint32_t numBins, uint32_t bottomUpThreshold)
{
    uint32_t rebuildRes;
    hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_rebuildBranchSAH(owner, &rebuildRes, owner->unk20, (uint8_t)(flags & 1), numBins, bottomUpThreshold);
    if (rebuildRes)
    {
        result->value = 1;
        return result;
    }
    if (flags & 2)
        hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_compactIndices(owner);
    result->value = 0;
    return result;
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_rebuildSAH

// @f4 0x141696a00  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:147
namespace ns_hkcdDynamicTree_DynamicStorage_releaseAll_CodecRawUint {
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct RecordBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint32_t unk10;
};

void hkcdDynamicTree_DynamicStorage_releaseAll_CodecRawUint(RecordBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t records = static_cast<uint32_t>(count & 0x3fffffff);
        uint32_t bytes = records * 3 * 16;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->unk10 = 0;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_releaseAll_CodecRawUint

// @f4 0x141696ad0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_reserve {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_reserve(hkArray32* self, int32_t* res, int size) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (size < cap2) ? cap2 : size, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_reserve

// @f4 0x141696b30  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_DynamicStorage32 {
// The plain layout of an hkArrayBase: the heap block, the element count and the
// capacity with its flag bits packed into the top two.  src: RTTI
// (hkContainerHeapAllocator::Allocator vtable at hkContainerHeapAllocator_s_alloc).
struct hkArrayLayout {
    void* data;                 // 0x00
    int32_t size;               // 0x08
    int32_t capacityAndFlags;   // 0x0c
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

// Grow the block of an hkArray through its allocator; result is 1 when the
// block was reallocated.  src: reasoned name
extern "C" uint32_t* hkArrayUtil_reserve(uint32_t* result, void* allocator, hkArrayLayout* array, int32_t count, int32_t itemSize);

// Make room for count items of 24 bytes, doubling the capacity when possible.
// result is 0 when the array was already large enough.  src: reasoned name
uint32_t* hkArrayBase_Reserve24(hkArrayLayout* array, uint32_t* result, int32_t size)
{
    int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size) {
        int32_t grown = capacity * 2;
        if (size < grown)
            size = grown;
        hkArrayUtil_reserve(result, hkContainerHeapAllocator_s_alloc, array, size, 0x18);
    } else {
        *result = 0;
    }
    return result;
}
}   // namespace ns_hkArray_reserve_DynamicStorage32

// @f4 0x141696b90  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_reserveExactly_CodecRawUint {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// class key unknown (no RTTI)
class hkcdDynamicTree {
public:
    // class key unknown (no RTTI)
    struct CodecRawUint {
        uint8_t data[0x30];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Grows the block to room for exactly n items.  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArray<hkcdDynamicTree::CodecRawUint, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if (getCapacity() < size) {
        return hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, size, sizeof(hkcdDynamicTree::CodecRawUint));
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_reserveExactly_CodecRawUint

// @f4 0x141696be0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:150
void hkcdDynamicTree_DynamicStorage_reserveNodes_CodecRawUint(void* object, void* result, int count);

// src: reasoned; hkcdDynamicTree_DynamicStorage_reserveNodes_CodecRawUint with the count doubled, returning the result pointer. Name unknown.
void* hkcdDynamicTree_DynamicStorage_reserveLeaves_CodecRawUint(void* object, void* result, int count)
{
    hkcdDynamicTree_DynamicStorage_reserveNodes_CodecRawUint(object, result, count * 2);
    return result;
}

// @f4 0x141696c00  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:152
namespace ns_hkcdDynamicTree_DynamicStorage_reserveNodes_CodecRawUint {
// Havok collision: grows the node storage of a dynamic AABB tree and links the new nodes into the free list.

// src: Havok (class name)
struct hkResult {
    enum {
        HK_SUCCESS = 0,  // src: Havok
        HK_FAILURE = 1   // src: Havok
    };

    hkResult(int result) : m_enum(result) {}
    bool isSuccess() const { return m_enum == HK_SUCCESS; }

    int m_enum;
};

// src: Havok (class name)
class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 (symbol name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elementSize);
};

// Fills numBytes bytes at dst with value.
void hkString_memSet(void* dst, int value, int numBytes);

// src: Havok (class name)
template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int index) { return m_data[index]; }

    hkResult reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            const int doubled = capacity * 2;
            const int newCapacity = n < doubled ? doubled : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, newCapacity, sizeof(T));
        }
        return hkResult(hkResult::HK_SUCCESS);
    }

    T* expandBy(int n)
    {
        const int oldSize = m_size;
        const int newSize = oldSize + n;
        const int capacity = getCapacity();
        if (capacity < newSize) {
            const int doubled = capacity * 2;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize < doubled ? doubled : newSize, sizeof(T));
        }
        m_size += n;
        return m_data + oldSize;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdDynamicTree {
    // src: Havok (class name)
    struct AnisotropicMetric {
    };

    // src: Havok (class name)
    struct CodecRawUint {
        typedef uint32_t Index;

        // One node of the tree; while the node is free its first word links to the next free node.
        struct Node {
            Index m_nextFree;  // src: reasoned name
            uint32_t unk04;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
        };
    };

    // src: Havok (class name)
    template <int Unknown, class Metric, class Codec>
    struct DynamicStorage {
        typedef typename Codec::Node Node;
        typedef typename Codec::Index Index;

        hkResult reserveNodes(int numNodes);

        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        Index m_firstFree;
    };

    // src: PC_PDB_2019 0x141696c00
    template <>
    hkResult DynamicStorage<0, AnisotropicMetric, CodecRawUint>::reserveNodes(int numAdditionalNodes)
    {
        if (numAdditionalNodes) {
            const int oldCapacity = m_nodes.getSize() < 1 ? 1 : m_nodes.getSize();
            if (!m_nodes.reserve(m_nodes.getSize() + numAdditionalNodes + 1).isSuccess()) {
                return hkResult(hkResult::HK_FAILURE);
            }
            const int oldSize = m_nodes.getSize();
            Node* newNodes = m_nodes.expandBy(m_nodes.getCapacity() - oldSize);
            hkString_memSet(newNodes, 0, (m_nodes.getSize() - oldSize) * sizeof(Node));
            const int last = m_nodes.getSize() - 1;
            for (int i = oldCapacity; i <= last; ++i) {
                m_nodes[i].m_nextFree = i < last ? Index(i + 1) : m_firstFree;
            }
            m_firstFree = oldCapacity;
        }
        return hkResult(hkResult::HK_SUCCESS);
    }
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_reserveNodes_CodecRawUint

// @f4 0x141696db0  Havok/common/base/container/array/hkarray.inl:590
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_swap {
// Havok heap allocator tag; carries no state.  // src: PDB 1.10.155
struct hkContainerHeapAllocator
{
};

// Growable array header: data pointer, element count, capacity with flags.  // src: PDB 1.10.155
template <typename T, typename Allocator>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArray<unsigned int, hkContainerHeapAllocator>::swap  // src: PDB 1.10.155
void hkArray_unsigned_int_hkContainerHeapAllocator_swap(hkArray<unsigned int, hkContainerHeapAllocator>* self,
                   hkArray<unsigned int, hkContainerHeapAllocator>* a)
{
    unsigned int* d = self->m_data;
    self->m_data = a->m_data;
    a->m_data = d;

    int s = self->m_size;
    self->m_size = a->m_size;
    a->m_size = s;

    int c = self->m_capacityAndFlags;
    self->m_capacityAndFlags = a->m_capacityAndFlags;
    a->m_capacityAndFlags = c;
}
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_swap

// @f4 0x141696de0  Havok/common/base/container/array/hkarray.inl:590
namespace ns_hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_swap {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_swap(DataBlockSwap* dest, DataBlockSwap* a)
{
    uint64_t src_f00 = a->field00;
    uint64_t d = dest->field00;
    dest->field00 = src_f00;
    a->field00 = d;

    uint32_t src_f08 = a->field08;
    uint32_t s = dest->field08;
    dest->field08 = src_f08;
    a->field08 = s;

    uint32_t src_f0c = a->field0c;
    uint32_t c = dest->field0c;
    dest->field0c = src_f0c;
    a->field0c = c;
}
}   // namespace ns_hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_swap

// @f4 0x141696e10  Havok/common/base/container/array/hkarray.inl:590
namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_swap {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_swap(DataBlockSwap* dest, DataBlockSwap* a)
{
    uint64_t src_f00 = a->field00;
    uint64_t d = dest->field00;
    dest->field00 = src_f00;
    a->field00 = d;

    uint32_t src_f08 = a->field08;
    uint32_t s = dest->field08;
    dest->field08 = src_f08;
    a->field08 = s;

    uint32_t src_f0c = a->field0c;
    uint32_t c = dest->field0c;
    dest->field0c = src_f0c;
    a->field0c = c;
}
}   // namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_swap

// @f4 0x141696e40  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:201
uint64_t hkcdDynamicTree_DynamicStorage_reserveNodes_CodecRawUint(uint64_t, uint64_t, uint64_t);

int64_t hkcdDynamicTree_DynamicStorage_tryAllocateNode_CodecRawUint(int64_t *self,int *res)

{

  int value1;

  int64_t value2;

  int *codecRawUint;

  uint8_t auStackX_8 [8];

  if ((int)self[2] == 0) {

    codecRawUint = (int *)hkcdDynamicTree_DynamicStorage_reserveNodes_CodecRawUint((uint64_t)(self),(uint64_t)(auStackX_8),(uint64_t)(1));

    value1 = *codecRawUint;

    *res = value1;

    if (value1 != 0) {

      return 0;

    }

  }

  else {

    *res = 0;

  }

  value2 = self[2];

  *(uint32_t *)(self + 2) = *(uint32_t *)(*self + (int64_t)(int)value2 * 0x30);

  return (int64_t)(int)value2;

}

// @f4 0x141696eb0  Havok/common/base/container/array/hkarray.h:350
namespace ns_hkArray_trySetSize_DynamicStorage32 {
// The Havok heap allocator used by the arrays below.
class hkMemoryAllocator {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void BufFree(void* data, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& GetArrayAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Unknown_Result {
    int value;
};

// An array of 4-byte items: data, size, capacity with flags in the top bits.
struct Unknown_Inner {
    Unknown_Inner() : data(nullptr), size(0), capacityAndFlags(0x80000000) {}
    ~Unknown_Inner()
    {
        size = 0;
        if (capacityAndFlags >= 0) {
            GetArrayAllocator().BufFree(data, (capacityAndFlags & 0x3fffffff) * 4);
        }
        data = nullptr;
        capacityAndFlags = 0x80000000;
    }

    int* data;
    int size;
    int capacityAndFlags;
};

// A 0x40-byte element whose first member is an inner array.
struct Unknown_Item {
    Unknown_Inner unk00;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

void hkArrayUtil_reserve(Unknown_Result* result, hkMemoryAllocator* allocator, void* array, int capacity, int itemSize);

// An array of 0x40-byte items.
class Unknown {
public:
    Unknown_Item* data;
    int size;
    int capacityAndFlags;

    Unknown_Result* hkArray_trySetSize(Unknown_Result* result, int newSize);
};

__forceinline void destruct(Unknown_Item* items, int count)
{
    for (int i = count - 1; i >= 0; i--) {
        items[i].~Unknown_Item();
    }
}

__forceinline void construct(Unknown_Item* items, int count)
{
    for (int i = 0; i < count; i++) {
        new (items + i) Unknown_Item();
    }
}

// Grows the storage if needed, destroys the items past the new size and builds the new ones.
Unknown_Result* Unknown::hkArray_trySetSize(Unknown_Result* result, int newSize)
{
    int capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < newSize) {
        int doubled = capacity * 2;
        hkArrayUtil_reserve(result, &hkContainerHeapAllocator_s_alloc, this, newSize < doubled ? doubled : newSize, 0x40);
        if (result->value != 0) {
            return result;
        }
    } else {
        result->value = 0;
    }
    destruct(data + newSize, size - newSize);
    construct(data + size, newSize - size);
    size = newSize;
    return result;
}
}   // namespace ns_hkArray_trySetSize_DynamicStorage32
