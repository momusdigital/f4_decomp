// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkcdRay.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "shared/hknpCompressedMeshShapeTreeDataRunData.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeKeyPath.h"
#include "shared/hknpShapeQueryInfo.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpSparseCompactMap.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "types/hknpShapeKeyMask.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x14157ca90  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape.cpp:383
namespace ns_hknpCompressedMeshShape_queryAabbImpl_hknpCollisionQueryCollector {
struct hknpCompressedMeshShapeTree {
  char m_nodes[16];
  hkAabb m_domain;
  int m_numPrimitiveKeys, m_bitsPerKey;
};
struct hkcdSimdTree {
  struct Node {
    char bounds[112];
    __m128 lx, hx;
  };
  struct LeafCollector {
    virtual ~LeafCollector() {}
    virtual void addLeaves(const unsigned *, int) = 0;
  };
  int m_storage;
  Node *m_nodes;
};
struct hknpCompressedMeshShapeData {
  char m_reference[16];
  hknpCompressedMeshShapeTree m_tree;
  char m_sections[0xb0 - 0x10 - sizeof(hknpCompressedMeshShapeTree)];
  hkcdSimdTree m_simdTree;
};
struct hknpCollisionQueryContext {
  void *m_dispatcher, *m_shapeTagCodec;
};
struct hknpAabbQuery {
  char m_filter[32];
  hkAabb m_aabb;
};
class hknpCollisionQueryCollector;
class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
  char m_shapeInfo[40];
  hknpShapeKeyMask* m_shapeKeyMask;
};
class hknpCompressedMeshShape {
  char m_shape[0x58];
  hknpCompressedMeshShapeData *m_data;

public:
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &,
                             const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &, hknpCollisionQueryCollector *,
                             hkAabb *) const;
};
extern const __m128 hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64;
struct MeshDecoder {
  __m128 m_sharedParms[2], m_packedParms[2];
  const hknpCompressedMeshShapeTree *m_mesh;
  const void *m_section, *m_primitives, *m_packedVertices, *m_sharedVertices,
      *m_sharedVerticesIndex, *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  MeshDecoder() {
    m_sharedParms[0] = _mm_setzero_ps();
    m_sharedParms[1] = _mm_setzero_ps();
    m_packedParms[0] = _mm_setzero_ps();
    m_packedParms[1] = _mm_setzero_ps();
    m_mesh = 0;
    m_section = 0;
    m_primitives = 0;
    m_packedVertices = 0;
    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;
    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
  }
  void initialize(const hknpCompressedMeshShapeTree &tree) {
    m_mesh = &tree;
    m_sharedParms[1] =
        _mm_sub_ps(tree.m_domain.m_max.m_quad, tree.m_domain.m_min.m_quad);
    m_sharedParms[0] = tree.m_domain.m_min.m_quad;
    m_sharedParms[1] = _mm_mul_ps(m_sharedParms[1], hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64);
  }
};
class hknpCompressedMeshShapeInternals {
public:
  template <class T> struct AabbOverlaps : hkcdSimdTree::LeafCollector {
    MeshDecoder m_decoder;
    int m_bitsShift;
    void *m_mask;
    hknpCollisionQueryContext *m_queryContext;
    const hknpAabbQuery *m_query;
    const hknpShapeQueryInfo *m_queryShapeInfo;
    const hknpCompressedMeshShape *m_targetShape;
    const hknpShapeQueryInfo *m_targetShapeInfo;
    void *m_shapeTagCodec;
    const hknpQueryFilterData *m_targetShapeFilterData;
    T *m_collector;
    virtual void addLeaves(const unsigned *, int);
  };
};
class hknpCollisionQueryCollector;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>
    MeshQuery;
extern void hkcdTreeQueries_aabbOverlapsNearMiss_hknpCompressedMeshShape(const hknpCompressedMeshShapeTree &, const hkAabb &,
                          void *, hkAabb &);
extern void hkcdSimdTree_aabbOverlapsNearMiss_OutOfLine(const hkcdSimdTree *, const hkAabb &, void *, hkAabb &,
                          unsigned);
extern void hkcdSimdTree_aabbOverlaps_OutOfLine(const hkcdSimdTree *, const hkAabb &, void *,
                          unsigned);
extern void hkcdTreeQueries_unary_hknpCompressedMeshShapeTree_hknpCollisionQueryCollector(const hknpCompressedMeshShapeTree &, void *, void *);
struct TreeSlot {
  hkAabb m_bounds;
  int m_index;
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
struct OverlapWrapper {
  MeshQuery &m_query;
  hkAabb m_aabb;
};
// src: PC_PDB_2019 0x14157ca90
void hknpCompressedMeshShape::queryAabbImpl(
    hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo, hknpCollisionQueryCollector *collector,
    hkAabb *nmpInOut) const {
  MeshQuery cmsQuery;
  const hknpCompressedMeshShapeTree &tree = m_data->m_tree;
  cmsQuery.m_decoder.initialize(tree);
  cmsQuery.m_bitsShift = 32 - tree.m_bitsPerKey;
  cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
  cmsQuery.m_queryContext = queryContext;
  cmsQuery.m_query = &query;
  cmsQuery.m_queryShapeInfo = &queryShapeInfo;
  cmsQuery.m_targetShape = this;
  cmsQuery.m_targetShapeInfo = &targetShapeInfo;
  cmsQuery.m_shapeTagCodec = queryContext->m_shapeTagCodec;
  cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
  cmsQuery.m_collector = collector;
  int useSimdTree = _mm_movemask_ps(_mm_cmple_ps(m_data->m_simdTree.m_nodes->lx,
                                                m_data->m_simdTree.m_nodes->hx));
  if (nmpInOut) {
    if (useSimdTree)
      hkcdSimdTree_aabbOverlapsNearMiss_OutOfLine(&m_data->m_simdTree, query.m_aabb, &cmsQuery, *nmpInOut, 1);
    else
      hkcdTreeQueries_aabbOverlapsNearMiss_hknpCompressedMeshShape(tree, query.m_aabb, &cmsQuery, *nmpInOut);
  } else if (useSimdTree)
    hkcdSimdTree_aabbOverlaps_OutOfLine(&m_data->m_simdTree, query.m_aabb, &cmsQuery, 1);
  else {
    OverlapWrapper wrapper = {cmsQuery, query.m_aabb};
    hkLocalArray<TreeSlot> stack(64);
    hkcdTreeQueries_unary_hknpCompressedMeshShapeTree_hknpCollisionQueryCollector(tree, &stack, &wrapper);
  }
}
}   // namespace ns_hknpCompressedMeshShape_queryAabbImpl_hknpCollisionQueryCollector

// @f4 0x14157cfe0  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape.cpp:730
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShape_castShapeImpl {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

struct hknpShapeTagCodec;
struct hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryContext {
  hknpCollisionQueryDispatcherBase* m_dispatcher;
  hknpShapeTagCodec *m_shapeTagCodec;
};
struct hknpShapeCastQuery {
  char m_collisionQuery[32];
  hkPadSpu<const hknpShape *> m_shape;
  hkcdRay m_ray;
  hkPadSpu<float> m_accuracy, m_startTolerance, m_hitTolerance;
};
class hknpBody;
struct hknpShapeQueryInfo {
  const hknpBody* m_body;
  const hknpShape *m_rootShape, *m_parentShape;
  hkUint64 m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  const hknpShapeKeyMask *m_shapeKeyMask;
  float m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
  hkVector4f m_shapeScale, m_shapeScaleOffset;
  __forceinline void setTransformWithScale(const hkTransformf &source, hkTransformf &result) const {
    result.getRotation().getColumn<0>().setMul(source.getColumn<0>(),
                                               m_shapeScale.getComponent<0>());
    result.getRotation().getColumn<1>().setMul(source.getColumn<1>(),
                                               m_shapeScale.getComponent<1>());
    result.getRotation().getColumn<2>().setMul(source.getColumn<2>(),
                                               m_shapeScale.getComponent<2>());
    result.getTranslation().setAdd(source.getTranslation(), m_shapeScaleOffset);
  }
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
namespace hkcdStaticTree {
class DynamicStorage5;
template <class Storage> struct Tree {
  struct Slot {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    hkAabb m_aabb;
    int m_index;
  };
};
} // namespace hkcdStaticTree
namespace hkcdTreeQueriesStacks {
template <int N, class Slot> struct Dynamic {
  hkLocalArray<Slot> m_stack;
  Dynamic() : m_stack(N) {}
  __forceinline ~Dynamic() {}
};
} // namespace hkcdTreeQueriesStacks
class hknpCollisionQueryCollector {
public:
  void *m_virtualTable;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};

class hkcdSimdTree : public hkBaseObject {
public:
  struct Node {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;
    hkUint32 m_data[4];
  };
  hkArray<Node> m_nodes;
  template <class Query>
  void aabbCast(const hkcdRay &, const hkVector4f &, Query &, bool, unsigned) const;
};

struct hknpCompressedMeshShapeTree {
  typedef hkcdStaticTree::DynamicStorage5 Storage;
  char m_nodes[16];
  hkAabb m_domain;
  int m_numPrimitiveKeys, m_bitsPerKey;
  unsigned m_maxKeyValue;
  char m_sectionData[0xa0 - 0x3c];
};
class hknpCompressedMeshShapeData : public hkReferencedObject {
public:
  hknpCompressedMeshShapeTree m_meshTree;
  hkcdSimdTree m_simdTree;

  __forceinline bool hasSimdTree() const {
    const hkcdSimdTree::Node &root = m_simdTree.m_nodes[1];
    return root.m_lx.lessEqual(root.m_hx).anyIsSet() != 0;
  }
};
class hknpCompositeShape : public hknpShape {
  char m_compositeData[0x60 - sizeof(hknpShape)];
};
class hknpCompressedMeshShape : public hknpCompositeShape {
  hknpCompressedMeshShapeData *m_data;
public:
  static void castShapeImpl(hknpCollisionQueryContext *, const hknpShapeCastQuery &,
                            const hknpShapeQueryInfo &, const hknpShape *,
                            const hknpQueryFilterData &, const hknpShapeQueryInfo &, bool,
                            hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
};

extern const __m128 hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64;
struct MeshDecoder {
  __m128 m_sharedParms[2], m_packedParms[2];
  const hknpCompressedMeshShapeTree *m_mesh;
  const void *m_section, *m_primitives, *m_packedVertices, *m_sharedVertices,
      *m_sharedVerticesIndex, *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  MeshDecoder() {
    m_sharedParms[0] = _mm_setzero_ps();
    m_sharedParms[1] = _mm_setzero_ps();
    m_packedParms[0] = _mm_setzero_ps();
    m_packedParms[1] = _mm_setzero_ps();
    m_mesh = 0;
    m_section = 0;
    m_primitives = 0;
    m_packedVertices = 0;
    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;
    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
  }
  void initialize(const hknpCompressedMeshShapeTree &tree) {
    m_mesh = &tree;
    m_sharedParms[1] =
        _mm_sub_ps(tree.m_domain.m_max.m_quad, tree.m_domain.m_min.m_quad);
    m_sharedParms[0] = tree.m_domain.m_min.m_quad;
    m_sharedParms[1] = _mm_mul_ps(m_sharedParms[1], hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64);
  }
};

class hknpCompressedMeshShapeInternals {
public:
  struct BaseUnaryQuery {
    MeshDecoder m_decoder;
    int m_bitsShift;
    const hknpShapeKeyMask *m_mask;
  };
  struct ShapeCastQueryBase : BaseUnaryQuery {
    hkTransformf m_queryToMesh;
    hknpCollisionQueryContext *m_queryContext;
    const hknpShapeCastQuery *m_query;
    const hknpShapeQueryInfo *m_queryShapeInfo;
    const hknpQueryFilterData *m_targetShapeFilterData;
    const hknpShapeTagCodec *m_targetShapeTagCodec;
    const hknpShapeQueryInfo *m_targetShapeInfo;
    const hknpCompositeShape *m_targetShape;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector *m_collector, *m_startCollector;
  };
  struct ShapeCastQueryUnscaled : ShapeCastQueryBase {};
  struct ShapeCastQueryScaled : ShapeCastQueryBase {
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    hkTransformf m_targetToWorldWithScale;
    int m_selectResult;
  };
};
template <template <int, class> class Stack, int Capacity, int Options> struct hkcdTreeQueries {
  template <class Tree, class Query>
  static void aabbCastExternal(const Tree &, const hkcdRay &, const hkVector4f &, Query &);
  template <class Tree, class StackType, class Query>
  static void unary(const Tree &, StackType &, Query &);
  template <class Tree, class Query>
  static __forceinline void unary(const Tree &tree, Query &query) {
    Stack<Capacity, typename hkcdStaticTree::Tree<typename Tree::Storage>::Slot> stack;
    unary(tree, stack, query);
  }
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshQueries;
static __forceinline void setOriginDirection(hkcdRay &ray, const hkVector4f &origin,
                                     const hkVector4f &direction) {
  hkVector4f dir;
  dir.setXYZ_W(direction, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
  dir.zeroIfTrue(dir.equalZero());
  hkVector4f inverse;
  inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
  inverse.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
  ray.m_direction = dir;
  ray.m_origin = origin;
  ray.m_invDirection = inverse;
}

// src: PC_PDB_2019 0x14157cfe0
void hknpCompressedMeshShape::castShapeImpl(
    hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
    const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
    bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector,
    hknpCollisionQueryCollector *startCollector) {
  const hknpCompressedMeshShape *mesh = static_cast<const hknpCompressedMeshShape *>(targetShape);
  hkTransformf queryToTarget;
  queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);
  hkSimdFloat32 aabbExpansion;
  aabbExpansion.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(),
                       hkSimdFloat32::fromFloat(query.m_startTolerance));
  const hknpCompressedMeshShapeTree &meshTree = mesh->m_data->m_meshTree;
  if (!targetShapeInfo.m_shapeIsScaled) {
    hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled cmsQuery;
    cmsQuery.m_decoder.initialize(mesh->m_data->m_meshTree);
    cmsQuery.m_bitsShift = 32 - meshTree.m_bitsPerKey;
    cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_targetShape = mesh;
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    cmsQuery.m_startCollector = startCollector;
    cmsQuery.m_queryToMesh = queryToTarget;

    hkVector4f localQueryAabbHalfExtents;
    hkTransformf queryToTargetWithScale;
    queryShapeInfo.setTransformWithScale(queryToTarget, queryToTargetWithScale);
    hkcdRay cmsInternalRay;
    hkAabb localQueryAabb;
    query.m_shape->calcAabb(queryToTargetWithScale, localQueryAabb);
    localQueryAabb.expandBy(aabbExpansion);
    localQueryAabb.getHalfExtents(localQueryAabbHalfExtents);
    hkVector4f rayStart;
    localQueryAabb.getCenter(rayStart);
    setOriginDirection(cmsInternalRay, rayStart, query.m_ray.m_direction);
    if (mesh->m_data->hasSimdTree()) {
      if (collector->m_hints & 1)
        mesh->m_data->m_simdTree.aabbCast(cmsInternalRay, localQueryAabbHalfExtents, cmsQuery, true, 1);
      else
        mesh->m_data->m_simdTree.aabbCast(cmsInternalRay, localQueryAabbHalfExtents, cmsQuery, false, 1);
    } else {
      MeshQueries::aabbCastExternal(meshTree, cmsInternalRay, localQueryAabbHalfExtents, cmsQuery);
    }
  } else {
    hknpCompressedMeshShapeInternals::ShapeCastQueryScaled cmsQuery;
    cmsQuery.m_decoder.initialize(mesh->m_data->m_meshTree);
    cmsQuery.m_bitsShift = 32 - meshTree.m_bitsPerKey;
    cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_targetShape = mesh;
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    cmsQuery.m_startCollector = startCollector;
    cmsQuery.m_queryToMesh = queryToTarget;

    hkTransformf queryToWorldWithScale, targetToWorldWithScale;
    queryShapeInfo.setTransformWithScale(*queryShapeInfo.m_shapeToWorld, queryToWorldWithScale);
    hkAabb queryAabbWs;
    query.m_shape->calcAabb(queryToWorldWithScale, queryAabbWs);
    queryAabbWs.expandBy(aabbExpansion);
    hkVector4f rayStartWs, rayDirectionWs;
    queryAabbWs.getHalfExtents(cmsQuery.m_halfExtent);
    targetShapeInfo.setTransformWithScale(*targetShapeInfo.m_shapeToWorld, targetToWorldWithScale);
    queryAabbWs.getCenter(rayStartWs);
    rayDirectionWs._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    setOriginDirection(cmsQuery.m_ray, rayStartWs, rayDirectionWs);
    cmsQuery.m_targetToWorldWithScale = targetToWorldWithScale;
    MeshQueries::unary(meshTree, cmsQuery);
  }
}
}   // namespace ns_hknpCompressedMeshShape_castShapeImpl
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14157d790  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape.cpp:54
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShape_buildInternalData {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern float real_7f7fffee;



class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
};

class hknpCompressedMeshShapeCinfo
{
public:
    virtual ~hknpCompressedMeshShapeCinfo();
    virtual int UnknownVirtual01() const = 0;
    virtual void UnknownVirtual02() const = 0;
    virtual void getVertex(int index, hkVector4f& vertex) const = 0;
    virtual void getIndices(int index, int* indices) const = 0;
    virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    virtual int getNumConvexShapes() const = 0;

    float m_convexRadius;
    hkBool m_mergeCoplanarTriangles;
    float m_mergeCoplanarTrianglesTolerance;
    hkBool m_flagInteriorTriangles;
    float m_triangleDegeneracyTolerance;
    float m_maxConvexShapeError;
    hkBool m_preserveVertexOrder;
    hkBool m_optimizeForSpeed;
    hkArray<unsigned int, hkContainerHeapAllocator>* m_triangleIndexToShapeKeyMap;
    hkArray<unsigned char, hkContainerHeapAllocator>* m_triangleIndexToVertexOrderMap;
};

namespace hknpCompressedMeshShapeInternals
{
    struct GeometryProvider
    {
        struct PrimitiveCache
        {
            hkAabb uiUnknown00; // meaning unknown
            hkArray<hkVector4> uiUnknown20; // meaning unknown

            __forceinline void operator delete(void* p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(PrimitiveCache));
            }
        };

        // @f4-second-body 0x1415d6290
        inline GeometryProvider(const hknpCompressedMeshShapeCinfo& cInfo)
            : uiUnknown00(&cInfo)
        {
            uiUnknown08.setSize(uiUnknown00->getNumConvexShapes(), 0);
        }

        __forceinline ~GeometryProvider()
        {
            for (int i = 0; i < uiUnknown08.getSize(); ++i)
            {
                delete uiUnknown08[i];
            }
        }

        const hknpCompressedMeshShapeCinfo* uiUnknown00; // meaning unknown
        hkArray<PrimitiveCache*> uiUnknown08; // meaning unknown
    };
}

namespace hkcdStaticTree
{
    struct Codec3Axis5;
}

struct hkcdStaticMeshTreeBase
{
    struct Section;
    struct Primitive;

    struct BuildConfig
    {
        __forceinline BuildConfig()
            : uiUnknown00(false)
            , uiUnknown01(true)
            , uiUnknown02(false)
            , uiUnknown03(false)
            , uiUnknown04(false)
            , uiUnknown08(0)
            , uiUnknown0C(0)
            , uiUnknown10(1)
            , uiUnknown14(0)
            , uiUnknown18(true)
            , uiUnknown1C(0.0f)
            , uiUnknown20(0.0f)
            , uiUnknown24(0.0f)
            , uiUnknown28(real_7f7fffee)
        {
        }

        hkBool uiUnknown00; // meaning unknown
        hkBool uiUnknown01; // meaning unknown
        hkBool uiUnknown02; // meaning unknown
        hkBool uiUnknown03; // meaning unknown
        hkBool uiUnknown04; // meaning unknown
        hkUint32 uiUnknown08; // meaning unknown
        hkUint32 uiUnknown0C; // meaning unknown
        hkUint32 uiUnknown10; // meaning unknown
        hkUint32 uiUnknown14; // meaning unknown
        hkBool uiUnknown18; // meaning unknown
        hkReal uiUnknown1C; // meaning unknown
        hkReal uiUnknown20; // meaning unknown
        hkReal uiUnknown24; // meaning unknown
        hkReal uiUnknown28; // meaning unknown
    };

    struct BuildMapping
    {
        hkArray<hkUint32> uiUnknown00; // meaning unknown
        hkArray<hkUint32> uiUnknown10; // meaning unknown
        hkArray<hkUint8> uiUnknown20; // meaning unknown
    };

    hkArray<hkcdStaticTree::Codec3Axis5> uiUnknown00; // meaning unknown
    hkAabb m_domain;
    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun;

template <typename KEY, typename RUN_KEY, int A, int B>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename CONFIG, typename DATA_RUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    template <typename GEOMETRY>
    bool build(const BuildConfig& config, const GEOMETRY& geometry, BuildMapping& mapping);

    hkArray<hkUint32> uiUnknown70; // meaning unknown
    hkArray<hkUint64> uiUnknown80; // meaning unknown
    hkArray<DATA_RUN> uiUnknown90; // meaning unknown
};

struct hknpCompressedMeshShapeTree
    : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>,
                                hknpCompressedMeshShapeTreeDataRun>
{
};

struct hkcdSimdTree
{
    struct Node;

    virtual ~hkcdSimdTree();

    hkArray<Node> uiUnknown08; // meaning unknown
};

struct hknpCompressedMeshShapeData : public hkReferencedObject
{
    hknpCompressedMeshShapeData();

    __forceinline hknpCompressedMeshShapeTree& getMesh() { return uiUnknown10; }

    hknpCompressedMeshShapeTree uiUnknown10; // meaning unknown
    hkcdSimdTree uiUnknownB0; // meaning unknown
};

class hknpCompressedMeshShape : public hknpCompositeShape
{
protected:
    void buildInternalData(const hknpCompressedMeshShapeCinfo& cInfo);

public:
    hknpCompressedMeshShapeData* m_data;
};

// src: PC_PDB_2019 0x14157d790
void hknpCompressedMeshShape::buildInternalData(const hknpCompressedMeshShapeCinfo& cInfo)
{
    m_data = new hknpCompressedMeshShapeData();

    hkcdStaticMeshTreeBase::BuildMapping mapping;
    {
        hknpCompressedMeshShapeInternals::GeometryProvider geometryProvider(cInfo);

        hkcdStaticMeshTreeBase::BuildConfig config;
        config.uiUnknown20 = m_convexRadius;
        config.uiUnknown24 = cInfo.m_triangleDegeneracyTolerance;
        config.uiUnknown03 = cInfo.m_preserveVertexOrder;
        m_data->getMesh().build(config, geometryProvider, mapping);

        m_numShapeKeyBits = static_cast<hkUint8>(m_data->getMesh().m_bitsPerKey);
    }

    hkArray<hkUint32>* map = cInfo.m_triangleIndexToShapeKeyMap;
    if (map)
    {
        map->setSize(mapping.uiUnknown00.getSize());
        for (int i = 0; i < mapping.uiUnknown00.getSize(); i++)
        {
            (*map)[i] = (mapping.uiUnknown00[i] << (sizeof(hkUint32) * 8 - m_numShapeKeyBits))
                | (0xffffffff >> m_numShapeKeyBits);
        }
    }

    if (cInfo.m_triangleIndexToVertexOrderMap)
    {
        const int numTriangles = mapping.uiUnknown20.getSize();
        cInfo.m_triangleIndexToVertexOrderMap->clear();
        cInfo.m_triangleIndexToVertexOrderMap->setSize(numTriangles, 0);
        for (int i = 0; i < numTriangles; ++i)
        {
            (*cInfo.m_triangleIndexToVertexOrderMap)[i] = mapping.uiUnknown20[i];
        }
    }
}
}   // namespace ns_hknpCompressedMeshShape_buildInternalData
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14157e250  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape.cpp:149
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShape_flagInteriorTriangles {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

struct hknpCompressedMeshShapeTree;

struct hknpCompressedMeshShapeTreeDataRun
{
    hkUint16 m_value;
    hkUint8 m_index;
    hkUint8 m_count;
};

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig
{
};


template <typename Storage>
class hkBitFieldBase
{
public:
    __forceinline int getSize() const { return m_storage.m_numBits; }
    __forceinline int get(int index) const
    {
        return (m_storage.m_words[index >> 5] >> (index & 0x1f)) & 1;
    }
    __forceinline void set(int index) { m_storage.m_words[index >> 5] |= 1 << (index & 0x1f); }
    __forceinline void clearAndDeallocate()
    {
        m_storage.m_numBits = 0;
        m_storage.m_words.clearAndDeallocate();
    }

    void setSizeAndFill(int startBit, int newNumBits, int fillValue);

    Storage m_storage;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32> > >
{
};

namespace hkAlgorithm
{
    template <typename T>
    class less
    {
    public:
        __forceinline hkBool32 operator()(const T& a, const T& b) { return a < b; }
    };

    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <typename T, typename L>
    __forceinline void quickSort(T* pArr, int iSize, L cmpLess)
    {
        if (iSize > 1)
        {
            quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
        }
    }
}

struct hkcdStaticMeshTreeBase
{
    struct CodecParameters
    {
        hkVector4f m_offset;
        hkVector4f m_scale;
    };

    struct Edge
    {
        __forceinline Edge() {}
        __forceinline Edge(hkUint32 key, hkUint32 idx) { m_key = key; m_idx = idx; }
        __forceinline bool isValid() const { return m_idx != 3; }

        hkUint32 m_key : 30;
        hkUint32 m_idx : 2;
    };

    struct Primitive
    {
        enum Type
        {
            INVALID = 0,
            TRIANGLE = 1,
            QUAD = 2,
            CUSTOM = 3
        };

        __forceinline Type getType() const
        {
            const int i3 = m_indices[3];
            const int i2 = m_indices[2];
            const int i1 = m_indices[1];
            if (i3 == i2)
            {
                if (i2 == i1)
                {
                    return CUSTOM;
                }
                return TRIANGLE;
            }
            else if (m_indices[0] == 0xde && i1 == 0xad && i2 == 0xde && i3 == 0xad)
            {
                return INVALID;
            }
            else
            {
                return QUAD;
            }
        }

        hkUint8 m_indices[4];
    };

    struct DataRange
    {
        __forceinline int getCount() const { return m_data & 0xff; }
        __forceinline hkUint32 getOffset() const { return m_data >> 8; }

        hkUint32 m_data;
    };

    struct Section
    {
        hkUint8 m_tree[0x30];
        hkFloat32 m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        DataRange m_sharedVertices;
        DataRange m_primitives;
        DataRange m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    struct Connectivity
    {
        struct SectionHeader
        {
            hkUint32 m_baseLocal;
            hkUint32 m_baseGlobal;
        };

        __forceinline Connectivity() {}
        ~Connectivity();
        template <typename T>
        void build(const T& mesh);
        Edge link(const Edge& e) const;

        hkArray<SectionHeader> m_headers;
        hkArray<hkUint8> m_localLinks;
        hkArray<hkUint32> m_globalLinks;
    };

    hkArray<hkVector4f> m_nodes;
    hkVector4f m_domainMin;
    hkVector4f m_domainMax;
    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64;

// Q14: the named intermediate steps are needed for the operand order.
template <typename T>
__forceinline void unpackVertex(const T* p, const hkcdStaticMeshTreeBase::CodecParameters& parms, hkVector4f& out)
{
    if (sizeof(T) == 8)
    {
        hkIntVector v;
        const hkUint32* words = (const hkUint32*)p;
        v.loadNotAligned<2>(words);
        hkIntVector z;
        hkIntVector zShifted;
        zShifted.setShiftRight32<10>(v);
        z.setPermutation<hkVectorPermutation::YYYY>(zShifted);
        z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ);
        hkIntVector y;
        hkIntVector yShifted;
        yShifted.setShiftRight128<2>(v);
        y.setShiftRight32<5>(yShifted);
        y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY);
        hkIntVector x;
        x.setAnd(v, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX);
        hkIntVector r;
        hkIntVector xz;
        xz.setOr(x, z);
        r.setOr(xz, y);
        hkVector4f f;
        r.convertS32ToF32(f);
        hkVector4f g;
        g.setMul(f, parms.m_scale);
        out.setAdd(g, parms.m_offset);
    }
    else
    {
        hkIntVector v;
        v.loadNotAligned<1>((const hkUint32*)p);
        hkIntVector z;
        hkIntVector zShifted;
        zShifted.setShiftRight32<22>(v);
        z.setPermutation<hkVectorPermutation::XXXX>(zShifted);
        z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ);
        hkIntVector y;
        y.setShiftRight32<11>(v);
        y.setPermutation<hkVectorPermutation::XXXX>(y);
        y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY);
        hkIntVector x;
        x.setAnd(v, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX);
        hkIntVector xz;
        xz.setOr(x, z);
        hkIntVector r;
        r.setOr(xz, y);
        hkVector4f f;
        r.convertS32ToF32(f);
        out.setMul(f, parms.m_scale);
        out.add(parms.m_offset);
    }
}

