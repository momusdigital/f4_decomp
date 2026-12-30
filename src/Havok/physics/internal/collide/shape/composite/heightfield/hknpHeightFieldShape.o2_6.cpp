// Functions of Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// @f4 0x1414f1c60  Havok/physics/internal/collide/shape/composite/heightfield/hknpheightfieldshapequeries.cxx:579
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpHeightFieldShape_getClosestPointsToHeightfield_1 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#define HKMASKALIGN_SPECIAL_MEMBERS

typedef hkUint16 hknpShapeTag;
typedef hkUint32 hknpShapeKey;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];   // high-bit masks of a shape key path, by path size

namespace hkAabbUtil
{
    void __cdecl calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}


class hknpShape
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void calcAabb(const hkTransform& transform, hkAabb& aabbOut) const;
    virtual void getMutationSignals();
    virtual void getNumberOfSupportVertices();
    virtual void getSupportVertices();
    virtual void getSupportingVertex();
    virtual void convertVertexIdsToVertices();
    virtual void getNumberOfFaces();
    virtual void getFaceInfo();
    virtual void getFaceVertices();
    virtual void getSupportingFace();
    virtual void calcMinAngleBetweenFaces();
    virtual void getSignedDistances();
    virtual void getSignedDistanceContacts();
    virtual void createShapeKeyMask();
    virtual void getShapeKeys();
    virtual void getLeafShapes();
    virtual void castRayImpl();
    virtual void queryPointImpl();
    virtual void vf24();
    virtual void vf25();
    virtual void selectLevelOfDetail();
    virtual void buildMassProperties();
    virtual void buildSurfaceGeometry();
    virtual void checkConsistency();

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_unk0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkUint64 m_unk20;
    hkUint64 m_unk28;
};

class hkcdVertex : public hkVector4
{
};

template <typename T>
class hkRelArray
{
public:
    __forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_unk34[3];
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

    __forceinline hkVector4* getPlanes() const { return m_planes.begin(); }

    hkRelArray<hkVector4> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
    hkUint32 m_unk4c;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    // Sets the three triangle vertices (d == a) and the face planes.
    __forceinline void _setVertices(hkVector4Parameter a, hkVector4Parameter b, hkVector4Parameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4* planes = getPlanes();
        hkVector4 plane;
        hkVector4Util::setNormalOfTriangle(plane, a, b, c);
        const hkSimdReal invLength = plane.lengthInverse<3>();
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
};

class hknpHeightFieldShape : public hknpShape
{
public:
    virtual void getQuadInfoAt(int x, int z, hkVector4* heightOut, hknpShapeTag* shapeTagOut, hkBool32* triangleFlipOut) const;
    virtual void getCoarseMinMax(int level, int x, int z, hkVector4* minOut, hkVector4* maxOut) const;

    inline hknpShapeKey shapeKeyFromCoordinates(int x, int z, int triangleIndex) const
    {
        return (z << (m_numBitsX + 1)) + (x << 1) + triangleIndex;
    }

    hkUint64 m_unk30;
    hkUint64 m_unk38;
    hkUint64 m_unk40;
    hkUint64 m_unk48;
    hkUint64 m_unk50;
    hkUint64 m_unk58;
    hkVector4 m_aabbMin;
    hkVector4 m_aabbMax;
    hkVector4 m_floatToIntScale;
    hkVector4 m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
    int m_numBitsX;
    int m_numBitsZ;
    hkUint64 m_minMaxTree[6];
    int m_minMaxTreeCoarseness;
};

struct hknpShapeKeyPath
{
    inline void appendSubKey(hknpShapeKey subKey, hkUint8 subKeySize)
    {
        const hk_size_t shift = sizeof(hknpShapeKey) * 8 - (m_size + subKeySize);
        m_key = (((subKey + 1) << shift) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += subKeySize;
    }

    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeKeyMask;

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo() {}
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other) { setFromInfo(other); }

