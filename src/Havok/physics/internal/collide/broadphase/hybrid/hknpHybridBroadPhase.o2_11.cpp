// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpQueryFilterData.h"
#include "hknpCollisionTypes.h"
#include "types/hknpShapeKeyMask.h"
#include "types/hknpShapeSignals.h"
#include "types/hknpRayCastQuery.h"

// @f4 0x14179ee00  Havok/physics/physics/collide/shape/hknpShapeQueryInterface.inl:194
namespace ns_hknpShapeQueryInterface_queryPoint_hknpQueryFilterData {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

struct hkMonitorStream {
    struct TimerCommand {
        const char* m_command;
        unsigned int m_time;
        unsigned int m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    void recordTimer(const char* command) {
        if (m_end < m_capacityMinus16) {
            TimerCommand* end = reinterpret_cast<TimerCommand*>(m_end);
            end->m_command = command;
            end->m_time = static_cast<unsigned int>(__rdtsc());
            m_end = reinterpret_cast<char*>(end + 1);
        }
    }
};

class hknpShape;

struct hknpPointQuery {
    hkVector4f m_position;
    char m_filterAndFlags[0x20];
    float m_maxDistance;
};

struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    const hkTransformf* m_shapeToWorld;
    unsigned long long m_shapeKeyPath;
    const hknpShapeKeyMask* m_shapeKeyMask;
    float m_convexRadius;
    unsigned int m_flags;
    unsigned int m_shapeTag;
    hkVector4f m_scale;
    hkVector4f m_offset;
};

class hknpCollisionQueryCollector {
    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

public:
    virtual ~hknpCollisionQueryCollector();

    void limitEarlyOutThreshold(float distance) {
        hkSimdFloat32 maxDistance;
        maxDistance.setFromFloat(distance);
        m_earlyOutThreshold.setMin(m_earlyOutThreshold, maxDistance);
    }
};

struct hknpShapeCollector;
class hkcdGsk { public: struct Cache; };
template <class T> class hkBlockStream { public: class Writer; };

class hknpShape : public hkReferencedObject {
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(const hkVector4f&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(const hkUint8*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex*) const;
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const hkcdGsk::Cache*, bool,
                                  hkUint32, hkVector4f&, int&) const;
    virtual hkReal calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(const hknpCdBody&, hkReal, int,
                                          hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32*, int, hkUint32, const GetShapeKeysConfig&) const;
    virtual int getLeafShapes(const hkUint32*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(hknpCollisionQueryContext*, const hknpRayCastQuery&, const hknpQueryFilterData&,
                             const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(hknpCollisionQueryContext*, const hknpPointQuery&, const hknpQueryFilterData&,
                                const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;

    float getConvexRadius() const { return m_convexRadius; }

private:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
};

class hknpShapeQueryInterface {
public:
    static void queryPoint(hknpCollisionQueryContext*, const hknpPointQuery&, const hknpShape&,
                           const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*);
};

// src: PC_PDB_2019 0x14179ee00
void hknpShapeQueryInterface::queryPoint(hknpCollisionQueryContext* queryContext, const hknpPointQuery& query,
                                        const hknpShape& targetShape, const hknpQueryFilterData& targetShapeFilterData,
                                        const hknpShapeQueryInfo& targetShapeInfo,
                                        hknpCollisionQueryCollector* collector) {
    hkMonitorStream* _timerStreamPtr195 = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    _timerStreamPtr195->recordTimer("TtQueryPoint");
    hknpShapeQueryInfo targetShapeInfoWithConvexRadius = {targetShapeInfo.m_body, targetShapeInfo.m_rootShape, targetShapeInfo.m_parentShape,
                                   targetShapeInfo.m_shapeToWorld, targetShapeInfo.m_shapeKeyPath, 0, targetShapeInfo.m_convexRadius,
                                   targetShapeInfo.m_flags, targetShapeInfo.m_shapeTag, targetShapeInfo.m_scale, targetShapeInfo.m_offset};
    targetShapeInfoWithConvexRadius.m_convexRadius = targetShape.getConvexRadius();
    collector->limitEarlyOutThreshold(query.m_maxDistance);
    targetShape.queryPointImpl(queryContext, query, targetShapeFilterData, targetShapeInfoWithConvexRadius, collector);
    _timerStreamPtr195->recordTimer(str_Et);
}
}   // namespace ns_hknpShapeQueryInterface_queryPoint_hknpQueryFilterData

// @f4 0x14179ef90  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:1285
namespace ns_recomputeLeafCSpaces {
class hkMemoryAllocator { public: virtual void v0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkAabb16
{
    void setExtentsOfCenters(const hkAabb16* aabbs, int numAabbs);
    uint16_t m_min[3];
    uint16_t m_shapeKeyByte;
    uint16_t m_max[3];
    uint16_t m_pad;
};



template <class Key, class Value, class Aabb>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        char pad00[0x10];
        int m_data;
    };

    struct LeafData
    {
        uint32_t m_numAabbs;
        char pad04[0xc];
        Aabb m_aabbs[31];
    };

    void deallocateLeafDataIdx(int idx)
    {
        m_freeLeafDataIdx.pushBack(idx);
        --m_numLeaves;
    }

    char pad00[0x24];
    int m_numLeaves;
    char pad28[0x18];
    hkArray<int> m_freeLeafDataIdx;
};

struct UpdateHelper
{
    int* m_idxMap;
    char pad08[0x208];
    char* m_leafOpened;
    char pad218[0x408];
    hkAabb16* m_leafSpace;
};

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> TreeU;

// src: PC_PDB_2019 0x14179ef90
void recomputeLeafCSpaces(TreeU* tree, const TreeU::Node* leaf, UpdateHelper& uHelper, const TreeU::LeafData* leafDatas)
{
    int leafDataIdx = leaf->m_data;
    const TreeU::LeafData& leafData = leafDatas[(unsigned int)leafDataIdx];
    if (leafData.m_numAabbs)
    {
        int leafIdx = uHelper.m_idxMap[leafDataIdx];
        hkAabb16& centersAabb = uHelper.m_leafSpace[leafIdx];
        centersAabb.setExtentsOfCenters(leafData.m_aabbs, (int)leafData.m_numAabbs);
        centersAabb.m_shapeKeyByte = 0;
    }
    else
    {
        int leafIdx = uHelper.m_idxMap[leafDataIdx];
        char& isOpened = uHelper.m_leafOpened[leafIdx];
        tree->deallocateLeafDataIdx(leafDataIdx);
        isOpened = 1;
    }
}
}   // namespace ns_recomputeLeafCSpaces