template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    struct Decoder
    {
        __forceinline Decoder()
        {
            m_sharedParms.m_offset.setZero();
            m_sharedParms.m_scale.setZero();
            m_packedParms.m_offset.setZero();
            m_packedParms.m_scale.setZero();
        }
        __forceinline void init(const hkcdStaticMeshTree* mesh)
        {
            m_section = 0;
            m_primitives = 0;
            m_packedVertices = 0;
            m_sharedVertices = 0;
            m_sharedVerticesIndex = 0;
            m_primitiveDataRuns = 0;
            m_firstSharedIndex = 0;
            m_sectionIndex = -1;
            m_nodeSectionIndex = -1;
            m_mesh = mesh;
            m_sharedParms.m_scale.setSub(mesh->m_domainMax, mesh->m_domainMin);
            m_sharedParms.m_offset = mesh->m_domainMin;
            m_sharedParms.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64);
        }
        __forceinline void loadSection(int index)
        {
            const Section& section = m_mesh->m_sections[index];
            m_sectionIndex = m_nodeSectionIndex = index;
            m_section = &section;
            m_packedVertices = m_mesh->m_packedVertices.begin() + section.m_firstPackedVertex;
            m_sharedVertices = m_mesh->m_sharedVertices.begin() + (section.m_page << 16);
            m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + section.m_sharedVertices.getOffset();
            m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + section.m_dataRuns.getOffset();
            m_firstSharedIndex = section.m_sharedVertices.getCount();
            m_primitives = m_mesh->m_primitives.begin() + section.m_primitives.getOffset();
            m_packedParms.m_offset.template load<4, HK_IO_NATIVE_ALIGNED>(section.m_codecParms);
            m_packedParms.m_scale.template load<3, HK_IO_NATIVE_ALIGNED>(section.m_codecParms + 3);
            m_packedParms.m_scale.zeroComponent<3>();
            m_sharedVerticesIndex -= section.m_sharedVertices.getCount();
        }

        __forceinline typename Primitive::Type getPrimitiveType(hkUint32 key)
        {
            const hkUint32 sectionIndex = key >> 8;
            const int primitiveIndex = (key >> 1) & 0x7f;
            if (sectionIndex != (hkUint32)m_sectionIndex)
            {
                loadSection(sectionIndex);
            }
            return m_primitives[primitiveIndex].getType();
        }

        __forceinline void decodeVertex(int index, hkVector4f& out) const
        {
            if (index >= m_firstSharedIndex)
            {
                const int sharedIndex = m_sharedVerticesIndex[index];
                unpackVertex(&m_sharedVertices[sharedIndex], m_sharedParms, out);
            }
            else
            {
                unpackVertex(&m_packedVertices[index], m_packedParms, out);
            }
        }
        template <typename K> __forceinline void decodeTriangle(const K& e, hkVector4f* vertices)
        {
            const hkUint32 key = e.m_key;
            const int sectionIndex = (int)key >> 8;
            if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex)
            {
                loadSection(sectionIndex);
            }
            const int primitiveIndex = (key >> 1) & 0x7f;
            const Primitive& primitive = m_primitives[primitiveIndex];
            decodeVertex(primitive.m_indices[0], vertices[0]);
            decodeVertex(primitive.m_indices[1], vertices[1]);
            decodeVertex(primitive.m_indices[2], vertices[2]);
            decodeVertex(primitive.m_indices[3], vertices[3]);
            if (e.m_key & 1)
            {
                vertices[1] = vertices[2];
                vertices[2] = vertices[3];
            }
        }

        CodecParameters m_sharedParms;
        CodecParameters m_packedParms;
        const hkcdStaticMeshTree* m_mesh;
        const Section* m_section;
        const Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const DATARUN* m_primitiveDataRuns;
        int m_firstSharedIndex;
        int m_sectionIndex;
        int m_nodeSectionIndex;
    };

    __forceinline hkUint32 getFirstKey() const
    {
        if (m_sections.getSize())
        {
            return 0;
        }
        return 0xffffffffu;
    }
    hkUint32 getNextKey(hkUint32 key) const;

    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DATARUN> m_primitiveDataRuns;
};

static const int s_numTriangles[4] = { 0, 1, 2, 2 };

template <typename CONFIG, typename DATARUN>
hkUint32 hkcdStaticMeshTree<CONFIG, DATARUN>::getNextKey(hkUint32 key) const
{
    int sectionIndex = key >> 8;
    int primitiveIndex = (key >> 1) & 0x7f;
    int triangleIndex = key & 1;
    const Section& section = m_sections[sectionIndex];
    const typename Primitive::Type type = m_primitives[section.m_primitives.getOffset() + primitiveIndex].getType();
    if (triangleIndex++ >= s_numTriangles[type] - 1)
    {
        triangleIndex = 0;
        if (++primitiveIndex >= section.m_primitives.getCount())
        {
            primitiveIndex = 0;
            if (++sectionIndex >= m_sections.getSize())
            {
                return 0xffffffffu;
            }
        }
    }
    if (sectionIndex < 0)
    {
        return 0xffffffffu;
    }
    return (((sectionIndex << 7) | primitiveIndex) << 1) | triangleIndex;
}

struct hknpCompressedMeshShapeTree
    : public hkcdStaticMeshTree<
hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>,
hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCompressedMeshShapeData
{
    void* m_vtable;
    hkUint64 m_header;
    hknpCompressedMeshShapeTree m_meshTree;
};

class hknpCompressedMeshShape
{
protected:
    void flagInteriorTriangles(float angleThreshold);

    hkUint8 m_base[0x60];
    hknpCompressedMeshShapeData* m_data;
    hkBitField m_quadIsFlat;
    hkBitField m_triangleIsInterior;
    int m_numTriangles;
    int m_numConvexShapes;
};

namespace
{
    struct InternalEdgeSortingStruct
    {
        __forceinline bool operator<(const InternalEdgeSortingStruct& other) const { return m_value < other.m_value; }

        int m_key;
        hkFloat32 m_value;
    };

    __forceinline void calcNormal(const hkVector4f* v, hkVector4f& normal)
    {
        hkVector4f e0;
        hkVector4f e1;
        e0.setSub(v[1], v[0]);
        e1.setSub(v[2], v[0]);
        normal.setCross(e0, e1);
    }
}

typedef hkcdStaticMeshTreeBase::Edge MeshEdge;
struct PlainKey { __forceinline PlainKey(hkUint32 k) : m_key(k) {} hkUint32 m_key; };

struct EdgeDirs { hkVector4f m_edge; hkVector4f m_cross; };

// src: PC_PDB_2019 0x14157e250
void hknpCompressedMeshShape::flagInteriorTriangles(float angleThreshold)
{
    m_triangleIsInterior.clearAndDeallocate();
    m_triangleIsInterior.setSizeAndFill(0, m_data->m_meshTree.m_maxKeyValue + 1, 0);

    hknpCompressedMeshShapeTree::Decoder decoder;
    decoder.init(&m_data->m_meshTree);
    hkcdStaticMeshTreeBase::Connectivity connectivity;
    connectivity.build(m_data->m_meshTree);

    hkArray<InternalEdgeSortingStruct> keys;
    keys.reserve(m_data->m_meshTree.m_numPrimitiveKeys * 2);

    for (hkUint32 key = m_data->m_meshTree.getFirstKey(); key != 0xffffffffu;)
    {
        hkUint32 nextKey = m_data->m_meshTree.getNextKey(key);
        const hkcdStaticMeshTreeBase::Primitive::Type type = decoder.getPrimitiveType(key);
        switch (type)
        {
            case hkcdStaticMeshTreeBase::Primitive::TRIANGLE:
            case hkcdStaticMeshTreeBase::Primitive::QUAD:
            {
                int numVertices = 3;
                if (m_quadIsFlat.getSize() && m_quadIsFlat.get(key >> 1))
                {
                    numVertices = 4;
                    nextKey = m_data->m_meshTree.getNextKey(nextKey);
                }

                hkVector4f verticesA[4];
                decoder.decodeTriangle(PlainKey(key), verticesA);
                hkVector4f normalA;
                calcNormal(verticesA, normalA);

                int numConcave = 0;

                for (int i = 0; i < numVertices; ++i)
                {
                    MeshEdge e = (numVertices == 4 && i >= 2) ? MeshEdge(key + 1, i - 1) : MeshEdge(key, i);
                    MeshEdge l = connectivity.link(e);
                    if (!l.isValid())
                    {
                        numVertices = 0;
                        break;
                    }

                    hkVector4f verticesB[4];
                    decoder.decodeTriangle(l, verticesB);
                    hkVector4f normalB;
                    calcNormal(verticesB, normalB);
                    // Q14: edge and cross product grouped, and the dot product taken in place, for the register order.
                    EdgeDirs dirs;
                    const int next = (i + 1) % numVertices;
                    dirs.m_edge.setSub(verticesA[next], verticesA[i]);
                    hkVector4f unitNormalB = normalB;
                    unitNormalB.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                    dirs.m_cross.setCross(normalA, unitNormalB);
                    dirs.m_edge.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
                    dirs.m_edge.mul(dirs.m_cross);
                    if (dirs.m_edge.horizontalAdd<3>().isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
                    {
                        ++numConcave;
                    }
                }

                if (numVertices)
                {
                    InternalEdgeSortingStruct& s = keys.expandOne();
                    s.m_key = key;
                    s.m_value = normalA.length<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>().getReal() + hkFloat32(numConcave) * 10.0f;
                }
            }
            break;
            default:
            break;
        }
        key = nextKey;
    }

    hkAlgorithm::quickSort(keys.begin(), keys.getSize(), hkAlgorithm::less<InternalEdgeSortingStruct>());

    const hkSimdFloat32 cosThreshold = hkSimdFloat32::fromFloat(hkMath::cos(angleThreshold));

    for (int k = 0; k < keys.getSize(); ++k)
    {
        const int key = keys[k].m_key;
        int numVertices = 3;
        if (m_quadIsFlat.getSize() && m_quadIsFlat.get((hkUint32)key >> 1))
        {
            numVertices = 4;
        }

        hkVector4f verticesA[4];
        decoder.decodeTriangle(PlainKey(key), verticesA);
        hkVector4f normalA;
        calcNormal(verticesA, normalA);
        hkVector4f unitNormalA = normalA;
        unitNormalA.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normalA = unitNormalA;

        bool isInterior = true;

        for (int i = 0; i < numVertices; ++i)
        {
            MeshEdge e = (numVertices == 4 && i >= 2) ? MeshEdge(key + 1, i - 1) : MeshEdge(key, i);
            MeshEdge l = connectivity.link(e);

            hkVector4f verticesB[4];
            decoder.decodeTriangle(PlainKey(l.m_key), verticesB);
            hkVector4f normalB;
            hkVector4f edge;
            hkVector4f cross;
            calcNormal(verticesB, normalB);
            normalB.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
            hkVector4f unitNormalB = normalB;
            // Q14: named end points give the load order.
            hkVector4f edgeEnd = verticesA[(i + 1) % numVertices];
            hkVector4f edgeStart = verticesA[i];
            edge.setSub(edgeEnd, edgeStart);
            cross.setCross(normalA, unitNormalB);
            edge.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
            if (edge.dot<3>(cross).isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
            {
                if (m_triangleIsInterior.get(l.m_key) || unitNormalB.dot<3>(normalA).isLess(cosThreshold))
                {
                    isInterior = false;
                    break;
                }
            }
        }

        if (isInterior)
        {
            m_triangleIsInterior.set(key);
        }
    }
}
}   // namespace ns_hknpCompressedMeshShape_flagInteriorTriangles
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141580170  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape.cpp:833
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeUtil_getClosestPointsToCompressedMesh {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpShapeTagCodec;
struct hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryContext {
  hknpCollisionQueryDispatcherBase* m_dispatcher;
  hknpShapeTagCodec *m_shapeTagCodec;
};
struct hknpClosestPointsQuery {
  char m_collisionQuery[32];
  const hknpShape *m_shape;
};
class hknpBody;
struct hknpShapeQueryInfo {
  const hknpBody* m_body;
  const hknpShape *m_rootShape, *m_parentShape;
  hkUint64 m_shapeKeyPath;
  const hkTransformf *m_shapeToWorld;
  const hknpShapeKeyMask *m_shapeKeyMask;
  float m_shapeConvexRadius;
  unsigned m_shapeIsScaled, m_shapeScaleMode;
  hkVector4f m_shapeScale, m_shapeScaleOffset;
  __forceinline void setTransformWithScale(const hkTransformf &source,
                                        hkTransformf &result) const {
    result.getRotation().getColumn<0>().setMul(source.getColumn<0>(),
                                               m_shapeScale.getComponent<0>());
    result.getRotation().getColumn<1>().setMul(source.getColumn<1>(),
                                               m_shapeScale.getComponent<1>());
    result.getRotation().getColumn<2>().setMul(source.getColumn<2>(),
                                               m_shapeScale.getComponent<2>());
    result.getTranslation().setAdd(source.getTranslation(), m_shapeScaleOffset);
  }
};
struct hknpCompressedMeshShapeTree {
  void *m_nodes;
  int m_numNodes, m_nodeCapacity;
  hkAabb m_domain;
  int m_numPrimitiveKeys, m_bitsPerKey;
};
class hknpCompressedMeshShapeData : public hkReferencedObject {
public:
  hknpCompressedMeshShapeTree m_meshTree;
};
class hknpCompressedMeshShape : public hknpShape {
public:
  char m_compositeShapeData[0x60 - sizeof(hknpShape)];
  const hknpCompressedMeshShapeData *m_data;
};
class hknpCollisionQueryCollector;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64;
namespace hknpCompressedMeshShapeInternals {
struct Decoder {
  struct CodecParameters {
    hkVector4f offset, scale;
    CodecParameters() { offset.setZero(); scale.setZero(); }
  };
  CodecParameters m_sharedParms, m_packedParms;
  const hknpCompressedMeshShapeTree *m_mesh;
  const void *m_section, *m_primitives, *m_packedVertices, *m_sharedVertices,
      *m_sharedVerticesIndex, *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;

  void initialize(const hknpCompressedMeshShapeTree &tree) {
    m_mesh = &tree;
    m_section = 0;
    m_primitives = 0;
    m_packedVertices = 0;
    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;

    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
    m_sharedParms.scale.setSub(m_mesh->m_domain.m_max, m_mesh->m_domain.m_min);
    m_sharedParms.offset = m_mesh->m_domain.m_min;
    m_sharedParms.scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64);
  }
};
struct MeshPairDecoders {
  Decoder m_decoders[2];
  int m_bitsShift[2];
};
struct MeshPairQuery : MeshPairDecoders {
  hknpCollisionQueryContext *m_queryContext;
  const hknpClosestPointsQuery *m_query;
  const hknpCompressedMeshShape *m_queryShape;
  const hknpShapeQueryInfo *m_queryShapeInfo;
  const hknpShapeTagCodec *m_queryShapeTagCodec;
  const hknpCompressedMeshShape *m_targetShape;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpShapeTagCodec *m_targetShapeTagCodec;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hkTransformf m_queryToTarget, m_targetToQuery;
  bool m_queryAndTargetSwapped;
  hknpCollisionQueryCollector *m_collector;
};
struct GetClosestPointsToMeshQueryUnscaled : MeshPairQuery {};
struct GetClosestPointsToMeshQueryScaled : MeshPairQuery {};
}
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
namespace hkcdStaticTree {
class DynamicStorage5;
template <class Storage> struct Tree {
  struct NodeContext;
  struct Slot {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    hkAabb m_aabb;
    int m_index;
  };
};
} // namespace hkcdStaticTree
namespace hkcdTreeQueriesStacks {
template <int N, class Slot> struct Dynamic {
  hkLocalArray<Slot> m_stack;
  Dynamic() : m_stack(N) {}
  __forceinline ~Dynamic() {}
};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class Stack, int Capacity, int Options>
struct hkcdTreeQueries {
  template<class TreeA, class TreeB> struct SlotPair {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot m_slots[2];
  };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> MeshQueries;
typedef hkcdTreeQueriesStacks::Dynamic<64, MeshQueries::SlotPair<hknpCompressedMeshShapeTree,hknpCompressedMeshShapeTree> > MeshPairStack;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext MeshNodeContext;
using namespace hknpCompressedMeshShapeInternals;
extern void hkcdTreeQueries_binary_GetClosestPointsToMeshQueryUnscaled_DynamicStorage5(bool, const hknpCompressedMeshShapeTree &, const hknpCompressedMeshShapeTree &, MeshPairStack &, GetClosestPointsToMeshQueryUnscaled &, const MeshNodeContext *, const MeshNodeContext *);
extern void hkcdTreeQueries_binary_GetClosestPointsToMeshQueryScaled_DynamicStorage5(bool, const hknpCompressedMeshShapeTree &, const hknpCompressedMeshShapeTree &, MeshPairStack &, GetClosestPointsToMeshQueryScaled &, const MeshNodeContext *, const MeshNodeContext *);
class hknpCompressedMeshShapeUtil {
public:
  static void getClosestPointsToCompressedMesh(
      hknpCollisionQueryContext *, const hknpClosestPointsQuery &,
      const hknpShapeQueryInfo &, const hknpCompressedMeshShape *,
      const hknpQueryFilterData &, const hknpShapeQueryInfo &,
      const hkTransformf &, bool, hknpCollisionQueryCollector *);
};
void hknpCompressedMeshShapeUtil::getClosestPointsToCompressedMesh(
    hknpCollisionQueryContext *queryContext,
    const hknpClosestPointsQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo,
    const hknpCompressedMeshShape *targetShape,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo,
    const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector *collector) {
  const hknpCompressedMeshShape *compressedMeshQueryShape = static_cast<const hknpCompressedMeshShape *>(query.m_shape);
  const hknpCompressedMeshShapeTree &smtA = compressedMeshQueryShape->m_data->m_meshTree;
  const hknpCompressedMeshShapeTree &smtB = targetShape->m_data->m_meshTree;
  hkTransformf targetToQuery;
  targetToQuery._setInverse(queryToTarget);
  if (!queryShapeInfo.m_shapeIsScaled && !targetShapeInfo.m_shapeIsScaled) {
    GetClosestPointsToMeshQueryUnscaled cmsQuery;
    cmsQuery.m_decoders[0].initialize(smtA);
    cmsQuery.m_decoders[1].initialize(smtB);
    cmsQuery.m_bitsShift[0] = 32 - smtA.m_bitsPerKey;
    cmsQuery.m_bitsShift[1] = 32 - smtB.m_bitsPerKey;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShape = compressedMeshQueryShape;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_queryShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShape = targetShape;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_queryToTarget = queryToTarget;
    cmsQuery.m_targetToQuery = targetToQuery;
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    hkcdTreeQueries_binary_GetClosestPointsToMeshQueryUnscaled_DynamicStorage5(false, smtA, smtB, MeshPairStack(), cmsQuery, 0, 0);
  } else {
    GetClosestPointsToMeshQueryScaled cmsQuery;
    cmsQuery.m_decoders[0].initialize(smtA);
    cmsQuery.m_decoders[1].initialize(smtB);
    cmsQuery.m_bitsShift[0] = 32 - smtA.m_bitsPerKey;
    cmsQuery.m_bitsShift[1] = 32 - smtB.m_bitsPerKey;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShape = compressedMeshQueryShape;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_queryShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShape = targetShape;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_queryToTarget = queryToTarget;
    targetShapeInfo.setTransformWithScale(targetToQuery, cmsQuery.m_targetToQuery);
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    hkcdTreeQueries_binary_GetClosestPointsToMeshQueryScaled_DynamicStorage5(false, smtA, smtB, MeshPairStack(), cmsQuery, 0, 0);
  }
}
}   // namespace ns_hknpCompressedMeshShapeUtil_getClosestPointsToCompressedMesh
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141580ca0  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape.cpp:994
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

struct hknpShapeTagCodec;
struct hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryContext {
  hknpCollisionQueryDispatcherBase* m_dispatcher;
  hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
};
class hknpHeightFieldShape : public hknpShape {};
struct hknpQueryFilterData {
  unsigned short m_materialId;
  unsigned m_collisionFilterInfo;
  hkUint64 m_userData;
  hknpQueryFilterData()
      : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};
class hknpCollisionFilter;
struct hknpCollisionQuery {
  hknpCollisionFilter* m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
class hknpBody;
struct hknpClosestPointsQuery : hknpCollisionQuery {
  const hknpShape *m_shape;
  float m_maxDistance;
  const hknpBody* m_body;
  hknpClosestPointsQuery() : m_shape(0), m_maxDistance(0), m_body(0) {}
};
struct hknpShapeQueryInfo {
  const hknpBody* m_body;
  const hknpShape *m_rootShape, *m_parentShape;
  hkUint64 m_shapeKeyPath;
  const hkTransformf *m_shapeToWorld;
  const hknpShapeKeyMask *m_shapeKeyMask;
  float m_shapeConvexRadius;
  unsigned m_shapeIsScaled, m_shapeScaleMode;
  hkVector4f m_shapeScale, m_shapeScaleOffset;
  __forceinline void setTransformWithScale(const hkTransformf &source,
                                        hkTransformf &result) const {
    result.getRotation().getColumn<0>().setMul(source.getColumn<0>(),
                                               m_shapeScale.getComponent<0>());
    result.getRotation().getColumn<1>().setMul(source.getColumn<1>(),
                                               m_shapeScale.getComponent<1>());
    result.getRotation().getColumn<2>().setMul(source.getColumn<2>(),
                                               m_shapeScale.getComponent<2>());
    result.getTranslation().setAdd(source.getTranslation(), m_shapeScaleOffset);
  }
};
struct hknpCompressedMeshShapeTree {
  void *m_nodes;
  int m_numNodes, m_nodeCapacity;
  hkAabb m_domain;
  int m_numPrimitiveKeys, m_bitsPerKey;
};
class hknpCompressedMeshShapeData : public hkReferencedObject {
public:
  hknpCompressedMeshShapeTree m_meshTree;
};
class hknpCompressedMeshShape : public hknpShape {
public:
  char m_compositeShapeData[0x60 - sizeof(hknpShape)];
  const hknpCompressedMeshShapeData *m_data;
};
class hknpCollisionQueryCollector;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64;
namespace hknpCompressedMeshShapeInternals {
struct Decoder {
  __m128 m_sharedParms[2], m_packedParms[2];
  const hknpCompressedMeshShapeTree *m_mesh;
  const void *m_section, *m_primitives, *m_packedVertices, *m_sharedVertices,
      *m_sharedVerticesIndex, *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  void initialize(const hknpCompressedMeshShapeTree &tree) {

    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_sharedParms[0] = _mm_setzero_ps();
    m_sharedParms[1] = _mm_setzero_ps();
    m_packedParms[0] = _mm_setzero_ps();
    m_packedParms[1] = _mm_setzero_ps();
    m_primitives = 0;
    m_packedVertices = 0;
    m_section = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;

    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
    m_mesh = &tree;
    m_sharedParms[1] = _mm_sub_ps(m_mesh->m_domain.m_max.m_quad,
                                  m_mesh->m_domain.m_min.m_quad);
    m_sharedParms[0] = m_mesh->m_domain.m_min.m_quad;
    m_sharedParms[1] = _mm_mul_ps(m_sharedParms[1], hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64.m_quad);
  }
};
struct BaseUnaryQuery {
  Decoder m_decoder;
  int m_bitsShift;
  const hknpShapeKeyMask *m_mask;
};
struct GetClosestPointsToHeightFieldQueryBase : BaseUnaryQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpClosestPointsQuery *m_query;
  const hknpHeightFieldShape *m_queryShape;
  const hknpShapeQueryInfo *m_queryShapeInfo;
  const hknpCompressedMeshShape *m_targetShape;
  const hknpQueryFilterData *m_targetShapeFilterData;
  const hknpShapeTagCodec *m_targetShapeTagCodec;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  hknpCollisionQueryCollector *m_collector;
  hknpClosestPointsQuery m_flippedQuery;
  hkTransformf m_queryToTarget, m_targetToQuery;
  bool m_queryAndTargetSwapped;
  int m_selectResult;
};
struct GetClosestPointsToHeightFieldQueryUnscaled
    : GetClosestPointsToHeightFieldQueryBase {};
struct GetClosestPointsToHeightFieldQueryScaled0
    : GetClosestPointsToHeightFieldQueryBase {
  hkTransformf m_heightfieldToWorld, m_worldToHeightfield;
};
struct GetClosestPointsToHeightFieldQueryScaled1
    : GetClosestPointsToHeightFieldQueryBase {
  hkTransformf m_targetToQueryWithScale;
};
struct GetClosestPointsToHeightFieldQueryScaled2
    : GetClosestPointsToHeightFieldQueryBase {
  hkTransformf m_heightfieldToWorld, m_worldToHeightfield,
      m_targetToWorldWithScale;
};
} // namespace hknpCompressedMeshShapeInternals
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
namespace hkcdStaticTree {
class DynamicStorage5;
template <class Storage> struct Tree {
  struct Slot {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    hkAabb m_aabb;
    int m_index;
  };
};
} // namespace hkcdStaticTree
namespace hkcdTreeQueriesStacks {
template <int N, class Slot> struct Dynamic {
  hkLocalArray<Slot> m_stack;
  Dynamic() : m_stack(N) {}
  __forceinline ~Dynamic() {}
};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class Stack, int Capacity, int Options>
struct hkcdTreeQueries {
  template <class Tree, class StackType, class Query>
  static void unary(const Tree &, StackType &, Query &);
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshQueries;
using namespace hknpCompressedMeshShapeInternals;
template <class Query>
static __forceinline void traverse(const hknpCompressedMeshShapeTree &smt,
                                   Query &cmsQuery) {
  hkcdTreeQueriesStacks::Dynamic<
      64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>
      stack;
  MeshQueries::unary(smt, stack, cmsQuery);
}

class hknpCompressedMeshShapeUtil {
public:
  static void getClosestPointsToHeightfield(
      hknpCollisionQueryContext *, const hknpClosestPointsQuery &,
      const hknpShapeQueryInfo &, const hknpCompressedMeshShape *,
      const hknpQueryFilterData &, const hknpShapeQueryInfo &,
      const hkTransformf &, bool, hknpCollisionQueryCollector *);
};
// src: PC_PDB_2019 0x141580ca0
void hknpCompressedMeshShapeUtil::getClosestPointsToHeightfield(
    hknpCollisionQueryContext *queryContext,
    const hknpClosestPointsQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo,
    const hknpCompressedMeshShape *targetShape,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo,
    const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector *collector) {
  const hknpHeightFieldShape *heightfieldQueryShape =
      query.m_shape->m_flags & 8
          ? static_cast<const hknpHeightFieldShape *>(query.m_shape)
          : 0;
  const hknpCompressedMeshShapeTree &smt = targetShape->m_data->m_meshTree;
  hkTransformf targetToQuery;
  targetToQuery._setInverse(queryToTarget);
  if (!targetShapeInfo.m_shapeIsScaled) {
    if (!queryShapeInfo.m_shapeIsScaled) {
      GetClosestPointsToHeightFieldQueryUnscaled cmsQuery;
      cmsQuery.m_decoder.initialize(smt);
      cmsQuery.m_bitsShift = 32 - smt.m_bitsPerKey;
      cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
      cmsQuery.m_queryContext = queryContext;
      cmsQuery.m_query = &query;
      cmsQuery.m_queryShape = heightfieldQueryShape;
      cmsQuery.m_queryShapeInfo = &queryShapeInfo;
      cmsQuery.m_targetShape = targetShape;
      cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
      cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
      cmsQuery.m_targetShapeInfo = &targetShapeInfo;
      cmsQuery.m_queryToTarget = queryToTarget;
      cmsQuery.m_targetToQuery = targetToQuery;
      cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
      cmsQuery.m_collector = collector;
      traverse(smt, cmsQuery);
    } else {
      GetClosestPointsToHeightFieldQueryScaled0 cmsQuery;
      cmsQuery.m_decoder.initialize(smt);
      cmsQuery.m_bitsShift = 32 - smt.m_bitsPerKey;
      cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
      cmsQuery.m_queryContext = queryContext;
      cmsQuery.m_query = &query;
      cmsQuery.m_queryShape = heightfieldQueryShape;
      cmsQuery.m_queryShapeInfo = &queryShapeInfo;
      cmsQuery.m_targetShape = targetShape;
      cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
      cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
      cmsQuery.m_targetShapeInfo = &targetShapeInfo;
      cmsQuery.m_queryToTarget = queryToTarget;
      cmsQuery.m_targetToQuery = targetToQuery;
      cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
      cmsQuery.m_collector = collector;
      hkTransformf heightfieldToWorld;
      queryShapeInfo.setTransformWithScale(*queryShapeInfo.m_shapeToWorld,
                                        heightfieldToWorld);
      cmsQuery.m_heightfieldToWorld = heightfieldToWorld;
      cmsQuery.m_worldToHeightfield._setInverse(heightfieldToWorld);
      traverse(smt, cmsQuery);
    }
  } else {
    if (!queryShapeInfo.m_shapeIsScaled) {
      GetClosestPointsToHeightFieldQueryScaled1 cmsQuery;
      cmsQuery.m_decoder.initialize(smt);
      cmsQuery.m_bitsShift = 32 - smt.m_bitsPerKey;
      cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
      cmsQuery.m_queryContext = queryContext;
      cmsQuery.m_query = &query;
      cmsQuery.m_queryShape = heightfieldQueryShape;
      cmsQuery.m_queryShapeInfo = &queryShapeInfo;
      cmsQuery.m_targetShape = targetShape;
      cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
      cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
      cmsQuery.m_targetShapeInfo = &targetShapeInfo;
      cmsQuery.m_queryToTarget = queryToTarget;
      cmsQuery.m_targetToQuery = targetToQuery;
      cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
      cmsQuery.m_collector = collector;
      targetShapeInfo.setTransformWithScale(targetToQuery,
                                         cmsQuery.m_targetToQueryWithScale);
      traverse(smt, cmsQuery);
    } else {
      GetClosestPointsToHeightFieldQueryScaled2 cmsQuery;
      cmsQuery.m_decoder.initialize(smt);
      cmsQuery.m_bitsShift = 32 - smt.m_bitsPerKey;
      cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
      cmsQuery.m_queryContext = queryContext;
      cmsQuery.m_query = &query;
      cmsQuery.m_queryShape = heightfieldQueryShape;
      cmsQuery.m_queryShapeInfo = &queryShapeInfo;
      cmsQuery.m_targetShape = targetShape;
      cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
      cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
      cmsQuery.m_targetShapeInfo = &targetShapeInfo;
      cmsQuery.m_queryToTarget = queryToTarget;
      cmsQuery.m_targetToQuery = targetToQuery;
      cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
      cmsQuery.m_collector = collector;
      hkTransformf heightfieldToWorld;
      queryShapeInfo.setTransformWithScale(*queryShapeInfo.m_shapeToWorld,
                                        heightfieldToWorld);
      cmsQuery.m_heightfieldToWorld = heightfieldToWorld;
      cmsQuery.m_worldToHeightfield._setInverse(heightfieldToWorld);
      targetShapeInfo.setTransformWithScale(*targetShapeInfo.m_shapeToWorld,
                                         cmsQuery.m_targetToWorldWithScale);
      traverse(smt, cmsQuery);
    }
  }
}
}   // namespace ns_hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141585fc0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:93
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkcdTreeQueries_binary_hkcdStaticMeshTreeBase_Section_SlotPair_hknpCompressedMeshShape {
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1

// src: PDB 1.10.155
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

struct hknpCollisionQueryCollector : hkBaseObject
{
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;

	__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }
};

namespace hkAabbUtil
{
	// src: PC_PDB_2019 0x1417c3bd0
	void __cdecl calcAabb(const hkTransformf& transform, const hkAabb& aabb, hkAabb& result);
}

namespace hkcdStaticTree
{
// src: PDB 1.10.155
struct Codec3Axis
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

	unsigned char m_xyz[3];

	// src: PC_PDB_2019 0x141578160
	static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& childA, const Codec3Axis& childB, hkAabb& aabbOutA, hkAabb& aabbOutB)
	{
		hkVector4f extent;
		extent.setSub(parent.m_max, parent.m_min);
		extent.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

		hkIntVector raw[2], bits[2];
		raw[0].load<1>((const hkUint32*)&childA);
		bits[0].setSplit8To32(raw[0]);
		raw[1].load<1>((const hkUint32*)&childB);
		bits[1].setSplit8To32(raw[1]);

		hkIntVector iminA; iminA.setShiftRight32<4>(bits[0]);
		hkIntVector iminB; iminB.setShiftRight32<4>(bits[1]);
		hkIntVector imaxA; imaxA.setAnd(bits[0], hkcdStaticTree_Codec3Axis_v_mask);
		hkIntVector imaxB; imaxB.setAnd(bits[1], hkcdStaticTree_Codec3Axis_v_mask);

		hkVector4f minA; iminA.convertS32ToF32(minA); minA.mul(minA);
		hkVector4f maxA; imaxA.convertS32ToF32(maxA); maxA.mul(maxA);
		hkVector4f minB; iminB.convertS32ToF32(minB); minB.mul(minB);
		hkVector4f maxB; imaxB.convertS32ToF32(maxB); maxB.mul(maxB);

		aabbOutA.m_min.setAddMul(parent.m_min, extent, minA);
		aabbOutA.m_max.setSubMul(parent.m_max, extent, maxA);
		aabbOutB.m_min.setAddMul(parent.m_min, extent, minB);
		aabbOutB.m_max.setSubMul(parent.m_max, extent, maxB);
	}
};

// src: PDB 1.10.155
struct Codec3Axis4 : Codec3Axis
{
	unsigned char m_data;

	// src: PC_PDB_2019 0x1415e8c90
	__forceinline unsigned int isInternal() const { return m_data & 1; }

	// src: PC_PDB_2019 0x1415e5e70
	__forceinline int getDelta() const { return m_data & 0xfe; }
};

// src: PDB 1.10.155
struct Codec3Axis5 : Codec3Axis
{
	unsigned char m_hiData;
	unsigned char m_loData;

	int getDelta() const;
};

// src: PDB 1.10.155
template<typename CodecType>
struct DynamicStorage
{
	typedef CodecType Codec;

	hkArray<CodecType, hkContainerHeapAllocator> m_nodes;

	__forceinline int getNumNodes() const { return m_nodes.getSize(); }

	__forceinline CodecType* getNode(int index) { return &m_nodes[index]; }
	__forceinline const CodecType* getNode(int index, bool useCache) const { (void)useCache; return &m_nodes[index]; }
};

// src: PDB 1.10.155
class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
{
};

// src: PDB 1.10.155
class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
{
};

// src: PDB 1.10.155
template<typename StorageType>
class Tree : public StorageType
{
public:
	typedef typename StorageType::Codec Codec;

	struct Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		hkAabb m_aabb;
		hkPadSpu<int> m_index;

		__forceinline Slot() {}
		__forceinline const Slot& operator=(const Slot& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			return *this;
		}
	};

	struct NodeContext : Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		const Codec* m_node;

		__forceinline NodeContext() {}
		__forceinline const NodeContext& operator=(const NodeContext& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			m_node = s.m_node;
			return *this;
		}
		__forceinline const Codec* operator->() const { return m_node; }
	};

	hkAabb m_domain;

	__forceinline bool isEmpty() const { return this->m_nodes.isEmpty(); }

	__forceinline void initializeRootContext(NodeContext& context, bool useCache) const
	{
		context.m_aabb = m_domain;
		context.m_node = this->m_nodes.begin();
		context.m_index = 0;
	}

	__forceinline void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const
	{
		children[0].m_index = context.m_index + 1;
		children[1].m_index = context.m_index + context.m_node->getDelta();
		children[0].m_node = this->getNode(children[0].m_index, useCache);
		children[1].m_node = this->getNode(children[1].m_index, useCache);
		Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
	}

	__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool useCache) const
	{
		context.m_index = slot.m_index;
		context.m_node = this->getNode(slot.m_index, useCache);
		context.m_aabb = slot.m_aabb;
	}

	__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
	{
		slot = context;
	}
};
} // namespace hkcdStaticTree

