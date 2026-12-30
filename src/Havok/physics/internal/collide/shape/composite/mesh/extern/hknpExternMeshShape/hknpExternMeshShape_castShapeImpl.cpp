#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#include "hkcdRay.h"
#include "havok_base.h"
#include "shared/hknpQueryFilterData.h"
#include "hknpCollisionTypes.h"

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
        result.getColumn(0).setMul(source.getColumn<0>(), m_shapeScale.getComponent<0>());
        result.getColumn(1).setMul(source.getColumn<1>(), m_shapeScale.getComponent<1>());
        result.getColumn(2).setMul(source.getColumn<2>(), m_shapeScale.getComponent<2>());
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
class DynamicStorage6;
class DefaultTreeStorage6 {
  public:
    typedef DynamicStorage6 Storage;
    char m_tree[0x30];
};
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
struct hknpExternMeshShapeData : hkReferencedObject {
    hkcdStaticTree::DefaultTreeStorage6 m_aabbTree;
    hkcdSimdTree m_simdTree;
};
class hknpExternMeshShape : public hknpShape {
  public:
    char m_compositeData[0x60 - sizeof(hknpShape)];
    const class hknpExternMeshShapeGeometry *m_geometry;
    const hknpExternMeshShapeData *m_boundingVolumeData;
    const hknpExternMeshShapeData &getBoundingVolumeData() const { return *m_boundingVolumeData; }
    static void castShapeImpl(hknpCollisionQueryContext *, const hknpShapeCastQuery &,
                              const hknpShapeQueryInfo &, const hknpShape *,
                              const hknpQueryFilterData &, const hknpShapeQueryInfo &, bool,
                              hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
};
namespace hknpExternMeshShapeInternals {
struct BaseQuery {
    const hknpExternMeshShape *m_targetShape;
};
struct ShapeCastQueryBase : BaseQuery {
    hkTransformf m_queryToMesh;
    hknpCollisionQueryContext *m_queryContext;
    const hknpShapeCastQuery *m_query;
    const hknpShapeQueryInfo *m_queryShapeInfo;
    const hknpQueryFilterData *m_targetShapeFilterData;
    const hknpShapeTagCodec *m_targetShapeTagCodec;
    const hknpShapeQueryInfo *m_targetShapeInfo;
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
}
template <template <int, class> class Stack, int Capacity, int Options> struct hkcdTreeQueries {
    template <class Tree, class Query>
    static void aabbCastExternal(const Tree &, const hkcdRay &, const hkVector4f &, Query &);
    template <class Tree, class StackType, class Query>
    static void unary(const Tree &, StackType &, Query &);
    template <class Tree, class Query> static __forceinline void unary(const Tree &tree, Query &query) {
        Stack<Capacity, typename hkcdStaticTree::Tree<typename Tree::Storage>::Slot> stack;
        unary(tree, stack, query);
    }
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshQueries;
using namespace hknpExternMeshShapeInternals;
static __forceinline void setOriginDirection(hkcdRay &ray, const hkVector4f &origin,
                                             const hkVector4f &direction) {
    hkVector4f dir;
    dir.setXYZ_W(direction, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    dir.zeroIfTrue(dir.equalZero());
    hkVector4f inverse;
    inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
    inverse.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray.m_origin = origin;
    ray.m_direction = dir;
    ray.m_invDirection = inverse;
}
// src: PC_PDB_2019 0x14165e570
void hknpExternMeshShape::castShapeImpl(
    hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
    const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
    bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector,
    hknpCollisionQueryCollector *startCollector) {
    const hknpExternMeshShape *target = static_cast<const hknpExternMeshShape *>(targetShape);
    hkTransformf queryToTarget;
    queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);
    hkSimdFloat32 aabbExpansion;
    aabbExpansion.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(),
                         hkSimdFloat32::fromFloat(query.m_startTolerance));
    if (!targetShapeInfo.m_shapeIsScaled) {
        hkTransformf queryToTargetWithScale;
        queryShapeInfo.setTransformWithScale(queryToTarget, queryToTargetWithScale);
        hkAabb localQueryAabb;
        query.m_shape->calcAabb(queryToTargetWithScale, localQueryAabb);
        localQueryAabb.expandBy(aabbExpansion);
        hkVector4f rayStart;
        localQueryAabb.getCenter(rayStart);
        hkcdRay emsInternalRay;
        setOriginDirection(emsInternalRay, rayStart, query.m_ray.m_direction);
        ShapeCastQueryUnscaled emsQuery;
        emsQuery.m_targetShape = target;
        emsQuery.m_query = &query;
        emsQuery.m_queryContext = queryContext;
        emsQuery.m_queryShapeInfo = &queryShapeInfo;
        emsQuery.m_targetShapeInfo = &targetShapeInfo;
        emsQuery.m_collector = collector;
        emsQuery.m_targetShapeFilterData = &targetShapeFilterData;
        emsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
        emsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
        emsQuery.m_startCollector = startCollector;
        emsQuery.m_queryToMesh = queryToTarget;
        {
            hkVector4f localQueryAabbHalfExtents;
            localQueryAabb.getHalfExtents(localQueryAabbHalfExtents);
            const hkcdSimdTree &tree = target->getBoundingVolumeData().m_simdTree;
            const hkcdSimdTree::Node &root = tree.m_nodes[1];
            if (root.m_lx.lessEqual(root.m_hx).anyIsSet())
                tree.aabbCast(emsInternalRay, localQueryAabbHalfExtents, emsQuery,
                              (collector->m_hints & 1) != 0, 1);
            else
                MeshQueries::aabbCastExternal(target->getBoundingVolumeData().m_aabbTree,
                                              emsInternalRay, localQueryAabbHalfExtents, emsQuery);
        }
    } else {
        hkTransformf queryToWorldWithScale;
        queryShapeInfo.setTransformWithScale(*queryShapeInfo.m_shapeToWorld, queryToWorldWithScale);
        hkAabb queryAabbWs;
        query.m_shape->calcAabb(queryToWorldWithScale, queryAabbWs);
        queryAabbWs.expandBy(aabbExpansion);
        hkVector4f rayStartWs, rayDirectionWs;
        hkVector4f queryAabbHalfExtentsWs;
        queryAabbWs.getHalfExtents(queryAabbHalfExtentsWs);
        queryAabbWs.getCenter(rayStartWs);
        hkTransformf targetToWorldWithScale;
        targetShapeInfo.setTransformWithScale(*targetShapeInfo.m_shapeToWorld, targetToWorldWithScale);
        rayDirectionWs._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(),
                                      query.m_ray.m_direction);
        hkcdRay emsInternalRay;
        setOriginDirection(emsInternalRay, rayStartWs, rayDirectionWs);
        ShapeCastQueryScaled emsQuery;
        emsQuery.m_targetShape = target;
        emsQuery.m_query = &query;
        emsQuery.m_queryContext = queryContext;
        emsQuery.m_queryShapeInfo = &queryShapeInfo;
        emsQuery.m_targetShapeInfo = &targetShapeInfo;
        emsQuery.m_targetShapeFilterData = &targetShapeFilterData;
        emsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
        emsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
        emsQuery.m_collector = collector;
        emsQuery.m_startCollector = startCollector;
        emsQuery.m_queryToMesh = queryToTarget;
        emsQuery.m_ray = emsInternalRay;
        emsQuery.m_halfExtent = queryAabbHalfExtentsWs;
        emsQuery.m_targetToWorldWithScale = targetToWorldWithScale;
        MeshQueries::unary(target->getBoundingVolumeData().m_aabbTree, emsQuery);
    }
}
