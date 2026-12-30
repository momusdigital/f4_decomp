#include "types/hkRefCountedProperties.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" {
extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[33];
}
#define g_vectorfConstants g_vectorfConstants_2
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdStaticTree {
struct Codec3Axis {
  hkUint8 m_xyz[3];
  hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
  static __forceinline void unpack(const hkAabb &parent, const Codec3Axis &leftNode,
                                   const Codec3Axis &rightNode, hkAabb &leftOut, hkAabb &rightOut) {
    const __m128 scale = _mm_mul_ps(_mm_sub_ps(parent.m_max.m_quad, parent.m_min.m_quad),
                                     g_vectorfConstants[HK_QUADREAL_INV_226]);
    const hkIntVector &mask = hkcdStaticTree_Codec3Axis_v_mask;

    hkIntVector v0;
    v0.loadNotAligned<1>((const hkUint32 *)leftNode.m_xyz);
    v0.m_quad = _mm_unpacklo_epi16(_mm_unpacklo_epi8(v0.m_quad, _mm_setzero_si128()), _mm_setzero_si128());
    hkIntVector hi0;
    hi0.m_quad = _mm_srli_epi32(v0.m_quad, 4);
    hkIntVector lo0;
    lo0.m_quad = _mm_and_si128(v0.m_quad, mask.m_quad);

    hkIntVector v1;
    v1.loadNotAligned<1>((const hkUint32 *)rightNode.m_xyz);
    v1.m_quad = _mm_unpacklo_epi16(_mm_unpacklo_epi8(v1.m_quad, _mm_setzero_si128()), _mm_setzero_si128());
    hkIntVector hi1;
    hi1.m_quad = _mm_srli_epi32(v1.m_quad, 4);
    hkIntVector lo1;
    lo1.m_quad = _mm_and_si128(v1.m_quad, mask.m_quad);

    hkVector4f fLo0, fHi0, fLo1, fHi1;
    hi0.convertS32ToF32(fHi0);
    lo0.convertS32ToF32(fLo0);
    hi1.convertS32ToF32(fHi1);
    lo1.convertS32ToF32(fLo1);

    fLo0.m_quad = _mm_mul_ps(fLo0.m_quad, fLo0.m_quad);
    fHi0.m_quad = _mm_mul_ps(fHi0.m_quad, fHi0.m_quad);
    fLo1.m_quad = _mm_mul_ps(fLo1.m_quad, fLo1.m_quad);
    fHi1.m_quad = _mm_mul_ps(fHi1.m_quad, fHi1.m_quad);
    leftOut.m_min.m_quad = _mm_add_ps(parent.m_min.m_quad, _mm_mul_ps(fHi0.m_quad, scale));
    leftOut.m_max.m_quad = _mm_sub_ps(parent.m_max.m_quad, _mm_mul_ps(fLo0.m_quad, scale));
    rightOut.m_min.m_quad = _mm_add_ps(parent.m_min.m_quad, _mm_mul_ps(fHi1.m_quad, scale));
    rightOut.m_max.m_quad = _mm_sub_ps(parent.m_max.m_quad, _mm_mul_ps(fLo1.m_quad, scale));
  }
};

struct Codec3Axis6 : Codec3Axis {
  hkUint8 m_hiData;
  hkUint16 m_loData;
  hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
  __forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
  __forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
  __forceinline int getData() const { return (unsigned(m_hiData) << 16) | unsigned(m_loData); }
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
  __forceinline void initializeRootContext(NodeContext &context, bool prefetch = true) const {
    context.m_aabb = m_domain;
    context.m_node = this->getNode(0, prefetch);
    context.m_index = 0;
  }
  __forceinline hkBool32 isInternal(const NodeContext &context) const { return context.m_node->isInternal(); }
  __forceinline void setContextFromSlot(const Slot &slot, NodeContext &context, bool prefetch = true) const {
    context.m_aabb = slot.m_aabb;
    context.m_index = slot.m_index;
    context.m_node = this->getNode(slot.m_index, prefetch);
  }
  __forceinline void setSlotFromContext(const NodeContext &context, Slot &slot) const { slot = context; }
  __forceinline void fetchChildren(const NodeContext &parent, NodeContext *children,
                                   bool prefetch = true) const {
    const int leftIdx = (int)parent.m_index + 1;
    const int rightIdx = (int)parent.m_index + parent.m_node->getDelta() * 2;
    children[0].m_index = leftIdx;
    children[1].m_index = rightIdx;
    const Codec *left = this->getNode(leftIdx, prefetch);
    const Codec *right = this->getNode(rightIdx, prefetch);
    children[0].m_node = left;
    children[1].m_node = right;
    Codec3Axis::unpack(parent.m_aabb, *left, *right, children[0].m_aabb, children[1].m_aabb);
  }
  template <typename QUERY> __forceinline void processLeaf(const NodeContext &context, QUERY &query) const {
    query.processLeaf(context);
  }
};

class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
} // namespace hkcdStaticTree

