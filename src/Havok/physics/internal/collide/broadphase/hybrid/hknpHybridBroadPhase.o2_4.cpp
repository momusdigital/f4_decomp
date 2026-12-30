// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include "hknpCollisionTypes.h"
#include "types/hknpBodyIdPair.h"
#include "types/hknpCollisionQueryDispatcherBase.h"

// @f4 0x14179f0b0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_BuildWorkStruct_hkContainerTempAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[24];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14179f0b0
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_BuildWorkStruct_hkContainerTempAllocator_reserve

// @f4 0x14179f110  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hknpBodyId_hkContainerTempAllocator_reserve {
struct LocalHashSlot;
struct LocalHashTable;
struct HashSlot;
struct HashTable;

struct HashSlotCopy
{
    uint32_t value;
};

struct HashTableCopy
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint32_t hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserve(LocalHashSlot*, void*, LocalHashTable*, int, int);

HashSlotCopy* hkArray_hknpBodyId_hkContainerTempAllocator_reserve(HashTableCopy* table, HashSlotCopy* slot, int size)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve(reinterpret_cast<LocalHashSlot*>((HashSlot*)slot), &hkContainerTempAllocator_s_alloc, reinterpret_cast<LocalHashTable*>((HashTable*)table), size, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_hknpBodyId_hkContainerTempAllocator_reserve

// @f4 0x14179f280  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_int_hkContainerTempAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x14179f280
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_int_hkContainerTempAllocator_setSize

// @f4 0x14179f2e0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hknpHybridAabbTree_Node_hkContainerTempAllocator {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x14179f2e0
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_setSize_hknpHybridAabbTree_Node_hkContainerTempAllocator

// @f4 0x14179f340  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_TraverseHelper {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[20];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x14179f340
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_setSize_TraverseHelper

// @f4 0x14179f3a0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkRadixSort_SortData32_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x14179f3a0
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkRadixSort_SortData32_hkContainerHeapAllocator_setSize

// @f4 0x14179f9d0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:2110
namespace ns_ClosestPointVisitor_visit {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[], str_TtGetClosestPoints[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    // Each timestamp advances the stream by one complete timer command.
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

template <class I, class D, class Bounds> class hknpHybridAabbTree {
  public:
    struct LeafData {
        int m_numAabbs;
        unsigned m_age;
        unsigned char alignmentPadding[8];
        Bounds m_aabbs[31];
    };
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
struct hkIntSpaceUtil {
    hkVector4f m_bitOffsetLow, m_bitOffsetHigh, m_bitScale, m_bitScaleInv;
    hkAabb m_aabb;

    __forceinline void restoreAabb(const hkAabb16 &aabbI, hkAabb &aabbOut) const {
        hkIntVector packed, lo, hi;
        packed.load<4>(reinterpret_cast<const unsigned *>(&aabbI));
        lo.setConvertLowerU16ToU32(packed);
        hi.setConvertUpperU16ToU32(packed);
        hkVector4f mi, ma;
        lo.convertS32ToF32(mi);
        hi.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        ma.mul(m_bitScaleInv);
        aabbOut.m_min.setSub(mi, m_bitOffsetLow);
        aabbOut.m_max.setSub(ma, m_bitOffsetLow);
    }
};
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    unsigned m_motionId, m_broadPhaseId;
    hknpMaterialId m_materialId;
    char motionProperties[22];
    hkUlong m_userData;
};
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    void setFromBody(const hknpBody& body) {
        m_materialId = body.m_materialId;
        m_collisionFilterInfo = body.m_collisionFilterInfo;
        m_userData = body.m_userData;
    }
    hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQueryType {
    enum Enum { GET_CLOSEST_POINTS = 4 };
};
class hknpWorld;
class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput;
    virtual int filterBodyPairs(const hknpWorld&, hknpBodyIdPair*, int) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, unsigned char) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
struct hknpClosestPointsQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape *> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody *> m_body;
};
class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*, hknpQueryFilterData*) const;
};
class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase *m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
    class hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
extern const hkVector4f xmm_3f8000003f8000003f8000003f800000;
class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    // The query copies each pointer at native width and loads the radius separately.
    const hknpBody *m_body;
    const hknpShape *m_rootShape, *m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf *m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    unsigned m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
    hknpShapeQueryInfo(const hknpShapeQueryInfo& o) {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = o.m_shapeIsScaled;
        m_shapeScaleMode = o.m_shapeScaleMode;
        m_shapeConvexRadius = o.m_shapeConvexRadius;
        m_shapeScale = o.m_shapeScale;
        m_shapeScaleOffset = o.m_shapeScaleOffset;
    }
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_parentShape(0), m_shapeToWorld(0), m_shapeKeyMask(0),
          m_shapeConvexRadius(0), m_shapeIsScaled(0), m_shapeScaleMode(0) {
        m_shapeScale = xmm_3f8000003f8000003f8000003f800000;
        m_shapeScaleOffset.setZero();
    }
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpCollisionQueryDispatcherBase {
public:
    void getClosestPoints(hknpCollisionQueryContext*, const hknpClosestPointsQuery&,
        const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
        const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*) const;
};