// src: PDB 1.10.155
template<typename ElementType>
class hkLocalArray : public hkArray<ElementType, hkContainerHeapAllocator>
{
public:
	ElementType* m_localMemory;
	int m_initialCapacity;
};

// src: PDB 1.10.155
struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	struct Primitive
	{
		unsigned char m_indices[4];
	};

	struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			unsigned int m_data;
		};
		struct Primitives
		{
			unsigned int m_data;
		};
		struct DataRuns
		{
			unsigned int m_data;
		};

		float m_codecParms[6];
		unsigned int m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		unsigned char m_numPackedVertices;
		unsigned char m_numSharedIndices;
		unsigned short m_leafIndex;
		unsigned char m_page;
		unsigned char m_flags;
		unsigned char m_layerData;
		unsigned char m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	unsigned int m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<unsigned short, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

// src: PDB 1.10.155
template<typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRun;

// src: PDB 1.10.155
template<typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
		hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkcdStaticMeshTreeBase::Primitive* m_primitives;
		const unsigned int* m_packedVertices;
		const unsigned __int64* m_sharedVertices;
		const unsigned short* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
	};

	struct BaseBinaryQuery
	{
		Decoder m_decoders[2];
	};
};

// src: PDB 1.10.155
struct hknpCompressedMeshShapeTree : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpShapeKeyMask;

// src: PDB 1.10.155
struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	unsigned __int64 m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<unsigned int> m_shapeIsScaled;
	hkPadSpu<unsigned int> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

struct hknpClosestPointsQuery;
struct hknpCompressedMeshShape;
struct hknpShapeTagCodec;

namespace hknpCompressedMeshShapeInternals
{
// src: PDB 1.10.155
struct BaseBinaryQuery : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery
{
	int m_bitsShiftA;
	int m_bitsShiftB;
};

// src: PDB 1.10.155
struct GetClosestPointsToMeshQueryBase : BaseBinaryQuery
{
	hknpCollisionQueryContext* m_queryContext;
	const hknpClosestPointsQuery* m_query;
	const hknpCompressedMeshShape* m_queryShape;
	const hknpShapeQueryInfo* m_queryShapeInfo;
	const hknpShapeTagCodec* m_queryShapeTagCodec;
	const hknpCompressedMeshShape* m_targetShape;
	const hknpShapeQueryInfo* m_targetShapeInfo;
	const hknpShapeTagCodec* m_targetShapeTagCodec;
	const hknpQueryFilterData* m_targetShapeFilterData;
	hkTransformf m_queryToTarget;
	hkTransformf m_targetToQuery;
	bool m_queryAndTargetSwapped;
	hknpCollisionQueryCollector* m_collector;

	// src: PC_PDB_2019 0x1415b7e50
	template<typename NodeContextType>
	__declspec(noalias) void processLeaves(const NodeContextType& leafA, const NodeContextType& leafB); // Q14: intra-TU IPA noalias of processLeaves
};

// src: PDB 1.10.155
struct GetClosestPointsToMeshQueryScaled : GetClosestPointsToMeshQueryBase
{
	// src: PC_PDB_2019 0x1415e3890
	__forceinline hkSimdFloat32 distanceSquared(const hkAabb& aabbA, const hkAabb& aabbB) const
	{
		hkAabb scaledA = aabbA;
		scaledA.m_min.mul(m_queryShapeInfo->m_shapeScale);
		scaledA.m_max.mul(m_queryShapeInfo->m_shapeScale);

		hkAabb aabbBinA;
		hkAabbUtil::calcAabb(m_targetToQuery, aabbB, aabbBinA);

		hkVector4f centerB;
		aabbBinA.getCenter(centerB);
		hkVector4f halfExtentsB;
		aabbBinA.getHalfExtents(halfExtentsB);

		hkAabb aabbSum;
		aabbSum.m_min.setSub(scaledA.m_min, halfExtentsB);
		aabbSum.m_max.setAdd(scaledA.m_max, halfExtentsB);

		hkVector4f closestPoint;
		closestPoint.setMax(aabbSum.m_min, centerB);
		closestPoint.setMin(aabbSum.m_max, closestPoint);
		return centerB.distanceToSquared(closestPoint);
	}

	// src: PC_PDB_2019 0x1415bad60
	template<typename NodeContextType>
	__forceinline unsigned int processNodes(const NodeContextType& a, const NodeContextType& b) const
	{
		hkSimdFloat32 maxDistanceSquared;
		maxDistanceSquared.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
		maxDistanceSquared = maxDistanceSquared * maxDistanceSquared;
		return distanceSquared(a.m_aabb, b.m_aabb).isLessEqual(maxDistanceSquared);
	}
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdTreeQueriesStacks
{
// src: PDB 1.10.155
template<int Size, typename ElementType>
struct Dynamic
{
	hkLocalArray<ElementType> m_stack;

	__forceinline int getSize() const { return m_stack.getSize(); }

	__forceinline ElementType& push()
	{
		return m_stack.expandOne();
	}

	__forceinline const ElementType& pop()
	{
		const ElementType& top = m_stack[m_stack.getSize() - 1];
		m_stack.popBack();
		return top;
	}
};
} // namespace hkcdTreeQueriesStacks

// src: PDB 1.10.155
template<template<int, typename> class StackTemplate, int StackSize, int Flags>
struct hkcdTreeQueries
{
	template<typename QueryType>
	struct UseTwoWayBinary
	{
		enum { Exist = 0 };
	};

	template<typename QueryType>
	struct IfProcessSelf
	{
		template<typename NodeContextType>
		__forceinline static unsigned int call(QueryType&, const NodeContextType&)
		{
			return 0;
		}
	};

	template<typename TreeA, typename TreeB>
	struct SlotPair
	{
		__forceinline SlotPair() {}
		__forceinline SlotPair(const typename TreeA::Slot& a, const typename TreeB::Slot& b) : m_nodeA(a), m_nodeB(b) {}

		typename TreeA::Slot m_nodeA;
		typename TreeB::Slot m_nodeB;
	};

	template<typename Queries, int A, int B>
	struct BinaryTrampoline
	{
		template<typename TreeA, typename TreeB, typename StackType, typename QueryType>
		static __forceinline void processLeaves(bool, const TreeA&, const TreeB&, StackType&, QueryType& query, const typename TreeA::NodeContext& contextA, const typename TreeB::NodeContext& contextB)
		{
			query.processLeaves(contextA, contextB);
		}
	};

	template<typename TreeA, typename TreeB, typename StackType, typename QueryType>
	static void binary(bool self, const TreeA& treeA, const TreeB& treeB, StackType& stackInstance, QueryType& query, const typename TreeA::NodeContext* rootContextA, const typename TreeB::NodeContext* rootContextB);
};

// src: PC_PDB_2019 0x141585fc0
template<> template<> void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::binary<hkcdStaticMeshTreeBase::Section, hkcdStaticMeshTreeBase::Section, hkcdTreeQueriesStacks::Dynamic<64, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree> >, hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled>(bool self, const hkcdStaticMeshTreeBase::Section& treeA, const hkcdStaticMeshTreeBase::Section& treeB, hkcdTreeQueriesStacks::Dynamic<64, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree> >& stackInstance, hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled& query, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext* rootContextA, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext* rootContextB)
{
	typedef hkcdStaticMeshTreeBase::Section TreeA;
	typedef hkcdStaticMeshTreeBase::Section TreeB;
	typedef SlotPair<TreeA, TreeB> PairType;
	typedef hkcdTreeQueriesStacks::Dynamic<64, PairType> LocalStackType;

	if ((treeA.isEmpty() | treeB.isEmpty()) != 0)
		return;

	LocalStackType& stack = reinterpret_cast<LocalStackType&>(stackInstance);
	const int stackBase = stack.getSize();

	TreeA::NodeContext contextA;
	if (rootContextA) contextA = *rootContextA; else treeA.initializeRootContext(contextA, true);
	TreeB::NodeContext contextB;
	if (rootContextB) contextB = *rootContextB; else treeB.initializeRootContext(contextB, true);
	TreeA::Slot slotA; treeA.setSlotFromContext(contextA, slotA);
	TreeB::Slot slotB; treeB.setSlotFromContext(contextB, slotB);

	if (self || query.processNodes(contextA, contextB))
	{
		for (;;)
		{
			if (self && contextA.m_node == contextB.m_node)
			{
				if (contextA->isInternal())
				{
					TreeA::NodeContext children[2];
					treeA.fetchChildren(contextA, children, true);
					slotA = children[0];
					slotB = children[1];

					stack.push() = PairType(slotB, slotB);

					if (query.processNodes(children[0], children[1]))
					{
						stack.push() = PairType(slotA, slotB);
					}

					slotB = slotA;
					contextA = children[0];
					contextB = contextA;
					continue;
				}
				else if (IfProcessSelf<hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled>::call(query, contextA))
				{
					BinaryTrampoline<hkcdTreeQueries, 0, 0>::processLeaves(self, treeA, treeB, stack, query, contextA, contextB);
				}
			}
			else if (contextA->isInternal())
			{
				TreeA::NodeContext childrenA[2];
				treeA.fetchChildren(contextA, childrenA, true);

				if (contextB->isInternal())
				{
					if (UseTwoWayBinary<hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled>::Exist)
					{
						if (treeA.m_nodes.getSize() > treeB.m_nodes.getSize())
							goto descendA;
						else
							goto descendB;
					}

					TreeB::NodeContext childrenB[2];
					treeB.fetchChildren(contextB, childrenB, true);

					const unsigned int c00 = query.processNodes(childrenA[0], childrenB[0]);
					const unsigned int c01 = query.processNodes(childrenA[0], childrenB[1]);
					const unsigned int c10 = query.processNodes(childrenA[1], childrenB[0]);
					const unsigned int c11 = query.processNodes(childrenA[1], childrenB[1]);

					TreeB::Slot slotsB0; treeB.setSlotFromContext(childrenB[0], slotsB0);
					TreeB::Slot slotsB1; treeB.setSlotFromContext(childrenB[1], slotsB1);

					if (c11)
					{
						stack.push() = PairType(childrenA[1], slotsB1);
					}
					if (c10)
					{
						stack.push() = PairType(childrenA[1], slotsB0);
					}
					if (c01)
					{
						stack.push() = PairType(childrenA[0], slotsB1);
					}
					if (c00)
					{
						stack.push() = PairType(childrenA[0], slotsB0);
					}
				}
				else
				{
				descendA:
					const unsigned int c0 = query.processNodes(childrenA[0], contextB);
					const unsigned int c1 = query.processNodes(childrenA[1], contextB);
					if (c1)
					{
						stack.push() = PairType(childrenA[1], slotB);
					}
					if (c0)
					{
						stack.push() = PairType(childrenA[0], slotB);
					}
				}
			}
			else if (contextB->isInternal())
			{
			descendB:
				TreeB::NodeContext childrenB[2];
				treeB.fetchChildren(contextB, childrenB, true);

				const unsigned int c0 = query.processNodes(contextA, childrenB[0]);
				const unsigned int c1 = query.processNodes(contextA, childrenB[1]);

				TreeB::Slot slotsB0; treeB.setSlotFromContext(childrenB[0], slotsB0);
				TreeB::Slot slotsB1; treeB.setSlotFromContext(childrenB[1], slotsB1);

				if (c1)
				{
					stack.push() = PairType(slotA, slotsB1);
				}
				if (c0)
				{
					stack.push() = PairType(slotA, slotsB0);
				}
			}
			else
			{
				BinaryTrampoline<hkcdTreeQueries, 0, 0>::processLeaves(self, treeA, treeB, stack, query, contextA, contextB);
			}

			if (stack.getSize() > stackBase)
			{
				const PairType& slotPair = stack.pop();
				slotA = slotPair.m_nodeA;
				slotB = slotPair.m_nodeB;
				treeA.setContextFromSlot(slotA, contextA, true);
				treeB.setContextFromSlot(slotB, contextB, true);
			}
			else
			{
				break;
			}
		}
	}
}
}   // namespace ns_hkcdTreeQueries_binary_hkcdStaticMeshTreeBase_Section_SlotPair_hknpCompressedMeshShape
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x14158a6e0  Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtreebuilder.inl:1057
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkcdStaticMeshTree_build {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// The number of triangles for each primitive type (g_typeToNumTriangles).
extern const int hkcdStaticMeshTreeBase_Primitive_g_typeToNumTriangles[];

// src: Havok 2014.1.0 SDK, hkBitField.h / hkBitField.inl
template <typename ArrayType>
struct hkBitFieldStorage
{
    __forceinline hkBitFieldStorage() : m_numBits(0) {}
    __forceinline void resize(int startBit, int numBits)
    {
        (void)startBit;
        m_numBits = numBits;
        m_words.setSize((numBits + 31) >> 5);
    }
    __forceinline int getOffset() const { return 0; }

    ArrayType m_words;
    int m_numBits;
};

// src: Havok 2014.1.0 SDK, hkBitField.h / hkBitField.inl
template <typename Storage>
class hkBitFieldBase
{
public:
    __forceinline hkBitFieldBase() {}
    __forceinline void assignAll(int bitVal)
    {
        hkString::memSet4(m_storage.m_words.begin(), -bitVal, m_storage.m_words.getSize());
    }
    __forceinline void resize(int startBit, int numBits) { m_storage.resize(startBit, numBits); }
    __forceinline int get(int index) const
    {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        return (m_storage.m_words[wordIdx] >> (index & 31)) & 1;
    }
    __forceinline void clear(int index)
    {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        m_storage.m_words[wordIdx] &= ~(1 << (index & 31));
    }

    Storage m_storage;
};

// src: Havok 2014.1.0 SDK, hkBitField.h
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >
{
public:
    __forceinline hkBitField() {}
};

// src: PDB 1.10.155 (class and layout)
namespace hkcdStaticTree
{
    struct Codec3Axis
    {
        unsigned char m_xyz[3];
    };

    struct Codec3Axis4 : public Codec3Axis
    {
        unsigned char m_data;
    };

    struct Codec3Axis5 : public Codec3Axis
    {
        unsigned char m_hiData;
        unsigned char m_loData;
    };

    template <typename CODEC>
    class DynamicStorage
    {
    public:
        typedef CODEC Node;
        hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
    };

    class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
    {
    };

    class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
    {
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        struct Slot
        {
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
        };

        struct NodeContext : public Slot
        {
            const Codec3Axis5* m_node;
        };

        hkAabb m_domain;
    };
}

// src: PDB 1.10.155 (classes, bases, members and layouts)
namespace hkcdDynamicTree
{
    struct AnisotropicMetric
    {
    };

    template <typename DATA>
    struct CodecRaw
    {
        hkAabb m_aabb;
        DATA m_parent;
        DATA m_children[2];
    };

    struct CodecRawUlong : public CodecRaw<unsigned __int64>
    {
    };

    template <int FLAGS, typename METRIC, typename CODEC>
    struct DynamicStorage : public METRIC
    {
        __forceinline DynamicStorage()
        {
        }

        __forceinline void releaseAll()
        {
            m_nodes.clearAndDeallocate();
            m_firstFree = 0;
        }

        hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
        unsigned __int64 m_firstFree;
    };

    template <typename CODEC>
    struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
    {
        __forceinline DefaultDynamicStorage()
        {
        }
    };

    struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
    {
        __forceinline DynamicStoragePtr()
        {
        }
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        __forceinline Tree()
        {
            clear();
        }

        __forceinline void clear()
        {
            releaseAll();
            m_root = 0;
            m_numLeaves = 0;
            m_path = 0;
        }

        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned __int64 m_root;
    };
}

// src: PDB 1.10.155 (class and layout)
class hknpCompressedMeshShapeCinfo
{
public:
    virtual ~hknpCompressedMeshShapeCinfo();
    virtual int getNumVertices() const = 0;
    virtual int getNumTriangles() const = 0;
    virtual void getVertex(int, hkVector4f&) const = 0;
    virtual void getIndices(int, int*) const = 0;
    virtual unsigned short getTriangleShapeTag(int) const;
    virtual int getNumConvexShapes() const = 0;
    virtual const struct hknpShapeInstance& getConvexShape(int) const = 0;
    virtual unsigned short getConvexShapeTag(int) const;
};

// src: PDB 1.10.155 (class, members and layouts)
namespace hknpCompressedMeshShapeInternals
{
    struct GeometryProvider
    {
        struct PrimitiveCache;

        int getNumVertices() const { return m_cInfo.getNumVertices(); }
        int getNumTriangles() const { return m_cInfo.getNumTriangles(); }
        void getVertex(int index, hkVector4f& vertexOut) const;

        const hknpCompressedMeshShapeCinfo& m_cInfo;
        hkArray<PrimitiveCache*, hkContainerHeapAllocator> m_primitiveCaches;
    };
}

// src: PDB 1.10.155 (namespace and class)
namespace hkGeometryUtils
{
    class IVertices
    {
    public:
        virtual ~IVertices();
        virtual int getNumVertices() const = 0;
        virtual void getVertex(int, hkVector4f&) const = 0;
        virtual bool isWeldingAllowed(int, int) const;
    };
}

// src: PDB 1.10.155 (classes, bases, members and layouts)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        enum Type { INVALID = 0, TRIANGLE = 1, QUAD = 2, CUSTOM = 3 };

        static __forceinline Type getType(int i0, int i1, int i2, int i3)
        {
            if (i3 == i2)
            {
                if (i2 == i1)
                    return CUSTOM;
                return TRIANGLE;
            }
            if (i0 == 0xde && i1 == 0xad && i2 == 0xde && i3 == 0xad)
                return INVALID;
            return QUAD;
        }

        __forceinline Type getType() const
        {
            return getType(m_indices[0], m_indices[1], m_indices[2], m_indices[3]);
        }

        __forceinline int getNumTriangles() const
        {
            return hkcdStaticMeshTreeBase_Primitive_g_typeToNumTriangles[getType()];
        }

        unsigned char m_indices[4];
        static const int g_typeToNumTriangles[4];
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        struct SharedVertices
        {
            unsigned int getFirstShared() const { return m_data >> 8; }
            unsigned int getFirstLocal() const { return (unsigned char)m_data; }

            unsigned int m_data;
        };

        struct Primitives
        {
            unsigned int getFirst() const { return m_data >> 8; }
            unsigned int getCount() const { return m_data & 0xff; }

            unsigned int m_data;
        };

        struct DataRuns
        {
            unsigned int getFirst() const { return m_data >> 8; }
            unsigned int getCount() const { return m_data & 0xff; }

            unsigned int m_data;
        };

        float m_codecParms[6];
        unsigned int m_firstPackedVertex;
        SharedVertices m_sharedVertices;
        Primitives m_primitives;
        DataRuns m_dataRuns;
        unsigned char m_numPackedVertices;
        unsigned char m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page;
        unsigned char m_flags;
        unsigned char m_layerData;
        unsigned char m_unusedData;
    };

    template <typename VALUETYPE>
    struct PrimitiveDataRunBase
    {
        VALUETYPE m_value;
        unsigned char m_index;
        unsigned char m_count;
    };

    struct CodecParameters
    {
        CodecParameters() { m_origin.setZero(); m_scale.setZero(); }
        void load(const float* const data)
        {
            m_origin.load<4, HK_IO_BYTE_ALIGNED>(data);
            m_scale.load<3, HK_IO_BYTE_ALIGNED>(data + 3);
            m_scale.zeroComponent<3>();
        }

        hkVector4f m_origin;
        hkVector4f m_scale;
    };

    struct BuildConfig
    {
        enum Vrp { VRP_EMBED_ADAPTIVE = 0, VRP_EMBED_GLOBAL = 1, VRP_EXTERN = 2 };
        enum Pbd { PBD_IGNORE = 0, PBD_MARK = 1, PBD_REMOVE = 2 };

        hkBool m_globalOptimizations;
        hkBool m_compactData;
        hkBool m_forceConvexQuads;
        hkBool m_preserveVertexOrder;
        hkBool m_vertexHasFlags;
        int m_balanceThreshold;
        Vrp m_vrp;
        Pbd m_pbd;
        int m_verbosity;
        hkBool m_weldVertices;
        float m_weldTolerance;
        float m_convexRadius;
        float m_degenerateTolerance;
        float m_maxCompressionError;
    };

    struct BuildMapping
    {
        hkArray<unsigned int, hkContainerHeapAllocator> m_triangleIndexToKey;
        hkArray<unsigned int, hkContainerHeapAllocator> m_customIndexToKey;
        hkArray<unsigned char, hkContainerHeapAllocator> m_triangleVertexRotations;
    };

    struct ExpandedPrimitiveKey
    {
        ExpandedPrimitiveKey(unsigned int key) { setPrimitiveKey(key); }
        ExpandedPrimitiveKey() {}
        void setPrimitiveKey(unsigned int key)
        {
            m_section = (int)(key >> 8);
            m_primitive = (int)((key >> 1) & 0x7f);
            m_triangle = (int)(key & 1);
        }
        unsigned int getPrimitiveKey() const { return (m_section << 8) | (m_primitive << 1) | m_triangle; }

        int m_section;
        int m_primitive;
        int m_triangle;
    };

    struct MemoryStatistics
    {
        int m_collisionSize;
        int m_geometrySize;
        int m_dataSize;
        int m_totalSize;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    unsigned int m_maxKeyValue;
    hkArray<Section, hkContainerHeapAllocator> m_sections;
    hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
    hkArray<unsigned short, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

// src: PDB 1.10.155 (class, base and layout)
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};

// src: PDB 1.10.155 (class and layout)
template <typename KEYTYPE, typename PLAYER, int NUMBITS0, int NUMBITS1>
struct hkcdStaticMeshTreeCommonConfig
{
};

// src: PC_PDB_2019 0x1416a2a20
namespace hkcdTriangleUtil
{
    unsigned int isDegenerate(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkSimdFloat32& tolerance);
}

// src: PDB 1.10.155 (classes, bases, members and layouts)
template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    struct EdgeBase
    {
        unsigned int m_t : 30;
        unsigned int m_s : 2;
    };

    struct Quad
    {
        Quad() {}
        unsigned int operator<(const Quad&) const;

        EdgeBase m_edges[2];
        float m_value;
    };

    struct SubTree
    {
        SubTree() {}
        SubTree(const struct DynamicTree&, unsigned __int64, int);

        unsigned __int64 m_node;
        int m_layer;
        int m_numLeaves;
        int m_numVertices;
    };

    struct DynamicTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>
    {
        DynamicTree() {}
        ~DynamicTree() {}
    };

    struct Decoder
    {
        __forceinline void initialize(const hkcdStaticMeshTree<CONFIG, DATARUN>* mesh)
        {
            m_mesh = mesh;
            m_section = 0;
            m_primitives = 0;
            m_packedVertices = 0;
            m_sharedVertices = 0;
            m_sharedVerticesIndex = 0;
            m_primitiveDataRuns = 0;
            m_firstSharedIndex = 0;
            m_sectionIndex = -1;
            m_nodeSectionIndex = -1;
        }