template <typename T> class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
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
  hkUint32 m_collisionFilterInfo;
  hkUint64 m_userData;
  __forceinline hknpQueryFilterData() {
    m_materialId.m_value = 0xffff;
    m_collisionFilterInfo = 0;
    m_userData = 0;
  }
};

struct hknpCollisionQuery {
  hknpCollisionFilter *m_filter;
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
    hkUint32 m_shapeKey;
    hkUint32 m_shapeCollisionFilterInfo;
    hkUint64 m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  hknpCollisionQueryType::Enum m_queryType;
  hkUint32 m_hitResult;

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
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hkUint8) const = 0;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData &,
                                  const hknpBody &) const = 0;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const = 0;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput &,
                                  const FilterInput &) const = 0;
};

struct hknpShapeTagCodec : public hkReferencedObject {
  hkUint8 m_type;
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const = 0;
  virtual void decode(hkUint16, hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *,
                      const hknpShape *, hkUint32, const hknpShape *, hknpQueryFilterData *) const = 0;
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
  __forceinline const hknpExternMeshShapeGeometry *getGeometry() const { return m_geometry; }
};

struct hknpAabbQueryUtil {
  static __forceinline void addHit(const hknpBody *queryBody,
                                   const hknpBody *targetBody, hkUint32 targetShapeKey,
                                   hknpCollisionQueryCollector *collector) {
    hknpCollisionResult result;
    result.m_queryType = hknpCollisionQueryType::AABB_OVERLAPS;
    result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id : hknpBodyId(0x7fffffff);
    result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId(0x7fffffff);
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    collector->addHit(result);
  }
  static __forceinline void addHit(const hknpBody *queryBody,
                                   const hknpQueryFilterData &queryShapeFilterData,
                                   const hknpBody *targetBody, hkUint32 targetShapeKey,
                                   const hknpQueryFilterData &targetShapeFilterData,
                                   hknpCollisionQueryCollector *collector) {
    hknpCollisionResult result;
    result.m_queryType = hknpCollisionQueryType::AABB_OVERLAPS;
    result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id : hknpBodyId(0x7fffffff);
    result.m_queryBodyInfo.m_shapeMaterialId = queryShapeFilterData.m_materialId;
    result.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryShapeFilterData.m_collisionFilterInfo;
    result.m_queryBodyInfo.m_shapeUserData = queryShapeFilterData.m_userData;
    result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId(0x7fffffff);
    result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
    result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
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

  __forceinline hkUint32
  processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext &context) {
    const hkUint32 triIdx = context.m_node->getData();
    return processLeaf((int)triIdx);
  }
  __forceinline hkUint32 processLeaf(int leafShapeKey) {
    const int triIdx = leafShapeKey;
    const hkUint32 shapeKey =
        m_targetShapeInfo->m_shapeKeyPath.makeKey(triIdx, m_targetShape->getNumShapeKeyBits());
    if (m_queryContext->m_shapeTagCodec) {
      hknpQueryFilterData targetFilterData = *m_targetShapeFilterData;
      const hkUint16 tag = m_targetShape->getGeometry()->getTriangleShapeTag(triIdx);
      m_shapeTagCodec->decode(tag, hknpCollisionQueryType::AABB_OVERLAPS, m_targetShapeInfo->m_body,
                              m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, 0, &targetFilterData);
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

        if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::AABB_OVERLAPS, true, inputA,
                                                   inputB)) {
          return 1;
        }
      }
      hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_query->m_filterData, m_targetShapeInfo->m_body,
                                shapeKey, targetFilterData, m_collector);
    } else {
      hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
    }
    return 1;
  }
};
} // namespace hknpExternMeshShapeInternals

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries {
  template <typename QUERY> struct BaseWrapper {
    QUERY &m_query;
    __forceinline BaseWrapper(QUERY &q) : m_query(q) {}
  };

  template <typename QUERY> struct AabbOverlapsNearMissAabbWrapper : BaseWrapper<QUERY> {
    hkAabb m_aabb;
    hkAabb m_nearMissAabb;
    template <typename NODE_CONTEXT> __forceinline hkBool32 processNode(const NODE_CONTEXT &context) {
      const hkVector4f &queryMin = m_aabb.m_min;
      const hkVector4Comparison above = queryMin.lessEqual(context.m_aabb.m_max);
      const hkVector4f oldMin = m_nearMissAabb.m_min;
      const hkVector4Comparison below = context.m_aabb.m_min.lessEqual(m_aabb.m_max);
      hkVector4Comparison overlap;
      overlap.m_mask = _mm_and_ps(above.m_mask, below.m_mask);
      hkVector4f min;
      min.m_quad = _mm_max_ps(oldMin.m_quad, context.m_aabb.m_max.m_quad);
      m_nearMissAabb.m_min.setSelect(above, oldMin, min);
      hkVector4f max;
      max.m_quad = _mm_min_ps(m_nearMissAabb.m_max.m_quad, context.m_aabb.m_min.m_quad);
      m_nearMissAabb.m_max.setSelect(below, m_nearMissAabb.m_max, max);
      return overlap.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
    }
    template <typename NODE_CONTEXT> __forceinline void processLeaf(const NODE_CONTEXT &context) {
      this->m_query.processLeaf(context);
    }
    template <typename NODE_CONTEXT> __forceinline hkBool32 testChild(const NODE_CONTEXT &child, hkAabb &nearBox) {
      hkVector4Comparison above = m_aabb.m_min.lessEqual(child.m_aabb.m_max);
      hkVector4Comparison below = child.m_aabb.m_min.lessEqual(m_aabb.m_max);
      hkVector4f upper, lower;
      upper.setMin(nearBox.m_max, child.m_aabb.m_min);
      lower.setMax(nearBox.m_min, child.m_aabb.m_max);
      hkVector4Comparison both;
      both.setAnd(above, below);
      nearBox.m_min.setSelect(above, nearBox.m_min, lower);
      nearBox.m_max.setSelect(below, nearBox.m_max, upper);
      return both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
    }
    template <typename NODE_CONTEXT> __forceinline hkUint32 call(const NODE_CONTEXT *children) {
      return (testChild(children[0], m_nearMissAabb) ? 1 : 0) |
             (testChild(children[1], m_nearMissAabb) ? 2 : 0);
    }
    __forceinline int select() const { return 0; }
  };

  template <typename TREE, typename STACK, typename QUERY>
  static void unary(const TREE &tree, STACK &stackInstance, QUERY &query);
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE &tree, STACK &stackInstance,
                                                                   QUERY &query) {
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
              tree.setSlotFromContext(children[1 - order], stackInstance.push());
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

// src: PC_PDB_2019 0x141686000
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdStaticTree::DefaultTreeStorage6,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNearMissAabbWrapper<
        hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>>>(
    const hkcdStaticTree::DefaultTreeStorage6 &,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> &,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNearMissAabbWrapper<
        hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>> &);
