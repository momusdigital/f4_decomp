#include "f4_common.h"

#include "hkPlanarPrelude.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpCollisionQueryContext.h"
#include "types/hkRefCountedProperties.h"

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

class hknpShapeKeyMask : public hkReferencedObject
{
public:
    virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
};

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
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryType = 0;
        m_hitResult = 0;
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

class hkBitField
{
public:
    __forceinline int getSize() const { return m_numBits; }
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_wordsSize;
    int m_wordsCapacityAndFlags;
    int m_numBits;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_numPrimitiveKeyBits;
};

class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    hkUint8 m_pad38[0x30];
    hkBitField m_quadIsFlat;
};

namespace hkcdStaticTree
{
class Codec3Axis4
{
public:
    __forceinline int getData() const { return m_data >> 1; }

    hkUint8 m_xyz[3];
    hkUint8 m_data;
};

class DynamicStorage4
{
public:
    typedef Codec3Axis4 Node;

    Node* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

class DynamicStorage5
{
public:
    void* m_nodes;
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
        const typename STORAGE::Node* m_node;
    };

    hkAabb m_domain;
};
}

namespace hkcdSimdTree
{
struct LeafCollector
{
    hkUint8 m_pad0[0x10];
};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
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

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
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
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
};

namespace hknpCompressedMeshShapeInternals
{
struct BaseUnaryQuery
{
    __forceinline hkcdStaticMeshTreeBase::Primitive::Type getPrimitiveType(int primitiveIndex) const
    {
        return m_primitives[primitiveIndex].getType();
    }

    __forceinline hkUint32 getPrimitiveKey(int primitiveIndex) const
    {
        return (m_sectionIndex << 8) | (primitiveIndex << 1);
    }

    __forceinline const hkcdStaticMeshTreeBase::DataRun* getPrimitiveData(int primitiveIndex) const
    {
        const hkcdStaticMeshTreeBase::DataRun* runs = m_dataRuns;
        const hkcdStaticMeshTreeBase::DataRun* result = 0;
        int lo = 0;
        int hi = int(m_section->m_dataRuns & 0xff) - 1;
        int numRuns = hi - lo + 1;
        while (numRuns > 4)
        {
            const int mid = (lo + hi) >> 1;
            const int delta = primitiveIndex - runs[mid].m_index;
            if (delta >= 0)
            {
                if (delta < runs[mid].m_count)
                {
                    return &runs[mid];
                }
                lo = mid + 1;
            }
            else
            {
                hi = mid;
            }
            numRuns = hi - lo + 1;
        }
        const hkcdStaticMeshTreeBase::DataRun* run = &runs[lo];
        for (int i = 0; i < numRuns; i++, run++)
        {
            const int delta = primitiveIndex - run->m_index;
            if (delta >= 0 && delta < run->m_count)
            {
                result = run;
                break;
            }
        }
        return result;
    }

    hkVector4f m_sharedOffset;
    hkVector4f m_sharedScale;
    hkVector4f m_packedOffset;
    hkVector4f m_packedScale;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const hkcdStaticMeshTreeBase::Primitive* m_primitives;
    const hkUint32* m_packedVertices;
    const hkUint64* m_sharedVertices;
    const hkUint16* m_sharedVerticesIndex;
    const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
    int m_numPackedVertices;
    hkUint32 m_sectionIndex;
    int m_lastSectionIndex;
    hkUint8 m_pad74[0xc];
    int m_keyShift;
    hkUint8 m_pad84[0xc];
};

template <typename COLLECTOR>
struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
{
    hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf);

    __forceinline hkUint32 processLeaf(int primitiveIndex);

    __forceinline bool filterPrimitiveKey(hkUint32 primitiveKey) const
    {
        const hknpShapeKeyMask* shapeKeyMask = m_targetShapeInfo->m_shapeKeyMask;
        return !shapeKeyMask || shapeKeyMask->isShapeKeyEnabled(primitiveKey << m_keyShift);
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

    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpCompressedMeshShape* m_targetShape;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    hkPadSpu<COLLECTOR*> m_collector;
};
}

template <typename COLLECTOR>
__forceinline hkUint32 hknpCompressedMeshShapeInternals::AabbOverlaps<COLLECTOR>::processLeaf(int primitiveIndex)
{
    const hkcdStaticMeshTreeBase::Primitive::Type pType = getPrimitiveType(primitiveIndex);
    if (pType == hkcdStaticMeshTreeBase::Primitive::INVALID)
    {
        return 1;
    }

    int numKeys = 1;
    hkUint32 primitiveKey = getPrimitiveKey(primitiveIndex);
    if (pType == hkcdStaticMeshTreeBase::Primitive::QUAD)
    {
        if (!m_targetShape->m_quadIsFlat.getSize() || !m_targetShape->m_quadIsFlat.get(int(primitiveKey >> 1)))
        {
            numKeys = 2;
        }
    }

    for (int i = 0; i < numKeys; i++, primitiveKey++)
    {
        if (!filterPrimitiveKey(primitiveKey))
        {
            continue;
        }

        const hkUint32 targetShapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(primitiveKey, m_tree->m_bitsPerKey);

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = getPrimitiveData(primitiveIndex)->m_value;
            hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
            m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_targetShape, targetShapeKey, 0, &targetChildShapeFilterData);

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

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    continue;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_query->m_filterData,
                targetChildShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_collector);
        }
    }
    return 1;
}

// src: PC_PDB_2019 0x1415ea210
template <>
hkUint32 hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::processLeaf(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf)
{
    return processLeaf(leaf.m_node->getData());
}