        __forceinline void setSection(int section, bool requireSectionTree = false)
        {
            if (section != m_sectionIndex || (requireSectionTree && m_nodeSectionIndex != section))
            {
                m_section = &m_mesh->m_sections[section];
                m_nodeSectionIndex = section;
                m_sectionIndex = section;
                m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
                m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((int)m_section->m_page << 16);
                m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
                m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
                m_firstSharedIndex = m_section->m_sharedVertices.getFirstLocal();
                m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
                m_packedParms.load(m_section->m_codecParms);
                m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
            }
        }

        void setSection(const hkcdStaticMeshTreeBase::Section*& section)
        {
            setSection((int)(section - m_mesh->m_sections.begin()), true);
        }

        __forceinline int getSection() const { return m_sectionIndex; }
        __forceinline int getPrimitiveTriangleCount(int primitiveIndex) const { return m_primitives[primitiveIndex].getNumTriangles(); }
        __forceinline unsigned int getPrimitiveKey(int primitive, int triangle) const { return (((unsigned int)m_sectionIndex) << 8) | (primitive << 1) | triangle; }

        hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
        hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
        const hkcdStaticMeshTree<CONFIG, DATARUN>* m_mesh;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const unsigned int* m_packedVertices;
        const unsigned __int64* m_sharedVertices;
        const unsigned short* m_sharedVerticesIndex;
        const DATARUN* m_primitiveDataRuns;
        int m_firstSharedIndex;
        int m_sectionIndex;
        int m_nodeSectionIndex;
    };

    struct Iterator : public Decoder
    {
        enum Action { ACTION_INVALID = 0, ACTION_NEXT_TRIANGLE = 1, ACTION_NEXT_PRIMITIVE = 2, ACTION_NEXT_SECTION = 3 };

        __forceinline Iterator(const hkcdStaticMeshTree<CONFIG, DATARUN>* mesh)
            : m_currentSection(0)
            , m_currentPrimitive(0)
            , m_currentTriangle(0)
            , m_valid(false)
        {
            initialize(mesh);
            if (mesh->m_sections.getSize() != 0)
            {
                m_valid = true;
                setSection(0, false);
            }
        }

        __forceinline hkBool isValid() const { return m_valid; }
        __forceinline unsigned int getKey() const { return getPrimitiveKey(m_currentPrimitive, m_currentTriangle); }

        __forceinline Action nextTriangle()
        {
            if (++m_currentTriangle < getPrimitiveTriangleCount(m_currentPrimitive))
                return ACTION_NEXT_TRIANGLE;
            m_currentTriangle = 0;
            if (++m_currentPrimitive < (int)m_section->m_primitives.getCount())
                return ACTION_NEXT_PRIMITIVE;
            m_currentPrimitive = 0;
            if (++m_currentSection >= m_mesh->m_sections.getSize())
            {
                m_currentSection = -1;
                m_valid = false;
                return ACTION_INVALID;
            }
            setSection(m_currentSection, true);
            return ACTION_NEXT_SECTION;
        }

        __forceinline hkBool nextPrimitive()
        {
            while (nextTriangle() == ACTION_NEXT_TRIANGLE && m_valid)
            {
            }
            return m_valid;
        }

        int m_currentSection;
        int m_currentPrimitive;
        int m_currentTriangle;
        hkBool m_valid;
    };

    template <typename PROVIDER>
    struct BuildGeometryProvider : public hkGeometryUtils::IVertices
    {
        __forceinline BuildGeometryProvider(const PROVIDER& provider) : m_provider(provider)
        {
            m_vMap.setSize(provider.getNumVertices());
            for (int i = 0; i < m_vMap.getSize(); ++i)
                m_vMap[i] = i;
            m_validTriangles.resize(0, provider.getNumTriangles());
            m_validTriangles.assignAll(1);
        }

        virtual ~BuildGeometryProvider();
        int getNumVertices() const { return m_provider.getNumVertices(); }
        void getVertex(int index, hkVector4f& vertexOut) const { m_provider.getVertex(index, vertexOut); }
        int isValid(int index) const { return m_validTriangles.get(index); }
        void clrValid(int index) { m_validTriangles.clear(index); }

        const PROVIDER& m_provider;
        hkArray<int, hkContainerHeapAllocator> m_vMap;
        hkBitField m_validTriangles;
    };

    struct Utilities
    {
        struct QuantizersInfos
        {
            QuantizersInfos() : m_numTags(0)
            {
                for (int i = 0; i < 3; ++i)
                {
                    m_count[i] = 0;
                    m_size[i] = 0;
                }
            }

            int m_size[3];
            int m_count[3];
            int m_numTags;
        };

        template <typename PROVIDER>
        static bool buildStep12(const hkcdStaticMeshTreeBase::BuildConfig& config, PROVIDER& provider, hkcdStaticMeshTreeBase::BuildMapping& mapping, hkArray<Quad, hkContainerHeapAllocator>& quads, hkArray<SubTree, hkContainerHeapAllocator>& roots, DynamicTree& masterTree);
        template <typename PROVIDER>
        static bool buildStep3(const hkcdStaticMeshTreeBase::BuildConfig& config, QuantizersInfos& qInfos, PROVIDER& provider, hkcdStaticMeshTreeBase::BuildMapping& mapping, hkArray<Quad, hkContainerHeapAllocator>& quads, hkArray<SubTree, hkContainerHeapAllocator>& roots, DynamicTree& masterTree, hkcdStaticMeshTree<CONFIG, DATARUN>& mesh);
    };

    template <typename PROVIDER>
    bool build(const hkcdStaticMeshTreeBase::BuildConfig& baseConfig, const PROVIDER& baseProvider, hkcdStaticMeshTreeBase::BuildMapping& mapping);

    void clear();
    unsigned int getFirstKey() const
    {
        if (m_sections.getSize() == 0)
            return 0xffffffff;
        return 0;
    }
    unsigned int getNextKey(unsigned int primitiveKey) const
    {
        hkcdStaticMeshTreeBase::ExpandedPrimitiveKey expKey(primitiveKey);
        const hkcdStaticMeshTreeBase::Section& sec = m_sections[expKey.m_section];
        const hkcdStaticMeshTreeBase::Primitive& prim = m_primitives[sec.m_primitives.getFirst() + expKey.m_primitive];
        if (expKey.m_triangle < prim.getNumTriangles() - 1)
        {
            ++expKey.m_triangle;
            return expKey.m_section >= 0 ? expKey.getPrimitiveKey() : 0xffffffff;
        }
        expKey.m_triangle = 0;
        if (++expKey.m_primitive < (int)sec.m_primitives.getCount())
            return expKey.m_section >= 0 ? expKey.getPrimitiveKey() : 0xffffffff;
        expKey.m_primitive = 0;
        if (++expKey.m_section < m_sections.getSize())
            return expKey.m_section >= 0 ? expKey.getPrimitiveKey() : 0xffffffff;
        return 0xffffffff;
    }
    void getTriangleVertices(unsigned int primitiveKey, hkVector4f* verticesOut) const;
    int getQuadVertices(unsigned int primitiveKey, hkVector4f* verticesOut) const;
    int getMemoryFootPrint(hkcdStaticMeshTreeBase::MemoryStatistics& stats) const
    {
        stats.m_collisionSize = m_nodes.getSize() * sizeof(hkcdStaticTree::Codec3Axis5);
        for (int i = 0; i < m_sections.getSize(); ++i)
            stats.m_collisionSize += m_sections[i].m_nodes.getSize() * sizeof(hkcdStaticTree::Codec3Axis4);
        stats.m_geometrySize = sizeof(*this);
        stats.m_geometrySize += m_sections.getSize() * sizeof(hkcdStaticMeshTreeBase::Section);
        stats.m_geometrySize += m_primitives.getSize() * sizeof(hkcdStaticMeshTreeBase::Primitive);
        stats.m_geometrySize += m_packedVertices.getSize() * sizeof(unsigned int);
        stats.m_geometrySize += m_sharedVertices.getSize() * sizeof(unsigned __int64);
        stats.m_geometrySize += m_sharedVerticesIndex.getSize() * sizeof(unsigned short);
        stats.m_dataSize = m_primitiveDataRuns.getSize() * sizeof(DATARUN);
        stats.m_totalSize = stats.m_collisionSize + stats.m_geometrySize + stats.m_dataSize;
        return stats.m_totalSize;
    }

    hkArray<unsigned int, hkContainerHeapAllocator> m_packedVertices;
    hkArray<unsigned __int64, hkContainerHeapAllocator> m_sharedVertices;
    hkArray<DATARUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

// src: PC_PDB_2019 0x14158a6e0
template <>
template <>
bool hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::build<hknpCompressedMeshShapeInternals::GeometryProvider>(const hkcdStaticMeshTreeBase::BuildConfig& baseConfig, const hknpCompressedMeshShapeInternals::GeometryProvider& baseProvider, hkcdStaticMeshTreeBase::BuildMapping& mapping)
{
    typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> MeshTree;
    typedef MeshTree::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider> BuildProvider;
    typedef MeshTree::Utilities::QuantizersInfos QuantizersInfos;

    BuildProvider provider(baseProvider);
    hkcdStaticMeshTreeBase::BuildConfig config = baseConfig;
    QuantizersInfos qInfos;

    for (;;)
    {
        clear();
        bool rebuild = false;
        {
            hkArray<MeshTree::Quad, hkContainerHeapAllocator> quads;
            MeshTree::DynamicTree masterTree;
            hkArray<MeshTree::SubTree, hkContainerHeapAllocator> roots;
            if (!MeshTree::Utilities::buildStep12<BuildProvider>(config, provider, mapping, quads, roots, masterTree))
                return false;
            if (!MeshTree::Utilities::buildStep3<BuildProvider>(config, qInfos, provider, mapping, quads, roots, masterTree, *this))
                return false;
        }

        m_numPrimitiveKeys = 0;
        for (int i = 0; i < m_primitives.getSize(); ++i)
            m_numPrimitiveKeys += m_primitives[i].getType() == hkcdStaticMeshTreeBase::Primitive::QUAD ? 2 : 1;

        unsigned int maxKey = 0;
        for (unsigned int key = getFirstKey(); key != 0xffffffff; key = getNextKey(key))
        {
            maxKey = hkMath::max2(key, maxKey);
        }
        m_maxKeyValue = maxKey;

        m_bitsPerKey = 0;
        {
            unsigned int key = maxKey + 1;
            while (key != 0)
            {
                ++m_bitsPerKey;
                key >>= 1;
            }
        }
        m_bitsPerKey = (m_bitsPerKey == 0 && m_numPrimitiveKeys != 0) ? 1 : m_bitsPerKey;

        if (config.m_vrp != hkcdStaticMeshTreeBase::BuildConfig::VRP_EXTERN)
        {
            hkSimdFloat32 tolerance;
            tolerance.setFromFloat(config.m_degenerateTolerance);
            int numDegenerated = 0;

            switch (config.m_pbd)
            {
            case hkcdStaticMeshTreeBase::BuildConfig::PBD_MARK:
            {
                for (MeshTree::Iterator iterator(this); iterator.isValid(); iterator.nextPrimitive())
                {
                    const unsigned int key = iterator.getKey();
                    hkcdStaticMeshTreeBase::ExpandedPrimitiveKey expKey(key);
                    hkcdStaticMeshTreeBase::Primitive& primitive = const_cast<hkcdStaticMeshTreeBase::Primitive&>(m_primitives[m_sections[expKey.m_section].m_primitives.getFirst() + expKey.m_primitive]);
                    const int numTriangles = primitive.getNumTriangles();
                    if (numTriangles != 0)
                    {
                        hkVector4f vertices[4];
                        getQuadVertices(key, vertices);
                        if (numTriangles > 1 && hkcdTriangleUtil::isDegenerate(vertices[0], vertices[2], vertices[3], tolerance))
                        {
                            primitive.m_indices[3] = primitive.m_indices[2];
                            ++numDegenerated;
                            const int index = mapping.m_triangleIndexToKey.indexOf(key + 1);
                            mapping.m_triangleIndexToKey[index] = 0xffffffff;
                        }
                        if (hkcdTriangleUtil::isDegenerate(vertices[0], vertices[1], vertices[2], tolerance))
                        {
                            if (primitive.m_indices[2] == primitive.m_indices[3])
                            {
                                *reinterpret_cast<unsigned int*>(primitive.m_indices) = 0xaddeadde;
                            }
                            else
                            {
                                primitive.m_indices[1] = primitive.m_indices[2];
                                primitive.m_indices[2] = primitive.m_indices[3];
                            }
                            ++numDegenerated;
                            const int index = mapping.m_triangleIndexToKey.indexOf(key);
                            mapping.m_triangleIndexToKey[index] = 0xffffffff;
                        }
                    }
                }
                if ((config.m_verbosity & 1) != 0 && numDegenerated != 0)
                {
                    char reportBuf[512];
                    {
                        hkErrStream ostr(reportBuf, sizeof(reportBuf));
                        ostr << "Found " << numDegenerated << " degenerated triangle(s) after build, marking them as invalid.";
                        hkError::messageReport(0, reportBuf, 0, 0);
                    }
                }
            }
            break;
            case hkcdStaticMeshTreeBase::BuildConfig::PBD_REMOVE:
            {
                for (MeshTree::Iterator iterator(this); iterator.isValid(); iterator.nextTriangle())
                {
                    const unsigned int key = iterator.getKey();
                    hkcdStaticMeshTreeBase::ExpandedPrimitiveKey expKey(key);
                    const int numTriangles = m_primitives[m_sections[expKey.m_section].m_primitives.getFirst() + expKey.m_primitive].getNumTriangles();
                    if (numTriangles != 0)
                    {
                        const int index = mapping.m_triangleIndexToKey.indexOf(key);
                        if (provider.isValid(index))
                        {
                            hkVector4f vertices[3];
                            getTriangleVertices(key, vertices);
                            if (hkcdTriangleUtil::isDegenerate(vertices[0], vertices[1], vertices[2], tolerance))
                            {
                                provider.clrValid(index);
                                ++numDegenerated;
                            }
                        }
                    }
                }
                if (numDegenerated != 0)
                {
                    config.m_weldVertices = false;
                    if (config.m_verbosity & 1)
                    {
                        char reportBuf[512];
                        {
                            hkErrStream ostr(reportBuf, sizeof(reportBuf));
                            ostr << "Found " << numDegenerated << " degenerated triangle(s) after build, rebuilding.";
                            hkError::messageReport(0, reportBuf, 0, 0);
                        }
                    }
                    rebuild = true;
                }
            }
            break;
            }
        }
        if (!rebuild)
            break;
    }

    if (config.m_verbosity & 2)
    {
        char reportBuf[512];
        {
            hkErrStream ostr(reportBuf, sizeof(reportBuf));
            ostr << "==== Statistics for " << static_cast<const void*>(this) << " =====\n";
            hkError::messageReport(0, reportBuf, 0, 0);
        }

        hkcdStaticMeshTreeBase::MemoryStatistics stats;
        getMemoryFootPrint(stats);

        hkStringBuf text;
        text.appendPrintf("Total size: %d Kb\n", (stats.m_totalSize + 0x200) >> 10);
        text.appendPrintf("Collision: %d (%d%%)\n", stats.m_collisionSize, (stats.m_collisionSize * 100 + 50) / stats.m_totalSize);
        text.appendPrintf("Geometry: %d (%d%%)\n", stats.m_geometrySize, (stats.m_geometrySize * 100 + 50) / stats.m_totalSize);
        text.appendPrintf("Data: %d (%d%%)\n", stats.m_dataSize, (stats.m_dataSize * 100 + 50) / stats.m_totalSize);

        int csum = hkMath::max2(1, qInfos.m_count[0] + qInfos.m_count[1] + qInfos.m_count[2]);
        text.appendPrintf("Compression 'CM_GLOBAL' : %d (%d%%)\n", qInfos.m_count[0], (qInfos.m_count[0] * 100 + 50) / csum);
        text.appendPrintf("Compression 'CM_LOCAL_4' : %d (%d%%)\n", qInfos.m_count[1], (qInfos.m_count[1] * 100 + 50) / csum);
        text.appendPrintf("Compression 'CM_LOCAL_2' : %d (%d%%)\n", qInfos.m_count[2], (qInfos.m_count[2] * 100 + 50) / csum);
        text.appendPrintf("Tags: %d (%d bytes)\n", qInfos.m_numTags, qInfos.m_numTags * sizeof(unsigned short));

        {
            hkErrStream ostr(reportBuf, sizeof(reportBuf));
            ostr << "" << text.cString();
            hkError::messageReport(0, reportBuf, 0, 0);
        }
        text.clear();

        int minLeavesPerSection = 256;
        int maxLeavesPerSection = 0;
        int avgLeavesPerSection = 0;
        if (m_sections.getSize() != 0)
        {
            for (int i = 0; i < m_sections.getSize(); ++i)
            {
                const int numLeaves = (m_sections[i].m_nodes.getSize() + 1) >> 1;
                minLeavesPerSection = hkMath::min2(minLeavesPerSection, numLeaves);
                maxLeavesPerSection = hkMath::max2(maxLeavesPerSection, numLeaves);
                avgLeavesPerSection += numLeaves;
            }
            avgLeavesPerSection /= m_sections.getSize();
        }

        text.appendPrintf("Number of pages: %u\n", (unsigned int)(m_sections.back().m_page + 1));
        text.appendPrintf("Number of sections: %d\n", m_sections.getSize());
        text.appendPrintf("Number of primitives: %d\n", m_primitives.getSize());
        text.appendPrintf("Number of shared indices: %d\n", m_sharedVerticesIndex.getSize());
        text.appendPrintf("Number of shared vertices: %d\n", m_sharedVertices.getSize());
        text.appendPrintf("Number of packed vertices: %d\n", m_packedVertices.getSize());
        text.appendPrintf("Number of data-runs: %d\n", m_primitiveDataRuns.getSize());
        text.appendPrintf("Number of keys: %d\n", m_numPrimitiveKeys);
        text.appendPrintf("Min. keys per section: %d\n", minLeavesPerSection);
        text.appendPrintf("Max. keys per section: %d\n", maxLeavesPerSection);
        text.appendPrintf("Avg. keys per section: %d\n", avgLeavesPerSection);
        text.appendPrintf("Data to primitive ratio: %f\n", (double)((float)m_primitiveDataRuns.getSize() / (float)m_primitives.getSize()));
        text.appendPrintf("Bits per key: %d\n", m_bitsPerKey);
        text.appendPrintf("Max key value: %u\n", m_maxKeyValue);

        {
            hkErrStream ostr(reportBuf, sizeof(reportBuf));
            ostr << "" << text.cString();
            hkError::messageReport(0, reportBuf, 0, 0);
        }
        text.clear();

        int totalPrims = m_primitives.getSize();
        int numInvalids = 0;
        int numQuads = 0;
        int numTris = 0;
        int numCustoms = 0;
        for (int i = 0; i < totalPrims; ++i)
        {
            switch (m_primitives[i].getType())
            {
            case hkcdStaticMeshTreeBase::Primitive::INVALID:
                ++numInvalids;
                break;
            case hkcdStaticMeshTreeBase::Primitive::TRIANGLE:
                ++numTris;
                break;
            case hkcdStaticMeshTreeBase::Primitive::QUAD:
                ++numQuads;
                break;
            case hkcdStaticMeshTreeBase::Primitive::CUSTOM:
                ++numCustoms;
                break;
            }
        }
        text.appendPrintf("Quads: %d(%d%%) Triangles: %d(%d%%) Customs: %d(%d%%) Invalids: %d(%d%%)\n",
            numQuads, (numQuads * 100 + 50) / totalPrims,
            numTris, (numTris * 100 + 50) / totalPrims,
            numCustoms, (numCustoms * 100 + 50) / totalPrims,
            numInvalids, (numInvalids * 100 + 50) / totalPrims);

        {
            hkErrStream ostr(reportBuf, sizeof(reportBuf));
            ostr << "" << text.cString();
            hkError::messageReport(0, reportBuf, 0, 0);
        }
        text.clear();

        {
            hkErrStream ostr(reportBuf, sizeof(reportBuf));
            ostr << "=====================";
            hkError::messageReport(0, reportBuf, 0, 0);
        }
    }

    return true;
}
}   // namespace ns_hkcdStaticMeshTree_build
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x14158b7b0  Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtreebuilder.inl:1318
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdStaticMeshTreeBase_Connectivity_build_hknpCompressedMeshShapeTree {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Q14: private stand-ins for the static mesh tree types the shared headers lack (layouts from the debug-info sizes).
namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_x;
		hkUint8 m_y;
		hkUint8 m_z;
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		hkUint8 m_data;
	};

	struct Codec3Axis5 : public Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
	};

	template <typename CodecType>
	class DynamicStorage
	{
	public:
		hkArray<CodecType, hkContainerHeapAllocator> m_nodes;
	};

	template <typename StorageType>
	class Tree : public StorageType
	{
	public:
		hkAabb m_domain;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree< hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5> >
{
	struct Primitive
	{
		enum Type
		{
			INVALID = 0,
			TRIANGLE = 1,
			QUAD = 2,
			CUSTOM = 3,
			NUM_TYPES = 4
		};

		// Q14: stand-in body of the library's primitive type query.
		Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	struct ExpandedPrimitiveKey
	{
		// Q14: stand-in body of the library's key decoder.
		ExpandedPrimitiveKey(hkUint32 primitiveKey)
		{
			m_section = primitiveKey >> 8;
			m_primitive = (primitiveKey >> 1) & 0x7f;
			m_triangle = primitiveKey & 1;
		}

		int m_section;
		int m_primitive;
		int m_triangle;
	};

	struct Section : public hkcdStaticTree::Tree< hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4> >
	{
		struct SharedVertices
		{
			hkUint32 m_data;
		};

		struct Primitives
		{
			// Q14: stand-in accessors of the packed primitive range (count in the low byte, first index above it).
			int getCount() const { return m_data & 0xff; }
			hkUint64 getFirst() const { return static_cast<hkUint64>(m_data) >> 8; }
			const Primitive* begin(const Primitive* base) const { return base + getFirst(); }
			hkUint32 m_data;
		};

		struct DataRuns
		{
			hkUint32 m_data;
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	struct Links
	{
		// Q14: stand-in for the link validity test (both top bits set marks an open edge).
		static bool isValid(hkUint32 link) { return (link & 0xc0000000) != 0xc0000000; }

		hkUint32 m_links[3];
	};

	struct Connectivity
	{
		struct SectionHeader
		{
			hkUint32 m_baseLocal;
			int m_baseGlobal;
		};

		void reset();

		template <typename MESH>
		void build(const MESH& mesh);

		hkArray<SectionHeader, hkContainerHeapAllocator> m_headers;
		hkArray<hkUint8, hkContainerHeapAllocator> m_localLinks;
		hkArray<hkUint32, hkContainerHeapAllocator> m_globalLinks;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkUint32 m_keyRangePadding;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

template <typename KeyType, typename PackedType, int NumBitsX, int NumBitsY>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	// Q14: stand-in body of the tree's primitive type lookup.
	Primitive::Type getPrimitiveType(hkUint32 primitiveKey) const
	{
		const ExpandedPrimitiveKey expKey(primitiveKey);
		const Primitive* primitives = 0;
		if (expKey.m_section != -1)
		{
			primitives = m_sections[expKey.m_section].m_primitives.begin(m_primitives.begin());
		}
		return primitives[expKey.m_primitive].getType();
	}

	void computeConnectivity(hkArray<Links, hkContainerHeapAllocator>& links) const;

	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DataRunType, hkContainerHeapAllocator> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

// src: PC_PDB_2019 0x14158b7b0
template <>
void hkcdStaticMeshTreeBase::Connectivity::build<hknpCompressedMeshShapeTree>(const hknpCompressedMeshShapeTree& mesh)
{
	hkArray<Links, hkContainerHeapAllocator> links;
	mesh.computeConnectivity(links);

	reset();

	m_headers.setSize(mesh.m_sections.getSize());
	for (hkUint32 sectionIndex = 0; sectionIndex < (hkUint32)mesh.m_sections.getSize(); ++sectionIndex)
	{
		const hkUint32 numPrimitives = mesh.m_sections[sectionIndex].m_primitives.getCount();
		SectionHeader& sectionHeader = m_headers[sectionIndex];
		sectionHeader.m_baseLocal = m_localLinks.getSize();
		sectionHeader.m_baseGlobal = m_globalLinks.getSize();

		hkUint8* lnks = m_localLinks.expandBy(numPrimitives * 5);

		for (hkUint32 primitiveIndex = 0; primitiveIndex < numPrimitives; ++primitiveIndex)
		{
			const hkUint32 pKey = ((sectionIndex << 7) | primitiveIndex) << 1;
			hkUint8* edge = lnks + primitiveIndex * 5;
			// Q14: the neighbour edge byte is named once and used for its reset and for each update.
			hkUint8& edgeBits = edge[4];
			edge[0] = edge[1] = edge[2] = edge[3] = 0xff;
			edgeBits = 0;

			Primitive::Type type0;
			{
				const ExpandedPrimitiveKey expKeyA(pKey);
				const Primitive* primitivesA = 0;
				if (expKeyA.m_section != -1)
				{
					const Section* __restrict sectionA = &mesh.m_sections[expKeyA.m_section];
					primitivesA = mesh.m_primitives.begin() + sectionA->m_primitives.getFirst();
				}
				type0 = primitivesA[expKeyA.m_primitive].getType();
			}
			switch (type0)
			{
			case Primitive::TRIANGLE:
			case Primitive::QUAD:
				{
				const int lut[2][8] = { { 0, 0, 0, 1, 0, 2, -1, -1 }, { 0, 0, 0, 1, 1, 1, 1, 2 } };
				int type;
				{
					const ExpandedPrimitiveKey expKeyB(pKey);
					const Primitive* primitivesB = 0;
					if (expKeyB.m_section != -1)
					{
						const Section* __restrict sectionB = &mesh.m_sections[expKeyB.m_section];
						primitivesB = mesh.m_primitives.begin() + sectionB->m_primitives.getFirst();
					}
					type = primitivesB[expKeyB.m_primitive].getType() == Primitive::QUAD ? 1 : 0;
				}
				const Links* lnkPtrs[2] = { &links[pKey], type ? &links[pKey | 1] : 0 };

				for (int j = 0; j < 4; ++j)
				{
					if (lut[type][j * 2] == -1)
					{
						break;
					}

					// Q14: the link is read through a reference so the validity tests read it again after the byte stores.
					const hkUint32& link = lnkPtrs[lut[type][j * 2]]->m_links[lut[type][j * 2 + 1]];
					const hkUint32 nKey = link;
					const hkUint32 globalKey = nKey & 0x3fffffff;
					const hkUint32 edgeIndex = nKey >> 30;
					const ExpandedPrimitiveKey edgeExpKey(globalKey);

					if (edgeIndex != 3)
					{
						hkUint8 bits;
						Primitive::Type type3;
						{
							const ExpandedPrimitiveKey expKeyC(nKey & 0x3fffffff);
							const Primitive* primitivesC = 0;
							if (expKeyC.m_section != -1)
							{
								const Section* __restrict sectionC = &mesh.m_sections[expKeyC.m_section];
								primitivesC = mesh.m_primitives.begin() + sectionC->m_primitives.getFirst();
							}
							type3 = primitivesC[expKeyC.m_primitive].getType();
						}
						if (type3 == Primitive::TRIANGLE)
						{
							bits = hkUint8(edgeIndex & 3);
						}
						else
						{
							// Q14: the quad half is built in place in the result byte.
							bits = hkUint8((nKey & 1) << 1);
							if (bits)
							{
								bits |= hkUint8((edgeIndex - 1) & 1);
							}
							else
							{
								bits = hkUint8(edgeIndex & 1);
							}
						}
						edgeBits |= bits << (j * 2);
					}

					if (edgeExpKey.m_section == (int)sectionIndex && Links::isValid(link))
					{
						edge[j] = hkUint8(edgeExpKey.m_primitive);
					}
					else
					{
						const hkUint32 globalIndex = Links::isValid(link) ? (link & 0x3fffffff) : 0xffffffff;
						int index = -1;
						for (int k = sectionHeader.m_baseGlobal; k < m_globalLinks.getSize(); ++k)
						{
							if (m_globalLinks[k] == globalIndex)
							{
								index = k;
								break;
							}
						}
						if (index == -1)
						{
							index = m_globalLinks.getSize();
							m_globalLinks.pushBack(globalIndex);
						}
						edge[j] = hkUint8(index - sectionHeader.m_baseGlobal) | 0x80;
					}
				}
				}
				break;
			default:
				break;
			}
		}

		if (m_globalLinks.getSize() - sectionHeader.m_baseGlobal > 127)
		{
			m_globalLinks.setSize(sectionHeader.m_baseGlobal);
			sectionHeader.m_baseGlobal = (sectionHeader.m_baseGlobal << 1) | 1;
			for (hkUint32 primitiveIndex = 0; primitiveIndex < numPrimitives; ++primitiveIndex)
			{
				const hkUint32 pKey = ((sectionIndex << 7) | primitiveIndex) << 1;
				hkUint32* globals = m_globalLinks.expandBy(4);
				hkUint8* edge = lnks + primitiveIndex * 5;
				edge[0] = edge[1] = edge[2] = edge[3] = 0;
				edge[4] = 0;
				globals[0] = globals[1] = globals[2] = globals[3] = 0xffffffff;

				const ExpandedPrimitiveKey expKey4(pKey);
				const Primitive* primitives4 = 0;
				if (expKey4.m_section != -1)
				{
					const Section* __restrict section4 = &mesh.m_sections[expKey4.m_section];
					primitives4 = mesh.m_primitives.begin() + section4->m_primitives.getFirst();
				}
				switch (primitives4[expKey4.m_primitive].getType())
				{
				case Primitive::TRIANGLE:
					{
						edge[3] = 0xff;
						hkUint32 nKey = links[pKey].m_links[0];
						if (Links::isValid(nKey)) globals[0] = (nKey << 2) | (nKey >> 30);
						nKey = links[pKey].m_links[1];
						if (Links::isValid(nKey)) globals[1] = (nKey << 2) | (nKey >> 30);
						nKey = links[pKey].m_links[2];
						if (Links::isValid(nKey)) globals[2] = (nKey << 2) | (nKey >> 30);
					}
					break;
				case Primitive::QUAD:
					{
						// Q14: the second triangle's key is named before the first loads.
						const hkUint32 pKey1 = pKey | 1;
						hkUint32 nKey = links[pKey].m_links[0];
						if (Links::isValid(nKey)) globals[0] = (nKey << 2) | (nKey >> 30);
						nKey = links[pKey].m_links[1];
						if (Links::isValid(nKey)) globals[1] = (nKey << 2) | (nKey >> 30);
						nKey = links[pKey1].m_links[1];
						if (Links::isValid(nKey)) globals[2] = (nKey << 2) | (nKey >> 30);
						nKey = links[pKey1].m_links[2];
						if (Links::isValid(nKey)) globals[3] = (nKey << 2) | (nKey >> 30);
					}
					break;
				default:
					break;
				}
			}
		}
		else
		{
			sectionHeader.m_baseGlobal <<= 1;
		}
	}

	m_headers.optimizeCapacity(0, true);
	m_localLinks.optimizeCapacity(0, true);
	m_globalLinks.optimizeCapacity(0, true);
}
}   // namespace ns_hkcdStaticMeshTreeBase_Connectivity_build_hknpCompressedMeshShapeTree
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141597dd0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:433
namespace ns_hkcdTreeQueries_closest_hknpCompressedMeshShapeTree {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int elemSize);
};


struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {};
    __forceinline hkMemoryAllocator& get() const;
};

extern "C" hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get() const
{
    return hkContainerHeapAllocator_s_alloc;
}


template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    __forceinline hkArray() : hkArrayBase<T>() {}
    __forceinline ~hkArray()
    {
        int capFlags = this->m_capacityAndFlags;
        this->m_size = 0;
        if (capFlags >= 0) {
            Allocator().get().bufFree(this->m_data, (capFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
    }
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    T* m_localMemory;
    int m_initialCapacity;

    __forceinline explicit hkLocalArray(int capacity)
        : hkArray<T, hkContainerHeapAllocator>(), m_initialCapacity(capacity)
    {
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int bytes = (capacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* mem = static_cast<T*>(alloc->fastBlockAlloc(bytes));
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | static_cast<int>(0x80000000u);
    }

    __forceinline ~hkLocalArray()
    {
        T* localMem = m_localMemory;
        if (localMem == this->m_data) {
            this->m_size = 0;
        }
        int bytes = (m_initialCapacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        alloc->fastBlockFree(localMem, bytes);
    }
};




namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() : m_stack(N) {}
        __forceinline ~Dynamic() {}
    };
}

namespace hkcdStaticTree { class DynamicStorage5 {}; template <class S> struct Tree { struct Slot { hkVector4f m_vecs[3]; }; }; }
struct hknpCompressedMeshShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> { typedef Slot NodeHandle; };
struct hknpCompressedMeshShapeInternals { struct GetClosestPointsToConvexQueryUnscaled {}; };

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct ClosestFromAabbWrapper {
        QUERY* m_query;
        hkAabb m_aabb;
        hkVector4f m_center;
        hkVector4f m_halfExtents;
        hkSimdFloat32 m_bestDistanceSquared;
        uint32_t m_hasHit;

        __forceinline ClosestFromAabbWrapper(const hkAabb& aabb, QUERY& query, const hkSimdFloat32& initDistSq)
            : m_query(&query), m_hasHit(0)
        {
            aabb.getCenter(m_center);
            aabb.getHalfExtents(m_halfExtents);
            m_aabb = aabb;
            m_bestDistanceSquared = initDistSq;
        }
    };

    template <class TREE, class STACK_INST, class WRAPPER>
    static void unary(const TREE& tree, STACK_INST& stack, WRAPPER& wrapper);

    template <class TREE, class WRAPPER>
    static __forceinline void unary(const TREE& tree, WRAPPER& wrapper)
    {
        STACK<STACK_SIZE, typename TREE::NodeHandle> stack;
        unary(tree, stack, wrapper);
    }

    template <class TREE, class QUERY>
    static hkSimdFloat32 closest(
        const TREE& tree,
        const hkAabb& aabb,
        QUERY& query,
        const hkSimdFloat32& initialDistanceSquared);
};

// src: PC_PDB_2019 0x141597dd0
template <>
template <>
hkSimdFloat32 hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest<
    hknpCompressedMeshShapeTree,
    hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled >(
    const hknpCompressedMeshShapeTree& tree,
    const hkAabb& aabb,
    hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled& query,
    const hkSimdFloat32& initialDistanceSquared)
{
    ClosestFromAabbWrapper<hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled > masterQuery(aabb, query, initialDistanceSquared);
    unary(tree, masterQuery);
    return masterQuery.m_bestDistanceSquared;
}
}   // namespace ns_hkcdTreeQueries_closest_hknpCompressedMeshShapeTree

// @f4 0x1415c3590  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkcdTreeQueries_unary_hkcdStaticMeshTreeBase_AabbCastWrapperExternal_ShapeCastQueryUnscaled {
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1
#define HKVOLATILE_SPECIAL_MEMBERS 1

extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
public:
	__forceinline void assign(const hkVector4f& v) { m_quad = v.m_quad; }
	__forceinline hkcdVertex& operator=(const hkVector4f& v) { assign(v); return *this; }
};

template <typename T>
class hkRelArray
{
public:
	__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
	__forceinline int getSize() const { return m_size; }
	__forceinline void _setSize(int size) { m_size = hkUint16(size); }
	__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

	hkUint16 m_size;
	hkUint16 m_offset;
};

template <typename ElementType>
class hkLocalArray : public hkArray<ElementType, hkContainerHeapAllocator>
{
public:
	ElementType* m_localMemory;
	int m_initialCapacity;
};

namespace hkcdStaticTree
{
struct Codec3Axis
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

	hkUint8 m_xyz[3];

	static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);
	static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& childA, const Codec3Axis& childB, hkAabb& aabbOutA, hkAabb& aabbOutB)
	{
		hkVector4f extent;
		extent.setSub(parent.m_max, parent.m_min);
		extent.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

		hkIntVector bits0, bits1;
		bits0.load<1>(reinterpret_cast<const hkUint32*>(&childA));
		bits0.setSplit8To32(bits0);
		bits1.load<1>(reinterpret_cast<const hkUint32*>(&childB));
		bits1.setSplit8To32(bits1);

		hkIntVector iminA; iminA.setShiftRight32<4>(bits0);
		hkIntVector iminB; iminB.setShiftRight32<4>(bits1);
		hkIntVector imaxA; imaxA.setAnd(bits0, hkcdStaticTree_Codec3Axis_v_mask);
		hkIntVector imaxB; imaxB.setAnd(bits1, hkcdStaticTree_Codec3Axis_v_mask);

		hkVector4f minA; iminA.convertS32ToF32(minA); minA.mul(minA);
		hkVector4f maxA; imaxA.convertS32ToF32(maxA); maxA.mul(maxA);
		hkVector4f minB; iminB.convertS32ToF32(minB); minB.mul(minB);
		hkVector4f maxB; imaxB.convertS32ToF32(maxB); maxB.mul(maxB);

		aabbOutA.m_min.setAddMul(parent.m_min, extent, minA);
		aabbOutA.m_max.setSubMul(parent.m_max, extent, maxA);
		aabbOutB.m_min.setAddMul(parent.m_min, extent, minB);
		aabbOutB.m_max.setSubMul(parent.m_max, extent, maxB);
	}
};