class hknpShapeQueryInterface {
public:
    static __forceinline void getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) {
        hkMonitorStream& monitor = hkMonitorStream::getInstance();
        monitor.timer(str_TtGetClosestPoints);
        hknpShapeQueryInfo queryInfo(queryShapeInfo);
        queryInfo.m_shapeConvexRadius = query.m_shape->m_convexRadius;
        hknpShapeQueryInfo targetInfo(targetShapeInfo);
        targetInfo.m_shapeConvexRadius = targetShape.m_convexRadius;
        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetInfo.m_shapeToWorld, *queryInfo.m_shapeToWorld);
        const hkSimdFloat32 maxDist = hkSimdFloat32::fromFloat(query.m_maxDistance);
        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, maxDist);
        context->m_dispatcher->getClosestPoints(context, query, queryInfo, &targetShape,
            targetShapeFilterData, targetInfo, queryToTarget, false, collector);
        monitor.timer(str_Et);
    }
};

static __forceinline hkSimdFloat32 hkcdAabbAabbDistanceSquared(const hkVector4f& center, const hkVector4f& halfExtents, const hkAabb& box) {
    hkVector4f low, high, closest;
    low.setSub(box.m_min, halfExtents);
    high.setAdd(box.m_max, halfExtents);
    closest.setMin(high, center);
    closest.setMax(low, closest);
    return closest.distanceToSquared(center);
}

class ClosestPointVisitor {
    char m_traversalHeader[0x10];
    hkVector4f m_center, m_halfExtents;
    hkSimdFloat32 m_maxDistSquared;
    char m_traversalState[0x1e0];
    hknpCollisionQueryContext m_queryContext;
    const hknpClosestPointsQuery* m_query;
    const hknpBody* m_bodies;
    hknpCollisionQueryCollector* m_collector;
    hknpShapeQueryInfo m_queryShapeInfo;
    const hkIntSpaceUtil* m_intSpaceUtil;
public:
    void visit(const BroadPhaseTree::LeafData& leafData);
};

// src: PC_PDB_2019 0x14179f9d0
void ClosestPointVisitor::visit(const BroadPhaseTree::LeafData& leafData) {
    hknpShapeQueryInfo targetShapeInfo;
    hknpQueryFilterData targetShapeFilterData;
    const int count = leafData.m_numAabbs;
    for (int i = 0; i < count; ++i) {
        const hkAabb16& packed = leafData.m_aabbs[i];
        hkAabb box;
        m_intSpaceUtil->restoreAabb(packed, box);
        if (!hkcdAabbAabbDistanceSquared(m_center, m_halfExtents, box).isLessEqual(m_maxDistSquared))
            continue;
        const unsigned targetBodyId = packed.m_key | (unsigned(packed.m_key1) << 16);
        const hknpBody& body = m_bodies[targetBodyId];
        if (m_query->m_body && body.m_id == m_query->m_body->m_id)
            continue;
        if (m_query->m_filter) {
            if (m_query->m_body && !m_query->m_filter->isCollisionEnabled(
                hknpCollisionQueryType::GET_CLOSEST_POINTS, m_query->m_body->m_id, body.m_id))
                continue;
            if (!m_query->m_filter->isCollisionEnabled(
                hknpCollisionQueryType::GET_CLOSEST_POINTS, m_query->m_filterData, body))
                continue;
        }
        const hknpShape* targetShape = body.m_shape;
        targetShapeFilterData.setFromBody(body);
        targetShapeInfo.m_body = &body;
        targetShapeInfo.m_rootShape = targetShape;
        targetShapeInfo.m_shapeToWorld = &body.m_transform;
        const hknpShapeTagCodec* codec = m_queryContext.m_shapeTagCodec;
        codec->overrideInitialFilterData(hknpCollisionQueryType::GET_CLOSEST_POINTS, &body, targetShape, &targetShapeFilterData);

        hknpShapeQueryInterface::getClosestPoints(&m_queryContext, *m_query, m_queryShapeInfo,
            *targetShape, targetShapeFilterData, targetShapeInfo, m_collector);
        const hkSimdFloat32 maxDist = m_collector->m_earlyOutThreshold;
        m_maxDistSquared = maxDist * maxDist;
    }
}
}   // namespace ns_ClosestPointVisitor_visit

