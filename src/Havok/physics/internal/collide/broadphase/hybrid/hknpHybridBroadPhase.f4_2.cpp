// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include "types/hknpCollisionQueryDispatcherBase.h"

// @f4 0x14178d180  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.cpp:751
namespace ns_hknpHybridBroadPhase_queryPoint {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
extern const char str_TtQueryPoint[]; // TtQueryPoint
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            unsigned ticks = static_cast<unsigned>(__rdtsc());
            entry->m_time0 = ticks;
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

template <class Index, class Data, class Bounds> class hknpHybridAabbTree {
  public:
    struct Node {
        Bounds m_volume;
        int m_children[2];
        int m_totalNumberOfLeafs;
        int m_parent;
    };
    struct LeafData {
        int m_numAabbs;
        unsigned m_age;
        unsigned m_reserved[2];
        Bounds m_aabbs[31];
    };
    struct NodeManager {
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeNodes;
    } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
struct hkIntSpaceUtil {
    hkVector4f m_bitOffsetLow, m_bitOffsetHigh, m_bitScale, m_bitScaleInv;
    hkAabb m_aabb;

    __forceinline void unpackAndScale(const hkAabb16 &aabbI, hkVector4f &loOut, hkVector4f &hiOut) const {
        hkIntVector packed, lo, hi;
        packed.load<4>(reinterpret_cast<const unsigned *>(&aabbI));
        lo.setConvertLowerU16ToU32(packed);
        hi.setConvertUpperU16ToU32(packed);
        lo.convertS32ToF32(loOut);
        hi.convertS32ToF32(hiOut);
        loOut.mul(m_bitScaleInv);
        hiOut.mul(m_bitScaleInv);
    }
    __forceinline void restoreAabb(const hkAabb16 &packed, hkAabb &box) const {
        hkVector4f mi, ma;
        unpackAndScale(packed, mi, ma);
        box.m_min.setSub(mi, m_bitOffsetLow);
        box.m_max.setSub(ma, m_bitOffsetLow);
    }
    __forceinline void restoreNode(const BroadPhaseTree::Node &node, hkAabb &box) const {
        unpackAndScale(node.m_volume, box.m_min, box.m_max);
        box.m_min.sub(m_bitOffsetLow);
        box.m_max.sub(m_bitOffsetLow);
    }
};
class hknpShape;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    unsigned m_id, m_nextAttachedBodyId, m_motionId, m_broadPhaseId;
    unsigned short m_materialId;
    char motionProperties[22];
    hkUlong m_userData;
};
struct hknpQueryFilterData {
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    hkUlong m_userData;
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionFilter {
    struct Methods {
        void *beforeQuery[7];
        bool (*isCollisionEnabled)(const hknpCollisionFilter *, int, const hknpQueryFilterData &,
                                   const hknpBody &);
        bool (*isLayerEnabled)(const hknpCollisionFilter *, int, hkUint8);
    } *vtable;
};
struct hknpPointQuery {
    const hknpCollisionFilter *m_filter;
    hknpQueryFilterData m_filterData;
    hkVector4f m_point;
    hkPadSpu<float> m_maxDistance;
};
struct hknpShapeTagCodec {
    struct Methods {
        void *beforeQuery[4];
        void (*overrideBodyCollisionFilterInfo)(const hknpShapeTagCodec *, int, const hknpBody &,
                                                const hknpShape &, hknpQueryFilterData &);
    } *vtable;
};

extern const hkVector4f g_vectorfConstants_2_m128_f32_0, xmm_3f8000003f8000003f8000003f800000;
class hknpWorld {
  public:
    char m_worldState[0x200];
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    char m_simulationState[0x638 - 0x208];
    const hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpInplaceTriangleShape {
    __declspec(align(16)) unsigned char m_buffer[240];

  public:
    hknpInplaceTriangleShape(float radius);
    hkReferencedObject *getTriangle() { return reinterpret_cast<hkReferencedObject *>(m_buffer); }
};
struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
    hkReferencedObject *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
    hknpCollisionQueryContext(hkReferencedObject *query, hkReferencedObject *target)
        : m_queryTriangle(query), m_targetTriangle(target), m_externallyAllocatedTriangles(1) {}
    __forceinline ~hknpCollisionQueryContext() {
        if (!m_externallyAllocatedTriangles) {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    const hknpBody *m_body;
    const hknpShape *m_rootShape, *m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf *m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    float m_shapeConvexRadius;
    unsigned m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
    hknpShapeQueryInfo(const hknpShapeQueryInfo &o)
        : m_body(o.m_body), m_rootShape(o.m_rootShape), m_parentShape(o.m_parentShape),
          m_shapeKeyPath(o.m_shapeKeyPath), m_shapeToWorld(o.m_shapeToWorld), m_shapeKeyMask(0),
          m_shapeConvexRadius(o.m_shapeConvexRadius), m_shapeIsScaled(o.m_shapeIsScaled),
          m_shapeScaleMode(o.m_shapeScaleMode), m_shapeScale(o.m_shapeScale),
          m_shapeScaleOffset(o.m_shapeScaleOffset) {}
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_parentShape(0), m_shapeToWorld(0), m_shapeKeyMask(0),
          m_shapeConvexRadius(0), m_shapeIsScaled(0), m_shapeScaleMode(0) {
        m_shapeScale = xmm_3f8000003f8000003f8000003f800000;
        m_shapeScaleOffset.setZero();
    }
};
class hknpCollisionQueryCollector {
  public:
    void *vtable;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpShape {
  public:
    struct Methods {
        void *beforeQuery[23];
        void (*queryPoint)(const hknpShape *, hknpCollisionQueryContext *, const hknpPointQuery &,
                           const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                           hknpCollisionQueryCollector *);
    } *vtable;
    char referenceAndShapeFlags[12];
    float m_convexRadius;
};
struct hknpShapeQueryInterface {
    static __forceinline void queryPoint(hknpCollisionQueryContext *context, const hknpPointQuery &query,
                                         const hknpShape *targetShape,
                                         const hknpQueryFilterData &targetShapeFilterData,
                                         const hknpShapeQueryInfo &targetShapeInfo,
                                         hknpCollisionQueryCollector *collector) {
        hkMonitorStream &monitor = hkMonitorStream::getInstance();
        monitor.timer(str_TtQueryPoint);
        hknpShapeQueryInfo info(targetShapeInfo);
        info.m_shapeConvexRadius = targetShape->m_convexRadius;

        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold,
                                              hkSimdFloat32::fromFloat(query.m_maxDistance));
        targetShape->vtable->queryPoint(targetShape, context, query, targetShapeFilterData, info, collector);
        monitor.timer(str_Et);
    }
};
class PointQueryVisitor {
    hkSimdFloat32 m_maxDistSquared;
    hknpInplaceTriangleShape m_queryTriangle, m_targetTriangle;
    hknpCollisionQueryContext m_queryContext;
    const hknpPointQuery *m_query;
    const hknpBody *m_bodies;
    hknpCollisionQueryCollector *m_collector;
    const hkIntSpaceUtil *m_intSpaceUtil;

  public:
    PointQueryVisitor(const hknpPointQuery &query, const hknpBody *bodies, const hknpWorld &world,
                      const hkIntSpaceUtil &intSpaceUtil, hknpCollisionQueryCollector *collector)
        : m_queryTriangle(0.0f), m_targetTriangle(0.0f), m_queryContext(m_queryTriangle.getTriangle(), m_targetTriangle.getTriangle()), m_query(&query), m_bodies(bodies),
          m_collector(collector), m_intSpaceUtil(&intSpaceUtil) {
        m_queryContext.m_dispatcher = world.m_collisionQueryDispatcher;
        m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec;
    }
    void setMaxDistance(hkSimdFloat32Parameter distance) { m_maxDistSquared.setMul(distance, distance); }
    __forceinline hkSimdFloat32 hkcdAabbAabbDistanceSquared(const hkAabb &box, const hkVector4f &point,
                                               const hkVector4f &radius) const {
        hkVector4f lo, hi, closest;
        lo.setSub(box.m_min, radius);
        hi.setAdd(box.m_max, radius);
        closest.setMin(hi, point);
        closest.setMax(lo, closest);
        hkVector4f delta;
        delta.setSub(closest, point);
        hkVector4f squared;
        squared.setMul(delta, delta);
        const hkSimdFloat32 x = squared.getComponent<0>();
        const hkSimdFloat32 y = squared.getComponent<1>();
        const hkSimdFloat32 z = squared.getComponent<2>();
        return x + y + z;
    }
    __forceinline void visit(const BroadPhaseTree::LeafData &leafData);
    __forceinline void traverse(const BroadPhaseTree *tree, const unsigned &rootIdx,
                                const hkIntSpaceUtil &space, const hkVector4f &point);
};
__forceinline void PointQueryVisitor::visit(const BroadPhaseTree::LeafData &leafData) {
    hknpShapeQueryInfo targetShapeInfo;
    hknpQueryFilterData targetShapeFilterData;
    const int count = leafData.m_numAabbs;
    for (int i = 0; i < count; ++i) {
        const hkAabb16 &packed = leafData.m_aabbs[i];
        hkAabb box;
        m_intSpaceUtil->restoreAabb(packed, box);
        hkVector4f closest;
        closest.setMin(box.m_max, m_query->m_point);
        closest.setMax(box.m_min, closest);
        closest.sub(m_query->m_point);
        hkVector4f squared;
        squared.setMul(closest, closest);
        if (!squared.horizontalAdd<3>().isLessEqual(m_maxDistSquared))
            continue;
        const hknpBody &body = m_bodies[(unsigned(packed.m_key1) << 16) | packed.m_key];
        if (m_query->m_filter &&
            !m_query->m_filter->vtable->isCollisionEnabled(m_query->m_filter, 3, m_query->m_filterData, body))
            continue;
        const hknpShape *targetShape = body.m_shape;
        targetShapeFilterData.m_materialId = body.m_materialId;
        targetShapeFilterData.m_collisionFilterInfo = body.m_collisionFilterInfo;
        targetShapeFilterData.m_userData = body.m_userData;
        targetShapeInfo.m_body = &body;
        targetShapeInfo.m_rootShape = targetShape;
        targetShapeInfo.m_shapeToWorld = &body.m_transform;
        const hknpShapeTagCodec *codec = m_queryContext.m_shapeTagCodec;
        codec->vtable->overrideBodyCollisionFilterInfo(codec, 3, body, *targetShape, targetShapeFilterData);
        hknpShapeQueryInterface::queryPoint(&m_queryContext, *m_query, targetShape, targetShapeFilterData,
                                            targetShapeInfo, m_collector);
        m_maxDistSquared = m_collector->m_earlyOutThreshold * m_collector->m_earlyOutThreshold;
    }
}

__forceinline void PointQueryVisitor::traverse(const BroadPhaseTree *tree, const unsigned &rootIdx,
                                               const hkIntSpaceUtil &space, const hkVector4f &point) {
    const hkVector4f radius = g_vectorfConstants_2_m128_f32_0;
    if (tree->m_rootNodeIdx == 0x7fffffff)
        return;
    int index = rootIdx;
    hkInplaceArray<int, 128> stack;
    for (;;) {
        const BroadPhaseTree::Node &node = tree->m_nodeManager.m_nodes[index];
        const int right = node.m_children[1];
        if (right != 0x7fffffff) {
            const int *children = node.m_children;
            const int left = children[0];
            const hkArray<BroadPhaseTree::Node> &nodes = tree->m_nodeManager.m_nodes;
            const BroadPhaseTree::Node &leftNode = nodes[left];
            const BroadPhaseTree::Node &rightNode = nodes[right];
            hkAabb leftBox, rightBox;
            space.restoreNode(leftNode, leftBox);
            space.restoreNode(rightNode, rightBox);
            const hkSimdFloat32 leftDist = hkcdAabbAabbDistanceSquared(leftBox, point, radius);
            const hkSimdFloat32 rightDist = hkcdAabbAabbDistanceSquared(rightBox, point, radius);
            const hkBool32 visitLeft = leftDist.isLessEqual(m_maxDistSquared);
            const hkBool32 visitRight = rightDist.isLessEqual(m_maxDistSquared);
            if (visitLeft & visitRight) {
                if (leftDist.isLess(rightDist)) {
                    index = left;
                    stack.pushBack(right);
                } else {
                    index = right;
                    stack.pushBack(left);
                }
                continue;
            }
            if (visitLeft) {
                index = left;
                continue;
            }
            if (visitRight) {
                index = right;
                continue;
            }
        } else {
            visit(tree->m_leafDatas[node.m_children[0]]);
        }
        if (stack.getSize() == 0)
            break;
        index = stack.back();
        stack.popBack();
    }
}


class hknpHybridBroadPhaseUtils {
  public:
    static __forceinline void queryPoint(const BroadPhaseTree *, unsigned, const hknpPointQuery &, const hknpBody *,
                           const hknpWorld &, const hkIntSpaceUtil &, hknpCollisionQueryCollector *);
};
__forceinline void hknpHybridBroadPhaseUtils::queryPoint(const BroadPhaseTree *tree, unsigned rootIdx,
                                           const hknpPointQuery &query, const hknpBody *bodies,
                                           const hknpWorld &world, const hkIntSpaceUtil &intSpaceUtil,
                                           hknpCollisionQueryCollector *collector) {
    hkSimdFloat32 maxDistance;
    maxDistance.setMin(hkSimdFloat32::fromFloat(query.m_maxDistance), collector->m_earlyOutThreshold);
    PointQueryVisitor visitor(query, bodies, world, intSpaceUtil, collector);
    visitor.setMaxDistance(maxDistance);
    visitor.traverse(tree, rootIdx, intSpaceUtil, query.m_point);
}

class hknpBroadPhaseConfig;
class hknpHybridBroadPhase {
    const hknpBroadPhaseConfig* m_broadPhaseConfig;
    BroadPhaseTree *m_trees[8];
    hkBool m_isTreeVolatile[8], m_isTreeDirty[8];
    int m_numLayers;
  public:
    virtual void queryPoint(const hknpPointQuery &query, const hknpBody *bodies, const hknpWorld &world,
                            const hkIntSpaceUtil &intSpaceUtil, hknpCollisionQueryCollector *collector) const;
};

// src: PC_PDB_2019 0x14178d180
void hknpHybridBroadPhase::queryPoint(const hknpPointQuery &query, const hknpBody *bodies,
                                     const hknpWorld &world, const hkIntSpaceUtil &intSpaceUtil,
                                     hknpCollisionQueryCollector *collector) const {
    for (hkUint8 layer = 0; layer < m_numLayers; ++layer) {
        if (query.m_filter && !query.m_filter->vtable->isLayerEnabled(query.m_filter, 4, layer))
            continue;
        const BroadPhaseTree *tree = m_trees[layer];
        hknpHybridBroadPhaseUtils::queryPoint(tree, tree->m_rootNodeIdx, query, bodies, world, intSpaceUtil, collector);
    }
}
}   // namespace ns_hknpHybridBroadPhase_queryPoint

// @f4 0x14179e6e0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:2058
namespace ns_hknpHybridBroadPhaseUtils_queryPoint {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
extern const char str_TtQueryPoint[]; // TtQueryPoint
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            unsigned ticks = static_cast<unsigned>(__rdtsc());
            entry->m_time0 = ticks;
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

template <class Index, class Data, class Bounds> class hknpHybridAabbTree {
  public:
    struct Node {
        Bounds m_volume;
        int m_children[2];
        int m_totalNumberOfLeafs;
        int m_parent;
    };
    struct LeafData {
        int m_numAabbs;
        unsigned m_age;
        unsigned m_reserved[2];
        Bounds m_aabbs[31];
    };
    struct NodeManager {
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeNodes;
    } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
struct hkIntSpaceUtil {
    hkVector4f m_bitOffsetLow, m_bitOffsetHigh, m_bitScale, m_bitScaleInv;
    hkAabb m_aabb;

    __forceinline void unpackAndScale(const hkAabb16 &aabbI, hkVector4f &loOut, hkVector4f &hiOut) const {
        hkIntVector packed, lo, hi;
        packed.load<4>(reinterpret_cast<const unsigned *>(&aabbI));
        lo.setConvertLowerU16ToU32(packed);
        hi.setConvertUpperU16ToU32(packed);
        lo.convertS32ToF32(loOut);
        hi.convertS32ToF32(hiOut);
        loOut.mul(m_bitScaleInv);
        hiOut.mul(m_bitScaleInv);
    }
    __forceinline void restoreAabb(const hkAabb16 &packed, hkAabb &box) const {
        hkVector4f mi, ma;
        unpackAndScale(packed, mi, ma);
        box.m_min.setSub(mi, m_bitOffsetLow);
        box.m_max.setSub(ma, m_bitOffsetLow);
    }
    __forceinline void restoreNode(const BroadPhaseTree::Node &node, hkAabb &box) const {
        unpackAndScale(node.m_volume, box.m_min, box.m_max);
        box.m_min.sub(m_bitOffsetLow);
        box.m_max.sub(m_bitOffsetLow);
    }
};
class hknpShape;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    unsigned m_id, m_nextAttachedBodyId, m_motionId, m_broadPhaseId;
    unsigned short m_materialId;
    char motionProperties[22];
    hkUlong m_userData;
};
struct hknpQueryFilterData {
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    hkUlong m_userData;
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionFilter {
    struct Methods {
        void *beforeQuery[7];
        bool (*isCollisionEnabled)(const hknpCollisionFilter *, int, const hknpQueryFilterData &,
                                   const hknpBody &);
    } *vtable;
};
struct hknpPointQuery {
    const hknpCollisionFilter *m_filter;
    hknpQueryFilterData m_filterData;
    hkVector4f m_point;
    hkPadSpu<float> m_maxDistance;
};
struct hknpShapeTagCodec {
    struct Methods {
        void *beforeQuery[4];
        void (*overrideBodyCollisionFilterInfo)(const hknpShapeTagCodec *, int, const hknpBody &,
                                                const hknpShape &, hknpQueryFilterData &);
    } *vtable;
};

extern const hkVector4f g_vectorfConstants_2_m128_f32_0, xmm_3f8000003f8000003f8000003f800000;
class hknpCollisionQueryDispatcherBase;
class hknpWorld {
  public:
    char m_worldState[0x200];
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    char m_simulationState[0x638 - 0x208];
    const hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpInplaceTriangleShape {
    __declspec(align(16)) unsigned char m_buffer[240];

  public:
    hknpInplaceTriangleShape(float radius);
    hkReferencedObject *getTriangle() { return reinterpret_cast<hkReferencedObject *>(m_buffer); }
};
struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
    hkReferencedObject *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
    hknpCollisionQueryContext() : m_externallyAllocatedTriangles(1) {}
    __forceinline ~hknpCollisionQueryContext() {
        if (!m_externallyAllocatedTriangles) {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    const hknpBody *m_body;
    const hknpShape *m_rootShape, *m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf *m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    float m_shapeConvexRadius;
    unsigned m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
    hknpShapeQueryInfo(const hknpShapeQueryInfo &o)
        : m_body(o.m_body), m_rootShape(o.m_rootShape), m_parentShape(o.m_parentShape),
          m_shapeKeyPath(o.m_shapeKeyPath), m_shapeToWorld(o.m_shapeToWorld), m_shapeKeyMask(0),
          m_shapeConvexRadius(o.m_shapeConvexRadius), m_shapeIsScaled(o.m_shapeIsScaled),
          m_shapeScaleMode(o.m_shapeScaleMode), m_shapeScale(o.m_shapeScale),
          m_shapeScaleOffset(o.m_shapeScaleOffset) {}
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_parentShape(0), m_shapeToWorld(0), m_shapeKeyMask(0),
          m_shapeConvexRadius(0), m_shapeIsScaled(0), m_shapeScaleMode(0) {
        m_shapeScale = xmm_3f8000003f8000003f8000003f800000;
        m_shapeScaleOffset.setZero();
    }
};
class hknpCollisionQueryCollector {
  public:
    void *vtable;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpShape {
  public:
    struct Methods {
        void *beforeQuery[23];
        void (*queryPoint)(const hknpShape *, hknpCollisionQueryContext *, const hknpPointQuery &,
                           const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                           hknpCollisionQueryCollector *);
    } *vtable;
    char referenceAndShapeFlags[12];
    float m_convexRadius;
};
struct hknpShapeQueryInterface {
    static __forceinline void queryPoint(hknpCollisionQueryContext *context, const hknpPointQuery &query,
                                         const hknpShape *targetShape,
                                         const hknpQueryFilterData &targetShapeFilterData,
                                         const hknpShapeQueryInfo &targetShapeInfo,
                                         hknpCollisionQueryCollector *collector) {
        hkMonitorStream &monitor = hkMonitorStream::getInstance();
        monitor.timer(str_TtQueryPoint);
        hknpShapeQueryInfo info(targetShapeInfo);
        info.m_shapeConvexRadius = targetShape->m_convexRadius;

        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold,
                                              hkSimdFloat32::fromFloat(query.m_maxDistance));
        targetShape->vtable->queryPoint(targetShape, context, query, targetShapeFilterData, info, collector);
        monitor.timer(str_Et);
    }
};
class PointQueryVisitor {
    hkSimdFloat32 m_maxDistSquared;
    hknpInplaceTriangleShape m_queryTriangle, m_targetTriangle;
    hknpCollisionQueryContext m_queryContext;
    const hknpPointQuery *m_query;
    const hknpBody *m_bodies;
    hknpCollisionQueryCollector *m_collector;
    const hkIntSpaceUtil *m_intSpaceUtil;

  public:
    PointQueryVisitor(const hknpPointQuery &query, const hknpBody *bodies, const hknpWorld &world,
                      const hkIntSpaceUtil &intSpaceUtil, hknpCollisionQueryCollector *collector)
        : m_queryTriangle(0.0f), m_targetTriangle(0.0f), m_query(&query), m_bodies(bodies),
          m_collector(collector), m_intSpaceUtil(&intSpaceUtil) {
        m_queryContext.m_queryTriangle = m_queryTriangle.getTriangle();
        m_queryContext.m_targetTriangle = m_targetTriangle.getTriangle();
        m_queryContext.m_dispatcher = world.m_collisionQueryDispatcher;
        m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec;
    }
    void setMaxDistance(hkSimdFloat32Parameter distance) { m_maxDistSquared.setMul(distance, distance); }
    __forceinline hkSimdFloat32 hkcdAabbAabbDistanceSquared(const hkAabb &box, const hkVector4f &point,
                                               const hkVector4f &radius) const {
        hkVector4f lo, hi, closest;
        lo.setSub(box.m_min, radius);
        hi.setAdd(box.m_max, radius);
        closest.setMin(hi, point);
        closest.setMax(lo, closest);
        closest.sub(point);
        return closest.lengthSquared<3>();
    }
    __forceinline void visit(const BroadPhaseTree::LeafData &leafData);
    __forceinline void traverse(const BroadPhaseTree *tree, const unsigned &rootIdx,
                                const hkIntSpaceUtil &space, const hkVector4f &point);
};
__forceinline void PointQueryVisitor::visit(const BroadPhaseTree::LeafData &leafData) {
    hknpShapeQueryInfo targetShapeInfo;
    hknpQueryFilterData targetShapeFilterData;
    const int count = leafData.m_numAabbs;
    for (int i = 0; i < count; ++i) {
        const hkAabb16 &packed = leafData.m_aabbs[i];
        hkAabb box;
        m_intSpaceUtil->restoreAabb(packed, box);
        hkVector4f closest;
        closest.setMin(box.m_max, m_query->m_point);
        closest.setMax(box.m_min, closest);
        closest.sub(m_query->m_point);
        if (!closest.lengthSquared<3>().isLessEqual(m_maxDistSquared))
            continue;
        const hknpBody &body = m_bodies[(unsigned(packed.m_key1) << 16) | packed.m_key];
        if (m_query->m_filter &&
            !m_query->m_filter->vtable->isCollisionEnabled(m_query->m_filter, 3, m_query->m_filterData, body))
            continue;
        const hknpShape *targetShape = body.m_shape;
        targetShapeFilterData.m_materialId = body.m_materialId;
        targetShapeFilterData.m_collisionFilterInfo = body.m_collisionFilterInfo;
        targetShapeFilterData.m_userData = body.m_userData;
        targetShapeInfo.m_body = &body;
        targetShapeInfo.m_rootShape = targetShape;
        targetShapeInfo.m_shapeToWorld = &body.m_transform;
        const hknpShapeTagCodec *codec = m_queryContext.m_shapeTagCodec;
        codec->vtable->overrideBodyCollisionFilterInfo(codec, 3, body, *targetShape, targetShapeFilterData);
        hknpShapeQueryInterface::queryPoint(&m_queryContext, *m_query, targetShape, targetShapeFilterData,
                                            targetShapeInfo, m_collector);
        m_maxDistSquared = m_collector->m_earlyOutThreshold * m_collector->m_earlyOutThreshold;
    }
}

__forceinline void PointQueryVisitor::traverse(const BroadPhaseTree *tree, const unsigned &rootIdx,
                                               const hkIntSpaceUtil &space, const hkVector4f &point) {
    const hkVector4f radius = g_vectorfConstants_2_m128_f32_0;
    if (tree->m_rootNodeIdx == 0x7fffffff)
        return;
    int index = rootIdx;
    hkInplaceArray<int, 128> stack;
    for (;;) {
        const BroadPhaseTree::Node &node = tree->m_nodeManager.m_nodes[index];
        const int right = node.m_children[1];
        if (right != 0x7fffffff) {
            const int left = node.m_children[0];
            const BroadPhaseTree::Node &leftNode = tree->m_nodeManager.m_nodes[left];
            const BroadPhaseTree::Node &rightNode = tree->m_nodeManager.m_nodes[right];
            hkAabb leftBox, rightBox;
            space.restoreNode(leftNode, leftBox);
            space.restoreNode(rightNode, rightBox);
            const hkSimdFloat32 leftDist = hkcdAabbAabbDistanceSquared(leftBox, point, radius);
            const hkSimdFloat32 rightDist = hkcdAabbAabbDistanceSquared(rightBox, point, radius);
            const hkBool32 visitLeft = leftDist.isLessEqual(m_maxDistSquared);
            const hkBool32 visitRight = rightDist.isLessEqual(m_maxDistSquared);
            if (visitLeft & visitRight) {
                if (leftDist.isLess(rightDist)) {
                    index = left;
                    stack.pushBack(right);
                } else {
                    index = right;
                    stack.pushBack(left);
                }
                continue;
            }
            if (visitLeft) {
                index = left;
                continue;
            }
            if (visitRight) {
                index = right;
                continue;
            }
        } else {
            visit(tree->m_leafDatas[node.m_children[0]]);
        }
        if (stack.getSize() == 0)
            break;
        index = stack.back();
        stack.popBack();
    }
}

class hknpHybridBroadPhaseUtils {
  public:
    static void queryPoint(const BroadPhaseTree *, unsigned, const hknpPointQuery &, const hknpBody *,
                           const hknpWorld &, const hkIntSpaceUtil &, hknpCollisionQueryCollector *);
};
// src: PC_PDB_2019 0x14179e6e0
void hknpHybridBroadPhaseUtils::queryPoint(const BroadPhaseTree *tree, unsigned rootIdx,
                                           const hknpPointQuery &query, const hknpBody *bodies,
                                           const hknpWorld &world, const hkIntSpaceUtil &intSpaceUtil,
                                           hknpCollisionQueryCollector *collector) {
    hkSimdFloat32 maxDistance;
    maxDistance.setMin(hkSimdFloat32::fromFloat(query.m_maxDistance), collector->m_earlyOutThreshold);
    PointQueryVisitor visitor(query, bodies, world, intSpaceUtil, collector);
    visitor.setMaxDistance(maxDistance);
    visitor.traverse(tree, rootIdx, intSpaceUtil, query.m_point);
}
}   // namespace ns_hknpHybridBroadPhaseUtils_queryPoint