struct Codec3Axis4 : Codec3Axis
{
	hkUint8 m_data;

	__forceinline hkUint32 isInternal() const { return m_data & 1; }
	__forceinline int getDelta() const { return m_data & 0xfe; }
	__forceinline int getData() const { return m_data >> 1; }
};

struct Codec3Axis5 : Codec3Axis
{
	hkUint8 m_hiData;
	hkUint8 m_loData;
};

template <typename CodecType>
struct DynamicStorage
{
	typedef CodecType Codec;

	hkArray<CodecType, hkContainerHeapAllocator> m_nodes;

	__forceinline int getNumNodes() const { return m_nodes.getSize(); }
	__forceinline const CodecType* getNode(int index, bool useCache = true) const { (void)useCache; return &m_nodes[index]; }
};

class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
{
};

class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
{
};

template <typename StorageType>
class Tree : public StorageType
{
public:
	typedef typename StorageType::Codec Codec;

	struct Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		hkAabb m_aabb;
		hkPadSpu<int> m_index;

		__forceinline Slot() {}
		__forceinline const Slot& operator=(const Slot& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			return *this;
		}
	};

	struct NodeContext : Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		const Codec* m_node;

		__forceinline NodeContext() {}
		__forceinline const NodeContext& operator=(const NodeContext& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			m_node = s.m_node;
			return *this;
		}
		__forceinline const Codec* operator->() const { return m_node; }
	};

	hkAabb m_domain;

	__forceinline bool isEmpty() const { return this->m_nodes.isEmpty(); }
	__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

	__forceinline void initializeRootContext(NodeContext& context, bool useCache = true) const
	{
		context.m_aabb = m_domain;
		context.m_node = this->m_nodes.begin();
		context.m_index = 0;
		(void)useCache;
	}

	__forceinline void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache = true) const
	{
		children[0].m_index = context.m_index + 1;
		children[1].m_index = context.m_index + context.m_node->getDelta();
		children[0].m_node = this->getNode(children[0].m_index, useCache);
		children[1].m_node = this->getNode(children[1].m_index, useCache);
		Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
	}

	__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool useCache = true) const
	{
		context.m_index = slot.m_index;
		context.m_node = this->getNode(slot.m_index, useCache);
		context.m_aabb = slot.m_aabb;
	}

	__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
	{
		slot = context;
	}

	template <typename QueryType>
	__forceinline void processLeaf(const NodeContext& context, QueryType& query) const
	{
		query.processLeaf(context);
	}

	int findLeafByValue(int value) const;
	void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
};

template <typename StorageType>
int Tree<StorageType>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec& node = this->m_nodes[i];
		if (!node.isInternal() && value == node.getData())
		{
			return i;
		}
	}
	return -1;
}

template <typename StorageType>
void Tree<StorageType>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + node.getDelta() };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		static __forceinline Type getType(int a, int b, int c, int d)
		{
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == b)
			{
				return INVALID;
			}
			return QUAD;
		}

		__forceinline Type getType() const { return getType(m_indices[0], m_indices[1], m_indices[2], m_indices[3]); }
		__forceinline hkUint8 getIndex(int i) const { return m_indices[i]; }

		hkUint8 m_indices[4];
	};

	template <typename T, typename STORAGE>
	static __forceinline int fetchIndex(int index)
	{
		enum { N = sizeof(STORAGE) / sizeof(T) };
		return (N == 1) ? index : ((index & ~(N - 1)) - (index & (N - 1)) + (N - 1));
	}

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = {
				1.0f / hkFloat32(MASK_X),
				1.0f / hkFloat32(MASK_Y),
				1.0f / hkFloat32(MASK_Z),
				1.0f
			};
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_scale.mul(reinterpret_cast<const hkVector4f&>(invBitScalesBuffer));
			config.m_origin = aabb.m_min;
		}

		static __forceinline void decode(const T& vertex, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& output)
		{
			if (sizeof(T) == 4 && BITS_X == 11 && BITS_Y == 11)
			{
				static __declspec(align(16)) const hkUint32 maskX[4] = { 0x7ff, 0, 0, 0 };
				static __declspec(align(16)) const hkUint32 maskY[4] = { 0, 0x7ff, 0, 0 };
				static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, 0x3ff, 0 };
				hkIntVector value; value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
				z.setOr(z, x); z.setOr(z, y); hkVector4f v; z.convertS32ToF32(v); output.setAddMul(offset, v, scale);
			}
			else
			{
				hkIntVector xyz; xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				hkVector4f v; xyz.convertS32ToF32(v); output.setAddMul(offset, v, scale);
			}
		}

		static __forceinline void decode(const T& vertex, const CodecParameters& decoder, hkVector4f& output)
		{
			decode(vertex, decoder.m_origin, decoder.m_scale, output);
		}
	};

	struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			hkUint32 m_data;
		};
		struct Primitives
		{
			hkUint32 m_data;
		};
		struct DataRuns
		{
			hkUint32 m_data;
			__forceinline int getCount() const { return m_data & 0xff; }
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& vertex, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& output)
	{
		static __declspec(align(16)) const hkUint32 maskX[4] = { 0x1fffff, 0, 0, 0 };
		static __declspec(align(16)) const hkUint32 maskY[4] = { 0, 0x1fffff, 0, 0 };
		static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, 0x3fffff, 0 };
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
		hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
		z.setOr(z, x); z.setOr(z, y);
		hkVector4f v; z.convertS32ToF32(v);
		output.setAddMul(offset, v, scale);
	}

	static __forceinline void decode(const hkUint64& vertex, const CodecParameters& decoder, hkVector4f& output)
	{
		decode(vertex, decoder.m_origin, decoder.m_scale, output);
	}
};

template <typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRunData
{
	hkUint16 m_value;
	__forceinline operator hkUint16() const { return m_value; }
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hknpCompressedMeshShapeTreeDataRunData m_value;
	hkUint8 m_index;
	hkUint8 m_count;

	__forceinline int getIndex() const { return m_index; }
	__forceinline int getCount() const { return m_count; }
	__forceinline const hknpCompressedMeshShapeTreeDataRunData& getValue() const { return m_value; }
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> PackedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> SharedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5> Custom16Codec;

		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline const Primitive& getPrimitive(int primitiveIndex) const { return m_primitives[primitiveIndex]; }
		__forceinline Primitive::Type getPrimitiveType(int primitiveIndex) const { return getPrimitive(primitiveIndex).getType(); }

		__forceinline void decodeVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				SharedCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedParms, vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedVertices[index], m_packedParms, vertexOut);
			}
		}

		__forceinline void decodePrimitive(int primitiveIndex, hkVector4f* verticesOut) const
		{
			const Primitive& p = getPrimitive(primitiveIndex);
			decodeVertex(p.getIndex(0), verticesOut[0]);
			decodeVertex(p.getIndex(1), verticesOut[1]);
			decodeVertex(p.getIndex(2), verticesOut[2]);
			decodeVertex(p.getIndex(3), verticesOut[3]);
		}

		__forceinline hkUint32 getPrimitiveKey(int primitiveIndex, int triIndex = 0) const
		{
			return (hkUint32(m_sectionIndex) << 8) | (primitiveIndex << 1) | triIndex;
		}

		__forceinline const hkUint16* getCustomPrimitive(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].getIndex(0)];
		}

		__forceinline int getCustomPrimitiveNumTags(int primitiveIndex) const
		{
			return (getCustomPrimitive(primitiveIndex)[0] >> 6) & 3;
		}

		__forceinline int getCustomPrimitiveCompressionMode(int primitiveIndex) const
		{
			return (getCustomPrimitive(primitiveIndex)[0] >> 4) & 3;
		}

		__forceinline int getCustomPrimitiveNumVertices(int primitiveIndex) const
		{
			return getCustomPrimitive(primitiveIndex)[0] >> 8;
		}

		__forceinline int getCustomPrimitiveType(int primitiveIndex) const
		{
			return getCustomPrimitive(primitiveIndex)[0] & 0xf;
		}

		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (getPrimitiveType(primitiveIndex) == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].getIndex(1), aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkVector4f* __restrict verticesOut) const
		{
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i)], parms, verticesOut[i]);
				CODEC::decode(inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i + 1)], parms, verticesOut[i + 1]);
			}
			for (int j = i; j < numVertices; ++j)
			{
				CODEC::decode(inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(j)], parms, verticesOut[j]);
			}
		}

		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, hkVector4f* verticesOut, int maxVertices) const
		{
			const int customIndex = m_primitives[primitiveIndex].getIndex(0);
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
			case 0:
				{
					decompressCustomPrimitiveVertices<SharedCodec, hkUint64>(m_sharedParms, count, &m_sharedVertices[dataOffset], verticesOut);
				}
				break;

			case 1:
				{
					CodecParameters config;
					PackedCodec::setupParameters(aabb, config);
					decompressCustomPrimitiveVertices<PackedCodec, hkUint32>(config, count, reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;

			case 2:
				{
					CodecParameters config;
					Custom16Codec::setupParameters(aabb, config);
					decompressCustomPrimitiveVertices<Custom16Codec, hkUint16>(config, count, reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;

			default:
				{
					if (1)
					{
						char assertBuf[512];
						hkErrStream ostr(assertBuf, sizeof(assertBuf));
						ostr << "Compression method #" << getCustomPrimitiveCompressionMode(primitiveIndex) << " not implemented";
						if (hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499))
						{
							__debugbreak();
						}
					}
				}
				break;
			}
			return count;
		}

		__forceinline const hknpCompressedMeshShapeTreeDataRunData& getPrimitiveData(int primitiveIndex) const
		{
			const DataRunType* runs = m_primitiveDataRuns;
			const DataRunType* found = 0;
			int bounds[2];
			bounds[0] = 0;
			bounds[1] = m_section->m_dataRuns.getCount() - 1;
			int n = bounds[1] - bounds[0] + 1;
			while (n > 4)
			{
				const int mid = (bounds[0] + bounds[1]) >> 1;
				const int offset = primitiveIndex - runs[mid].getIndex();
				if (offset >= 0)
				{
					if (offset < runs[mid].getCount())
					{
						return runs[mid].getValue();
					}
					bounds[0] = mid + 1;
				}
				else
				{
					bounds[1] = mid;
				}
				n = bounds[1] - bounds[0] + 1;
			}
			const DataRunType* run = &runs[bounds[0]];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->getIndex();
				if (offset >= 0 && offset < run->getCount())
				{
					found = run;
					break;
				}
			}
			return found->getValue();
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};
};

struct hknpCompressedMeshShapeTree : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};



struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCompositeShape;

struct hknpShapeKeyMask : public hkBaseObject
{
	virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
	virtual bool commitChanges() = 0;
	virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
public:
	__forceinline hknpShapeKeyPath() { reset(); }
	__forceinline void reset() { m_key = 0xffffffff; m_size = 0; }

	__forceinline hknpShapeKey getKey() const { return m_key; }
	__forceinline int getSize() const { return m_size; }

	__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
	{
		return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
	}

	__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
	{
		m_key = makeKey(subKey, subKeySize);
		m_size += subKeySize;
	}

	hknpShapeKey m_key;
	int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}

	__forceinline void setFromInfo(const hknpShapeQueryInfo& other)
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
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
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
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<const hknpShape*> m_shape;
	};

	virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
		const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
	virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body,
		const hknpShape* rootShape, hknpQueryFilterData* filterDataInOut) const;
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
		const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
		hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;

	__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	hkUint32 m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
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

class hknpCollisionQueryDispatcherBase
{
public:
	void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
		const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
		const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
		const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
		hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const;
};

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum
	{
		IS_CONVEX_SHAPE = 1 << 0,
		IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
		IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
		IS_SPHERE_SHAPE = 1 << 8
	};

	enum ScaleMode
	{
		SCALE_SURFACE,
		SCALE_VERTICES
	};

	__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType)
	{
		m_properties = 0;
		m_flags.clear();
		m_numShapeKeyBits = 0;
		m_dispatchType = hkUint8(dispatchType);
		m_convexRadius = 0.0f;
		m_userData = 0;
	}

	virtual hknpShapeType::Enum getType() const;

	hkFlags<FlagsEnum, hkUint16> m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	const hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
public:
	__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		: hknpShape(hknpCollisionDispatchType::CONVEX)
	{
		m_flags.orWith(IS_CONVEX_SHAPE);
		m_convexRadius = radius;
		m_vertices._setOffset(sizeOfBaseClass - 0x30);
		m_vertices._setSize(numVertices);
	}

	__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }
	__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

	hkUint64 m_reserved28;
	hkRelArray<hkcdVertex> m_vertices;
	hkUint32 m_reserved34[3];
};

class hknpSphereShape : public hknpConvexShape
{
public:
	__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		: hknpConvexShape(4, radius, sizeof(hknpSphereShape))
	{
		m_flags.setAll(IS_CONVEX_SHAPE | IS_TRIANGLE_OR_QUAD_SHAPE | IS_SPHERE_SHAPE);
		hkcdVertex* vertices = getVertices();
		vertices[0] = static_cast<const hkcdVertex&>(center);
		vertices[1] = static_cast<const hkcdVertex&>(center);
		vertices[2] = static_cast<const hkcdVertex&>(center);
		vertices[3] = static_cast<const hkcdVertex&>(center);
		vertices[0].setInt24W(0);
		vertices[1].setInt24W(0);
		vertices[2].setInt24W(0);
		vertices[3].setInt24W(0);
	}

	virtual hknpShapeType::Enum getType() const;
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

	__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		: hknpConvexShape(numVertices, radius, sizeOfBaseClass)
	{
		m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
		const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
		const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
		const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
		const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
		m_planes._setSize(numPlanes);
		m_planes._setOffset(verticesEnd - 0x40);
		m_faces._setSize(numFaces);
		m_faces._setOffset(planesEnd - 0x44);
		m_indices._setSize(numIndices);
		m_indices._setOffset(facesEnd - 0x48);
	}

	__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

	hkRelArray<hkVector4f> m_planes;
	hkRelArray<Face> m_faces;
	hkRelArray<hkUint8> m_indices;
	hkUint32 m_reserved4c;
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
public:
	__forceinline hknpCapsuleShape(hkVector4fParameter a, hkVector4fParameter b, hkReal radius)
		: hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
	{
		init(a, b);
	}

	virtual hknpShapeType::Enum getType() const;

protected:
	void init(hkVector4fParameter a, hkVector4fParameter b);

public:
	hkVector4f m_a;
	hkVector4f m_b;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
	__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
	{
		hkcdVertex* vertices = getVertices();
		hkVector4f* planes = getPlanes();
		hkVector4f plane;
		hkVector4Util::setNormalOfTriangle(plane, a, b, c);
		const hkSimdFloat32 invLength = plane.lengthInverse<3>();
		plane.setXYZ_W(plane, -plane.dot<3>(a));
		plane.mul(invLength);
		vertices[0] = static_cast<const hkcdVertex&>(a);
		vertices[1] = static_cast<const hkcdVertex&>(b);
		vertices[2] = static_cast<const hkcdVertex&>(c);
		vertices[3] = static_cast<const hkcdVertex&>(d);
		vertices[0].setInt24W(0);
		vertices[1].setInt24W(1);
		vertices[2].setInt24W(2);
		vertices[3].setInt24W(3);
		planes[0] = plane;
		planes[1].setNeg<4>(plane);
		planes[2] = plane;
		planes[3] = plane;
	}

	__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
	{
		hkcdVertex* vertices = getVertices();
		hkVector4f* planes = getPlanes();
		hkVector4f plane;
		hkVector4Util::setNormalOfTriangle(plane, a, b, c);
		const hkSimdFloat32 invLength = plane.lengthInverse<3>();
		plane.setXYZ_W(plane, -plane.dot<3>(a));
		plane.mul(invLength);
		vertices[0] = static_cast<const hkcdVertex&>(a);
		vertices[1] = static_cast<const hkcdVertex&>(b);
		vertices[2] = static_cast<const hkcdVertex&>(c);
		vertices[3] = static_cast<const hkcdVertex&>(a);
		vertices[0].setInt24W(0);
		vertices[1].setInt24W(1);
		vertices[2].setInt24W(2);
		vertices[3].setInt24W(0);
		planes[0] = plane;
		planes[1].setNeg<4>(plane);
		planes[2] = plane;
		planes[3] = plane;
	}

	__forceinline void convertToSingleTriangle()
	{
		hkcdVertex* v = m_vertices.begin();
		v[3] = v[0];
	}
};

class hknpShapeUtil
{
public:
	static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
		hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
		hkVector4f* __restrict offsetOut);
};

class hkBitField
{
public:
	__forceinline int getSize() const { return m_numBits; }
	__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

	hkArray<hkUint32, hkContainerHeapAllocator> m_words;
	int m_numBits;
};

class hknpCompositeShape : public hknpShape
{
public:
	hkUint8 m_compositeData[0x38];
};

class hknpCompressedMeshShapeData;
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
	const hknpCompressedMeshShapeData* m_data;
	hkBitField m_quadIsFlat;

	__forceinline hkBool32 isTrianglePartOfQuad(hknpShapeKey key) const
	{
		return m_quadIsFlat.getSize() && m_quadIsFlat.get(key >> 1);
	}
};

static __forceinline hkBool32 hkcdRayDirectionAabbIntersect(const hkVector4f& rayInvDirection, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut)
{
	hkVector4f dNear; dNear.setMul(rayInvDirection, aabb.m_min);
	hkVector4f dFar; dFar.setMul(aabb.m_max, rayInvDirection);
	hkVector4f tNearV; tNearV.setMin(dNear, dFar);
	hkVector4f tFarV; tFarV.setMax(dNear, dFar);
	hkSimdFloat32 maxFrac = *fractionInOut;
	hkSimdFloat32 nearVal = tNearV.horizontalMax<3>();
	hkSimdFloat32 farVal = tFarV.horizontalMin<3>();
	nearVal.setMax(nearVal, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	*fractionInOut = nearVal;
	farVal.setMin(farVal, maxFrac);
	return nearVal.isLessEqual(farVal);
}

static __forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut)
{
	hkAabb shifted;
	shifted.m_min.setSub(aabb.m_min, ray.m_origin);
	shifted.m_max.setSub(aabb.m_max, ray.m_origin);
	return hkcdRayDirectionAabbIntersect(ray.m_invDirection, shifted, fractionInOut);
}

namespace hknpCompressedMeshShapeInternals
{
struct KeyMask;

struct BaseUnaryQuery : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
{
	int m_bitsShift;
	const KeyMask* m_mask;

	__forceinline bool filterPrimitiveKey(const hknpShapeKeyMask* mask, hknpShapeKey primitiveKey) const
	{
		return !mask || mask->isShapeKeyEnabled(primitiveKey << m_bitsShift);
	}
};

static __forceinline const hknpShape* decodeCustomPrimitive(
	const hknpCompressedMeshShapeTree::Decoder& decoder,
	int primitiveIndex,
	hkReal defaultRadius,
	hkVector4fParameter scale,
	hkUint8* shapeBuffer)
{
	enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

	hkReal radius;
	if (decoder.getCustomPrimitiveNumTags(primitiveIndex))
	{
		radius = reinterpret_cast<const hkHalf*>(&decoder.getCustomPrimitive(primitiveIndex)[2])->getReal();
	}
	else
	{
		radius = defaultRadius;
	}

	hkAabb aabb;
	if (decoder.getCustomPrimitiveCompressionMode(primitiveIndex) == 0)
	{
		aabb.setEmpty();
	}
	else
	{
		decoder.getPrimitiveAabb(primitiveIndex, aabb);
	}

	int numVertices = decoder.getCustomPrimitiveNumVertices(primitiveIndex);
	const int shapeType = decoder.getCustomPrimitiveType(primitiveIndex);
	int numAllocatedVertices = HK_NEXT_MULTIPLE_OF(4, numVertices);

	hkcdVertex customVertices[2];
	hknpConvexShape* shape;
	hkcdVertex* vertices;
	if (shapeType == CUSTOM_CONVEX)
	{
		hknpConvexShape* convex = new (shapeBuffer) hknpConvexShape(numAllocatedVertices, radius, sizeof(hknpConvexShape));
		convex->setMemorySizeAndFlags(0);
		vertices = convex->getVertices();
		shape = convex;
	}
	else
	{
		radius = radius * scale(0);
		shape = 0;
		vertices = customVertices;
	}

	decoder.getCustomPrimitiveVertices(primitiveIndex, aabb, vertices, numVertices);

	if (shapeType == CUSTOM_SPHERE)
	{
		hknpSphereShape* sphere = new (shapeBuffer) hknpSphereShape(vertices[0], radius);
		sphere->setMemorySizeAndFlags(0);
		shape = sphere;
	}
	else if (shapeType == CUSTOM_CAPSULE)
	{
		hknpCapsuleShape* capsule = new (shapeBuffer) hknpCapsuleShape(vertices[0], vertices[1], radius);
		capsule->setMemorySizeAndFlags(0);
		shape = capsule;
		numVertices = 8;
		numAllocatedVertices = 8;
	}

	hkcdVertex* shapeVertices = shape->getVertices();
	for (int i = 0; i < numVertices; ++i)
	{
		shapeVertices[i].setMul(scale, shapeVertices[i]);
		shapeVertices[i].setInt24W(i);
	}
	for (int i = numVertices; i < numAllocatedVertices; ++i)
	{
		shapeVertices[i] = shapeVertices[numVertices - 1];
	}
	return shape;
}

struct ShapeCastQueryBase : BaseUnaryQuery
{
	typedef hkcdStaticMeshTreeBase::Primitive Primitive;