    __forceinline void setFromInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = nullptr;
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
    hkPadSpu<const hkTransform*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<hkReal> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4 m_shapeScale;
    hkVector4 m_shapeScaleOffset;
};

struct hknpQueryFilterData
{
    inline void operator=(const hknpQueryFilterData& other)
    {
        m_materialId = other.m_materialId;
        m_collisionFilterInfo = other.m_collisionFilterInfo;
        m_userData = other.m_userData;
    }

    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

class hknpShapeTagCodec
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void overrideInitialFilterData();
    virtual void decode(hknpShapeTag shapeTag, int queryType, const hknpBody* body, const hknpShape* rootShape,
        const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape, hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryContext
{
    hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
};

struct hknpCollisionQuery
{
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<hkReal> m_maxDistance;
    hkPadSpu<const void*> m_body;
};

class hknpCollisionQueryCollector
{
public:
    void* m_vtable;
    hkUint64 m_unk08;
    hkSimdReal m_earlyOutDistance;
};

extern "C" void hknpHeightFieldShape_getClosestPoints_1(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hkVector4& queryCenter, const hkVector4& queryHalfExtents,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransform& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);
extern "C" void hknpHeightFieldShape_getClosestPoints_0(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hkVector4& queryCenter, const hkVector4& queryHalfExtents,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransform& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

namespace hknpHeightFieldShapeUtils
{
    struct QuadTreeWalkerStackElement
    {
        hkAabb m_aabb;
        int m_level;
        int m_x;
        int m_z;
        hkReal m_minDistSq;
    };

    // Puts the vector with the larger x component first.
    __forceinline void sortByX(hkVector4& a, hkVector4& b)
    {
        const hkVector4 tmp = a;
        hkVector4Comparison mask;
        mask = a.getComponent<0>().less(b.getComponent<0>());
        a.setSelect(mask, b, a);
        b.setSelect(mask, tmp, b);
    }

    template <int N>
    __forceinline void descendQuadTreeWithClosestPoint(
        QuadTreeWalkerStackElement* stack, int& stackSize, const hkAabb& parent,
        hkVector4Parameter minY, hkVector4Parameter maxY, int level, int x, int z,
        hkSimdRealParameter maxDistSq, hkVector4Parameter center, hkVector4Parameter halfExtents,
        hkVector4Parameter intToFloatScale, const hkTransform& shapeToWorld)
    {
        hkVector4Comparison mask[4];
        mask[0].set(hkVector4ComparisonMask::MASK_NONE);
        mask[1].set(hkVector4ComparisonMask::MASK_X);
        mask[2].set(hkVector4ComparisonMask::MASK_XZ);
        mask[3].set(hkVector4ComparisonMask::MASK_Z);

        hkVector4 mid; mid.setAdd(parent.m_max, parent.m_min);
        mid.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());

        hkAabb children[4];
        hkVector4 distances[4];
        for (int i = 0; i < 4; i++)
        {
            const hkVector4Comparison& select = mask[i];
            children[i].m_min.setSelect(select, mid, parent.m_min);
            children[i].m_max.setSelect(select, parent.m_max, mid);
            children[i].m_min.setComponent<1>(minY.getComponent(i));
            children[i].m_max.setComponent<1>(maxY.getComponent(i));

            hkAabb scaled;
            scaled.m_min.setMul(children[i].m_min, intToFloatScale);
            scaled.m_max.setMul(children[i].m_max, intToFloatScale);
            hkAabb transformed;
            hkAabbUtil::calcAabb(shapeToWorld, scaled, transformed);

            transformed.m_max.add(halfExtents);
            transformed.m_min.sub(halfExtents);
            transformed.m_max.setMin(transformed.m_max, center);
            transformed.m_min.setMax(transformed.m_min, transformed.m_max);
            transformed.m_min.sub(center);

            distances[i].setAll(transformed.m_min.lengthSquared<3>());
            distances[i].setInt24W(i);
        }

        // Farthest child first, so that the nearest one is on top of the stack.
        sortByX(distances[0], distances[2]);
        sortByX(distances[1], distances[3]);
        sortByX(distances[0], distances[1]);
        sortByX(distances[2], distances[3]);
        sortByX(distances[1], distances[2]);

        for (int i = 0; i < 4; i++)
        {
            const hkSimdReal d = distances[i].getComponent<0>();
            if (d <= maxDistSq)
            {
                const int index = distances[i].getInt16W();
                QuadTreeWalkerStackElement& e = stack[stackSize++];
                d.store<1, HK_IO_NATIVE_ALIGNED>(&e.m_minDistSq);
                e.m_level = level;
                e.m_x = x * 2 + (((index + 1) >> 1) & 1);
                e.m_z = z * 2 + ((index >> 1) & 1);
                e.m_aabb = children[index];
            }
        }
    }
}

namespace
{
    struct QuadEvaluator
    {
        void getQuadInfoAt(int x, int z)
        {
            m_shape->getQuadInfoAt(x, z, &m_quadHeights, &m_quadShapeTag, &m_quadTriangleFlip);
        }

        const hknpHeightFieldShape* m_shape;
        hkVector4 m_quadHeights;
        hknpShapeTag m_quadShapeTag;
        hkBool32 m_quadTriangleFlip;
    };

    template <int A, int B>
    class QuadTreeWalker
    {
    public:
        typedef hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement Element;

        QuadTreeWalker(const hknpHeightFieldShape* __restrict shape, const hkVector4& aabbMin, const hkVector4& aabbMax);

        __forceinline const Element* getNextLeafClosestPoint(const hkTransform& shapeToWorld, hkVector4Parameter intToFloatScale,
            const hkVector4& center, const hkVector4& halfExtents, const hknpCollisionQueryCollector* collector)
        {
            while (m_stackSize)
            {
                const int topLevel = top().m_level;
                if (topLevel == 0)
                {
                    if (top().m_x < m_shape->m_intSizeX && top().m_z < m_shape->m_intSizeZ)
                    {
                        m_evaluator.getQuadInfoAt(top().m_x, top().m_z);
                        m_quadHeights = m_evaluator.m_quadHeights;
                        m_quadShapeTag = m_evaluator.m_quadShapeTag;
                        m_quadTriangleFlip = m_evaluator.m_quadTriangleFlip;
                        m_stackSize--;
                        return m_stack + m_stackSize;
                    }
                    m_stackSize--;
                    continue;
                }

                hkSimdReal maxDist; maxDist.setMax(hkSimdReal::getConstant<HK_QUADREAL_0>(), collector->m_earlyOutDistance);
                const hkSimdReal maxDistSq = maxDist * maxDist;
                hkSimdReal minDistSq; minDistSq.load<1>(&m_stack[m_stackSize - 1].m_minDistSq);
                if (minDistSq > maxDistSq)
                {
                    m_stackSize--;
                    continue;
                }

                hkVector4 minY; minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
                hkVector4 maxY; maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
                calcNextMinMax(topLevel - 1, top().m_x, top().m_z, minY, maxY);

                const int level = top().m_level - 1;
                const int z = top().m_z;
                const int x = top().m_x;
                const hkAabb& parent = m_stack[m_stackSize - 1].m_aabb;
                m_stackSize--;
                hknpHeightFieldShapeUtils::descendQuadTreeWithClosestPoint<1>(
                    m_stack, m_stackSize, parent, minY, maxY, level, x, z,
                    maxDistSq, center, halfExtents, intToFloatScale, shapeToWorld);
            }
            return nullptr;
        }

        Element& top() { return *(m_stack + m_stackSize - 1); }

        void calcNextMinMax(int level, int x, int z, hkVector4& minY, hkVector4& maxY)
        {
            if (level >= m_shape->m_minMaxTreeCoarseness)
            {
                m_shape->getCoarseMinMax(level, x, z, &minY, &maxY);
            }
        }

        Element m_stack[48];
        int m_stackSize;
        const hknpHeightFieldShape* m_shape;
        hkVector4 m_quadHeights;
        hknpShapeTag m_quadShapeTag;
        hkBool32 m_quadTriangleFlip;
        QuadEvaluator m_evaluator;
    };
}

template <int N>
void hknpHeightFieldShape_getClosestPointsToHeightfield(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& targetShapeInfo, const hkVector4& targetCenterInQuerySpace, const hkVector4& targetHalfExtentsInQuerySpace,
    const hknpHeightFieldShape* queryShape, const hknpQueryFilterData& queryShapeFilterData, const hknpShapeQueryInfo& queryShapeInfo,
    const hkTransform& targetToQuery, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x1414f1c60
template <>
void hknpHeightFieldShape_getClosestPointsToHeightfield<1>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& targetShapeInfo, const hkVector4& targetCenterInQuerySpace, const hkVector4& targetHalfExtentsInQuerySpace,
    const hknpHeightFieldShape* queryShape, const hknpQueryFilterData& queryShapeFilterData, const hknpShapeQueryInfo& queryShapeInfo,
    const hkTransform& targetToQuery, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    typedef QuadTreeWalker<1, 0>::Element Element;

    const hknpHeightFieldShape* targetHeightfieldShape = queryShape;
    const hknpShape* targetShape = query.m_shape;

    QuadTreeWalker<1, 0> quadTreeWalker(targetHeightfieldShape, hkVector4::getZero(),
        hkVector4(hkReal(targetHeightfieldShape->m_intSizeX), 0.0f, hkReal(targetHeightfieldShape->m_intSizeZ), 0.0f));

    hkVector4 intToFloatScale = targetHeightfieldShape->m_intToFloatScale;
    if (queryShapeInfo.m_shapeIsScaled)
    {
        intToFloatScale.mul(queryShapeInfo.m_shapeScale);
    }

    hkVector4Comparison mask[4];
    mask[0].set(hkVector4ComparisonMask::MASK_NONE);
    mask[1].set(hkVector4ComparisonMask::MASK_X);
    mask[2].set(hkVector4ComparisonMask::MASK_Z);
    mask[3].set(hkVector4ComparisonMask::MASK_XZ);

    hkTransform queryToTarget;
    queryToTarget._setInverse(targetToQuery);

    while (const Element* leaf = quadTreeWalker.getNextLeafClosestPoint(*queryShapeInfo.m_shapeToWorld, intToFloatScale,
        targetCenterInQuerySpace, targetHalfExtentsInQuerySpace, collector))
    {
        hkVector4 vertices[4];
        for (int i = 0; i < 4; i++)
        {
            hkVector4 v;
            v.setSelect(mask[i], leaf->m_aabb.m_max, leaf->m_aabb.m_min);
            v.setComponent<1>(quadTreeWalker.m_quadHeights.getComponent(i));
            v.mul(intToFloatScale);
            vertices[i] = v;
        }

        const hknpShapeTag queryShapeTag = quadTreeWalker.m_quadShapeTag;

        hknpShapeQueryInfo queryChildShapeInfo(queryShapeInfo);
        queryChildShapeInfo.m_shapeScale.setAll(1.0f);
        queryChildShapeInfo.m_shapeScaleOffset.setZero();

        {
            queryChildShapeInfo.m_shapeKeyPath.appendSubKey(
                targetHeightfieldShape->shapeKeyFromCoordinates(leaf->m_x, leaf->m_z, 0), targetHeightfieldShape->m_numShapeKeyBits);
            queryChildShapeInfo.m_parentShape = targetHeightfieldShape;
            queryChildShapeInfo.m_shapeIsScaled = 0;

            hknpTriangleShape* queryTriangleShape = queryContext->m_queryTriangle;
            hkVector4 flipVert = quadTreeWalker.m_quadTriangleFlip ? vertices[3] : vertices[2];
            queryTriangleShape->_setVertices(vertices[0], flipVert, vertices[1]);
            queryTriangleShape->m_convexRadius = targetHeightfieldShape->m_convexRadius;

            hknpQueryFilterData queryChildShapeFilterData = queryShapeFilterData;
            if (queryContext->m_shapeTagCodec)
            {
                queryContext->m_shapeTagCodec->decode(queryShapeTag, 4, queryShapeInfo.m_body, queryShapeInfo.m_rootShape,
                    targetHeightfieldShape, queryChildShapeInfo.m_shapeKeyPath.m_key, queryTriangleShape, &queryChildShapeFilterData);
            }

            hknpClosestPointsQuery subQuery = query;
            subQuery.m_shape = queryTriangleShape;
            subQuery.m_filterData = queryChildShapeFilterData;

            if (targetShapeInfo.m_shapeIsScaled)
            {
                hkAabb queryAabb;
                queryTriangleShape->calcAabb(*queryShapeInfo.m_shapeToWorld, queryAabb);
                hkVector4 queryHalfExtents; queryAabb.getHalfExtents(queryHalfExtents);
                hkVector4 queryCenter; queryAabb.getCenter(queryCenter);
                hknpHeightFieldShape_getClosestPoints_1(queryContext, subQuery, queryChildShapeInfo, queryCenter, queryHalfExtents,
                    targetShape, query.m_filterData, targetShapeInfo, queryToTarget, !queryAndTargetSwapped, collector);
            }
            else
            {
                hkAabb queryAabb;
                queryTriangleShape->calcAabb(queryToTarget, queryAabb);
                hkVector4 queryHalfExtents; queryAabb.getHalfExtents(queryHalfExtents);
                hkVector4 queryCenter; queryAabb.getCenter(queryCenter);
                hknpHeightFieldShape_getClosestPoints_0(queryContext, subQuery, queryChildShapeInfo, queryCenter, queryHalfExtents,
                    targetShape, query.m_filterData, targetShapeInfo, queryToTarget, !queryAndTargetSwapped, collector);
            }
        }

        {
            queryChildShapeInfo.m_shapeKeyPath = queryShapeInfo.m_shapeKeyPath;
            queryChildShapeInfo.m_shapeKeyPath.appendSubKey(
                targetHeightfieldShape->shapeKeyFromCoordinates(leaf->m_x, leaf->m_z, 1), targetHeightfieldShape->m_numShapeKeyBits);

            hknpTriangleShape* queryTriangleShape = queryContext->m_queryTriangle;
            hkVector4 flipVert = quadTreeWalker.m_quadTriangleFlip ? vertices[0] : vertices[1];
            queryTriangleShape->_setVertices(flipVert, vertices[2], vertices[3]);
            queryTriangleShape->m_convexRadius = targetHeightfieldShape->m_convexRadius;

            hknpQueryFilterData queryChildShapeFilterData = queryShapeFilterData;
            if (queryContext->m_shapeTagCodec)
            {
                queryContext->m_shapeTagCodec->decode(queryShapeTag, 4, queryShapeInfo.m_body, queryShapeInfo.m_rootShape,
                    targetHeightfieldShape, queryChildShapeInfo.m_shapeKeyPath.m_key, queryTriangleShape, &queryChildShapeFilterData);
            }

            hknpClosestPointsQuery subQuery = query;
            subQuery.m_shape = queryTriangleShape;
            subQuery.m_filterData = queryChildShapeFilterData;

            if (targetShapeInfo.m_shapeIsScaled)
            {
                hkAabb queryAabb;
                queryTriangleShape->calcAabb(*queryShapeInfo.m_shapeToWorld, queryAabb);
                hkVector4 queryHalfExtents; queryAabb.getHalfExtents(queryHalfExtents);
                hkVector4 queryCenter; queryAabb.getCenter(queryCenter);
                hknpHeightFieldShape_getClosestPoints_1(queryContext, subQuery, queryChildShapeInfo, queryCenter, queryHalfExtents,
                    targetShape, query.m_filterData, targetShapeInfo, queryToTarget, !queryAndTargetSwapped, collector);
            }
            else
            {
                hkAabb queryAabb;
                queryTriangleShape->calcAabb(queryToTarget, queryAabb);
                hkVector4 queryHalfExtents; queryAabb.getHalfExtents(queryHalfExtents);
                hkVector4 queryCenter; queryAabb.getCenter(queryCenter);
                hknpHeightFieldShape_getClosestPoints_0(queryContext, subQuery, queryChildShapeInfo, queryCenter, queryHalfExtents,
                    targetShape, query.m_filterData, targetShapeInfo, queryToTarget, !queryAndTargetSwapped, collector);
            }
        }
    }
}
}   // namespace ns_hknpHeightFieldShape_getClosestPointsToHeightfield_1
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
