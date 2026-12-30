#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkcdRay.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpCollisionQueryContext.h"
#include "types/hkRefCountedProperties.h"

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

struct hknpMaterialId
{
	hkUint16 m_value;
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId& operator=(const hknpMaterialId& o) { m_value = o.m_value; return *this; }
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
    virtual bool hasHit() const = 0;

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
namespace hknpExternMeshShapeInternals
{
struct BaseQuery
{
    const hknpExternMeshShape* m_shape;
};

struct RayCastQuery : public BaseQuery
{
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
            m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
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

    __forceinline bool processSimdTreeLeaf(unsigned int leafData, const hkcdRay& ray)
    {
        processLeaf(leafData, ray);
        return m_collector->hasHit();
    }

    hknpCollisionQueryContext* m_queryContext;
    const hknpRayCastQuery* m_query;
    const hknpShapeTagCodec* m_shapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    hknpCollisionQueryCollector* m_collector;
};
}

extern "C" const hkInt8 hkcdSimdTreeUtils_Tables_g_orderingTable[64][4];

struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree : public hkBaseObject
{
    struct TransposedPoint
    {
        __forceinline TransposedPoint(hkVector4fParameter p)
        {
            m_x.setBroadcast<0>(p);
            m_y.setBroadcast<1>(p);
            m_z.setBroadcast<2>(p);
        }

        hkVector4f m_x;
        hkVector4f m_y;
        hkVector4f m_z;
    };

    struct Node : public hkcdFourAabb
    {
        hkUint32 m_data[4];
    };

    template <int A, int B>
    static __forceinline hkUint32 sortPush(const Node& node, const hkVector4f& hitFractions, hkUint32*& stack)
    {
        if (hitFractions(A) < hitFractions(B))
        {
            *stack++ = node.m_data[B];
            return node.m_data[A];
        }
        *stack++ = node.m_data[A];
        return node.m_data[B];
    }

    template <typename QUERY>
    void rayCast(const hkcdRay& ray, QUERY& query, bool stopAtFirstHit, unsigned int root) const;

    hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
__forceinline hkVector4fComparison rayCastFourAabbs(const hkcdRay& ray, const hkcdSimdTree::TransposedPoint& orgT,
    const hkcdSimdTree::TransposedPoint& invDirT, const hkVector4f& maxFraction, const hkcdFourAabb* aabbs,
    hkVector4f* __restrict fractionsOut)
{
    hkVector4f tx0; tx0.setSub(aabbs->m_lx, orgT.m_x); tx0.mul(invDirT.m_x);
    hkVector4f tx1; tx1.setSub(aabbs->m_hx, orgT.m_x); tx1.mul(invDirT.m_x);
    hkVector4f ty0; ty0.setSub(aabbs->m_ly, orgT.m_y); ty0.mul(invDirT.m_y);
    hkVector4f ty1; ty1.setSub(aabbs->m_hy, orgT.m_y); ty1.mul(invDirT.m_y);
    hkVector4f tz0; tz0.setSub(aabbs->m_lz, orgT.m_z); tz0.mul(invDirT.m_z);
    hkVector4f tz1; tz1.setSub(aabbs->m_hz, orgT.m_z); tz1.mul(invDirT.m_z);

    hkVector4f tMinX; tMinX.setMin(tx0, tx1);
    hkVector4f tMaxX; tMaxX.setMax(tx0, tx1);
    hkVector4f tMinY; tMinY.setMin(ty0, ty1);
    hkVector4f tMaxY; tMaxY.setMax(ty0, ty1);
    hkVector4f tMinZ; tMinZ.setMin(tz0, tz1);
    hkVector4f tMaxZ; tMaxZ.setMax(tz0, tz1);

    hkVector4f tMin; tMin.setMax(tMinX, tMinY); tMin.setMax(tMin, tMinZ);
    hkVector4f tMax; tMax.setMin(tMaxX, tMaxY); tMax.setMin(tMax, tMaxZ);
    tMin.setMax(tMin, hkVector4f::getZero());
    tMax.setMin(tMax, maxFraction);
    hkVector4fComparison valid = aabbs->m_lx.lessEqual(aabbs->m_hx);
    hkVector4fComparison hit; hit.setAnd(tMin.lessEqual(tMax), valid);
    *fractionsOut = tMin;
    return hit;
}
}

// src: PC_PDB_2019 0x141683e70
template <typename QUERY>
void hkcdSimdTree::rayCast(const hkcdRay& ray, QUERY& query, bool stopAtFirstHit, unsigned int root) const
{
    hkUint32 buffer[256];
    buffer[255] = 0xcf213844;
    hkUint32* stack = buffer;
    *stack++ = root << 1;

    const hkVector4f invalids = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    const TransposedPoint orgT(ray.m_origin);
    const TransposedPoint invDirT(ray.m_invDirection);
    hkVector4f maxFractions; maxFractions.setAll(query.m_collector->getEarlyOutHitFraction());

    do
    {
        hkUint32 nodeData = *--stack;
        for (;;)
        {
            if (0 != (nodeData & 1))
            {
                query.processSimdTreeLeaf(nodeData >> 1, ray);
                hkVector4f newFractions; newFractions.setAll(query.m_collector->getEarlyOutHitFraction());
                if (stopAtFirstHit && newFractions.less(maxFractions).anyIsSet())
                {
                    return;
                }
                maxFractions = newFractions;
                break;
            }

            const Node& node = m_nodes[nodeData >> 1];
            hkVector4f hitFractions;
            const hkVector4fComparison hits = hkcdSimdTreeUtils::rayCastFourAabbs(ray, orgT, invDirT, maxFractions, &node, &hitFractions);
            const int mask = hits.getMask();
            if (!mask)
            {
                break;
            }
            hitFractions.setSelect(hits, hitFractions, invalids);
            switch (mask)
            {
                case 1: nodeData = node.m_data[0]; break;
                case 2: nodeData = node.m_data[1]; break;
                case 3: nodeData = sortPush<0, 1>(node, hitFractions, stack); break;
                case 4: nodeData = node.m_data[2]; break;
                case 5: nodeData = sortPush<0, 2>(node, hitFractions, stack); break;
                case 6: nodeData = sortPush<1, 2>(node, hitFractions, stack); break;
                case 7:
                case 11:
                case 13:
                case 14:
                {
                    hkVector4f v;
                    v.setPermutation<hkVectorPermutation::WXYZ>(hitFractions);
                    int code = (hitFractions.less(v).getMask() & 1) << 2;
                    v.setPermutation<hkVectorPermutation::ZWXY>(hitFractions);
                    code |= hitFractions.less(v).getMask() & 3;
                    code <<= 3;
                    v.setPermutation<hkVectorPermutation::YZWX>(hitFractions);
                    code |= hitFractions.less(v).getMask() & 7;
                    const hkInt8* order = hkcdSimdTreeUtils_Tables_g_orderingTable[code];
                    *stack++ = node.m_data[order[2]];
                    *stack++ = node.m_data[order[1]];
                    nodeData = node.m_data[order[0]];
                }
                break;
                case 8: nodeData = node.m_data[3]; break;
                case 9: nodeData = sortPush<0, 3>(node, hitFractions, stack); break;
                case 10: nodeData = sortPush<1, 3>(node, hitFractions, stack); break;
                case 12: nodeData = sortPush<2, 3>(node, hitFractions, stack); break;
                default:
                {
                    hkVector4f v;
                    v.setPermutation<hkVectorPermutation::WXYZ>(hitFractions);
                    int code = (hitFractions.less(v).getMask() & 1) << 2;
                    v.setPermutation<hkVectorPermutation::ZWXY>(hitFractions);
                    code |= hitFractions.less(v).getMask() & 3;
                    code <<= 3;
                    v.setPermutation<hkVectorPermutation::YZWX>(hitFractions);
                    code |= hitFractions.less(v).getMask() & 7;
                    const hkInt8* order = hkcdSimdTreeUtils_Tables_g_orderingTable[code];
                    *stack++ = node.m_data[order[3]];
                    *stack++ = node.m_data[order[2]];
                    *stack++ = node.m_data[order[1]];
                    nodeData = node.m_data[order[0]];
                }
                break;
            }
        }
    } while (stack != buffer);

    if (buffer[255] != 0xcf213844)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Stack overflow";
        if (hkError::messageError(0xca3f6c0f, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/SimdTree/hkcdSimdTree.inl", 0x459))
        {
            __debugbreak();
        }
    }
}

template void hkcdSimdTree::rayCast<hknpExternMeshShapeInternals::RayCastQuery>(const hkcdRay& ray,
    hknpExternMeshShapeInternals::RayCastQuery& query, bool stopAtFirstHit, unsigned int root) const;