	hkTransformf m_queryToMesh;
	hknpCollisionQueryContext* m_queryContext;
	const hknpShapeCastQuery* m_query;
	const hknpShapeQueryInfo* m_queryShapeInfo;
	const hknpQueryFilterData* m_targetShapeFilterData;
	const hknpShapeTagCodec* m_targetShapeTagCodec;
	const hknpShapeQueryInfo* m_targetShapeInfo;
	const hknpCompositeShape* m_targetShape;
	bool m_queryAndTargetSwapped;
	hknpCollisionQueryCollector* m_collector;
	hknpCollisionQueryCollector* m_startCollector;

	__forceinline hkSimdFloat32 getFraction() const
	{
		return m_collector->getEarlyOutThreshold();
	}

	__forceinline void processLeaf(int primitiveIndex)
	{
		const Primitive::Type pType = m_decoder.getPrimitiveType(primitiveIndex);
		if (pType == Primitive::INVALID)
		{
			return;
		}

		const hkBool32 isTriangleOrQuad = (pType == Primitive::TRIANGLE || pType == Primitive::QUAD);
		int numKeys = 1;
		hkVector4f vertices[4];
		__declspec(align(16)) hkUint8 shapeBuffer[2048];
		const hknpShape* targetChildShape;

		if (isTriangleOrQuad)
		{
			m_decoder.decodePrimitive(primitiveIndex, vertices);
			hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
			triangle->_setVertices(vertices[0], vertices[1], vertices[2], vertices[3]);
			triangle->m_convexRadius = m_targetShape->m_convexRadius;
			targetChildShape = triangle;
			if (pType == Primitive::QUAD)
			{
				const hknpShapeKey quadKey = m_decoder.getPrimitiveKey(primitiveIndex);
				if (!static_cast<const hknpCompressedMeshShape*>(m_targetShape)->isTrianglePartOfQuad(quadKey))
				{
					numKeys = 2;
					triangle->convertToSingleTriangle();
				}
			}
		}
		else
		{
			targetChildShape = decodeCustomPrimitive(
				m_decoder,
				primitiveIndex,
				m_targetShape->m_convexRadius,
				hkVector4f::getConstant<HK_QUADREAL_1>(),
				shapeBuffer);
		}

		const hkUint16 targetShapeTag = m_decoder.getPrimitiveData(primitiveIndex);

		for (int i = 0; i < numKeys; ++i)
		{
			const hknpShapeKey targetPrimitiveKey = m_decoder.getPrimitiveKey(primitiveIndex, i);
			if (!filterPrimitiveKey(m_targetShapeInfo->m_shapeKeyMask, targetPrimitiveKey))
			{
				continue;
			}

			if (i > 0)
			{
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->_setVertices(vertices[0], vertices[2], vertices[3]);
				triangle->m_convexRadius = m_targetShape->m_convexRadius;
			}

			hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
			hknpShapeQueryInfo targetChildShapeInfo;
			targetChildShapeInfo.setFromInfo(*m_targetShapeInfo);
			targetChildShapeInfo.m_parentShape = m_targetShape;
			targetChildShapeInfo.m_shapeKeyPath.appendSubKey(targetPrimitiveKey, m_decoder.m_mesh->m_bitsPerKey);
			targetChildShapeInfo.m_shapeConvexRadius = targetChildShape->m_convexRadius;

			if (m_queryContext->m_shapeTagCodec)
			{
				m_targetShapeTagCodec->decode(
					targetShapeTag,
					hknpCollisionQueryType::SHAPE_CAST,
					m_targetShapeInfo->m_body,
					m_targetShapeInfo->m_rootShape,
					m_targetShape,
					targetChildShapeInfo.m_shapeKeyPath.getKey(),
					targetChildShape,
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
					shapeFilterInputB.m_parentShape = m_targetShape;
					shapeFilterInputB.m_shapeKey = targetChildShapeInfo.m_shapeKeyPath.getKey();
					shapeFilterInputB.m_shape = targetChildShape;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped, shapeFilterInputA, shapeFilterInputB))
					{
						continue;
					}
				}
			}

			if (m_targetShapeInfo->m_shapeIsScaled && !isTriangleOrQuad)
			{
				const hknpConvexShape* convex = static_cast<const hknpConvexShape*>(targetChildShape);
				hknpShapeUtil::calcScalingParameters(
					targetChildShape->getType(),
					convex->getVertices(),
					convex->getNumberOfVertices(),
					hknpShape::ScaleMode(targetChildShapeInfo.m_shapeScaleMode.val()),
					&targetChildShapeInfo.m_shapeScale,
					&targetChildShapeInfo.m_shapeConvexRadius.ref(),
					&targetChildShapeInfo.m_shapeScaleOffset);
			}

			m_queryContext->m_dispatcher->castShape(
				m_queryContext,
				*m_query,
				*m_queryShapeInfo,
				targetChildShape,
				targetChildShapeFilterData,
				targetChildShapeInfo,
				m_queryToMesh,
				m_queryAndTargetSwapped,
				m_collector,
				m_startCollector);
		}
	}

	template <typename NodeContextType>
	__forceinline void processLeaf(const NodeContextType& leaf)
	{
		processLeaf(leaf.m_node->getData());
	}
};

struct ShapeCastQueryUnscaled : ShapeCastQueryBase
{
	template <typename NodeContextType>
	__forceinline void processLeaf(const NodeContextType& leaf, const hkcdRay&)
	{
		ShapeCastQueryBase::processLeaf(leaf);
	}
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdTreeQueriesStacks
{
template <int Size, typename ElementType>
struct Dynamic
{
	hkLocalArray<ElementType> m_stack;

	__forceinline int getSize() const { return m_stack.getSize(); }
	__forceinline ElementType& push() { return m_stack.expandOne(); }
	__forceinline const ElementType& pop()
	{
		const ElementType& top = m_stack[m_stack.getSize() - 1];
		m_stack.popBack();
		return top;
	}
};
} // namespace hkcdTreeQueriesStacks

template <template <int, typename> class StackTemplate, int StackSize, int Flags>
struct hkcdTreeQueries
{
	template <typename QueryType>
	struct BaseWrapper
	{
		QueryType& m_query;
		__forceinline BaseWrapper(QueryType& q) : m_query(q) {}
		template <typename NodeContextType>
		__forceinline bool filterNode(const NodeContextType&) const { return true; }
	};

	template <typename QueryType>
	struct AabbCastWrapperExternal : BaseWrapper<QueryType>
	{
		hkcdRay m_ray;
		hkVector4f m_halfExtent;
		mutable int m_selectResult;

		template <typename NodeContextType>
		__forceinline hkBool32 processNode(const NodeContextType& context) const
		{
			hkAabb enlarged;
			enlarged.m_min.setSub(context.m_aabb.m_min, m_halfExtent);
			enlarged.m_max.setAdd(context.m_aabb.m_max, m_halfExtent);
			hkSimdFloat32 frac = this->m_query.getFraction();
			return hkcdIntersectRayAabb(m_ray, enlarged, &frac);
		}

		template <typename NodeContextType>
		__forceinline int processChildren(const NodeContextType* children) const
		{
			hkAabb aabbs[2];
			aabbs[0].m_min.setSub(children[0].m_aabb.m_min, m_halfExtent);
			aabbs[0].m_max.setAdd(children[0].m_aabb.m_max, m_halfExtent);
			aabbs[1].m_min.setSub(children[1].m_aabb.m_min, m_halfExtent);
			aabbs[1].m_max.setAdd(children[1].m_aabb.m_max, m_halfExtent);
			hkSimdFloat32 f[2];
			f[0] = this->m_query.getFraction();
			f[1] = f[0];
			const int mask = ((hkcdIntersectRayAabb(m_ray, aabbs[0], &f[0]) && this->filterNode(children[0])) ? 1 : 0)
			               | ((hkcdIntersectRayAabb(m_ray, aabbs[1], &f[1]) && this->filterNode(children[1])) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = (f[1] < f[0]) ? 1 : 0;
			}
			return mask;
		}

		__forceinline int select() const { return m_selectResult; }

		template <typename NodeContextType>
		__forceinline void processLeaf(const NodeContextType& context)
		{
			this->m_query.processLeaf(context, m_ray);
		}
	};

	template <typename TreeType, typename StackType, typename QueryType>
	static void unary(const TreeType& tree, StackType& stackInstance, QueryType& query);
};

// src: PC_PDB_2019 0x1415c3590
template <> template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
	hkcdStaticMeshTreeBase::Section,
	hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
	hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled>
>(
	const hkcdStaticMeshTreeBase::Section& tree,
	hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stackInstance,
	hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled>& query)
{
	typedef hkcdStaticMeshTreeBase::Section TreeType;
	typedef hkcdTreeQueriesStacks::Dynamic<64, TreeType::Slot> LocalStackType;

	if (!tree.isEmpty())
	{
		LocalStackType& stack = reinterpret_cast<LocalStackType&>(stackInstance);
		const int stackBase = stack.getSize();
		TreeType::NodeContext context;

		for (int frontIndex = 0; frontIndex < 1; ++frontIndex)
		{
			tree.initializeRootContext(context, true);
			if (query.processNode(context))
			{
				for (;;)
				{
					if (tree.isInternal(context))
					{
						TreeType::NodeContext children[2];
						tree.fetchChildren(context, children, true);
						switch (query.processChildren(children))
						{
						case 0:
							goto pop_node;
						case 1:
							context = children[0];
							continue;
						case 2:
							context = children[1];
							continue;
						case 3:
							{
								const int first = query.select();
								tree.setSlotFromContext(children[1 - first], stack.push());
								context = children[first];
								continue;
							}
						default:
							break;
						}
					}
					else
					{
						tree.processLeaf(context, query);
					}

				pop_node:
					if (stack.getSize() > stackBase)
					{
						tree.setContextFromSlot(stack.pop(), context, true);
					}
					else
					{
						break;
					}
				}
			}
		}
	}
}
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticMeshTreeBase_AabbCastWrapperExternal_ShapeCastQueryUnscaled
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x1415cd7c0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkcdTreeQueries_unary_hkcdStaticMeshTreeBase_ShapeCastQueryScaled {
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1
#define HKVOLATILE_SPECIAL_MEMBERS 1

extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

namespace hkAabbUtil
{
	void calcAabb(const hkTransformf& BtoA, const hkAabb& aabbInB, hkAabb& aabbOutA);
}

class hkcdVertex : public hkVector4f
{
public:
	__forceinline void assign(const hkVector4f& v) { m_quad = v.m_quad; }
	__forceinline hkcdVertex& operator=(const hkVector4f& v) { assign(v); return *this; }
};

template <typename T>
class hkRelArray
{
public:
	__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
	__forceinline int getSize() const { return m_size; }
	__forceinline void _setSize(int size) { m_size = hkUint16(size); }
	__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

	hkUint16 m_size;
	hkUint16 m_offset;
};

template <typename ElementType>
class hkLocalArray : public hkArray<ElementType, hkContainerHeapAllocator>
{
public:
	ElementType* m_localMemory;
	int m_initialCapacity;
};

namespace hkcdStaticTree
{
struct Codec3Axis
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

	hkUint8 m_xyz[3];

	static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);
	static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& childA, const Codec3Axis& childB, hkAabb& aabbOutA, hkAabb& aabbOutB)
	{
		hkVector4f extent;
		extent.setSub(parent.m_max, parent.m_min);
		extent.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

		hkIntVector bits0, bits1;
		bits0.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(&childA));
		bits0.setSplit8To32(bits0);
		bits1.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(&childB));
		bits1.setSplit8To32(bits1);

		hkIntVector iminA; iminA.setShiftRight32<4>(bits0);
		hkIntVector iminB; iminB.setShiftRight32<4>(bits1);
		hkIntVector imaxA; imaxA.setAnd(bits0, hkcdStaticTree_Codec3Axis_v_mask);
		hkIntVector imaxB; imaxB.setAnd(bits1, hkcdStaticTree_Codec3Axis_v_mask);

		hkVector4f minA; iminA.convertS32ToF32(minA); minA.mul(minA);
		hkVector4f maxA; imaxA.convertS32ToF32(maxA); maxA.mul(maxA);
		hkVector4f minB; iminB.convertS32ToF32(minB); minB.mul(minB);
		hkVector4f maxB; imaxB.convertS32ToF32(maxB); maxB.mul(maxB);

		aabbOutA.m_min.setAddMul(parent.m_min, extent, minA);
		aabbOutA.m_max.setSubMul(parent.m_max, extent, maxA);
		aabbOutB.m_min.setAddMul(parent.m_min, extent, minB);
		aabbOutB.m_max.setSubMul(parent.m_max, extent, maxB);
	}
};

struct Codec3Axis4 : Codec3Axis
{
	hkUint8 m_data;

	__forceinline hkUint32 isInternal() const { return m_data & 1; }
	__forceinline int getDelta() const { return m_data & 0xfe; }
	__forceinline int getData() const { return m_data >> 1; }
};

struct Codec3Axis5 : Codec3Axis
{
	hkUint8 m_hiData;
	hkUint8 m_loData;
};

template <typename CodecType>
struct DynamicStorage
{
	typedef CodecType Codec;

	hkArray<CodecType, hkContainerHeapAllocator> m_nodes;

	__forceinline int getNumNodes() const { return m_nodes.getSize(); }
	__forceinline const CodecType* getNode(int index, bool /*useCache*/ = true) const { return &m_nodes[index]; }
};

class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
{
};

class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
{
};

template <typename StorageType>
class Tree : public StorageType
{
public:
	typedef typename StorageType::Codec Codec;

	struct Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		hkAabb m_aabb;
		hkPadSpu<int> m_index;

		__forceinline Slot() {}
		__forceinline const Slot& operator=(const Slot& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			return *this;
		}
	};

	struct NodeContext : Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		const Codec* m_node;

		__forceinline NodeContext() {}
		__forceinline const NodeContext& operator=(const NodeContext& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			m_node = s.m_node;
			return *this;
		}
		__forceinline const Codec* operator->() const { return m_node; }
	};

	hkAabb m_domain;

	__forceinline bool isEmpty() const { return this->m_nodes.isEmpty(); }
	__forceinline hkUint32 isInternal(const NodeContext& context) const { return context->isInternal(); }

	__forceinline void initializeRootContext(NodeContext& context, bool /*useCache*/ = true) const
	{
		context.m_aabb = m_domain;
		context.m_node = this->m_nodes.begin();
		context.m_index = 0;
	}

	__forceinline void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache = true) const
	{
		children[0].m_index = context.m_index + 1;
		children[1].m_index = context.m_index + context->getDelta();
		children[0].m_node = this->getNode(children[0].m_index, useCache);
		children[1].m_node = this->getNode(children[1].m_index, useCache);
		Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
	}

	__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool useCache = true) const
	{
		context.m_index = slot.m_index;
		context.m_node = this->getNode(slot.m_index, useCache);
		context.m_aabb = slot.m_aabb;
	}

	__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
	{
		slot = context;
	}

	template <typename QueryType>
	__forceinline void processLeaf(const NodeContext& context, QueryType& query) const
	{
		query.processLeaf(context);
	}

	int findLeafByValue(int value) const;
	void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
};

template <typename StorageType>
int Tree<StorageType>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec& node = this->m_nodes[i];
		if (!node.isInternal() && value == node.getData())
		{
			return i;
		}
	}
	return -1;
}

template <typename StorageType>
void Tree<StorageType>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + node.getDelta() };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		static __forceinline Type getType(int a, int b, int c, int d)
		{
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == b)
			{
				return INVALID;
			}
			return QUAD;
		}

		__forceinline Type getType() const { return getType(getIndex(0), getIndex(1), getIndex(2), getIndex(3)); }
		__forceinline hkUint8 getIndex(int i) const { return m_indices[i]; }

		hkUint8 m_indices[4];
	};

	template <int N>
	static __forceinline int fetchIndex(hkUint32 i)
	{
		return int((i & ~hkUint32(N - 1)) - (i & (N - 1)) + (N - 1));
	}

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = {
				1.0f / hkFloat32(MASK_X),
				1.0f / hkFloat32(MASK_Y),
				1.0f / hkFloat32(MASK_Z),
				1.0f
			};
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_scale.mul(reinterpret_cast<const hkVector4f&>(invBitScalesBuffer));
			config.m_origin = aabb.m_min;
		}

		static __forceinline void decode(const T& vertex, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& output)
		{
			static __declspec(align(16)) const hkUint32 maskX[4] = { MASK_X, 0, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskY[4] = { 0, MASK_Y, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, MASK_Z, 0 };
			hkVector4f v;
			if (sizeof(T) == 4)
			{
				hkIntVector value; value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
				z.setOr(z, x); z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else if (sizeof(T) == 8)
			{
				hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
				z.setOr(z, x); z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else
			{
				hkIntVector xyz; xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			output.setAddMul(offset, v, scale);
		}

		static __forceinline void decode(const T& vertex, const CodecParameters& decoder, hkVector4f& output)
		{
			decode(vertex, decoder.m_origin, decoder.m_scale, output);
		}
	};

	struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			hkUint32 m_data;
		};
		struct Primitives
		{
			hkUint32 m_data;
		};
		struct DataRuns
		{
			hkUint32 m_data;
			__forceinline int getCount() const { return m_data & 0xff; }
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

template <typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRunData
{
	hkUint16 m_value;
	__forceinline operator hkUint16() const { return m_value; }
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hknpCompressedMeshShapeTreeDataRunData m_value;
	hkUint8 m_index;
	hkUint8 m_count;

	__forceinline int getIndex() const { return m_index; }
	__forceinline int getCount() const { return m_count; }
	__forceinline const hknpCompressedMeshShapeTreeDataRunData& getValue() const { return m_value; }
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> PackedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> SharedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5> Custom16Codec;

		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline const Primitive& getPrimitive(int primitiveIndex) const { return m_primitives[primitiveIndex]; }
		__forceinline Primitive::Type getPrimitiveType(int primitiveIndex) const { return getPrimitive(primitiveIndex).getType(); }

		__forceinline void decodeVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				SharedCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedParms, vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedVertices[index], m_packedParms, vertexOut);
			}
		}

		__forceinline void decodePrimitive(int primitiveIndex, hkVector4f* verticesOut) const
		{
			const Primitive& p = getPrimitive(primitiveIndex);
			decodeVertex(p.getIndex(0), verticesOut[0]);
			decodeVertex(p.getIndex(1), verticesOut[1]);
			decodeVertex(p.getIndex(2), verticesOut[2]);
			decodeVertex(p.getIndex(3), verticesOut[3]);
		}

		__forceinline hkUint32 getPrimitiveKey(int primitiveIndex, int triIndex = 0) const
		{
			return (hkUint32(m_sectionIndex) << 8) | (primitiveIndex << 1) | triIndex;
		}

		__forceinline const hkUint16* getCustomPrimitive(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].getIndex(0)];
		}

		__forceinline int getCustomPrimitiveNumTags(int primitiveIndex) const
		{
			return (getCustomPrimitive(primitiveIndex)[0] >> 6) & 3;
		}

		__forceinline int getCustomPrimitiveCompressionMode(int primitiveIndex) const
		{
			return (getCustomPrimitive(primitiveIndex)[0] >> 4) & 3;
		}

		__forceinline int getCustomPrimitiveNumVertices(int primitiveIndex) const
		{
			return getCustomPrimitive(primitiveIndex)[0] >> 8;
		}

		__forceinline int getCustomPrimitiveType(int primitiveIndex) const
		{
			return getCustomPrimitive(primitiveIndex)[0] & 0xf;
		}

		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (getPrimitiveType(primitiveIndex) == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].getIndex(1), aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		template <typename T, int BITS_X, int BITS_Y, int SWAP_N>
		static __forceinline void decompressCustomPrimitiveVertices(const T* data, int count, hkVector4fParameter origin, hkVector4fParameter scale, hkcdVertex* __restrict verticesOut)
		{
			typedef hkcdStaticMeshTreeBase::VertexCODEC<T, BITS_X, BITS_Y> Codec;
			int i = 0;
			for (; i < count - 1; i += 2)
			{
				Codec::decode(data[hkcdStaticMeshTreeBase::fetchIndex<SWAP_N>(i)], origin, scale, verticesOut[i]);
				Codec::decode(data[hkcdStaticMeshTreeBase::fetchIndex<SWAP_N>(i + 1)], origin, scale, verticesOut[i + 1]);
			}
			for (; i < count; ++i)
			{
				Codec::decode(data[hkcdStaticMeshTreeBase::fetchIndex<SWAP_N>(i)], origin, scale, verticesOut[i]);
			}
		}

		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, int maxVertices, hkcdVertex* __restrict verticesOut) const
		{
			const Primitive& p = getPrimitive(primitiveIndex);
			const int customIndex = p.getIndex(0);
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
			case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					decompressCustomPrimitiveVertices<hkUint64, 21, 21, 1>(data, count, m_sharedParms.m_origin, m_sharedParms.m_scale, verticesOut);
				}
				break;

			case 1:
				{
					const hkVector4f offset = aabb.m_min;
					CodecParameters config;
					PackedCodec::setupParameters(aabb, config);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					decompressCustomPrimitiveVertices<hkUint32, 11, 11, 2>(data32, count, offset, config.m_scale, verticesOut);
				}
				break;

			case 2:
				{
					const hkVector4f offset = aabb.m_min;
					CodecParameters config;
					Custom16Codec::setupParameters(aabb, config);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					decompressCustomPrimitiveVertices<hkUint16, 5, 5, 4>(data16, count, offset, config.m_scale, verticesOut);
				}
				break;

			default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(primitiveIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499))
					{
						__debugbreak();
					}
				}
				break;
			}
			return count;
		}

		__forceinline const hknpCompressedMeshShapeTreeDataRunData& getPrimitiveData(int primitiveIndex) const
		{
			const DataRunType* runs = m_primitiveDataRuns;
			const DataRunType* found = 0;
			int bounds[2];
			bounds[0] = 0;
			bounds[1] = m_section->m_dataRuns.getCount() - 1;
			int n = bounds[1] - bounds[0] + 1;
			while (n > 4)
			{
				const int mid = (bounds[0] + bounds[1]) >> 1;
				const int offset = primitiveIndex - runs[mid].getIndex();
				if (offset >= 0)
				{
					if (offset < runs[mid].getCount())
					{
						return runs[mid].getValue();
					}
					bounds[0] = mid + 1;
				}
				else
				{
					bounds[1] = mid;
				}
				n = bounds[1] - bounds[0] + 1;
			}
			const DataRunType* run = &runs[bounds[0]];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->getIndex();
				if (offset >= 0 && offset < run->getCount())
				{
					found = run;
					break;
				}
			}
			return found->getValue();
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};
};

struct hknpCompressedMeshShapeTree : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};



struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCompositeShape;

struct hknpShapeKeyMask : public hkBaseObject
{
	virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
	virtual bool commitChanges() = 0;
	virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
public:
	__forceinline hknpShapeKeyPath() { reset(); }
	__forceinline void reset() { m_key = 0xffffffff; m_size = 0; }

	__forceinline hknpShapeKey getKey() const { return m_key; }
	__forceinline int getSize() const { return m_size; }

	__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
	{
		return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
	}

	__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
	{
		m_key = makeKey(subKey, subKeySize);
		m_size += subKeySize;
	}

	hknpShapeKey m_key;
	int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo* other) { setFromInfo(*other); }

	__forceinline void setFromInfo(const hknpShapeQueryInfo& other)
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
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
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
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<const hknpShape*> m_shape;
	};

	virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
		const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
	virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body,
		const hknpShape* rootShape, hknpQueryFilterData* filterDataInOut) const;
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
		const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
		hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;

	__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	hkUint32 m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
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

class hknpCollisionQueryDispatcherBase
{
public:
	void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
		const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
		const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
		const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
		hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const;
};

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum
	{
		IS_CONVEX_SHAPE = 1 << 0,
		IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
		IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
		IS_SPHERE_SHAPE = 1 << 8
	};

	enum ScaleMode
	{
		SCALE_SURFACE,
		SCALE_VERTICES
	};

	__forceinline void init(hknpCollisionDispatchType::Enum dispatchType)
	{
		m_properties = 0;
		m_flags.clear();
		m_numShapeKeyBits = 0;
		m_dispatchType = hkUint8(dispatchType);
		m_convexRadius = 0.0f;
		m_userData = 0;
	}
	__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType) { init(dispatchType); }

	virtual hknpShapeType::Enum getType() const;

	hkFlags<FlagsEnum, hkUint16> m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	const hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
public:
	__forceinline void init(int numVertices, hkReal radius, int sizeOfBaseClass)
	{
		m_flags.orWith(IS_CONVEX_SHAPE);
		m_convexRadius = radius;
		m_vertices._setOffset(sizeOfBaseClass - 0x30);
		m_vertices._setSize(numVertices);
	}
	__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		: hknpShape(hknpCollisionDispatchType::CONVEX)
	{
		init(numVertices, radius, sizeOfBaseClass);
	}
	static __forceinline hknpConvexShape* createInPlace(void* buffer, int numVertices, hkReal radius)
	{
		hknpConvexShape* shape = new (buffer) hknpConvexShape(numVertices, radius, sizeof(hknpConvexShape));
		shape->setMemorySizeAndFlags(0);
		return shape;
	}

	__forceinline const hkcdVertex* getVertices() const { return m_vertices.begin(); }
	__forceinline hkcdVertex* accessVertices() { return m_vertices.begin(); }
	__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

	hkUint64 m_reserved28;
	hkRelArray<hkcdVertex> m_vertices;
	hkUint32 m_reserved34[3];
};

class hknpSphereShape : public hknpConvexShape
{
public:
	__forceinline void init(hkVector4fParameter center)
	{
		m_flags.setAll(IS_CONVEX_SHAPE | IS_TRIANGLE_OR_QUAD_SHAPE | IS_SPHERE_SHAPE);
		hkcdVertex* vertices = accessVertices();
		vertices[0] = static_cast<const hkcdVertex&>(center);
		vertices[1] = static_cast<const hkcdVertex&>(center);
		vertices[2] = static_cast<const hkcdVertex&>(center);
		vertices[3] = static_cast<const hkcdVertex&>(center);
		vertices[0].setInt24W(0);
		vertices[1].setInt24W(0);
		vertices[2].setInt24W(0);
		vertices[3].setInt24W(0);
	}

	__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		: hknpConvexShape(4, radius, sizeof(hknpSphereShape))
	{
		init(center);
	}

	static __forceinline hknpSphereShape* createInPlace(hkVector4fParameter center, hkReal radius, hkUint8* buffer, int /*bufferSize*/)
	{
		hknpSphereShape* shape = new (buffer) hknpSphereShape(center, radius);
		shape->setMemorySizeAndFlags(0);
		return shape;
	}

	virtual hknpShapeType::Enum getType() const;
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

	__forceinline void init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass)
	{
		m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
		const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
		const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
		const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
		const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
		m_planes._setSize(numPlanes);
		m_planes._setOffset(verticesEnd - 0x40);
		m_faces._setSize(numFaces);
		m_faces._setOffset(planesEnd - 0x44);
		m_indices._setSize(numIndices);
		m_indices._setOffset(facesEnd - 0x48);
	}

	__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		: hknpConvexShape(numVertices, radius, sizeOfBaseClass)
	{
		init(numVertices, numFaces, numIndices, sizeOfBaseClass);
	}

	__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

	hkRelArray<hkVector4f> m_planes;
	hkRelArray<Face> m_faces;
	hkRelArray<hkUint8> m_indices;
	hkUint32 m_reserved4c;
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
public:
	__forceinline hknpCapsuleShape(hkVector4fParameter a, hkVector4fParameter b, hkReal radius)
		: hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
	{
		init(a, b);
	}

	static __forceinline hknpCapsuleShape* createInPlace(hkVector4fParameter a, hkVector4fParameter b, hkReal radius, hkUint8* buffer, int /*bufferSize*/)
	{
		hknpCapsuleShape* shape = new (buffer) hknpCapsuleShape(a, b, radius);
		shape->setMemorySizeAndFlags(0);
		return shape;
	}

	virtual hknpShapeType::Enum getType() const;

protected:
	void init(hkVector4fParameter a, hkVector4fParameter b);

public:
	hkVector4f m_a;
	hkVector4f m_b;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
	__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
	{
		hkcdVertex* vertices = accessVertices();
		hkVector4f* planes = getPlanes();
		hkVector4f plane;
		hkVector4Util::setNormalOfTriangle(plane, a, b, c);
		const hkSimdFloat32 invLength = plane.lengthInverse<3>();
		plane.setXYZ_W(plane, -plane.dot<3>(a));
		plane.mul(invLength);
		vertices[0] = static_cast<const hkcdVertex&>(a);
		vertices[1] = static_cast<const hkcdVertex&>(b);
		vertices[2] = static_cast<const hkcdVertex&>(c);
		vertices[3] = static_cast<const hkcdVertex&>(d);
		vertices[0].setInt24W(0);
		vertices[1].setInt24W(1);
		vertices[2].setInt24W(2);
		vertices[3].setInt24W(3);
		planes[0] = plane;
		planes[1].setNeg<4>(plane);
		planes[2] = plane;
		planes[3] = plane;
	}

	__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
	{
		hkcdVertex* vertices = accessVertices();
		hkVector4f* planes = getPlanes();
		hkVector4f plane;
		hkVector4Util::setNormalOfTriangle(plane, a, b, c);
		const hkSimdFloat32 invLength = plane.lengthInverse<3>();
		plane.setXYZ_W(plane, -plane.dot<3>(a));
		plane.mul(invLength);
		vertices[0] = static_cast<const hkcdVertex&>(a);
		vertices[1] = static_cast<const hkcdVertex&>(b);
		vertices[2] = static_cast<const hkcdVertex&>(c);
		vertices[3] = static_cast<const hkcdVertex&>(a);
		vertices[0].setInt24W(0);
		vertices[1].setInt24W(1);
		vertices[2].setInt24W(2);
		vertices[3].setInt24W(0);
		planes[0] = plane;
		planes[1].setNeg<4>(plane);
		planes[2] = plane;
		planes[3] = plane;
	}

	__forceinline void convertToSingleTriangle()
	{
		hkcdVertex* v = m_vertices.begin();
		v[3] = v[0];
	}
};