// @f4 0x14179fe60  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:1994
#pragma push_macro("g_vectorfConstants")
namespace ns_PointQueryVisitor_visit {
#define g_vectorfConstants g_vectorfConstants_2

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            unsigned ticks = static_cast<unsigned>(__rdtsc());
            entry->ticks = ticks;
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

template <class I, class D, class Bounds> class hknpHybridAabbTree {
  public:
    struct LeafData {
        int m_numAabbs;
        unsigned m_age, m_reserved[2];
        Bounds m_aabbs[31];
    };
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
struct hkIntSpaceUtil {
    hkVector4f m_bitOffsetLow, m_bitOffsetHigh, m_bitScale, m_bitScaleInv;
    void restoreAabb(const hkAabb16 &aabb, hkAabb &out) const {
        hkVector4f minimum, maximum;
        hkIntVector packed, lo, hi;
        packed.load<4>(reinterpret_cast<const unsigned *>(&aabb));
        lo.setConvertLowerU16ToU32(packed);
        hi.setConvertUpperU16ToU32(packed);
        lo.convertS32ToF32(minimum);
        hi.convertS32ToF32(maximum);
        minimum.mul(m_bitScaleInv);
        out.m_min.setSub(minimum, m_bitOffsetLow);
        maximum.mul(m_bitScaleInv);
        out.m_max.setSub(maximum, m_bitOffsetLow);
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
    unsigned char m_qualityId, m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    short m_motionToBodyRotation[4];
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
struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
    void *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody *> m_body;
    hkPadSpu<const hknpShape *> m_rootShape, m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf *> m_shapeToWorld;
    hkPadSpu<const void *> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
    hknpShapeQueryInfo(const hknpShapeQueryInfo &o)
        : m_body(o.m_body), m_rootShape(o.m_rootShape), m_parentShape(o.m_parentShape),
          m_shapeKeyPath(o.m_shapeKeyPath), m_shapeToWorld(o.m_shapeToWorld), m_shapeKeyMask(o.m_shapeKeyMask),
          m_shapeConvexRadius(o.m_shapeConvexRadius), m_shapeIsScaled(o.m_shapeIsScaled),
          m_shapeScaleMode(o.m_shapeScaleMode), m_shapeScale(o.m_shapeScale),
          m_shapeScaleOffset(o.m_shapeScaleOffset) {}
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_parentShape(0), m_shapeToWorld(0), m_shapeKeyMask(0),
          m_shapeConvexRadius(0), m_shapeIsScaled(0), m_shapeScaleMode(0) {
        m_shapeScale.m_quad = _mm_set1_ps(1.0f);
        m_shapeScaleOffset.setZero();
    }
};
struct hknpCollisionQueryCollector {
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
static __forceinline void queryPoint(const hknpShape &shape, hknpCollisionQueryContext &m_queryContext,
    const hknpPointQuery &query, const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo, hknpCollisionQueryCollector *collector) {
    const hknpShape *targetShape = &shape;
    hkMonitorStream &monitor = hkMonitorStream::getInstance();
    monitor.timer("TtQueryPoint");
    hknpShapeQueryInfo info(targetShapeInfo);
    info.m_shapeConvexRadius = targetShape->m_convexRadius;

    collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold,
                                          hkSimdFloat32::fromFloat(query.m_maxDistance));
    targetShape->vtable->queryPoint(targetShape, &m_queryContext, query, targetShapeFilterData,
                                    info, collector);
    monitor.timer(str_Et);
}
class PointQueryVisitor {
    hkSimdFloat32 m_maxDistSquared;
    char traversalState[480];
    hknpCollisionQueryContext m_queryContext;
    const hknpPointQuery *m_query;
    const hknpBody *m_bodies;
    hknpCollisionQueryCollector *m_collector;
    const hkIntSpaceUtil *m_intSpaceUtil;

  public:
    void visit(const BroadPhaseTree::LeafData &leafData);
};
// src: PC_PDB_2019 0x14179fe60
void PointQueryVisitor::visit(const BroadPhaseTree::LeafData &leafData) {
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
        const unsigned targetBodyId = packed.m_key | (unsigned(packed.m_key1) << 16);
        const hknpBody &body = m_bodies[targetBodyId];
        if (m_query->m_filter && !m_query->m_filter->vtable->isCollisionEnabled(
                                     m_query->m_filter, 3, m_query->m_filterData, body))
            continue;
        const hknpShape *targetShape = body.m_shape;
        targetShapeFilterData.m_materialId = body.m_materialId;
        targetShapeFilterData.m_collisionFilterInfo = body.m_collisionFilterInfo;
        targetShapeFilterData.m_userData = body.m_userData;
        targetShapeInfo.m_body = &body;
        targetShapeInfo.m_rootShape = targetShape;
        targetShapeInfo.m_shapeToWorld = &body.m_transform;
        const hknpShapeTagCodec *codec = m_queryContext.m_shapeTagCodec;
        codec->vtable->overrideBodyCollisionFilterInfo(codec, 3, body, *targetShape,
                                                       targetShapeFilterData);
        const hknpPointQuery &query = *m_query;
        hknpCollisionQueryCollector *collector = m_collector;
        queryPoint(*targetShape, m_queryContext, query, targetShapeFilterData,
                   targetShapeInfo, collector);
        m_maxDistSquared = m_collector->m_earlyOutThreshold * m_collector->m_earlyOutThreshold;
    }
}
}   // namespace ns_PointQueryVisitor_visit
#pragma pop_macro("g_vectorfConstants")
