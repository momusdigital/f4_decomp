#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hknpCollisionQueryContext.h"

// Leaf pass of the AABB overlap query over an extern mesh shape: it turns the leaf shape key of the
// dynamic tree into a full shape key and records that key when the collision filter lets the pair through.

// src: reasoned use as a prefix mask table indexed by the prefix length.
extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;
class hknpWorld;
struct hknpBodyIdPair;
class hknpShape;
class hknpExternMeshShapeGeometry;
class hknpShapeTagCodec;
class hknpCollisionFilter;
struct hknpAabbQuery;

namespace hknpCollisionQueryType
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
}

// src: reasoned layout and names. The invalid material index is 0xFFFF.
struct hknpMaterialId
{
    unsigned short m_value;
};

// Material, collision filter and user data of a query.  // src: reasoned layout and names
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

// The shape keys a shape sits at.  // src: reasoned layout and names
struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;

    static __forceinline unsigned int makeKey(int keyInPath, int numKeyBits)
    {
        const size_t shift = sizeof(unsigned int) * CHAR_BIT - numKeyBits;
        return ((static_cast<unsigned int>(keyInPath) + 1) << shift) - 1;
    }
};

// Where a query's shape sits in the shape hierarchy.  // src: reasoned layout and names
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
};


// A collision query: its filter and the filter data of the querying shape.  // src: reasoned layout and names
struct hknpCollisionQuery
{
    hkRefPtr<hknpCollisionFilter> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

// The mesh geometry of an extern mesh shape.  // src: reasoned layout and names
class hknpExternMeshShapeGeometry : public hkReferencedObject
{
public:
    virtual int getNumTriangles() const;
    virtual void getTriangleVertices(int triangleIndex, hkVector4f* verticesOut) const;
    virtual unsigned short getTriangleShapeTag(int triangleIndex) const;
    virtual bool isMutable() const;
};

// Turns a mesh shape tag into the filter data of the child shape it names.  // src: reasoned layout and names
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body,
                                           const hknpShape* shape, hknpQueryFilterData* filterData);
    virtual void decode(unsigned short shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
                        const hknpShape* rootShape, const hknpShape* shape, unsigned int shapeKey,
                        const hknpShape* contextShape, hknpQueryFilterData* filterData) const;
};

// A shape of the collide mesh: only the width of its shape keys is read here.  // src: reasoned layout and names
class hknpShape : public hkReferencedObject
{
public:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    const hkReferencedObject* m_properties;

    __forceinline unsigned char getNumShapeKeyBits() const { return m_numShapeKeyBits; }
};

// src: reasoned names for the composite and mesh storage.
class hknpCompositeShape : public hknpShape
{
public:
    unsigned int m_shapeTagCodecInfo;
    hkArray<unsigned int> m_edgeWeldingMap;
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    hkAabb m_aabb;
    const hknpExternMeshShapeGeometry* m_geometry;
};

// Decides whether two shapes may collide.  // src: reasoned layout and names
class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape* m_shape;

        __forceinline FilterInput() {}

        // Q14: The constructor assigns the input members in source order.
        __forceinline FilterInput(const hknpQueryFilterData& filterData,
                                  const hknpShapeQueryInfo& shapeInfo,
                                  unsigned int shapeKey, const hknpShape* parentShape)
        {
            m_filterData.m_materialId = filterData.m_materialId;
            m_filterData.m_collisionFilterInfo = filterData.m_collisionFilterInfo;
            m_filterData.m_userData = filterData.m_userData;
            m_body = shapeInfo.m_body;
            m_rootShape = shapeInfo.m_rootShape;
            m_shapeKey = shapeKey;
            m_shape = nullptr;
            m_parentShape = parentShape;
        }
    };

    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* bodyPairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool isSupportShape,
                                    const FilterInput& shapeA, const FilterInput& shapeB) const;
};

// src: PC_PDB_2019 0x141690360
struct hknpExternMeshShapeInternals
{
    struct BaseQuery
    {
        const hknpExternMeshShape* m_targetShape;
    };

    template <typename Collector>
    struct AabbOverlaps : public BaseQuery
    {
        unsigned int processLeaf(int leafShapeKey);

        hknpCollisionQueryContext* m_queryContext;
        const hknpAabbQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        Collector* m_collector;
    };
};

// src: PC_PDB_2019 0x141690360
template<>
unsigned int hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> >::processLeaf(int leafShapeKey)
{
    // Q14: Keep the target shape and its query info in separate locals.
    const hknpShapeQueryInfo* targetShapeInfo = this->m_targetShapeInfo;
    const hknpExternMeshShape* targetShape = this->m_targetShape;
    const int numUsedKeyBits = targetShapeInfo->m_shapeKeyPath.m_size + targetShape->getNumShapeKeyBits();
    const unsigned int targetShapeKey =
        (targetShapeInfo->m_shapeKeyPath.m_key & hknpShapeKeyPath_usedBitsMaskTable[targetShapeInfo->m_shapeKeyPath.m_size])
        | hknpShapeKeyPath::makeKey(leafShapeKey, numUsedKeyBits);

    if (this->m_queryContext->m_shapeTagCodec != nullptr)
    {
        // The codec fills in the filter data of the child shape the mesh tag names.
        hknpQueryFilterData targetChildShapeFilterData = *this->m_targetShapeFilterData;

        unsigned short targetShapeTag = this->m_targetShape->m_geometry->getTriangleShapeTag(leafShapeKey);

        this->m_shapeTagCodec->decode(targetShapeTag,
                                      hknpCollisionQueryType::QUERY_AABB,
                                      this->m_targetShapeInfo->m_body,
                                      this->m_targetShapeInfo->m_rootShape,
                                      this->m_targetShape,
                                      targetShapeKey,
                                      nullptr,
                                      &targetChildShapeFilterData);

        if (this->m_query->m_filter != nullptr)
        {
            // Q14: Initialize the query filter data before copying its fields.
            hknpCollisionFilter::FilterInput shapeFilterInputA;
            shapeFilterInputA.m_filterData.m_collisionFilterInfo = 0;
            shapeFilterInputA.m_filterData.m_userData = 0;
            shapeFilterInputA.m_filterData.m_materialId.m_value = 0xFFFF;
            shapeFilterInputA.m_filterData.m_materialId = this->m_query->m_filterData.m_materialId;
            shapeFilterInputA.m_filterData.m_collisionFilterInfo = this->m_query->m_filterData.m_collisionFilterInfo;
            unsigned __int64 queryUserData = this->m_query->m_filterData.m_userData;
            shapeFilterInputA.m_filterData.m_userData = queryUserData;
            shapeFilterInputA.m_body = this->m_queryShapeInfo->m_body;
            shapeFilterInputA.m_rootShape = this->m_queryShapeInfo->m_rootShape;
            shapeFilterInputA.m_parentShape = this->m_queryShapeInfo->m_parentShape;
            unsigned int queryShapeKey = this->m_queryShapeInfo->m_shapeKeyPath.m_key;
            shapeFilterInputA.m_shape = nullptr;
            shapeFilterInputA.m_shapeKey = queryShapeKey;

            const hknpCollisionFilter::FilterInput shapeFilterInputB(
                targetChildShapeFilterData, *this->m_targetShapeInfo, targetShapeKey, this->m_targetShape);

            if (!this->m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                                                            shapeFilterInputA, shapeFilterInputB))
            {
                return 1;
            }
        }
    }

    this->m_collector->pushBack(targetShapeKey);

    return 1;
}