class hknpShapeUtil
{
public:
	static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
		hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
		hkVector4f* __restrict offsetOut);

	static __forceinline void calcScalingParameters(const hknpConvexShape& convexShape,
		hknpShape::ScaleMode mode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
		hkVector4f* __restrict offsetOut)
	{
		const hkcdVertex* vertices = convexShape.getVertices();
		calcScalingParameters(convexShape.getType(), vertices, convexShape.getNumberOfVertices(), mode, scaleInOut, radiusInOut, offsetOut);
	}
};


template <typename Storage>
class hkBitFieldBase
{
public:
	__forceinline int getSize() const { return m_storage.m_numBits; }
	__forceinline int get(int index) const { return (m_storage.m_words[index >> 5] >> (index & 0x1f)) & 1; }

	Storage m_storage;
};

typedef hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > > hkBitField;

class hknpCompositeShape : public hknpShape
{
public:
	hkUint8 m_compositeData[0x38];
};

class hknpCompressedMeshShapeData;
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
	const hknpCompressedMeshShapeData* m_data;
	hkBitField m_quadIsFlat;

	__forceinline hkBool32 isTrianglePartOfQuad(hknpShapeKey key) const
	{
		return m_quadIsFlat.getSize() && m_quadIsFlat.get(key >> 1);
	}
};

static __forceinline hkBool32 hkcdRayDirectionAabbIntersect(const hkVector4f& rayInvDirection, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut)
{
	hkVector4f dNear; dNear.setMul(rayInvDirection, aabb.m_min);
	hkVector4f dFar; dFar.setMul(aabb.m_max, rayInvDirection);
	hkVector4f tNearV; tNearV.setMin(dNear, dFar);
	hkVector4f tFarV; tFarV.setMax(dNear, dFar);
	hkSimdFloat32 maxFrac = *fractionInOut;
	hkSimdFloat32 nearVal = tNearV.horizontalMax<3>();
	hkSimdFloat32 farVal = tFarV.horizontalMin<3>();
	nearVal.setMax(nearVal, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	*fractionInOut = nearVal;
	farVal.setMin(farVal, maxFrac);
	return nearVal.isLessEqual(farVal);
}

static __forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut)
{
	hkAabb shifted;
	shifted.m_min.setSub(aabb.m_min, ray.m_origin);
	shifted.m_max.setSub(aabb.m_max, ray.m_origin);
	return hkcdRayDirectionAabbIntersect(ray.m_invDirection, shifted, fractionInOut);
}

namespace hknpCompressedMeshShapeInternals
{
struct KeyMask;

struct BaseUnaryQuery : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
{
	int m_bitsShift;
	const KeyMask* m_mask;

	__forceinline bool filterPrimitiveKey(const hknpShapeKeyMask* mask, hknpShapeKey primitiveKey) const
	{
		return !mask || mask->isShapeKeyEnabled(primitiveKey << m_bitsShift);
	}
};

static __forceinline const hknpShape* decodeCustomPrimitive(
	const hknpCompressedMeshShapeTree::Decoder& decoder,
	int primitiveIndex,
	hkReal defaultRadius,
	hkVector4fParameter scale,
	hkUint8* shapeBuffer)
{
	enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

	hkReal radius;
	if (decoder.getCustomPrimitiveNumTags(primitiveIndex))
	{
		radius = reinterpret_cast<const hkHalf&>(decoder.getCustomPrimitive(primitiveIndex)[2]).getReal();
	}
	else
	{
		radius = defaultRadius;
	}

	hkAabb aabb;
	if (decoder.getCustomPrimitiveCompressionMode(primitiveIndex) == 0)
	{
		aabb.setEmpty();
	}
	else
	{
		decoder.getPrimitiveAabb(primitiveIndex, aabb);
	}

	int numVertices = decoder.getCustomPrimitiveNumVertices(primitiveIndex);
	const int shapeType = decoder.getCustomPrimitiveType(primitiveIndex);
	int numAllocatedVertices = HK_NEXT_MULTIPLE_OF(4, numVertices);

	hkcdVertex customVertices[2];
	hknpConvexShape* shape;
	hkcdVertex* vertices;
	if (shapeType == CUSTOM_CONVEX)
	{
		hknpConvexShape* convex = hknpConvexShape::createInPlace(shapeBuffer, numAllocatedVertices, radius);
		vertices = convex->accessVertices();
		shape = convex;
	}
	else
	{
		radius = radius * scale(0);
		shape = 0;
		vertices = customVertices;
	}

	decoder.getCustomPrimitiveVertices(primitiveIndex, aabb, numVertices, vertices);

	if (shapeType == CUSTOM_SPHERE)
	{
		shape = hknpSphereShape::createInPlace(vertices[0], radius, shapeBuffer, 512);
	}
	else if (shapeType == CUSTOM_CAPSULE)
	{
		shape = hknpCapsuleShape::createInPlace(vertices[0], vertices[1], radius, shapeBuffer, 512);
		numVertices = 8;
		numAllocatedVertices = 8;
	}

	hkcdVertex* shapeVertices = shape->accessVertices();
	for (int i = 0; i < numVertices; ++i)
	{
		shapeVertices[i].mul(scale);
		shapeVertices[i].setInt24W(i);
	}
	for (int i = numVertices; i < numAllocatedVertices; ++i)
	{
		shapeVertices[i] = shapeVertices[numVertices - 1];
	}
	return shape;
}

struct ShapeCastQueryBase : BaseUnaryQuery
{
	typedef hkcdStaticMeshTreeBase::Primitive Primitive;

	hkTransformf m_queryToMesh;
	hknpCollisionQueryContext* m_queryContext;
	const hknpShapeCastQuery* m_query;
	const hknpShapeQueryInfo* m_queryShapeInfo;
	const hknpQueryFilterData* m_targetShapeFilterData;
	const hknpShapeTagCodec* m_targetShapeTagCodec;
	const hknpShapeQueryInfo* m_targetShapeInfo;
	const hknpCompositeShape* m_targetShape;
	bool m_queryAndTargetSwapped;
	hknpCollisionQueryCollector* m_collector;
	hknpCollisionQueryCollector* m_startCollector;

	__forceinline hkSimdFloat32 getFraction() const
	{
		return m_collector->getEarlyOutThreshold();
	}

	__forceinline void processLeaf(int primitiveIndex)
	{
		const Primitive::Type pType = m_decoder.getPrimitiveType(primitiveIndex);
		if (pType == Primitive::INVALID)
		{
			return;
		}

		const hkBool32 isTriangleOrQuad = (pType == Primitive::TRIANGLE || pType == Primitive::QUAD);
		int numKeys = 1;
		hkVector4f vertices[4];
		__declspec(align(16)) hkUint8 shapeBuffer[2048];
		const hknpShape* targetChildShape;

		if (isTriangleOrQuad)
		{
			m_decoder.decodePrimitive(primitiveIndex, vertices);
			hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
			triangle->_setVertices(vertices[0], vertices[1], vertices[2], vertices[3]);
			triangle->m_convexRadius = m_targetShape->m_convexRadius;
			targetChildShape = triangle;
			if (pType == Primitive::QUAD)
			{
				const hknpShapeKey quadKey = m_decoder.getPrimitiveKey(primitiveIndex);
				if (!static_cast<const hknpCompressedMeshShape*>(m_targetShape)->isTrianglePartOfQuad(quadKey))
				{
					numKeys = 2;
					triangle->convertToSingleTriangle();
				}
			}
		}
		else
		{
			targetChildShape = decodeCustomPrimitive(
				m_decoder,
				primitiveIndex,
				m_targetShape->m_convexRadius,
				hkVector4f::getConstant<HK_QUADREAL_1>(),
				shapeBuffer);
		}

		const hkUint16 targetShapeTag = m_decoder.getPrimitiveData(primitiveIndex);

		for (int i = 0; i < numKeys; ++i)
		{
			const hknpShapeKey targetPrimitiveKey = m_decoder.getPrimitiveKey(primitiveIndex, i);
			if (!filterPrimitiveKey(m_targetShapeInfo->m_shapeKeyMask.val(), targetPrimitiveKey))
			{
				continue;
			}

			if (i > 0)
			{
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->_setVertices(vertices[0], vertices[2], vertices[3]);
				triangle->m_convexRadius = m_targetShape->m_convexRadius;
			}

			hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
			hknpShapeQueryInfo targetChildShapeInfo(m_targetShapeInfo);
			targetChildShapeInfo.m_parentShape = m_targetShape;
			targetChildShapeInfo.m_shapeKeyPath.appendSubKey(targetPrimitiveKey, m_decoder.m_mesh->m_bitsPerKey);
			targetChildShapeInfo.m_shapeConvexRadius = targetChildShape->m_convexRadius;

			if (m_queryContext->m_shapeTagCodec)
			{
				m_targetShapeTagCodec->decode(
					targetShapeTag,
					hknpCollisionQueryType::SHAPE_CAST,
					m_targetShapeInfo->m_body.val(),
					m_targetShapeInfo->m_rootShape.val(),
					m_targetShape,
					targetChildShapeInfo.m_shapeKeyPath.getKey(),
					targetChildShape,
					&targetChildShapeFilterData);

				if (m_query->m_filter)
				{
					hknpCollisionFilter::FilterInput shapeFilterInputA;
					shapeFilterInputA.m_filterData = m_query->m_filterData;
					shapeFilterInputA.m_body = m_queryShapeInfo->m_body.val();
					shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape.val();
					shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape.val();
					shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
					shapeFilterInputA.m_shape = m_query->m_shape;

					hknpCollisionFilter::FilterInput shapeFilterInputB;
					shapeFilterInputB.m_filterData = targetChildShapeFilterData;
					shapeFilterInputB.m_body = m_targetShapeInfo->m_body.val();
					shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape.val();
					shapeFilterInputB.m_parentShape = m_targetShape;
					shapeFilterInputB.m_shapeKey = targetChildShapeInfo.m_shapeKeyPath.getKey();
					shapeFilterInputB.m_shape = targetChildShape;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped, shapeFilterInputA, shapeFilterInputB))
					{
						continue;
					}
				}
			}

			if (m_targetShapeInfo->m_shapeIsScaled && !isTriangleOrQuad)
			{
				hknpShapeUtil::calcScalingParameters(
					*static_cast<const hknpConvexShape*>(targetChildShape),
					hknpShape::ScaleMode(targetChildShapeInfo.m_shapeScaleMode.val()),
					&targetChildShapeInfo.m_shapeScale,
					&targetChildShapeInfo.m_shapeConvexRadius.ref(),
					&targetChildShapeInfo.m_shapeScaleOffset);
			}

			m_queryContext->m_dispatcher->castShape(
				m_queryContext,
				*m_query,
				*m_queryShapeInfo,
				targetChildShape,
				targetChildShapeFilterData,
				targetChildShapeInfo,
				m_queryToMesh,
				m_queryAndTargetSwapped,
				m_collector,
				m_startCollector);
		}
	}

	template <typename NodeContextType>
	__forceinline void processLeaf(const NodeContextType& leaf)
	{
		processLeaf(leaf->getData());
	}
};

struct ShapeCastQueryScaled : ShapeCastQueryBase
{
	hkcdRay m_ray;
	hkVector4f m_halfExtent;
	hkTransformf m_targetToWorldWithScale;
	mutable int m_selectResult;

	template <typename NodeContextType>
	__forceinline hkBool32 processNode(const NodeContextType& context) const
	{
		hkSimdFloat32 frac = getFraction();
		hkAabb aabb;
		hkAabbUtil::calcAabb(m_targetToWorldWithScale, context.m_aabb, aabb);
		hkAabb enlarged;
		enlarged.m_min.setSub(aabb.m_min, m_halfExtent);
		enlarged.m_max.setAdd(m_halfExtent, aabb.m_max);
		return hkcdIntersectRayAabb(m_ray, enlarged, &frac);
	}

	template <typename NodeContextType>
	__forceinline int processChildren(const NodeContextType* children) const
	{
		hkAabb aabb0;
		hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[0].m_aabb, aabb0);
		hkAabb aabb1;
		hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[1].m_aabb, aabb1);
		hkAabb enlarged[2];
		enlarged[0].m_min.setSub(aabb0.m_min, m_halfExtent);
		enlarged[0].m_max.setAdd(m_halfExtent, aabb0.m_max);
		enlarged[1].m_min.setSub(aabb1.m_min, m_halfExtent);
		enlarged[1].m_max.setAdd(m_halfExtent, aabb1.m_max);
		hkSimdFloat32 f[2];
		f[0] = getFraction();
		f[1] = f[0];
		const hkBool32 hit0 = hkcdIntersectRayAabb(m_ray, enlarged[0], &f[0]);
		const hkBool32 hit1 = hkcdIntersectRayAabb(m_ray, enlarged[1], &f[1]);
		const int mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
		if (mask == 3)
		{
			m_selectResult = (f[1] < f[0]) ? 1 : 0;
		}
		return mask;
	}

	__forceinline int select() const { return m_selectResult; }
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdTreeQueriesStacks
{
template <int Size, typename ElementType>
struct Dynamic
{
	hkLocalArray<ElementType> m_stack;

	__forceinline int getSize() const { return m_stack.getSize(); }
	__forceinline ElementType& push() { return m_stack.expandOne(); }
	__forceinline const ElementType& pop()
	{
		const ElementType& top = m_stack[m_stack.getSize() - 1];
		m_stack.popBack();
		return top;
	}
};
} // namespace hkcdTreeQueriesStacks

template <template <int, typename> class StackTemplate, int StackSize, int Flags>
struct hkcdTreeQueries
{
	template <typename TreeType, typename StackType, typename QueryType>
	static void unary(const TreeType& tree, StackType& stackInstance, QueryType& query);
};

// src: PC_PDB_2019 0x1415cd7c0
template <> template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
	hkcdStaticMeshTreeBase::Section,
	hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
	hknpCompressedMeshShapeInternals::ShapeCastQueryScaled
>(
	const hkcdStaticMeshTreeBase::Section& tree,
	hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stackInstance,
	hknpCompressedMeshShapeInternals::ShapeCastQueryScaled& query)
{
	typedef hkcdStaticMeshTreeBase::Section TreeType;
	typedef hkcdTreeQueriesStacks::Dynamic<64, TreeType::Slot> LocalStackType;

	if (!tree.isEmpty())
	{
		LocalStackType& stack = reinterpret_cast<LocalStackType&>(stackInstance);
		const int stackBase = stack.getSize();
		TreeType::NodeContext context;

		for (int frontIndex = 0; frontIndex < 1; ++frontIndex)
		{
			tree.initializeRootContext(context, true);
			if (query.processNode(context))
			{
				for (;;)
				{
					if (tree.isInternal(context))
					{
						TreeType::NodeContext children[2];
						tree.fetchChildren(context, children, true);
						switch (query.processChildren(children))
						{
						case 0:
							goto pop_node;
						case 1:
							context = children[0];
							continue;
						case 2:
							context = children[1];
							continue;
						case 3:
							{
								const int first = query.select();
								tree.setSlotFromContext(children[1 - first], stack.push());
								context = children[first];
								continue;
							}
						}
					}
					else
					{
						tree.processLeaf(context, query);
					}

				pop_node:
					if (stack.getSize() > stackBase)
					{
						tree.setContextFromSlot(stack.pop(), context, true);
					}
					else
					{
						break;
					}
				}
			}
		}
	}
}
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticMeshTreeBase_ShapeCastQueryScaled
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x1415d4f10  Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtreebuildtypes.inl:41
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_ctor {
// src: PC_PDB_2019 0x1415d4f10
// hkcdStaticMeshTree<...>::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider> constructor:
// keeps the source geometry, starts with the identity triangle remap and marks every vertex as used.
#define HK_DISABLE_MATH_CONSTRUCTORS

// Private stand-in for hkBitField (hkArray<hkUint32> words + bit count).
class hkBitFieldStandIn
{
public:
    __forceinline hkBitFieldStandIn() : m_numBits(0) {}

    __forceinline int getNumWords() const { return (m_numBits + 31) >> 5; }

    __forceinline void setSizeAndFill(int numBits, int value)
    {
        m_numBits = numBits;
        const int numWords = getNumWords();
        m_words.setSize(numWords);
        const hkUint32 fill = value ? 0xffffffff : 0;
        hkUint32* words = m_words.begin();
        for (int i = numWords - 1; i >= 0; i--)
        {
            *words++ = fill;
        }
    }

    hkArray<hkUint32> m_words;
    int m_numBits;
};

// Private stand-in: the source geometry interface (triangle count in slot 1, vertex count in slot 2).
class hknpCompressedMeshShapeCinfo
{
public:
    virtual ~hknpCompressedMeshShapeCinfo();
    virtual int getNumTriangles() const = 0;
    virtual int getNumVertices() const = 0;
};

namespace hknpCompressedMeshShapeInternals
{
    struct GeometryProvider
    {
        hknpCompressedMeshShapeCinfo* m_geometry;
    };
}

struct hknpCompressedMeshShapeTreeDataRun;

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig;

template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree
{
    struct GeometryProvider
    {
        virtual ~GeometryProvider() {}
        virtual int getNumTriangles() const = 0;
    };

    template <typename GEOMETRY>
    struct BuildGeometryProvider : public GeometryProvider
    {
        BuildGeometryProvider(const GEOMETRY& geometry);
        virtual ~BuildGeometryProvider();
        virtual int getNumTriangles() const;

        const GEOMETRY* m_geometry;
        hkArray<int> m_triangleRemap;
        hkBitFieldStandIn m_usedVertices;
    };
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> CmsMeshTree;

template <>
template <>
CmsMeshTree::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider>::BuildGeometryProvider(
    const hknpCompressedMeshShapeInternals::GeometryProvider& geometry)
    : m_geometry(&geometry)
{
    const int numTriangles = geometry.m_geometry->getNumTriangles();
    m_triangleRemap.setSize(numTriangles);
    for (int i = 0; i < m_triangleRemap.getSize(); i++)
    {
        m_triangleRemap[i] = i;
    }
    m_usedVertices.setSizeAndFill(geometry.m_geometry->getNumVertices(), 1);
}
}   // namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_ctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d6290  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeInternals.inl:22
namespace ns_hknpCompressedMeshShapeInternals_GeometryProvider_ctor {
class hknpCompressedMeshShapeCinfo;
struct MeshCinfoDispatch {void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;int(*GetNumPrimitives)(hknpCompressedMeshShapeCinfo const*);};
class hknpCompressedMeshShapeCinfo {public:MeshCinfoDispatch* vtable;};
namespace hknpCompressedMeshShapeInternals {struct GeometryProvider {struct PrimitiveCache;hknpCompressedMeshShapeCinfo const& m_cInfo;hkArray<PrimitiveCache*,hkContainerHeapAllocator> m_primitiveCaches;GeometryProvider(hknpCompressedMeshShapeCinfo const&);};
// src: PC_PDB_2019 0x1415d6290
GeometryProvider::GeometryProvider(hknpCompressedMeshShapeCinfo const& cinfo):m_cInfo(cinfo){m_primitiveCaches.setSize(m_cInfo.vtable->GetNumPrimitives(&m_cInfo),0);}
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GeometryProvider_ctor

// @f4 0x1415d6d10  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeInternals.h:88
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpCompressedMeshShapeData_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = bufAlloc(n);
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;






// The vector of HK_REAL_MAX in all four lanes, from Havok's constant table.  src: reasoned
extern const __m128 g_vectorfConstants_33_m128_f32_0;
// The settings of a static mesh tree: key and index types and bit counts.  src: PC_PDB_2019 (type name)
template <typename KEY, typename SHARED, int BITS_A, int BITS_B>
struct hkcdStaticMeshTreeCommonConfig {
};
// A run of primitives that share data in a compressed mesh.  src: PC_PDB_2019 (type name); fields not needed here
struct hknpCompressedMeshShapeTreeDataRun {
    unsigned int m_value;
};
// A static tree of boxes over a domain.  src: PC_PDB_2019 (type name); fields src: modding community (Havok
// headers), types not needed here
namespace hkcdStaticTree {
// The node storage with 5-byte nodes.  src: PC_PDB_2019 (type name)
struct DynamicStorage5;
template <typename STORAGE>
struct Tree {
    HK_FORCE_INLINE Tree() { m_domain.setEmpty(); }
    hkArray<unsigned char> m_nodes;                  // +00
    hkAabb m_domain;                                 // +10
};
}
// The base of the static mesh trees.  src: PC_PDB_2019 (type name); fields src: modding community (Havok headers),
// types not needed here
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
    HK_FORCE_INLINE hkcdStaticMeshTreeBase() : m_numPrimitiveKeys(0), m_bitsPerKey(0) {}
    int m_numPrimitiveKeys;                          // +30
    int m_bitsPerKey;                                // +34
    unsigned int m_maxKeyValue;                      // +38
    unsigned char pad3c[0x4];
    hkArray<unsigned char> m_sections;               // +40
    hkArray<unsigned char> m_primitives;             // +50
    hkArray<unsigned short> m_sharedVerticesIndex;   // +60
};
// A compressed static tree of mesh sections.  src: PC_PDB_2019 (type name); fields src: modding community (Havok
// headers)
template <typename CONFIG, typename DATA>
class hkcdStaticMeshTree : public hkcdStaticMeshTreeBase {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkcdStaticMeshTree();
    hkArray<unsigned int> m_packedVertices;          // +70
    hkArray<unsigned __int64> m_sharedVertices;      // +80
    hkArray<DATA> m_primitiveDataRuns;               // +90
};
// The mesh tree of a compressed mesh shape.  src: PC_PDB_2019 (type name)
class hknpCompressedMeshShapeTree
    : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> {
};
// A tree of boxes stored four children to a node, for SIMD queries.  src: modding community (Buffout 4 PDB)
class hkcdSimdTree : public hkBaseObject {
public:
    // A node: four children's boxes and data.  src: PC_PDB_2019 (type name); fields not needed here
    struct Node {
        unsigned char pad00[0x70];
    };
    HK_FORCE_INLINE hkcdSimdTree() { clear(); }
    HK_FORCE_INLINE virtual ~hkcdSimdTree() {}
    // src: PC_PDB_2019 (bound name)
    void clear();
    hkArray<Node, hkContainerHeapAllocator> m_nodes;    // +08
    unsigned char pad18[0x8];
};
// The data of a compressed mesh shape: its mesh tree and a SIMD tree.  src: PC_PDB_2019 0x1415d6d10 (type, fields)
struct hknpCompressedMeshShapeData : public hkReferencedObject {
    // src: PC_PDB_2019 (bound name)
    hknpCompressedMeshShapeData();
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpCompressedMeshShapeData();

    hknpCompressedMeshShapeTree m_meshTree;    // +10
    hkcdSimdTree m_simdTree;                   // +B0
};

// Starts with an empty mesh tree and an empty SIMD tree.  src: PC_PDB_2019 0x1415d6d10
hknpCompressedMeshShapeData::hknpCompressedMeshShapeData()
{
}
}   // namespace ns_hknpCompressedMeshShapeData_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1415d7f80  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_dtor_hkcdStaticMeshTree {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x1415d7f80
extern unsigned int hkMemoryRouter_s_memoryRouter;


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkLifoAllocator
{
public:
	static void hkDeallocateStack(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem
{
	char m_pad[8];
};


template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	T* m_pLocal;
	int m_iLocalSize;

	~hkLocalArray()
	{
		if (m_pLocal == this->m_data)
			this->m_size = 0;

		hkLifoAllocator::hkDeallocateStack(m_pLocal, m_iLocalSize * (int)sizeof(T));
	}
};

template class hkLocalArray<Elem>;
}   // namespace ns_hkLocalArray_dtor_hkcdStaticMeshTree

// @f4 0x1415d82e0
namespace ns_hkcdStaticMeshTreeBase_BuildMapping_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
class hkcdStaticMeshTreeBase {
public:
    struct BuildMapping {
        ~BuildMapping();
        hkArray<int, hkContainerHeapAllocator> m_triangleMapping;   // 00
        hkArray<int, hkContainerHeapAllocator> m_sectionMapping;    // 10
        hkArray<uint8_t, hkContainerHeapAllocator> m_flags;         // 20
    };
};

// src: PC_PDB_2019 0x1415d82e0
hkcdStaticMeshTreeBase::BuildMapping::~BuildMapping() {
}
}   // namespace ns_hkcdStaticMeshTreeBase_BuildMapping_dtor

// @f4 0x1415d8850
namespace ns_hkcdStaticMeshTreeBase_dtor {
// src: PC_PDB_2019 0x1415d8850


extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct Elem5 {
    uint8_t b[5];
};

struct Elem96 {
    hkPodArray<uint32_t> m_unk00;
    uint8_t unk10[0x50];
};

class hkcdStaticMeshTreeBase {
public:
    ~hkcdStaticMeshTreeBase();
    hkPodArray<Elem5> m_unk00;            // +0x00
    uint8_t unk10[0x30];                  // +0x10
    hkObjArray<Elem96> m_unk40;           // +0x40
    hkPodArray<uint32_t> m_unk50;         // +0x50
    hkPodArray<uint16_t> m_unk60;         // +0x60
};

hkcdStaticMeshTreeBase::~hkcdStaticMeshTreeBase() {
}
}   // namespace ns_hkcdStaticMeshTreeBase_dtor

// @f4 0x1415da2d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkPointerMap_int {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;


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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1415da2d0
    // src: PC_PDB_2019 0x1415def80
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

typedef unsigned __int64 hkUlong;


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    ~hkMapBase();

    void clearAndDeallocate(hkMemoryAllocator& alloc);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    ~hkMap()
    {
        this->clearAndDeallocate(Allocator::get(this));
    }
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template void hkArrayBase<hkPointerMap<int, int, hkContainerHeapAllocator> >::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkPointerMap_int

// @f4 0x1415db950  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkPointerMap_int_int_hkContainerHeapAllocator_setSize {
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
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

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

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1415db950
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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


typedef unsigned __int64 hkUlong;


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkMapBase() : m_elem(0), m_numElems(0), m_hashMod(-1) {}
    ~hkMapBase();

    void clearAndDeallocate(hkMemoryAllocator& alloc);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    ~hkMap()
    {
        this->clearAndDeallocate(Allocator::get(this));
    }
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template void hkArrayBase<hkPointerMap<int, int, hkContainerHeapAllocator> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkPointerMap_int_int_hkContainerHeapAllocator_setSize

// @f4 0x1415dcd70  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape.cpp:1137
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_CustomGeometryConverter_appendCustomPrimitiveToGeometry {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometry : public hkReferencedObject {
    struct Triangle { int m_a, m_b, m_c, m_material; };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
    virtual ~hkGeometry();
    hkResult appendGeometry(const hkGeometry&, const hkMatrix4f*);
};
class hknpShape {
public:
    enum ConvexRadiusDisplayMode { NONE, PLANAR, ROUNDED };
};
class hknpShapeUtil {
public:
    static hkResult createConvexHullGeometry(const hkVector4f*, int, float,
                                             hknpShape::ConvexRadiusDisplayMode, hkGeometry*, int);
};
class hkGeometryUtils {
public:
    static void createCapsuleGeometry(const hkVector4f&, const hkVector4f&, float, int, int,
                                      const hkTransformf&, hkGeometry&);
    static void createSphere(const hkVector4f&, float, int, hkGeometry*, int);
};

namespace hkcdStaticTree {
struct Codec3Axis4 { hkUint8 m_xyz[3], m_data; };
struct Codec3Axis5;
template <class Codec> struct DynamicStorage {
    hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> struct Tree : Storage {
    hkAabb m_domain;
    void getNodeAabb(int node, hkAabb& aabb) const;
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
    struct CodecParameters {
        hkVector4f offset, scale;
    };
    struct Primitive {
        enum Type { INVALID, TRIANGLE, QUAD, CUSTOM };
        unsigned char m_indices[4];
        Type getType() const {
            const int d = m_indices[3], c = m_indices[2], b = m_indices[1];
            if (d == c) {
                if (c == b)
                    return CUSTOM;
                return TRIANGLE;
            }
            if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == b)
                return INVALID;
            return QUAD;
        }
    };
    struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
        float m_codecParms[6];
        unsigned m_firstPackedVertex;
        struct SharedVertices {
            unsigned m_data;
        } m_sharedVertices;
        struct Primitives {
            unsigned m_data;
        } m_primitives;
        struct DataRuns {
            unsigned m_data;
        } m_dataRuns;
        unsigned char m_numPackedVertices, m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page, m_flags, m_layerData, m_unusedData;
    };
};

template<class Packed, class Shared, int PackedBits, int SharedBits>
struct hkcdStaticMeshTreeCommonConfig {};
struct hknpCompressedMeshShapeTreeDataRun {
    hknpCompressedMeshShapeTreeDataRunData m_value;
    hkUint8 m_index, m_count;
};
template<class Config, class DataRun> struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase {
    struct Decoder {
        CodecParameters m_sharedParms, m_packedParms;
        const hkcdStaticMeshTree *m_mesh;
        const Section *m_section;
        const Primitive *m_primitives;
        const unsigned *m_packedVertices;
        const hkUint64 *m_sharedVertices;
        const unsigned short *m_sharedVerticesIndex;
        const DataRun *m_primitiveDataRuns;
        int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
    };
};
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned, hkUint64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun> MeshTree;

extern const hkQuadReal hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint;
extern const hkQuadReal hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
extern const char str_P_P4_Other_DevRel_Clients_Bethesda_Insti[], str_Compression_method[], str_not_implemented[];

// Packed vertices are stored in 64-bit words. Narrower vertices run in reverse order within each word.
static __forceinline int swap16(int i) { return (i & 0xfffffffc) - (i & 3) + 3; }
static __forceinline int swap32(int i) { return (i & 0xfffffffe) - (i & 1) + 1; }

static __forceinline int findLeafByValue(const MeshTree::Section* tree, int data)
{
    for (int i = 0; i < tree->m_nodes.getSize(); ++i) {
        const hkcdStaticTree::Codec3Axis4& node = tree->m_nodes[i];
        if (!(node.m_data & 1) && data == (node.m_data >> 1)) {
            return i;
        }
    }
    return -1;
}

static __forceinline void decode16(hkUint16 packed, const hkVector4f& origin, const hkVector4f& scale, hkVector4f& out)
{
    const __m128i xyz = _mm_setr_epi32(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
    out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(xyz), scale.m_quad), origin.m_quad);
}

static __forceinline void decode32(const hkUint32* packed, const hkVector4f& origin, const hkVector4f& scale, hkVector4f& out)
{
    const __m128i v = _mm_castps_si128(_mm_load_ss(reinterpret_cast<const float*>(packed)));
    const __m128i maskZ = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ, maskY = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY, maskX = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
    const __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(v, 22), 0), maskZ);
    const __m128i x = _mm_and_si128(v, maskX);
    const __m128i y = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(v, 11), 0), maskY);
    const __m128i xyz = _mm_or_si128(_mm_or_si128(z, x), y);
    out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(xyz), scale.m_quad), origin.m_quad);
}

static __forceinline void decode(const hkUint64* packed, const hkVector4f& origin, const hkVector4f& scale, hkVector4f& out)
{
    const __m128i v = _mm_castpd_si128(_mm_load_sd(reinterpret_cast<const double*>(packed)));
    const __m128i maskZ = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ, maskY = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY, maskX = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
    const __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(v, 10), 0x55), maskZ);
    const __m128i x = _mm_and_si128(v, maskX);
    const __m128i y = _mm_and_si128(_mm_srli_epi32(_mm_slli_si128(v, 2), 5), maskY);
    const __m128i xyz = _mm_or_si128(_mm_or_si128(z, x), y);
    out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(xyz), scale.m_quad), origin.m_quad);
}

static __forceinline const hknpCompressedMeshShapeTreeDataRun* getPrimitiveData(const MeshTree::Decoder& decoder, int primitiveIndex)
{
    const hknpCompressedMeshShapeTreeDataRun* runs = decoder.m_primitiveDataRuns;
    const hknpCompressedMeshShapeTreeDataRun* run = 0;
    int first = 0;
    int last = int(decoder.m_section->m_dataRuns.m_data & 255) - 1;
    int count = last - first + 1;
    while (count > 4) {
        const int middle = (last + first) >> 1;
        const int offset = primitiveIndex - runs[middle].m_index;
        if (offset >= 0) {
            if (offset < runs[middle].m_count) {
                run = &runs[middle];
                return run;
            }
            first = middle + 1;
        } else {
            last = middle;
        }
        count = last - first + 1;
    }
    {
        const hknpCompressedMeshShapeTreeDataRun* current = runs + first;
        for (int i = 0; i < count; ++i, ++current) {
            const int offset = primitiveIndex - current->m_index;
            if (offset >= 0 && offset < current->m_count) {
                run = current;
                break;
            }
        }
    }
    return run;
}

namespace {
class CustomGeometryConverter {
    hknpShape::ConvexRadiusDisplayMode m_radiusMode;
    float m_convexRadius;
public:
    virtual void appendCustomPrimitiveToGeometry(const MeshTree::Decoder&, int, hkGeometry&) const;
};

// src: PC_PDB_2019 0x1415dcd70
void CustomGeometryConverter::appendCustomPrimitiveToGeometry(const MeshTree::Decoder& decoder,
                                                              int primitiveIndex, hkGeometry& geometry) const
{
    const int material = getPrimitiveData(decoder, primitiveIndex)->m_value.m_data;
    hkVector4f origin, maximum;
    {
        hkAabb aabb;
        const MeshTree::Primitive& primitive = decoder.m_primitives[primitiveIndex];
        if (primitive.getType() == MeshTree::Primitive::CUSTOM)
            decoder.m_section->getNodeAabb(decoder.m_primitives[primitiveIndex].m_indices[1], aabb);
        else
            decoder.m_section->getNodeAabb(findLeafByValue(decoder.m_section, primitiveIndex), aabb);

        origin = aabb.m_min;
        maximum = aabb.m_max;
    }

    // The first word holds the vertex count, radius flags, compression method and shape type.
    const hkUint16* header = decoder.m_sharedVerticesIndex + decoder.m_primitives[primitiveIndex].m_indices[0];
    const hkUint16 info = header[0];
    float convexRadius = m_convexRadius;
    if (info & 0xc0)
        convexRadius = reinterpret_cast<const hkHalf*>(header + 2)->getFloat32();
    const int numVertices = hkMath::min2(int(info >> 8), 112);
    const hkUint16 firstPackedVertex = header[1];
    hkVector4f vertices[112];
    switch ((info >> 4) & 3) {
    case 0: {
        const hkUint64* packed = decoder.m_sharedVertices + firstPackedVertex;
        int i = 0;
        for (; i < numVertices - 1; i += 2) {
            hkVector4f* out = &vertices[i];
            decode(&packed[i], decoder.m_sharedParms.offset, decoder.m_sharedParms.scale, out[0]);
            decode(&packed[i + 1], decoder.m_sharedParms.offset, decoder.m_sharedParms.scale, out[1]);
        }
        for (; i < numVertices; ++i) {
            decode(&packed[i], decoder.m_sharedParms.offset, decoder.m_sharedParms.scale, vertices[i]);
        }
    } break;
    case 1: {
        hkVector4f scale;
        scale.setSub(maximum, origin);
        scale.m_quad = _mm_mul_ps(scale.m_quad, hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint);
        const hkUint32* packed =
            reinterpret_cast<const hkUint32*>(decoder.m_sharedVertices + firstPackedVertex);
        int i = 0;
        for (; i < numVertices - 1; i += 2) {
            hkVector4f* out = &vertices[i];
            decode32(&packed[swap32(i)], origin, scale, out[0]);
            decode32(&packed[swap32(i + 1)], origin, scale, out[1]);
        }
        for (; i < numVertices; ++i) {
            decode32(&packed[swap32(i)], origin, scale, vertices[i]);
        }
    } break;
    case 2: {
        hkVector4f scale;
        scale.setSub(maximum, origin);
        scale.m_quad = _mm_mul_ps(scale.m_quad, hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort);
        const hkUint16* packed =
            reinterpret_cast<const hkUint16*>(decoder.m_sharedVertices + firstPackedVertex);
        int i = 0;
        for (; i < numVertices - 1; i += 2) {
            hkVector4f* out = &vertices[i];
            decode16(packed[swap16(i)], origin, scale, out[0]);
            decode16(packed[swap16(i + 1)], origin, scale, out[1]);
        }
        for (; i < numVertices; ++i) {
            decode16(packed[swap16(i)], origin, scale, vertices[i]);
        }
    } break;
    default: {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << str_Compression_method
             << ((decoder.m_sharedVerticesIndex[decoder.m_primitives[primitiveIndex].m_indices[0]] >> 4) & 3)
             << str_not_implemented;
        if (hkError::messageError(0x902f09ed, assertBuf, str_P_P4_Other_DevRel_Clients_Bethesda_Insti, 499)) {
            __debugbreak();
        }
    } break;
    }

    const int type = decoder.m_sharedVerticesIndex[decoder.m_primitives[primitiveIndex].m_indices[0]] & 15;
    switch (type) {
    case 0:
        hkGeometryUtils::createSphere(vertices[0], convexRadius, 12, &geometry, material);
        break;
    case 1: {
        hkGeometry geometryTmp;
        hkGeometryUtils::createCapsuleGeometry(vertices[0], vertices[1], convexRadius, 1, 8,
                                               hkTransformf::getIdentity(), geometryTmp);
        geometry.appendGeometry(geometryTmp, 0);
        break;
    }
    case 2: {
        hkResult result = hknpShapeUtil::createConvexHullGeometry(vertices, numVertices, convexRadius,
                                                                  m_radiusMode, &geometry, material);
        (void)result;
        break;
    }
    }
}
}
}   // namespace ns_CustomGeometryConverter_appendCustomPrimitiveToGeometry
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415dd840  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:878
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_attachBranch {
// src: Havok hkcdDynamicTree (names, layouts and inlined helpers from the game's PDB records)

namespace hkcdDynamicTree {

template<class T0> struct Tree;
template<class T0> struct CodecRaw;
template<class T0> struct DefaultDynamicStorage;
template<int V0, class T1, class T2> struct DynamicStorage;

// Node with a 64-bit index codec: bounding box, parent index and two child indices.
template<> struct CodecRaw<unsigned __int64>
{
    void getAabb(hkAabb& aabb) const { aabb.m_min = m_aabb.m_min; aabb.m_max = m_aabb.m_max; }
    void setAabb(const hkAabb& aabb) { m_aabb.m_min = aabb.m_min; m_aabb.m_max = aabb.m_max; }
    unsigned __int64 getChild(int i) const { return m_children[i]; }
    void setChild(int i, unsigned __int64 child) { m_children[i] = child; }
    unsigned __int64 getParent() const { return m_parent; }
    void setParent(unsigned __int64 parent) { m_parent = parent; }
    unsigned int isInternal() const { return (unsigned int)getChild(0); }

    hkAabb m_aabb;                     // 0x00
    unsigned __int64 m_parent;         // 0x20
    unsigned __int64 m_children[2];    // 0x28
};

struct CodecRawUlong : public CodecRaw<unsigned __int64>
{
};

struct AnisotropicMetric
{
};

template<> struct DynamicStorage<0, AnisotropicMetric, CodecRawUlong> : public AnisotropicMetric
{
    hkResult reserveNodes(int numAdditionalNodes);

    // Free nodes form a list threaded through the first word of each node.
    __forceinline unsigned __int64 allocateNode()
    {
        if (!m_firstFree) reserveNodes(1);
        unsigned __int64 newNode = m_firstFree;
        m_firstFree = *reinterpret_cast<unsigned __int64*>(&m_nodes[(int)newNode]);
        return newNode;
    }

    __forceinline void releaseNode(unsigned __int64 i)
    {
        *reinterpret_cast<unsigned __int64*>(&m_nodes[(int)i]) = m_firstFree;
        m_firstFree = i;
    }

    hkArray<CodecRawUlong, hkContainerHeapAllocator> m_nodes;   // 0x00
    unsigned __int64 m_firstFree;                               // 0x10
};

template<> struct DefaultDynamicStorage<CodecRawUlong> : public DynamicStorage<0, AnisotropicMetric, CodecRawUlong>
{
};

struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
{
};

template<> struct Tree<DynamicStoragePtr> : public DynamicStoragePtr
{
    void attachBranch(const Tree<DynamicStoragePtr>& branch, unsigned __int64 leaf);

    CodecRawUlong* getNode(unsigned __int64 i) { return m_nodes.begin() + i; }
    const CodecRawUlong* getNode(unsigned __int64 i) const { return m_nodes.begin() + i; }

    int internalIndex(unsigned __int64 parent, unsigned __int64 child) const { return getNode(parent)->getChild(1) == child; }

    __forceinline unsigned __int64 nextRightNode(unsigned __int64 root, unsigned __int64 node) const
    {
        unsigned __int64 parent = getNode(node)->getParent();
        unsigned __int64 rightNode = node;
        while (parent != root && internalIndex(parent, rightNode))
        {
            rightNode = parent;
            parent = getNode(parent)->getParent();
        }
        unsigned __int64 next = parent ? getNode(parent)->getChild(1) : rightNode;
        if (parent == root && next == rightNode) return 0;
        return next;
    }

    __forceinline unsigned __int64 nextLeftNode(unsigned __int64 root, unsigned __int64 node) const
    {
        if (node)
        {
            if (getNode(node)->isInternal()) return getNode(node)->getChild(0);
            return nextRightNode(root, node);
        }
        return 0;
    }

    __forceinline void collectNodes(unsigned __int64 parent, hkArray<unsigned __int64, hkContainerHeapAllocator>& nodes) const
    {
        if (parent)
        {
            nodes.pushBack(parent);
            if (getNode(parent)->isInternal())
            {
                for (unsigned __int64 i = getNode(parent)->getChild(0); i; i = nextLeftNode(parent, i)) nodes.pushBack(i);
            }
        }
    }

    unsigned int m_numLeaves;   // 0x18
    unsigned int m_path;        // 0x1c
    unsigned __int64 m_root;    // 0x20
};

template <typename NODE>
static __forceinline void cloneNode(const NODE* src, NODE* dst)
{
    hkAabb aabb;
    src->getAabb(aabb);
    const unsigned __int64 parent = src->getParent();
    const unsigned __int64 child0 = src->getChild(0);
    const unsigned __int64 child1 = src->getChild(1);
    dst->setAabb(aabb);
    dst->setParent(parent);
    dst->setChild(0, child0);
    dst->setChild(1, child1);
}

// Replaces the leaf with a copy of every node of the branch, remapping parent and child indices into this tree.
void Tree<DynamicStoragePtr>::attachBranch(const Tree<DynamicStoragePtr>& branch, unsigned __int64 leaf)
{
    hkArray<unsigned __int64, hkContainerHeapAllocator> nodes;
    branch.collectNodes(branch.m_root, nodes);
    hkArray<unsigned __int64, hkContainerHeapAllocator> newNodes;
    newNodes.setSize(nodes.getSize());
    hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator> indexMap;
    indexMap.reserve(nodes.getSize() + 1);
    indexMap.insert(0, getNode(leaf)->getParent());
    releaseNode(leaf);
    m_numLeaves += branch.m_numLeaves - 1;
    for (int i = 0; i < newNodes.getSize(); i++)
    {
        newNodes[i] = allocateNode();
        cloneNode(branch.getNode(nodes[i]), getNode(newNodes[i]));
        indexMap.insert(nodes[i], newNodes[i]);
    }
    for (int i = 0; i < newNodes.getSize(); i++)
    {
        CodecRawUlong* nodePtr = getNode(newNodes[i]);
        nodePtr->setParent(indexMap.getValue(indexMap.findKey((int)nodePtr->getParent())));
        if (nodePtr->isInternal())
        {
            nodePtr->setChild(0, indexMap.getValue(indexMap.findKey((int)nodePtr->getChild(0))));
            nodePtr->setChild(1, indexMap.getValue(indexMap.findKey((int)nodePtr->getChild(1))));
        }
    }
}

}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_attachBranch

// @f4 0x1415def80  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkPointerMap_int_int_hkContainerHeapAllocator_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;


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
    // src: PC_PDB_2019 0x1415def80
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1415def80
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

typedef unsigned __int64 hkUlong;


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    ~hkMapBase();

    void clearAndDeallocate(hkMemoryAllocator& alloc);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    ~hkMap()
    {
        this->clearAndDeallocate(Allocator::get(this));
    }
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template void hkArrayBase<hkPointerMap<int, int, hkContainerHeapAllocator> >::clear();
}   // namespace ns_hkArrayBase_hkPointerMap_int_int_hkContainerHeapAllocator_clear

// @f4 0x1415e17d0  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeInternals.inl:322
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeInternals_decodeCustomPrimitive {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HKVOLATILE_SPECIAL_MEMBERS

// Havok 2014.1 compressed mesh shape cast (hknpCompressedMeshShape.cpp): a leaf of the mesh tree is one primitive,
// decoded into the context's target triangle (triangles and quads) or into a convex shape built on the stack
// (custom primitives), then cast against with the collision query dispatcher.


template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
		__forceinline int getSize() const { return m_size; }
		__forceinline void _setSize(int size) { m_size = hkUint16(size); }
		__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// The vertex codecs' component masks and the inverse quantization scales of the custom primitive vertex formats.
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort;
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// Vertex quantized in an integer: X and Y bits from the bottom, Z in the remaining top bits.
	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
	};
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>
{
	static __forceinline void decode(const hkUint32& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<1>(&packed);
		hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.m_quad = _mm_and_si128(z.m_quad, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ);
		hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.m_quad = _mm_and_si128(y.m_quad, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY);
		hkIntVector x; x.m_quad = _mm_and_si128(value.m_quad, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		hkVector4f result; result.setAddMul(offset, v, scale);
		vertexOut = result;
	}

	static __forceinline void decode(const hkUint32& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&packed));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.m_quad = _mm_and_si128(z.m_quad, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ);
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.m_quad = _mm_and_si128(y.m_quad, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY);
		hkIntVector x; x.m_quad = _mm_and_si128(value.m_quad, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		hkVector4f result; result.setAddMul(offset, v, scale);
		vertexOut = result;
	}

	static __forceinline void decode(const hkUint64& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> hkcdPackedVertexCodec;
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> hkcdSharedVertexCodec;

namespace hkcdStaticTree
{
	struct Codec3Axis4
	{
		__forceinline int getData() const { return m_data >> 1; }

		hkUint8 m_xyz[3];
		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		struct Slot
		{
			hkAabb m_aabb;
			int m_index;
		};

		struct NodeContext : public Slot
		{
			const Codec3Axis4* m_node;
		};

		__forceinline int findLeafByValue(int value) const
		{
			for (int i = 0; i < this->m_nodes.getSize(); ++i)
			{
				const Codec3Axis4& node = this->m_nodes[i];
				if (!(node.m_data & 1) && value == (node.m_data >> 1))
				{
					return i;
				}
			}
			return -1;
		}
		void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
	};
}

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshSection : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getNumDataRuns() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};



typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpCollisionQueryCollector;





class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};


struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkVector4f m_origin;
	hkVector4f m_direction;
};

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		enum ScaleMode
		{
			SCALE_SURFACE,
			SCALE_VERTICES
		};

		__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType)
		{
			m_properties = 0;
			m_flags.clear();
			m_numShapeKeyBits = 0;
			m_dispatchType = hkUint8(dispatchType);
			m_convexRadius = 0.0f;
			m_userData = 0;
		}

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		:	hknpShape(hknpCollisionDispatchType::CONVEX)
		{
			m_flags.orWith(IS_CONVEX_SHAPE);
			m_convexRadius = radius;
			m_vertices._setOffset(sizeOfBaseClass - 0x30);
			m_vertices._setSize(numVertices);
		}

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }
		__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpSphereShape : public hknpConvexShape
{
	public:

		__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		:	hknpConvexShape(4, radius, sizeof(hknpSphereShape))
		{
			m_flags.setAll(IS_CONVEX_SHAPE | IS_TRIANGLE_OR_QUAD_SHAPE | IS_SPHERE_SHAPE);
			hkcdVertex* vertices = getVertices();
			vertices[0] = static_cast<const hkcdVertex&>(center);
			vertices[1] = static_cast<const hkcdVertex&>(center);
			vertices[2] = static_cast<const hkcdVertex&>(center);
			vertices[3] = static_cast<const hkcdVertex&>(center);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(0);
			vertices[2].setInt24W(0);
			vertices[3].setInt24W(0);
		}

		virtual hknpShapeType::Enum getType() const;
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

		__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		:	hknpConvexShape(numVertices, radius, sizeOfBaseClass)
		{
			m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
			const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
			const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
			const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
			const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
			m_planes._setSize(numPlanes);
			m_planes._setOffset(verticesEnd - 0x40);
			m_faces._setSize(numFaces);
			m_faces._setOffset(planesEnd - 0x44);
			m_indices._setSize(numIndices);
			m_indices._setOffset(facesEnd - 0x48);
		}

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:

		__forceinline hknpCapsuleShape(hkVector4fParameter a, hkVector4fParameter b, hkReal radius)
		:	hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
		{
			init(a, b);
		}

		virtual hknpShapeType::Enum getType() const;

	protected:

		void init(hkVector4fParameter a, hkVector4fParameter b);

	public:

		hkVector4f m_a;
		hkVector4f m_b;
};

namespace hkcdTriangleUtil
{
	__forceinline void calcNonUnitNormal(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkVector4f& normalOut)
	{
		hkVector4f vAB; vAB.setSub(vB, vA);
		hkVector4f vAC; vAC.setSub(vC, vA);
		normalOut.setCross(vAB, vAC);
	}
}


class hknpCollisionQueryDispatcherBase
{
	public:

		void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
			const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
			const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
			const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
			hknpCollisionQueryCollector* startPointCollector) const;
};

namespace hknpShapeUtil
{
	void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
		hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
		hkVector4f* __restrict offsetOut);
}

class hkBitField
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitField m_quadIsFlat;
};

struct SharedCodec
{
	static __forceinline int fetchIndex(int i) { return i; }
	static __forceinline void decode(const hkUint64& packed, const hkcdStaticMeshTreeBase::VertexDecoder& params, hkVector4f& out) { hkcdSharedVertexCodec::decode(packed, params, out); }
};
struct Codec32
{
	static __forceinline int fetchIndex(hkUint32 i) { return int((i & ~hkUint32(1)) - (i & 1) + 1); }
	static __forceinline void decode(const hkUint32& packed, const hkcdStaticMeshTreeBase::VertexDecoder& params, hkVector4f& out) { hkcdPackedVertexCodec::decode(packed, params.m_offset, params.m_scale, out); }
};
struct Codec16
{
	static __forceinline int fetchIndex(hkUint32 i) { return int((i & ~hkUint32(3)) - (i & 3) + 3); }
	static __forceinline void decode(hkUint32 packed, const hkcdStaticMeshTreeBase::VertexDecoder& params, hkVector4f& out)
	{
		hkIntVector xyz; xyz.set(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
		hkVector4f v; xyz.convertS32ToF32(v);
		out.setAddMul(params.m_offset, v, params.m_scale);
	}
};

template <typename TYPE, typename SHARED, int BITS_PACKED, int BITS_SHARED>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		__forceinline const hkUint16* getCustomPrimitiveNumTags(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]];
		}

		// Index of the i-th N-bit word of a stream of big-endian 64-bit words.
		template <int N>
		static __forceinline int fetchIndex(hkUint32 i) { return int((i & ~hkUint32(N - 1)) - (i & (N - 1)) + (N - 1)); }

		static __forceinline void decodeVertex16(hkUint32 packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
		{
			hkIntVector xyz; xyz.set(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
			hkVector4f v; xyz.convertS32ToF32(v);
			vertexOut.setAddMul(offset, v, scale);
		}

		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (m_primitives[primitiveIndex].getType() == hkcdStaticMeshTreeBase::Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].m_indices[1], aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, hkVector4f* __restrict verticesOut, int maxVertices) const
		{
			const int customIndex = m_primitives[primitiveIndex].m_indices[0];
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
				case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
						hkcdSharedVertexCodec::decode(data[i + 1], m_sharedDecoder, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
					}
				}
				break;

				case 1:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				case 2:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
						decodeVertex16(data16[fetchIndex<4>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				default:
				{
					if(1) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << "Compression method #" << ((getCustomPrimitiveNumTags(primitiveIndex)[0] >> 4) & 3) << " not implemented"; if ( hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499) ) { __debugbreak();; } } else;
				}
				break;
			}
			return count;
		}


		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshSection* m_section;
		const hkcdStaticMeshTreeBase::Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DATARUN* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
	};
};


typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> hknpCompressedMeshShapeTreeBase;

class hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape
{
	public:

		hknpConvexShape* decodeCustomPrimitive(hknpCompressedMeshShapeTreeBase::Decoder& decoder, int primitiveIndex, const hkVector4f& scale, hkUint8* buffer, int bufferSize) const;
};

// src: PC_PDB_2019 0x1415e17d0
hknpConvexShape* hknpCompressedMeshShapeInternals::decodeCustomPrimitive(hknpCompressedMeshShapeTreeBase::Decoder& decoder, int primitiveIndex, const hkVector4f& scale, hkUint8* buffer, int bufferSize) const
{
		const hkUint16* header = decoder.getCustomPrimitiveNumTags(primitiveIndex);
		hkReal convexRadius;
		if ((header[0] >> 6) & 3)
		{
			convexRadius = reinterpret_cast<const hkHalf*>(&header[2])->getReal();
		}
		else
		{
			convexRadius = m_convexRadius;
		}

		hkAabb aabb;
		if (((header[0] >> 4) & 3) == 0)
		{
			aabb.setEmpty();
		}
		else
		{
			decoder.getPrimitiveAabb(primitiveIndex, aabb);
		}

		const hkUint16 info = decoder.getCustomPrimitiveNumTags(primitiveIndex)[0];
		int numVertices = info >> 8;
		const int primitiveType = info & 0xf;
		int numVerticesPadded = HK_NEXT_MULTIPLE_OF(4, numVertices);

		hkcdVertex vertexBuffer[2];
		hknpConvexShape* convexShape;
		hkcdVertex* vertices;
		if (primitiveType == 2)
		{
			hknpConvexShape* convex = new (buffer) hknpConvexShape(numVerticesPadded, convexRadius, sizeof(hknpConvexShape));
			convex->setMemorySizeAndFlags(0);
			vertices = convex->getVertices();
			convexShape = convex;
		}
		else
		{
			convexRadius = convexRadius * scale(0);
			convexShape = 0;
			vertices = vertexBuffer;
		}

		decoder.getCustomPrimitiveVertices(primitiveIndex, aabb, vertices, numVertices);

		if (primitiveType == 0)
		{
			hknpSphereShape* sphere = new (buffer) hknpSphereShape(vertices[0], convexRadius);
			sphere->setMemorySizeAndFlags(0);
			convexShape = sphere;
		}
		else if (primitiveType == 1)
		{
			hknpCapsuleShape* capsule = new (buffer) hknpCapsuleShape(vertices[0], vertices[1], convexRadius);
			capsule->setMemorySizeAndFlags(0);
			numVertices = 8;
			numVerticesPadded = numVertices;
			convexShape = capsule;
		}

		hkcdVertex* shapeVertices = convexShape->getVertices();
		for (int i = 0; i < numVertices; ++i)
		{
			shapeVertices[i].mul(scale);
			shapeVertices[i].setInt24W(i);
		}
		hkInt64 dst = numVertices;
		for (int i = numVertices; i < numVerticesPadded; ++i)
		{
			shapeVertices[dst] = shapeVertices[numVertices - 1];
			dst++;
		}
		return convexShape;
	}
}   // namespace ns_hknpCompressedMeshShapeInternals_decodeCustomPrimitive
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141600f90  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:711
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_rebuildGlobalSAH {
extern const char str_empty_49[];
extern const char str_empty_29[];
extern const char str_P_P4_Other_DevRel_Clients_Bethesda_Insti_3[];
namespace hkcdDynamicTree {
struct CodecRawUlong {
  hkAabb m_aabb;
  hkUlong m_parent, m_children[2];
};
struct DynamicStoragePtr {
  hkArray<CodecRawUlong> m_nodes;
  hkUlong m_firstFree;
  DynamicStoragePtr() : m_firstFree(0) {}
};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path;
  hkUlong m_root;
  Tree() {
    m_nodes.clearAndDeallocate();
    m_firstFree = 0;
    m_root = 0;
    m_path = 0;
    m_numLeaves = 0;
  }
  template <class Other> void copyTo(Other &output) const;
  hkSimdFloat32 computeCost() const;
  hkResult rebuildBranchSAH(hkUlong branch, hkBool minimize, int numBins,
                            int bottomUpThreshold);
  void rebuildGlobalSAH(int minBins, int maxBins, int step);
};

// src: PC_PDB_2019 0x141600f90
template <>
void Tree<DynamicStoragePtr>::rebuildGlobalSAH(int minBins, int maxBins,
                                               int step) {
  Tree current;
  copyTo(current);
  hkSimdFloat32 initial;
  {
    const hkSimdFloat32 measured = current.computeCost();
    initial = measured;
  }
  if (minBins <= maxBins) {
    hkSimdFloat32 cost;
    cost = initial;
    for (int i = minBins; i <= maxBins; i += step) {
      rebuildBranchSAH(m_root, true, i, 16);
      hkSimdFloat32 newCost;
      {
        const hkSimdFloat32 &measured = computeCost();
        newCost.m_real = measured.m_real;
      }
      if (newCost < cost) {
        {
          char reportBuf[512];
          hkErrStream ostr(reportBuf, sizeof(reportBuf));
          ostr << str_empty_49 << i << str_empty_29 << newCost.getReal();
          hkError::messageReport(-1, reportBuf, str_P_P4_Other_DevRel_Clients_Bethesda_Insti_3, 720);
        }
        copyTo(current);
        cost = newCost;
      }
    }
  }
  current.copyTo(*this);
}
} // namespace hkcdDynamicTree
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_rebuildGlobalSAH
