// Functions of Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include <hkPlanarPrelude.h>
#include <hkcdRay.h>
#include "hknpCollisionTypes.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpCollisionQueryDispatcherBase.h"
#include "types/hkClass.h"
#include "types/hknpShapeSignals.h"

// @f4 0x1414e4cf0  Havok/physics/internal/collide/shape/composite/heightfield/hknpheightfieldshapequeries.cxx:24
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpHeightFieldShape_castRayImpl {
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#define HKMASKALIGN_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1414e4cf0 (function name)
struct hkcdRay;
class hknpBody;
class hknpCollisionQueryCollector;
class hknpShape;
class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpHeightFieldShape;
struct hknpCollisionQueryContext;
struct hknpCollisionResult;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeQueryInfo;

class hkcdVertex : public hkVector4f
{
public:
    using hkVector4f::operator=;
};

// src: PDB 1.10.155 (struct, presets)
struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0xffff,
        PRESET_DEFAULT = 0
    };

    hknpMaterialId() {}
    hknpMaterialId(Preset aePreset) : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (struct, presets)
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0x7fffffff,
        PRESET_WORLD = 0
    };

    hknpBodyId() {}
    hknpBodyId(Preset aePreset) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (struct, members, the defaults)
struct hknpQueryFilterData
{
    hknpQueryFilterData() {}

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[33];

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_size;

    __forceinline hkUint32 makeKey(hkUint32 subkey, int sizeInBits) const
    {
        return (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]) | (((subkey + 1) << (sizeof(hkUint32) * 8 - (m_size + sizeInBits))) - 1);
    }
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

class hknpWorld;
struct hknpBodyIdPair;

// src: PDB 1.10.155 (struct, enum)
struct hknpCollisionQueryType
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
};

struct hknpCollisionFilter
{
    // src: PDB 1.10.155 (class, nested struct, members)
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape* m_shape;
    };

    static const FilterInput& getQueryShapeInput(bool swapped, const FilterInput& queryInput, const FilterInput& targetInput)
    {
        return swapped ? queryInput : targetInput;
    }
    static const FilterInput& getTargetShapeInput(bool swapped, const FilterInput& queryInput, const FilterInput& targetInput)
    {
        return swapped ? targetInput : queryInput;
    }

    virtual ~hknpCollisionFilter();
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual void unknown008();
    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* bodyIdPairs, int numBodyIdPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char collisionType) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& filterData, const hknpBody& body) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool swapped, const FilterInput& inputA, const FilterInput& inputB) const;

    unsigned char unknown010[8];
};

struct hknpShapeTagCodec
{
    virtual ~hknpShapeTagCodec();
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual void unknown008();
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* rootShape, hknpQueryFilterData* targetFilterData) const;
    virtual void decode(unsigned short materialId, hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* rootShape,
        const hknpShape* parentShape, unsigned int shapeKey, const hknpShape* shape,
        hknpQueryFilterData* targetFilterData) const;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionFilter* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hkcdRayCastResult
{
    hkcdRayCastResult() {}
    hkcdRayCastResult(int value) { m_value = (unsigned int)value; }
    unsigned int isHit() const { return m_value; }
    unsigned int m_value;
};

namespace hkcdRayQueryFlags
{
    enum Enum
    {
        NO_FLAGS = 0,
        DISABLE_BACK_FACING_TRIANGLE_HITS = 1,
        DISABLE_FRONT_FACING_TRIANGLE_HITS = 2,
        ENABLE_INSIDE_HITS = 4,
        ENABLE_EXTRA_TRIANGLE_BEVELPLANES = 8
    };
}

namespace hkcdRayCastTriangle
{
    hkcdRayCastResult safeUsingDynamicTolerance(const hkcdRay& ray, const hkVector4f& vertex0, const hkVector4f& vertex1,
        const hkVector4f& vertex2, hkFlags<hkcdRayQueryFlags::Enum, unsigned int> flags, hkSimdFloat32& hitFraction,
        hkVector4f& hitNormal);
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.h
struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;

    __forceinline void setEndPoints(hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction);
    __forceinline hkSimdFloat32 getFraction() const { return m_direction.getComponent<3>(); }
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.inl
__forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_MID, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask(hkVector4ComparisonMask::MASK_XYZ)));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.inl
__forceinline void hkcdRay::setEndPoints(hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction)
{
    hkVector4f direction;
    direction.setSub(end, start);
    hkcdRay_setDirection(direction, fraction, this);
    m_origin = start;
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl
__forceinline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4fParameter rayInvDirection, const hkAabb& aabb,
    hkSimdFloat32* fractionInOut)
{
    hkVector4f dNearTemp;
    dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;
    dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear;
    dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;
    dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl
__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl
__forceinline int hkcdIntersectRayBundleAabb(const hkcdRay& ray, const hkAabb& aabb0, const hkAabb& aabb1,
    const hkAabb& aabb2, const hkAabb& aabb3, const hkSimdFloat32& earlyOutHitFraction)
{
    hkVector4f dNearTemp0, dNearTemp1, dNearTemp2, dNearTemp3;
    hkVector4f dFarTemp0, dFarTemp1, dFarTemp2, dFarTemp3;
    dNearTemp0.setSub(aabb0.m_min, ray.m_origin);
    dFarTemp0.setSub(aabb0.m_max, ray.m_origin);
    dNearTemp1.setSub(aabb1.m_min, ray.m_origin);
    dFarTemp1.setSub(aabb1.m_max, ray.m_origin);
    dNearTemp2.setSub(aabb2.m_min, ray.m_origin);
    dFarTemp2.setSub(aabb2.m_max, ray.m_origin);
    dNearTemp3.setSub(aabb3.m_min, ray.m_origin);
    dFarTemp3.setSub(aabb3.m_max, ray.m_origin);
    dNearTemp0.mul(ray.m_invDirection);
    dFarTemp0.mul(ray.m_invDirection);
    dNearTemp1.mul(ray.m_invDirection);
    dFarTemp1.mul(ray.m_invDirection);
    dNearTemp2.mul(ray.m_invDirection);
    dFarTemp2.mul(ray.m_invDirection);
    dNearTemp3.mul(ray.m_invDirection);
    dFarTemp3.mul(ray.m_invDirection);
    hkVector4f dNear0;
    dNear0.setMin(dNearTemp0, dFarTemp0);
    hkVector4f dFar0;
    dFar0.setMax(dNearTemp0, dFarTemp0);
    hkVector4f dNear1;
    dNear1.setMin(dNearTemp1, dFarTemp1);
    hkVector4f dFar1;
    dFar1.setMax(dNearTemp1, dFarTemp1);
    hkVector4f dNear2;
    dNear2.setMin(dNearTemp2, dFarTemp2);
    hkVector4f dFar2;
    dFar2.setMax(dNearTemp2, dFarTemp2);
    hkVector4f dNear3;
    dNear3.setMin(dNearTemp3, dFarTemp3);
    hkVector4f dFar3;
    dFar3.setMax(dNearTemp3, dFarTemp3);
    _MM_TRANSPOSE4_PS(dNear0.m_quad, dNear1.m_quad, dNear2.m_quad, dNear3.m_quad);
    _MM_TRANSPOSE4_PS(dFar0.m_quad, dFar1.m_quad, dFar2.m_quad, dFar3.m_quad);
    hkVector4f fraction;
    fraction.setAll(earlyOutHitFraction);
    dNear0.setMax(dNear0, dNear1);
    dNear2.setMax(dNear2, hkVector4f::getZero());
    dFar0.setMin(dFar0, dFar1);
    dFar2.setMin(dFar2, fraction);
    dNear0.setMax(dNear0, dNear2);
    dFar0.setMin(dFar0, dFar2);
    hkVector4fComparison nearLtFar = dNear0.lessEqual(dFar0);
    return nearLtFar.getMask();
}

// src: PDB 1.10.155 (struct, members, the defaults)
struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpRayCastQuery : hknpCollisionQuery
{
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_flags;
    unsigned char unknown054[12];
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void unknown008();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    __forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

    int m_hints;
    unsigned int unknown00c;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (struct, members, the defaults)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    __forceinline hknpCollisionResult() { clear(); }

    __forceinline void clear()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::INVALID;
        m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::INVALID;
        m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0;
    }

    hkVector4 m_position;
    hkVector4 m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

struct hknpMinMaxQuadTree
{
    unsigned char unknown000[16];
    hkVector4f m_offset;
    float m_multiplier;
    float m_invMultiplier;
    unsigned char unknown028[8];
};

class hknpCompositeShape
{
public:
    virtual ~hknpCompositeShape();
    virtual void unknown008();
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertices, int maxVertices) const;
    virtual void getSupportingVertex(const hkVector4f& point, void* vertex) const;
    virtual void convertVertexIdsToVertices(const unsigned char* vertexIds, int numVertices, void* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceIndex, hkVector4f& plane, int& numVertices) const;
    virtual int getFaceVertices(int faceIndex, hkVector4f& plane, hkcdVertex* vertices) const;
    virtual int getSupportingFace(const hkVector4f& point, const hkVector4f& direction, const void* cache, bool useSimilar,
        unsigned int shapeKey, hkVector4f& faceVertices, int& numVertices) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contacts) const;
    virtual int getSignedDistanceContacts(const void* body, float radius, int maxContacts, void* contacts) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int* shapeKeys, int maxShapeKeys, unsigned int shapeKeyMask, const void* config) const;
    virtual int getLeafShapes(const unsigned int* captureAreaShapeKeys, int numCaptureAreas, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const;
    virtual void queryPointImpl(void* queryContext, const void* query, const void* targetShapeFilterData,
        const void* targetShapeInfo, void* collector) const;
    virtual int queryAabbImpl(void* queryContext, const void* query, const void* targetShapeFilterData,
        const void* targetShapeInfo, const void* collectorInfo, hkArray<unsigned int, hkContainerHeapAllocator>* shapeKeys,
        hkAabb* aabb) const;
    virtual void queryAabbImpl(void* queryContext, const void* query, const void* targetShapeFilterData,
        const void* targetShapeInfo, const void* collectorInfo, hknpCollisionQueryCollector* collector,
        hkAabb* aabb) const;
    virtual int selectLevelOfDetail(const void* solverInfo, const void* body, int level) const;
    virtual void buildMassProperties(const void* config, void* properties) const;
    virtual int buildSurfaceGeometry(const void* config, void* geometry) const;
    virtual void checkConsistency() const;

    int m_refCount;
    int unknown00c;
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char unknown028[8];
    unsigned char m_edgeWeldingMap[0x28];
    unsigned int m_shapeTagCodecInfo;
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual int getType() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual void getSignedDistances(const void* query, void* contacts) const;
    virtual int getShapeKeys(unsigned int* shapeKeys, int maxShapeKeys, unsigned int shapeKeyMask, const void* config) const;
    virtual int getLeafShapes(const unsigned int* captureAreaShapeKeys, int numCaptureAreas, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const;
    virtual int queryAabbImpl(void* queryContext, const void* query, const void* targetShapeFilterData,
        const void* targetShapeInfo, const void* collectorInfo, hkArray<unsigned int, hkContainerHeapAllocator>* shapeKeys,
        hkAabb* aabb) const;
    virtual void queryAabbImpl(void* queryContext, const void* query, const void* targetShapeFilterData,
        const void* targetShapeInfo, const void* collectorInfo, hknpCollisionQueryCollector* collector,
        hkAabb* aabb) const;
    virtual int buildSurfaceGeometry(const void* config, void* geometry) const;
    virtual void getQuadInfoAt(int x, int z, hkVector4f* vertices, unsigned short* materialId, unsigned int* shapeTag) const = 0;
    virtual void getCoarseMinMax(int level, int x, int z, hkVector4f* minY, hkVector4f* maxY) const;

    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
    int m_numBitsX;
    int m_numBitsZ;
    hknpMinMaxQuadTree m_minMaxTree;
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
};

namespace hknpHeightFieldShapeUtils
{
    struct NoCacheT
    {
    };

    template <typename TShape, typename TCache>
    struct QuadCollector
    {
        const TShape* m_obj;
        TCache m_cache;

        __forceinline void collect4Heights(int x, int z, hkVector4f* heightsOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut)
        {
            m_obj->getQuadInfoAt(x, z, heightsOut, shapeTagOut, triangleFlipOut);
        }
    };

    template <typename TShape, typename TCache>
    struct TriangleEvaluator : public QuadCollector<TShape, TCache>
    {
        hkVector4f m_heights;
        unsigned short m_shapeTag;
        unsigned int m_triangleFlip;

        __forceinline void gatherHeightsAndInfo(int x, int z)
        {
            this->collect4Heights(x, z, &m_heights, &m_shapeTag, &m_triangleFlip);
        }
    };

    struct QuadTreeWalkerStackElement
    {
        hkAabb m_aabb;
        int m_level;
        int m_x;
        int m_z;
        float m_minSquaredDist;
    };

    static __forceinline void createRotationMasks(const hkcdRay& ray, int& rotOffsetOut,
        hkVector4fComparison& mask0Out, hkVector4fComparison& mask1Out,
        hkVector4fComparison& mask2Out, hkVector4fComparison& mask3Out)
    {
        const hkVector4ComparisonMask::Mask minMasks[4] = {
            hkVector4ComparisonMask::MASK_NONE,
            hkVector4ComparisonMask::MASK_X,
            hkVector4ComparisonMask::MASK_XZ,
            hkVector4ComparisonMask::MASK_Z
        };
        rotOffsetOut = 0;
        int signs = ray.m_direction.lessZero().getMask();
        switch (signs & 5)
        {
        case 0: rotOffsetOut = 0; break;
        case 1: rotOffsetOut = 1; break;
        case 5: rotOffsetOut = 2; break;
        case 4: rotOffsetOut = 3; break;
        default: break;
        }
        mask0Out.set(minMasks[rotOffsetOut]);
        mask1Out.set(minMasks[(rotOffsetOut + 1) & 3]);
        mask2Out.set(minMasks[(rotOffsetOut - 2) & 3]);
        mask3Out.set(minMasks[(rotOffsetOut - 1) & 3]);
    }

    static __forceinline void descendQuadTreeWithRay(
        QuadTreeWalkerStackElement* stack,
        int* stackSize,
        const hkAabb& aabb,
        const hkVector4f& minY,
        const hkVector4f& maxY,
        int x,
        int z,
        int nextlevel,
        const hkcdRay& ray,
        int rotOffset,
        const hkSimdFloat32& earlyOutHitFraction,
        const hkVector4fComparison& mask0,
        const hkVector4fComparison& mask1,
        const hkVector4fComparison& mask2,
        const hkVector4fComparison& mask3)
    {
        --(*stackSize);
        hkVector4f center;
        aabb.getCenter(center);

        hkAabb aabb0, aabb1, aabb2, aabb3;
        aabb0.m_min.setSelect(mask0, center, aabb.m_min);
        aabb0.m_max.setSelect(mask0, aabb.m_max, center);
        aabb0.m_min.setComponent<1>(minY.getComponent<0>());
        aabb0.m_max.setComponent<1>(maxY.getComponent<0>());

        aabb1.m_min.setSelect(mask1, center, aabb.m_min);
        aabb1.m_max.setSelect(mask1, aabb.m_max, center);
        aabb1.m_min.setComponent<1>(minY.getComponent<1>());
        aabb1.m_max.setComponent<1>(maxY.getComponent<1>());

        aabb2.m_min.setSelect(mask2, center, aabb.m_min);
        aabb2.m_max.setSelect(mask2, aabb.m_max, center);
        aabb2.m_min.setComponent<1>(minY.getComponent<2>());
        aabb2.m_max.setComponent<1>(maxY.getComponent<2>());

        aabb3.m_min.setSelect(mask3, center, aabb.m_min);
        aabb3.m_max.setSelect(mask3, aabb.m_max, center);
        aabb3.m_min.setComponent<1>(minY.getComponent<3>());
        aabb3.m_max.setComponent<1>(maxY.getComponent<3>());

        int hits = hkcdIntersectRayBundleAabb(ray, aabb0, aabb1, aabb2, aabb3, earlyOutHitFraction);

        if (hits & hkVector4ComparisonMask::MASK_Z)
        {
            QuadTreeWalkerStackElement& element = stack[(*stackSize)++];
            element.m_level = nextlevel;
            element.m_x = (((rotOffset - 1) >> 1) & 1) + x * 2;
            element.m_z = (((rotOffset - 2) >> 1) & 1) + z * 2;
            element.m_aabb = aabb2;
        }
        if (hits & hkVector4ComparisonMask::MASK_Y)
        {
            QuadTreeWalkerStackElement& element = stack[(*stackSize)++];
            element.m_level = nextlevel;
            element.m_x = (((rotOffset - 2) >> 1) & 1) + x * 2;
            element.m_z = (((rotOffset + 1) >> 1) & 1) + z * 2;
            element.m_aabb = aabb1;
        }
        else if (hits & hkVector4ComparisonMask::MASK_W)
        {
            QuadTreeWalkerStackElement& element = stack[(*stackSize)++];
            element.m_level = nextlevel;
            element.m_x = ((rotOffset >> 1) & 1) + x * 2;
            element.m_z = (((rotOffset - 1) >> 1) & 1) + z * 2;
            element.m_aabb = aabb3;
        }
        if (hits & hkVector4ComparisonMask::MASK_X)
        {
            QuadTreeWalkerStackElement& element = stack[(*stackSize)++];
            element.m_level = nextlevel;
            element.m_x = (((rotOffset + 1) >> 1) & 1) + x * 2;
            element.m_z = ((rotOffset >> 1) & 1) + z * 2;
            element.m_aabb = aabb0;
        }
    }
}

namespace
{
    enum ENodeEval
    {
        eDiscard = 0,
        eNode = 1,
        eLeaf = 2
    };

    template <int TA, int TB> class QuadTreeWalker
    {
    public:
        __declspec(noalias) QuadTreeWalker(const hknpHeightFieldShape* __restrict shape, const hkVector4f& posA, const hkVector4f& posB); // Q14: models intra-TU non-escaping analysis for same-TU ctor (hknpheightfieldshape.cpp:88)

        __forceinline hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& top()
        {
            return m_stack[m_stackSize - 1];
        }

        __forceinline void calcNextMinMax(int rotOffset, hkVector4f* __restrict minYOut, hkVector4f* __restrict maxYOut)
        {
            const hkAabb& topAabb = top().m_aabb;
            int nextLevel = (m_stack + m_stackSize - 1)->m_level - 1;
            minYOut->setAll(topAabb.m_min.getComponent<1>());
            maxYOut->setAll(topAabb.m_max.getComponent<1>());
            if (nextLevel >= m_hfShape->m_minMaxTreeCoarseness)
            {
                m_hfShape->getCoarseMinMax(nextLevel, (m_stack + m_stackSize - 1)->m_x, (m_stack + m_stackSize - 1)->m_z, minYOut, maxYOut);
                switch (rotOffset)
                {
                case 1:
                    minYOut->setPermutation<hkVectorPermutation::YZWX>(*minYOut);
                    maxYOut->setPermutation<hkVectorPermutation::YZWX>(*maxYOut);
                    break;
                case 2:
                    minYOut->setPermutation<hkVectorPermutation::ZWXY>(*minYOut);
                    maxYOut->setPermutation<hkVectorPermutation::ZWXY>(*maxYOut);
                    break;
                case 3:
                    minYOut->setPermutation<hkVectorPermutation::WXYZ>(*minYOut);
                    maxYOut->setPermutation<hkVectorPermutation::WXYZ>(*maxYOut);
                    break;
                default:
                    break;
                }
            }
        }

        __forceinline ENodeEval evalTop()
        {
            if ((m_stack + m_stackSize - 1)->m_level == 0)
            {
                if ((m_stack + m_stackSize - 1)->m_x < m_hfShape->m_intSizeX && (m_stack + m_stackSize - 1)->m_z < m_hfShape->m_intSizeZ)
                {
                    m_eval.gatherHeightsAndInfo((m_stack + m_stackSize - 1)->m_x, (m_stack + m_stackSize - 1)->m_z);
                    m_cornerLeafHeights = m_eval.m_heights;
                    m_shapeTag = m_eval.m_shapeTag;
                    m_triangleFlip = m_eval.m_triangleFlip;
                    return eLeaf;
                }
                return eDiscard;
            }
            return eNode;
        }

        __forceinline hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement* getNextLeafRay(
            const hkcdRay& ray,
            int rotOffset,
            const hkSimdFloat32& earlyOutHitFraction,
            const hkVector4fComparison& mask0,
            const hkVector4fComparison& mask1,
            const hkVector4fComparison& mask2,
            const hkVector4fComparison& mask3)
        {
            while (m_stackSize > 0)
            {
                ENodeEval res = evalTop();
                if (res == eLeaf)
                {
                    return &m_stack[--m_stackSize];
                }
                if (res == eDiscard)
                {
                    --m_stackSize;
                    continue;
                }
                hkVector4f minY, maxY;
                calcNextMinMax(rotOffset, &minY, &maxY);
                hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement* topElem = m_stack + m_stackSize - 1;
                hknpHeightFieldShapeUtils::descendQuadTreeWithRay(
                    m_stack, &m_stackSize, top().m_aabb, minY, maxY,
                    topElem->m_x, topElem->m_z, topElem->m_level - 1,
                    ray, rotOffset, earlyOutHitFraction,
                    mask0, mask1, mask2, mask3);
            }
            return nullptr;
        }

        hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement m_stack[48];
        int m_stackSize;
        const hknpHeightFieldShape* m_hfShape;
        hkVector4f m_cornerLeafHeights;
        unsigned short m_shapeTag;
        unsigned int m_triangleFlip;
        hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape, hknpHeightFieldShapeUtils::NoCacheT> m_eval;
    };
}

template <typename TElement> struct hkRelArray
{
    unsigned short m_size;
    unsigned short m_offset;
    __forceinline TElement* begin() const { return reinterpret_cast<TElement*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + m_offset); }
};

struct hknpConvexPolytopeShapeFace
{
    unsigned short m_firstIndex;
    unsigned char m_numIndices;
    unsigned char m_minHalfAngle;
};

class hknpTriangleShape
{
public:
    unsigned char unknown000[0x14];
    float m_convexRadius;
    unsigned char unknown018[0x18];
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char unknown034[12];
    hkRelArray<hkVector4f> m_planes;
    hkRelArray<hknpConvexPolytopeShapeFace> m_faces;
    hkRelArray<unsigned char> m_indices;

    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c)
    {
        hkcdVertex* vertices = m_vertices.begin();
        hkVector4f* planes = m_planes.begin();
        hkVector4f normal;
        hkVector4UtilImpl<float>::setNormalOfTriangle(normal, a, b, c);
        hkSimdFloat32 invLength = normal.lengthInverse<3>();
        hkSimdFloat32 d = -normal.dot<3>(a);
        normal.setXYZ_W(normal, d);
        normal.mul(invLength);

        vertices[0] = a;
        vertices[1] = b;
        vertices[2] = c;
        vertices[3] = a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);

        planes[0] = normal;
        planes[1].setNeg<4>(normal);
        planes[2] = normal;
        planes[3] = normal;
    }
};

class hknpBody
{
public:
    unsigned char unknown000[0x60];
    hknpBodyId m_bodyId;
};

namespace hknpHeightFieldShapeUtils
{
    __forceinline hkUint32 shapeKeyFromCoordinates(int bitsPerX, int x, int z, int triIndex)
    {
        return (hkUint32)((z << (bitsPerX + 1)) + triIndex + (x << 1));
    }

    __forceinline void rayTriangleQuadCheckHelper(
        const hkcdRay& ray,
        hkAabb& aabb,
        const hkVector4f& heights,
        const hkVector4fComparison& flipSelect,
        const hkVector4f& floatToIntScale,
        hkFlags<hkcdRayQueryFlags::Enum, unsigned int> flags,
        const hkSimdFloat32& earlyOutFraction,
        hkSimdFloat32* earlyOutHitFractionOut0,
        hkSimdFloat32* earlyOutHitFractionOut1,
        hkVector4f* normalOut0,
        hkcdRayCastResult* hit0,
        hkVector4f* normalOut1,
        hkcdRayCastResult* hit1)
    {
        (void)floatToIntScale;
        hit0->m_value = 0;
        hit1->m_value = 0;
        aabb.m_min.setComponent<1>(heights.horizontalMin<4>());
        aabb.m_max.setComponent<1>(heights.horizontalMax<4>());
        hkSimdFloat32 fraction = earlyOutFraction;
        if (hkcdIntersectRayAabb(ray, aabb, &fraction))
        {
            hkVector4f c0 = aabb.m_min;
            c0.setComponent<1>(heights.getComponent<0>());
            hkVector4f c1 = aabb.m_min;
            c1.setComponent<1>(heights.getComponent<1>());
            c1.setComponent<0>(aabb.m_max.getComponent<0>());
            hkVector4f c3 = aabb.m_max;
            c3.setComponent<1>(heights.getComponent<3>());
            hkVector4f c2 = aabb.m_min;
            c2.setComponent<1>(heights.getComponent<2>());
            c2.setComponent<2>(aabb.m_max.getComponent<2>());
            hkVector4f cFlip;
            cFlip.setSelect(flipSelect, c3, c1);
            *earlyOutHitFractionOut0 = ray.getFraction();
            *earlyOutHitFractionOut1 = ray.getFraction();
            *hit0 = hkcdRayCastTriangle::safeUsingDynamicTolerance(ray, c0, c2, cFlip, flags, *earlyOutHitFractionOut0, *normalOut0);
            cFlip.setSelect(flipSelect, c0, c2);
            *hit1 = hkcdRayCastTriangle::safeUsingDynamicTolerance(ray, c3, c1, cFlip, flags, *earlyOutHitFractionOut1, *normalOut1);
        }
    }

    __forceinline void fillQueryResult(
        hknpCollisionResult* resultOut,
        hknpCollisionQueryType::Enum queryType,
        const hkVector4f& pos,
        const hkVector4f& normal,
        const hknpRayCastQuery& ray,
        const hknpShapeQueryInfo& shapeInfo,
        const hkSimdFloat32& hitFraction,
        unsigned int shapeKey,
        int bitsPerKey,
        const hknpQueryFilterData& shapeFilterData,
        hkcdRayCastResult hitResult)
    {
        (void)bitsPerKey;
        resultOut->m_queryType = queryType;
        resultOut->m_position.setTransformedPos(*shapeInfo.m_shapeToWorld, pos);
        resultOut->m_normal.setRotatedDir(shapeInfo.m_shapeToWorld->getRotation(), normal);
        resultOut->m_fraction = hitFraction.getReal();
        resultOut->m_queryBodyInfo.m_shapeMaterialId = ray.m_filterData.m_materialId;
        resultOut->m_queryBodyInfo.m_shapeCollisionFilterInfo = ray.m_filterData.m_collisionFilterInfo;
        resultOut->m_queryBodyInfo.m_shapeUserData = ray.m_filterData.m_userData;
        resultOut->m_hitBodyInfo.m_bodyId = shapeInfo.m_body ? shapeInfo.m_body->m_bodyId : hknpBodyId(hknpBodyId::INVALID);
        resultOut->m_hitBodyInfo.m_shapeKey = shapeKey;
        resultOut->m_hitBodyInfo.m_shapeMaterialId = shapeFilterData.m_materialId;
        resultOut->m_hitBodyInfo.m_shapeCollisionFilterInfo = shapeFilterData.m_collisionFilterInfo;
        resultOut->m_hitBodyInfo.m_shapeUserData = shapeFilterData.m_userData;
        resultOut->m_hitResult = hitResult.m_value;
    }
}

// src: PC_PDB_2019 0x1414e4cf0
void hknpHeightFieldShape::castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    hknpCollisionQueryCollector* collector) const
{
    const hkVector4f& scale = m_floatToIntScale;
    hkVector4f origin;
    origin.setMul(scale, query.m_ray.m_origin);
    hkVector4f direction;
    direction.setMul(scale, query.m_ray.m_direction);
    hkVector4f to;
    to.setAdd(origin, direction);

    hkcdRay localRay;
    localRay.setEndPoints(origin, to, collector->getEarlyOutThreshold());

    hkVector4f endPos;
    endPos.setAddMul(origin, direction, collector->getEarlyOutThreshold());

    int rotOffset;
    hkVector4fComparison mask0, mask1, mask2, mask3;
    hknpHeightFieldShapeUtils::createRotationMasks(query.m_ray, rotOffset, mask0, mask1, mask2, mask3);

    const bool stopAtFirstHit = (collector->m_hints & 1) != 0;
    hkSimdFloat32 earlyOutHitFraction = collector->getEarlyOutThreshold();

    hkVector4fComparison extractMask[4];
    extractMask[0].set(hkVector4ComparisonMask::MASK_NONE);
    extractMask[1].set(hkVector4ComparisonMask::MASK_X);
    extractMask[2].set(hkVector4ComparisonMask::MASK_Z);
    extractMask[3].set(hkVector4ComparisonMask::MASK_XZ);

    QuadTreeWalker<0, 0> quadTreeWalker(this, origin, endPos);

    while (hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement* leaf =
        quadTreeWalker.getNextLeafRay(localRay, rotOffset, earlyOutHitFraction, mask0, mask1, mask2, mask3))
    {
        hkVector4f vertices[4];
        for (int i = 0; i < 4; i++)
        {
            hkVector4f v;
            v.setSelect(extractMask[i], leaf->m_aabb.m_max, leaf->m_aabb.m_min);
            v.setComponent<1>(quadTreeWalker.m_cornerLeafHeights.getComponent(i));
            v.mul(m_intToFloatScale);
            vertices[i] = v;
        }

        int x = leaf->m_x;
        int z = leaf->m_z;
        int triangleFlip = (int)quadTreeWalker.m_triangleFlip;
        hkVector4fComparison flipSelect;
        flipSelect.set(triangleFlip ? hkVector4ComparisonMask::MASK_XYZW : hkVector4ComparisonMask::MASK_NONE);

        hkcdRayCastResult hit[2];
        hkSimdFloat32 hitFractions[2];
        hkVector4f normals[2];
        hknpHeightFieldShapeUtils::rayTriangleQuadCheckHelper(
            localRay, leaf->m_aabb, quadTreeWalker.m_cornerLeafHeights, flipSelect, m_floatToIntScale,
            query.m_flags, earlyOutHitFraction, &hitFractions[0], &hitFractions[1],
            &normals[0], &hit[0], &normals[1], &hit[1]);

        for (int triIndex = 0; triIndex < 2; triIndex++)
        {
            if (hit[triIndex].isHit())
            {
                hkVector4f normal = normals[triIndex];
                hkSimdFloat32 hitFraction = hitFractions[triIndex];

                unsigned int targetShapeKey = targetShapeInfo.m_shapeKeyPath.makeKey(
                    hknpHeightFieldShapeUtils::shapeKeyFromCoordinates(m_numBitsX, x, z, triIndex),
                    m_numShapeKeyBits);

                hknpQueryFilterData targetChildShapeFilterData = targetShapeFilterData;
                if (queryContext->m_shapeTagCodec)
                {
                    hknpTriangleShape* targetTriangleShape = queryContext->m_targetTriangle;
                    targetTriangleShape->m_convexRadius = m_convexRadius;
                    if (triIndex == 0)
                    {
                        hkVector4f flipVert = triangleFlip ? vertices[3] : vertices[2];
                        targetTriangleShape->_setVertices(vertices[0], flipVert, vertices[1]);
                    }
                    else
                    {
                        hkVector4f flipVert = triangleFlip ? vertices[0] : vertices[1];
                        targetTriangleShape->_setVertices(flipVert, vertices[2], vertices[3]);
                    }
                    queryContext->m_shapeTagCodec->decode(quadTreeWalker.m_shapeTag, hknpCollisionQueryType::RAY_CAST,
                        targetShapeInfo.m_body, targetShapeInfo.m_rootShape, (const hknpShape*)this,
                        targetShapeKey, (const hknpShape*)targetTriangleShape, &targetChildShapeFilterData);

                    if (query.m_filter)
                    {
                        hknpCollisionFilter::FilterInput shapeFilterInputA;
                        shapeFilterInputA.m_filterData = query.m_filterData;
                        shapeFilterInputA.m_body = nullptr;
                        shapeFilterInputA.m_rootShape = nullptr;
                        shapeFilterInputA.m_parentShape = nullptr;
                        shapeFilterInputA.m_shapeKey = 0xffffffff;
                        shapeFilterInputA.m_shape = nullptr;

                        hknpCollisionFilter::FilterInput shapeFilterInputB;
                        shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                        shapeFilterInputB.m_body = targetShapeInfo.m_body;
                        shapeFilterInputB.m_rootShape = targetShapeInfo.m_rootShape;
                        shapeFilterInputB.m_parentShape = (const hknpShape*)this;
                        shapeFilterInputB.m_shapeKey = targetShapeKey;
                        shapeFilterInputB.m_shape = (const hknpShape*)targetTriangleShape;

                        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true,
                            shapeFilterInputA, shapeFilterInputB))
                        {
                            continue;
                        }
                    }
                }

                normal.mul(m_floatToIntScale);
                normal.normalize<3>();
                hkVector4f pos;
                pos.setAddMul(query.m_ray.m_origin, query.m_ray.m_direction, hitFraction);
                hknpCollisionResult output;
                hknpHeightFieldShapeUtils::fillQueryResult(&output, hknpCollisionQueryType::RAY_CAST,
                    pos, normal, query, targetShapeInfo, hitFraction, targetShapeKey, m_numShapeKeyBits,
                    targetChildShapeFilterData, hit[triIndex]);
                collector->addHit(output);
                if (stopAtFirstHit && collector->hasHit())
                {
                    return;
                }
                earlyOutHitFraction = collector->getEarlyOutThreshold();
            }
        }
    }
}
}   // namespace ns_hknpHeightFieldShape_castRayImpl
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1414e8520  Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape.cpp:383
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpHeightFieldShape_getCellMinMax {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape


struct hknpShapeCollector;
namespace hknpShapeType {
enum Enum : int;
}
struct hkcdGsk {
    struct Cache;
};
template <class T> class hkBlockStream {
  public:
    class Writer;
};
struct __declspec(align(16)) hknpShape : hkReferencedObject {
    enum ScaleMode { Surface, Vertices };
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const &, hkAabb &) const;
    virtual hknpShapeSignals *getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const *getSupportVertices(hkcdVertex *, int) const;
    virtual void getSupportingVertex(hkVector4f const &, hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(unsigned char const *, int, hkcdVertex *) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int, hkVector4f &, int &) const;
    virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
    virtual int getSupportingFace(hkVector4f const &, hkVector4f const &, hkcdGsk::Cache const *, bool,
                                  unsigned int, hkVector4f &, int &) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                                          hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *, int, unsigned int, GetShapeKeysConfig const &) const;
    virtual int getLeafShapes(unsigned int const *, int, struct hknpShapeCollector *) const;

    struct MassConfig;
    struct BuildSurfaceGeometryConfig;
    virtual void castRayImpl(class hknpCollisionQueryContext *, const class hknpRayCastQuery &,
                             const class hknpQueryFilterData &, const class hknpShapeQueryInfo &,
                             class hknpCollisionQueryCollector *) const;
    virtual void queryPointImpl(hknpCollisionQueryContext *, const class hknpPointQuery &,
                                const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                                hknpCollisionQueryCollector *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const class hknpAabbQuery &,
                               const hknpShapeQueryInfo &, const hknpQueryFilterData &,
                               const hknpShapeQueryInfo &, hkArray<unsigned> *, hkAabb *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &,
                               const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                               hknpCollisionQueryCollector *, hkAabb *) const;
    virtual int selectLevelOfDetail(const class hknpSolverInfo &, const hknpCdBody &, int) const;
    virtual void buildMassProperties(const MassConfig &, class hkDiagonalizedMassProperties &) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig &, class hkGeometry *) const;
    virtual void checkConsistency() const;
};
class hknpCompositeShape : public hknpShape {
    char m_edgeWeldingMap[40];
    unsigned m_shapeTagCodecInfo;
};
class hknpHeightFieldShapeCinfo;
class hknpHeightFieldShape : public hknpCompositeShape {
  public:
    hknpHeightFieldShape(const hknpHeightFieldShapeCinfo &);
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale, m_intToFloatScale;
    int m_intSizeX, m_intSizeZ;
    int m_numBitsX, m_numBitsZ;
    char m_minMaxTree[48];
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
    virtual void getQuadInfoAt(int x, int z, hkVector4f *heights, hkUint16 *shapeTag, hkBool32 *flip) const;
    virtual void getMinMax(int level, int x, int z, hkVector4f *minY, hkVector4f *maxY) const;
};

struct hknpQueryAabbNmpUtil {
    static unsigned checkOverlapWithNmp(const hkAabb &query, const hkAabb &child, hkAabb *nmp);
    template <int Mode>
    static __forceinline unsigned overlaps(const hkAabb &query, const hkAabb &child, hkAabb *nmp) {
        if (Mode)
            return checkOverlapWithNmp(query, child, nmp);
        hkVector4fComparison upper = child.m_min.lessEqual(query.m_max);
        hkVector4fComparison lower = query.m_min.lessEqual(child.m_max);
        hkVector4fComparison mask;
        mask.setAnd(lower, upper);
        return mask.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
    }
};
namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
    hkAabb m_aabb;
    int m_level, m_x, m_z;
    float m_minSquaredDist;
};

template <int Mode>
__forceinline void descendQuadTreeWithAabb(QuadTreeWalkerStackElement *stack, int &stackSize,
                                           const hkAabb &aabb, const hkVector4f &minY, const hkVector4f &maxY,
                                           int x, int z, int nextlevel, const hkAabb &intAabb,
                                           hkAabb *nmpInOut) {
    --stackSize;
    hkVector4f center;
    const hkVector4f lower = aabb.m_min;
    const hkVector4f upper = aabb.m_max;
    aabb.getCenter(center);
    hkVector4fComparison masks[4];
    hkAabb aabb0, aabb1, aabb2, aabb3;
    masks[3].set(hkVector4ComparisonMask::MASK_Z);
    masks[2].set(hkVector4ComparisonMask::MASK_XZ);
    masks[1].set(hkVector4ComparisonMask::MASK_X);
    masks[0].set(hkVector4ComparisonMask::MASK_NONE);
    aabb0.m_min.setSelect(masks[0], center, lower);
    aabb0.m_max.setSelect(masks[0], upper, center);
    aabb0.m_min.setComponent<1>(minY.getComponent<0>());
    aabb0.m_max.setComponent<1>(maxY.getComponent<0>());
    aabb1.m_min.setSelect(masks[1], center, lower);
    aabb1.m_max.setSelect(masks[1], upper, center);
    aabb1.m_min.setComponent<1>(minY.getComponent<1>());
    aabb1.m_max.setComponent<1>(maxY.getComponent<1>());
    aabb2.m_min.setSelect(masks[2], center, lower);
    aabb2.m_max.setSelect(masks[2], upper, center);
    aabb2.m_min.setComponent<1>(minY.getComponent<2>());
    aabb2.m_max.setComponent<1>(maxY.getComponent<2>());
    aabb3.m_min.setSelect(masks[3], center, lower);
    aabb3.m_max.setSelect(masks[3], upper, center);
    aabb3.m_min.setComponent<1>(minY.getComponent<3>());
    aabb3.m_max.setComponent<1>(maxY.getComponent<3>());
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb0, nmpInOut)) {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x;
        newElement.m_z = 2 * z;
        newElement.m_aabb = aabb0;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb1, nmpInOut)) {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x + 1;
        newElement.m_z = 2 * z;
        newElement.m_aabb = aabb1;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb2, nmpInOut)) {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x + 1;
        newElement.m_z = 2 * z + 1;
        newElement.m_aabb = aabb2;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb3, nmpInOut)) {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x;
        newElement.m_z = 2 * z + 1;
        newElement.m_aabb = aabb3;
    }
}

} // namespace hknpHeightFieldShapeUtils

using hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement;
template <int Mode, int Cache> struct QuadTreeWalker {
    __forceinline QuadTreeWalkerStackElement *getNextLeafAabb(const hkAabb &queryAabb, hkAabb *nmp);
    QuadTreeWalkerStackElement m_stack[48];
    int m_stackSize;
    const hknpHeightFieldShape *m_shape;
    struct QuadInfo {
        hkVector4f m_heights;
        hkUint16 m_shapeTag;
        hkBool32 m_flip;
    } m_quad;
    struct QuadCollector {
        const hknpHeightFieldShape *shape;
        QuadInfo quad;
        inline const QuadInfo &get(int x, int z) {
            shape->getQuadInfoAt(x, z, &quad.m_heights, &quad.m_shapeTag, &quad.m_flip);
            return quad;
        }
    } m_collector;
};

template <>
__forceinline QuadTreeWalkerStackElement *QuadTreeWalker<0, 0>::getNextLeafAabb(const hkAabb &queryAabb,
                                                                                hkAabb *nmp) {
    while (m_stackSize) {
        const QuadTreeWalkerStackElement &node = (m_stack + m_stackSize)[-1];
        if (!node.m_level) {
            if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ) {
                const QuadTreeWalkerStackElement &leaf = (m_stack + m_stackSize)[-1];
                const QuadInfo &quad = m_collector.get(leaf.m_x, leaf.m_z);
                m_quad = quad;
                return &m_stack[--m_stackSize];
            }
            --m_stackSize;
            continue;
        }
        hkVector4f maxY, minY;
        minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
        maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
        const QuadTreeWalkerStackElement &current = (m_stack + m_stackSize)[-1];
        if (current.m_level - 1 >= m_shape->m_minMaxTreeCoarseness)
            m_shape->getMinMax(current.m_level - 1, current.m_x, current.m_z, &minY, &maxY);
        const QuadTreeWalkerStackElement &parent = (m_stack + m_stackSize)[-1];
        hknpHeightFieldShapeUtils::descendQuadTreeWithAabb<0>(
            m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY, parent.m_x, parent.m_z,
            parent.m_level - 1, queryAabb, nmp);
    }
    return 0;
}

extern void QuadTreeWalker_0_0_ctor(QuadTreeWalker<0, 0> *, const hknpHeightFieldShape *, const hkVector4f &,
                          const hkVector4f &);

// src: REASONED height bounds for a height field cell
void hknpHeightFieldShape_getCellMinMax(hknpHeightFieldShape* self, int x, int z, int coarseness, int gridSize,
                   hkSimdFloat32 &minOut, hkSimdFloat32 &maxOut) {
    QuadTreeWalker<0, 0> quadTreeWalker;
    {
        hkVector4f m;
        m.set(float(self->m_intSizeX), 0.f, float(self->m_intSizeZ), 0.f);
        QuadTreeWalker_0_0_ctor(&quadTreeWalker, self, hkVector4f::getConstant<HK_QUADREAL_0>(), m);
    }
    if (coarseness >= 0) {
        quadTreeWalker.m_stack[quadTreeWalker.m_stackSize - 1].m_x = x;
        quadTreeWalker.m_stack[quadTreeWalker.m_stackSize - 1].m_z = z;
        quadTreeWalker.m_stack[quadTreeWalker.m_stackSize - 1].m_level = coarseness;
        quadTreeWalker.m_stack[quadTreeWalker.m_stackSize - 1].m_aabb.m_min.set(x * float(gridSize), 0.f, z * float(gridSize),
                                                                0.f);
        quadTreeWalker.m_stack[quadTreeWalker.m_stackSize - 1].m_aabb.m_max.set((x + 1) * float(gridSize), 1.f,
                                                                (z + 1) * float(gridSize), 0.f);
    }
    minOut = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    maxOut = -hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkAabb testAabb;
    testAabb.setFull();
    while (quadTreeWalker.getNextLeafAabb(testAabb, 0)) {
        const hkVector4f &heights = quadTreeWalker.m_quad.m_heights;
        minOut.setMin(minOut, heights.horizontalMin<4>());
        maxOut.setMax(maxOut, heights.horizontalMax<4>());
    }
}
}   // namespace ns_hknpHeightFieldShape_getCellMinMax
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414e8c50  Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape.cpp:765
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape


struct hknpShapeCollector;
namespace hknpShapeType {
enum Enum : int;
}
class hknpShapeSignals;
struct hkcdGsk {
  struct Cache;
};
template <class T> class hkBlockStream {
public:
  class Writer;
};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  hkRefCountedProperties* m_properties;
  struct SdfQuery;
  struct SdfContactPoint;
  struct GetShapeKeysConfig;
  virtual hknpShapeType::Enum getType(void) const;
  virtual int calcSize(void) const;
  virtual void calcAabb(hkTransformf const &, hkAabb &) const;
  virtual hknpShapeSignals *getMutationSignals(void);
  virtual int getNumberOfSupportVertices(void) const;
  virtual hkcdVertex const *getSupportVertices(hkcdVertex *, int) const;
  virtual void getSupportingVertex(hkVector4f const &, hkcdVertex *) const;
  virtual void convertVertexIdsToVertices(unsigned char const *, int, hkcdVertex *) const;
  virtual int getNumberOfFaces(void) const;
  virtual void getFaceInfo(int, hkVector4f &, int &) const;
  virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
  virtual int getSupportingFace(hkVector4f const &, hkVector4f const &, hkcdGsk::Cache const *, bool,
                                unsigned int, hkVector4f &, int &) const;
  virtual float calcMinAngleBetweenFaces(void) const;
  virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
  virtual int getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                                        hkBlockStream<SdfContactPoint>::Writer &) const;
  virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
  virtual int getShapeKeys(unsigned int *, int, unsigned int, GetShapeKeysConfig const &) const;
  virtual int getLeafShapes(unsigned int const *, int, struct hknpShapeCollector *) const;

  struct MassConfig;
  struct BuildSurfaceGeometryConfig;
  virtual void castRayImpl(class hknpCollisionQueryContext *, const class hknpRayCastQuery &,
                           const class hknpQueryFilterData &, const class hknpShapeQueryInfo &,
                           class hknpCollisionQueryCollector *) const;
  virtual void queryPointImpl(hknpCollisionQueryContext *, const class hknpPointQuery &,
                              const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                              hknpCollisionQueryCollector *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const class hknpAabbQuery &,
                             const hknpShapeQueryInfo &, const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &, hkArray<unsigned> *, hkAabb *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                             hknpCollisionQueryCollector *, hkAabb *) const;
  virtual int selectLevelOfDetail(const class hknpSolverInfo &, const hknpCdBody &, int) const;
  virtual void buildMassProperties(const MassConfig &, class hkDiagonalizedMassProperties &) const;
  virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig &, class hkGeometry *) const;
  virtual void checkConsistency() const;
};
class hknpCompositeShape : public hknpShape {
  char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};
class hknpHeightFieldShape : public hknpCompositeShape {
public:
  hkAabb m_aabb;
  hkVector4f m_floatToIntScale, m_intToFloatScale;
  int m_intSizeX, m_intSizeZ;
  int m_numBitsX, m_numBitsZ;
  char m_minMaxTree[48];
  int m_minMaxTreeCoarseness;
  hkBool m_includeShapeKeyInSdfContacts;
  virtual void getQuadInfoAt(int x, int z, hkVector4f *heights, hkUint16 *shapeTag, hkBool32 *flip) const;
  virtual void getMinMax(int level, int x, int z, hkVector4f *minY, hkVector4f *maxY) const;
};

namespace hkAabbUtil {
void calcAabb(const hkTransformf &bvToWorld, const hkAabb &aabb, hkAabb &aabbOut);
}

namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
  hkAabb m_aabb;
  int m_level, m_x, m_z;
  float m_minSquaredDist;
};
static __forceinline void orderByX(hkVector4f &a, hkVector4f &b) {
  hkVector4f left = a;
  hkVector4f right = b;
  hkVector4fComparison mask;
  mask.m_mask =
      _mm_cmplt_ps(_mm_shuffle_ps(left.m_quad, left.m_quad, 0), _mm_shuffle_ps(right.m_quad, right.m_quad, 0));
  hkVector4f hi;
  hi.m_quad = _mm_or_ps(_mm_and_ps(mask.m_mask, right.m_quad), _mm_andnot_ps(mask.m_mask, left.m_quad));
  hkVector4f lo;
  lo.setSelect(mask, left, right);
  a = hi;
  b = lo;
}
static __forceinline void sortByX(hkVector4f *values) {
  orderByX(values[0], values[2]);
  orderByX(values[1], values[3]);
  orderByX(values[0], values[1]);
  orderByX(values[2], values[3]);
  orderByX(values[1], values[2]);
}
template <int Mode>
static __forceinline void
descendQuadTreeWithClosestPoint(QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
                                const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
                                const hkSimdFloat32 &maxSquaredDist, const hkVector4f &cvxHalfExtent,
                                const hkVector4f &cvxCenter, const hkVector4f &intToFloatScale,
                                const hkTransformf &heightfieldToWorld) {
  --stackSize;
  hkVector4f distSquared[4];
  hkVector4fComparison mask[4];
  mask[0].set(hkVector4ComparisonMask::MASK_NONE);
  mask[1].set(hkVector4ComparisonMask::MASK_X);
  mask[2].set(hkVector4ComparisonMask::MASK_XZ);
  mask[3].set(hkVector4ComparisonMask::MASK_Z);
  hkAabb subAabb[4];
  hkVector4f center;
  aabb.getCenter(center);
  const hkVector4f scale = intToFloatScale;
  for (int i = 0; i < 4; ++i) {
    hkVector4f childMin, childMax;
    childMin.setSelect(mask[i], center, aabb.m_min);
    childMax.setSelect(mask[i], aabb.m_max, center);
    childMin.setComponent<1>(minY.getComponent(i));
    subAabb[i].m_min = childMin;
    childMax.setComponent<1>(maxY.getComponent(i));
    subAabb[i].m_max = childMax;
    hkAabb scaledAabb;
    scaledAabb.m_min.setMul(subAabb[i].m_min, scale);
    scaledAabb.m_max.setMul(subAabb[i].m_max, scale);
    scaledAabb.m_min.sub(cvxHalfExtent);
    hkVector4f upper;
    upper.m_quad = _mm_add_ps(cvxHalfExtent.m_quad, scaledAabb.m_max.m_quad);
    hkVector4f nearest;
    nearest.setMin(upper, cvxCenter);
    nearest.setMax(scaledAabb.m_min, nearest);
    nearest.sub(cvxCenter);
    distSquared[i].setAll(nearest.lengthSquared<3>());
    distSquared[i].setInt24W(i);
  }
  // Push the nearest child last so the next pop visits it first.
  sortByX(distSquared);
  for (int i = 0; i < 4; ++i) {
    hkSimdFloat32 distSq = distSquared[i].getComponent<0>();
    if (distSq > maxSquaredDist)
      continue;
    int index = distSquared[i].getInt16W();
    QuadTreeWalkerStackElement &newElement = stack[stackSize++];
    distSq.store<1>(&newElement.m_minSquaredDist);
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x + (((index + 1) >> 1) & 1);
    newElement.m_z = 2 * z + ((index >> 1) & 1);
    newElement.m_aabb = subAabb[index];
  }
}

} // namespace hknpHeightFieldShapeUtils

using hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement;
namespace {
template <int Mode, int Cache> struct QuadTreeWalker {
  QuadTreeWalker(const hknpHeightFieldShape *__restrict shape, const hkVector4f &posA, const hkVector4f &posB);
  QuadTreeWalkerStackElement m_stack[48];
  int m_stackSize;
  const hknpHeightFieldShape *m_shape;
  struct QuadInfo {
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkBool32 m_flip;
  } m_quad;
  struct QuadCollector {
    const hknpHeightFieldShape *shape;
    QuadInfo quad;
    inline void get(int x, int z) {
      shape->getQuadInfoAt(x, z, &quad.m_heights, &quad.m_shapeTag, &quad.m_flip);
    }
  } m_collector;
  enum NodeType { Outside, Internal, Leaf };
  __forceinline NodeType classify(const QuadTreeWalkerStackElement &node) {
    if (node.m_level == 0) {
      if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ) {
        m_collector.get(node.m_x, node.m_z);
        m_quad.m_heights = m_collector.quad.m_heights;
        m_quad.m_shapeTag = m_collector.quad.m_shapeTag;
        m_quad.m_flip = m_collector.quad.m_flip;
        return Leaf;
      } else {
        return Outside;
      }
    }
    return Internal;
  }

  __forceinline bool calcClosestDistanceSquaredLowerEstimate(const hkVector4f &intToFloatScale,
                                                             const hkTransformf &heightfieldToWorld,
                                                             int minLevel, const hkVector4f &center,
                                                             const hkVector4f &halfExtent,
                                                             const hkSimdFloat32 &maxSquaredDist,
                                                             hkSimdFloat32 &distanceOut) {
    hkSimdFloat32 best = maxSquaredDist;
    bool found = false;
    while (m_stackSize) {
      const QuadTreeWalkerStackElement &node = m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1];
      const QuadTreeWalker::NodeType type = classify(node);
      if (type == QuadTreeWalker::Leaf || node.m_level <= minLevel) {
        hkAabb box = (m_stack + m_stackSize)[-1].m_aabb;
        if (type == QuadTreeWalker::Leaf) {
          box.m_min.setComponent<1>(m_quad.m_heights.horizontalMin<4>());
          box.m_max.setComponent<1>(m_quad.m_heights.horizontalMax<4>());
        }

        box.m_min.mul(intToFloatScale);
        box.m_max.mul(intToFloatScale);
        hkAabb world;
        if (Mode)
          hkAabbUtil::calcAabb(heightfieldToWorld, box, world);
        const hkAabb &chosen = Mode ? world : box;
        hkAabb expanded;
        expanded.m_min.setSub(chosen.m_min, halfExtent);
        expanded.m_max.setAdd(halfExtent, chosen.m_max);
        hkVector4f nearest;
        nearest.m_quad = _mm_min_ps(expanded.m_max.m_quad, center.m_quad);
        nearest.m_quad = _mm_max_ps(expanded.m_min.m_quad, nearest.m_quad);
        nearest.m_quad = _mm_sub_ps(nearest.m_quad, center.m_quad);
        hkSimdFloat32 distance = nearest.lengthSquared<3>();
        if (distance < best) {
          best = distance;
          found = true;
          if (distance.isLessEqualZero())
            break;
        }
        --m_stackSize;
      } else if (type == QuadTreeWalker::Outside) {
        --m_stackSize;
      } else {
        hkVector4f maxY, minY;
        minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
        maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
        if (node.m_level - 1 >= m_shape->m_minMaxTreeCoarseness)
          m_shape->getMinMax(node.m_level - 1, m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_x,
                             m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_z, &minY, &maxY);
        const QuadTreeWalkerStackElement &parent = (m_stack + m_stackSize)[-1];
        hknpHeightFieldShapeUtils::descendQuadTreeWithClosestPoint<Mode>(
            m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY, parent.m_x, parent.m_z,
            parent.m_level - 1, best, halfExtent, center, intToFloatScale, heightfieldToWorld);
      }
    }
    distanceOut = best;
    return found;
  }
};

} // namespace
// src: REASONED height-field distance estimate with an identity transform
unsigned hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_0(const hknpHeightFieldShape *heightfield, const hkTransformf &heightfieldToWorld,
                       const hkAabb &intAabb, int level, const hkVector4f &queryCenter,
                       const hkVector4f &queryHalfExtents, const hkSimdFloat32 &maxSquaredDist,
                       hkSimdFloat32 *distSquaredOut) {
  QuadTreeWalker<0, 0> quadTreeWalker(heightfield, intAabb.m_min, intAabb.m_max);
  return quadTreeWalker.calcClosestDistanceSquaredLowerEstimate(heightfield->m_intToFloatScale, heightfieldToWorld, level,
                                                        queryCenter, queryHalfExtents, maxSquaredDist, *distSquaredOut);
}
}   // namespace ns_hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_0
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1414e9330  Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape.cpp:765
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_1 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS

typedef hkUint16 hknpShapeTag;

class hknpShape
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void calcAabb();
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

    hkUint64 m_unk08, m_unk10, m_unk18, m_unk20, m_unk28, m_unk30, m_unk38, m_unk40, m_unk48, m_unk50, m_unk58;
};

class hknpHeightFieldShape : public hknpShape
{
public:
    virtual void getQuadInfoAt(int x, int z, hkVector4* heightOut, hknpShapeTag* shapeTagOut, hkBool32* triangleFlipOut) const;
    virtual void getCoarseMinMax(int level, int x, int z, hkVector4* minOut, hkVector4* maxOut) const;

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
}

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
}

namespace hknpHeightFieldShapeUtils
{
    __forceinline void pushChildren(QuadTreeWalkerStackElement* stack, int& stackSize, const hkAabb* children, const hkVector4* distances,
        const hkSimdReal& maxDistSq, int level, int x, int z)
    {
        for (int i = 0; i < 4; i++)
        {
            hkSimdReal d; d = distances[i].getComponent<0>();
            if (d <= maxDistSq)
            {
                const int index = distances[i].getInt16W();
                QuadTreeWalkerStackElement& e = stack[stackSize++];
                d.store<1, HK_IO_NATIVE_ALIGNED>(&e.m_minDistSq);
                e.m_level = level;

                const int offsetX = ((index + 1) >> 1) & 1;
                const int offsetZ = (index >> 1) & 1;
                e.m_x = x * 2 + offsetX;
                e.m_z = z * 2 + offsetZ;
                e.m_aabb.m_min = children[index].m_min;
                e.m_aabb.m_max = children[index].m_max;
            }
        }
    }

    __forceinline hkVector4Comparison lessX(const hkVector4& a, const hkVector4& b)
    {
        hkVector4Comparison mask;
        mask = a.getComponent<0>().less(b.getComponent<0>());
        return mask;
    }

    // Puts the vector with the larger x component first.
    __forceinline void sortByX(hkVector4& a, hkVector4& b)
    {
        const hkVector4 oldA = a;
        const hkVector4 oldB = b;
        hkVector4Comparison mask;
        mask = lessX(oldA, oldB);
        a.setSelect(mask, oldB, oldA);
        b.setSelect(mask, oldA, oldB);
    }

    // Sorts four vectors by their x component, largest first.
    __forceinline void sortDescending(hkVector4& a, hkVector4& b, hkVector4& c, hkVector4& d)
    {
        sortByX(a, c);
        sortByX(b, d);
        sortByX(a, b);
        sortByX(c, d);
        sortByX(b, c);
    }

    template <int N>
    __forceinline void descendQuadTreeWithClosestPoint(
        QuadTreeWalkerStackElement* stack, int& stackSize, const hkAabb& parent,
        const hkVector4& minY, const hkVector4& maxY, int level, int x, int z,
        hkSimdRealParameter maxDistSq, hkVector4Parameter center, hkVector4Parameter halfExtents,
        const hkVector4& intToFloatScale, const hkTransform& shapeToWorld)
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
            children[i].m_min.setSelect(mask[i], mid, parent.m_min);
            children[i].m_max.setSelect(mask[i], parent.m_max, mid);
            children[i].m_min.setComponent<1>(minY.getComponent(i));
            children[i].m_max.setComponent<1>(maxY.getComponent(i));

            hkAabb scaled;
            scaled.m_min = children[i].m_min;
            scaled.m_max = children[i].m_max;
            scaled.m_min.mul(intToFloatScale);
            scaled.m_max.mul(intToFloatScale);
            hkAabb transformed;
            hkAabbUtil::calcAabb(shapeToWorld, scaled, transformed);

            transformed.m_max.add(halfExtents);
            transformed.m_min.sub(halfExtents);
            hkVector4 closest;
            closest.setMin(transformed.m_max, center);
            closest.setMax(transformed.m_min, closest);
            closest.sub(center);

            distances[i].setAll(closest.lengthSquared<3>());
            distances[i].setInt24W(i);
        }

        // Farthest child first, so that the nearest one is on top of the stack.
        sortDescending(distances[0], distances[1], distances[2], distances[3]);

        pushChildren(stack, stackSize, children, distances, maxDistSq, level, x, z);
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

        __forceinline void descend(const hkAabb& parent, const hkVector4& minY, const hkVector4& maxY, int level, int x, int z,
            const hkSimdReal& maxDistSq, const hkVector4& center, const hkVector4& halfExtents, const hkVector4& intToFloatScale,
            const hkTransform& shapeToWorld)
        {
            hknpHeightFieldShapeUtils::descendQuadTreeWithClosestPoint<1>(
                m_stack, m_stackSize, parent, minY, maxY, level, x, z,
                maxDistSq, center, halfExtents, intToFloatScale, shapeToWorld);
        }

        void pop() { m_stackSize--; }
        Element& top() { return m_stack[m_stackSize - 1]; }

        int evalTop(hkLong offset, int& level)
        {
            level = hkAddByteOffsetConst(m_stack, offset)->m_level;
            if (level == 0)
            {
                if (hkAddByteOffsetConst(m_stack, offset)->m_x < m_shape->m_intSizeX && hkAddByteOffsetConst(m_stack, offset)->m_z < m_shape->m_intSizeZ)
                {
                    m_evaluator.getQuadInfoAt(hkAddByteOffsetConst(m_stack, offset)->m_x, hkAddByteOffsetConst(m_stack, offset)->m_z);
                    m_quadHeights = m_evaluator.m_quadHeights;
                    m_quadShapeTag = m_evaluator.m_quadShapeTag;
                    m_quadTriangleFlip = m_evaluator.m_quadTriangleFlip;
                    return 2;
                }
                return 0;
            }
            return 1;
        }

        void calcNextMinMax(int level, hkLong offset, hkVector4& minY, hkVector4& maxY)
        {
            if (level >= m_shape->m_minMaxTreeCoarseness)
            {
                m_shape->getCoarseMinMax(level, hkAddByteOffsetConst(m_stack, offset)->m_x, hkAddByteOffsetConst(m_stack, offset)->m_z, &minY, &maxY);
            }
        }

        // Byte offset of the top element in the stack.
        hkLong topOffset() const { return m_stackSize * sizeof(Element) - sizeof(Element); }

        __forceinline hkBool32 calcClosestDistanceSquaredLowerEstimate(const hkTransform& heightfieldToWorld, const hkVector4& intToFloatScale, int level,
            const hkVector4& queryCenter, const hkVector4& queryHalfExtents, const hkSimdReal& maxSquaredDist, hkSimdReal* distSquaredOut)
        {
            hkSimdReal maxCurrentSquaredDist = maxSquaredDist;
            bool res = false;

            while (m_stackSize)
            {
                int nodeLevel;
                const int nodeEval = evalTop(topOffset(), nodeLevel);
                hkAabb scaledAabb;
                hkAabb scaledAabbWs;
                if (nodeEval == 2 || nodeLevel <= level)
                {
                    scaledAabb.m_min = top().m_aabb.m_min;
                    scaledAabb.m_max = top().m_aabb.m_max;
                    if (nodeEval == 2)
                    {
                        scaledAabb.m_min.setComponent<1>(m_quadHeights.horizontalMin<4>());
                        scaledAabb.m_max.setComponent<1>(m_quadHeights.horizontalMax<4>());
                    }
                    scaledAabb.m_min.mul(intToFloatScale);
                    scaledAabb.m_max.mul(intToFloatScale);
                    hkAabbUtil::calcAabb(heightfieldToWorld, scaledAabb, scaledAabbWs);
                    scaledAabbWs.m_max.add(queryHalfExtents);
                    scaledAabbWs.m_min.sub(queryHalfExtents);
                    hkVector4 closest;
                    closest.setMin(scaledAabbWs.m_max, queryCenter);
                    closest.setMax(scaledAabbWs.m_min, closest);
                    closest.sub(queryCenter);
                    const hkSimdReal dist = closest.lengthSquared<3>();
                    if (dist < maxCurrentSquaredDist)
                    {
                        maxCurrentSquaredDist = dist;
                        res = true;
                        if (dist.isLessEqualZero())
                        {
                            break;
                        }
                    }
                    pop();
                }
                else if (nodeEval == 0)
                {
                    pop();
                }
                else
                {
                    hkVector4 minY; minY.setBroadcast<1>(top().m_aabb.m_min);
                    hkVector4 maxY; maxY.setBroadcast<1>(top().m_aabb.m_max);

                    const int childLevel = nodeLevel - 1;
                    calcNextMinMax(childLevel, topOffset(), minY, maxY);

                    const int nextLevel = top().m_level - 1;
                    const int z = top().m_z;
                    const int x = top().m_x;
                    const hkAabb& parent = top().m_aabb;
                    pop();

                    descend(parent, minY, maxY, nextLevel, x, z, maxCurrentSquaredDist, queryCenter, queryHalfExtents,
                        intToFloatScale, heightfieldToWorld);
                }
            }
            *distSquaredOut = maxCurrentSquaredDist;
            return res;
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

// src: PC_PDB_2019 0x1414e9330
template <int QUAD_TYPE>
static unsigned int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate(const hknpHeightFieldShape* heightfield, const hkTransform& heightfieldToWorld,
    const hkAabb& intAabb, int level, const hkVector4& queryCenter, const hkVector4& queryHalfExtents, const hkSimdReal& maxSquaredDist,
    hkSimdReal* distSquaredOut)
{
    QuadTreeWalker<QUAD_TYPE, 0> quadTreeWalker(heightfield, intAabb.m_min, intAabb.m_max);
    return quadTreeWalker.calcClosestDistanceSquaredLowerEstimate(heightfieldToWorld, heightfield->m_intToFloatScale, level, queryCenter, queryHalfExtents,
        maxSquaredDist, distSquaredOut);
}

template unsigned int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate<1>(const hknpHeightFieldShape* heightfield,
    const hkTransform& heightfieldToWorld, const hkAabb& intAabb, int level, const hkVector4& queryCenter, const hkVector4& queryHalfExtents,
    const hkSimdReal& maxSquaredDist, hkSimdReal* distSquaredOut);
}   // namespace ns_hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_1
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1414f46c0  Havok/physics/internal/collide/shape/composite/heightfield/hknpheightfieldshapequeries.cxx:862
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpHeightFieldShape_queryAabb_hknpCollisionQueryCollector_0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS

typedef hkUint16 hknpShapeTag;
typedef hkUint32 hknpShapeKey;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];   // high-bit masks of a shape key path, by path size

struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(hkUint32 serialAndIndex) : m_serialAndIndex(serialAndIndex) {}

    static hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }

    hkUint32 m_serialAndIndex;
};

class hknpShape;

class hknpBody
{
public:
    hkTransform m_transform;
    hkAabb16 m_aabb;
    const hknpShape* m_shape;
    hkUint32 m_flags;
    hkUint32 m_unk5c;
    hknpBodyId m_id;
};

class hknpShape
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void calcAabb();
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
    hkUint64 m_unk30;
    hkUint64 m_unk38;
    hkUint64 m_unk40;
    hkUint64 m_unk48;
    hkUint64 m_unk50;
    hkUint64 m_unk58;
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
    inline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
    {
        const hk_size_t shift = sizeof(hknpShapeKey) * 8 - (m_size + subKeySize);
        return (((subKey + 1) << shift) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
    }

    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
};

struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

    inline void operator=(const hknpQueryFilterData& other)
    {
        m_materialId = other.m_materialId;
        m_collisionFilterInfo = other.m_collisionFilterInfo;
        m_userData = other.m_userData;
    }

    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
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

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual void vf00();
    virtual void vf01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void filterBodyPairs();
    virtual bool isCollisionEnabled(int queryType, bool targetShapeIsB, const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQueryContext
{
    hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpAabbQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkAabb m_aabb;
};

class hknpQueryAabbNmpUtil
{
public:
    static unsigned int checkOverlapWithNmp(const hkAabb& a, const hkAabb& b, hkAabb* out);
};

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

    __forceinline void setSelect(hkVector4f& out, const hkVector4fComparison& c, const hkVector4f& t, const hkVector4f& f)
    {
        __m128 a = _mm_and_ps(c.m_mask, t.m_quad);
        __m128 b = _mm_andnot_ps(c.m_mask, f.m_quad);
        out.m_quad = _mm_or_ps(a, b);
    }

    __forceinline hkBool32 ovl01(hkVector4f amin, hkVector4f amax, hkVector4f bmin, hkVector4f bmax)
    {
        hkVector4Comparison x = hkVector4Comparison::convert(_mm_cmple_ps(amin.m_quad, bmax.m_quad));
        hkVector4Comparison y = hkVector4Comparison::convert(_mm_cmple_ps(bmin.m_quad, amax.m_quad));
        hkVector4Comparison both; both.setAnd(x, y);
        return both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
    }

    template <int N>
    __forceinline void descendQuadTreeWithAabb(QuadTreeWalkerStackElement* stack, int& stackSize, const hkAabb& aabb,
        const hkVector4f& minY, const hkVector4f& maxY, int x, int z, int level, const hkAabb& queryAabb, hkAabb* leafAabb)
    {
        --stackSize;

        hkVector4 mid; mid.setAdd(aabb.m_min, aabb.m_max);
        mid.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());

        hkVector4Comparison quadrant00; quadrant00.set(hkVector4ComparisonMask::MASK_NONE);
        hkVector4Comparison quadrant10; quadrant10.set(hkVector4ComparisonMask::MASK_X);
        hkVector4Comparison quadrant11; quadrant11.set(hkVector4ComparisonMask::MASK_XZ);
        hkVector4Comparison quadrant01; quadrant01.set(hkVector4ComparisonMask::MASK_Z);

        hkAabb child00;
        setSelect(child00.m_min, quadrant00, mid, aabb.m_min);
        child00.m_max.m_quad = _mm_or_ps(_mm_and_ps(quadrant00.m_mask, aabb.m_max.m_quad), _mm_andnot_ps(quadrant00.m_mask, mid.m_quad));
        child00.m_min.setComponent<1>(minY.getComponent<0>());
        child00.m_max.setComponent<1>(maxY.getComponent<0>());

        hkAabb child10;
        setSelect(child10.m_min, quadrant10, mid, aabb.m_min);
        child10.m_max.m_quad = _mm_or_ps(_mm_and_ps(quadrant10.m_mask, aabb.m_max.m_quad), _mm_andnot_ps(quadrant10.m_mask, mid.m_quad));
        child10.m_min.setComponent<1>(minY.getComponent<1>());
        child10.m_max.setComponent<1>(maxY.getComponent<1>());

        hkAabb child11;
        setSelect(child11.m_min, quadrant11, mid, aabb.m_min);
        child11.m_max.m_quad = _mm_or_ps(_mm_and_ps(quadrant11.m_mask, aabb.m_max.m_quad), _mm_andnot_ps(quadrant11.m_mask, mid.m_quad));
        child11.m_min.setComponent<1>(minY.getComponent<2>());
        child11.m_max.setComponent<1>(maxY.getComponent<2>());

        hkAabb child01;
        setSelect(child01.m_min, quadrant01, mid, aabb.m_min);
        child01.m_max.m_quad = _mm_or_ps(_mm_and_ps(quadrant01.m_mask, aabb.m_max.m_quad), _mm_andnot_ps(quadrant01.m_mask, mid.m_quad));
        child01.m_min.setComponent<1>(minY.getComponent<3>());
        child01.m_max.setComponent<1>(maxY.getComponent<3>());

        if (N == 0 ? child00.overlaps(queryAabb) : hknpQueryAabbNmpUtil::checkOverlapWithNmp(queryAabb, child00, leafAabb))
        {
                QuadTreeWalkerStackElement& e = stack[stackSize++];
                e.m_level = level;
                e.m_x = x * 2;
                e.m_z = z * 2;
                e.m_aabb = child00;
            }
        if (N == 0 ? child10.overlaps(queryAabb) : hknpQueryAabbNmpUtil::checkOverlapWithNmp(queryAabb, child10, leafAabb))
        {
                QuadTreeWalkerStackElement& e = stack[stackSize++];
                e.m_level = level;
                e.m_x = x * 2 + 1;
                e.m_z = z * 2;
                e.m_aabb = child10;
            }
        hkVector4Comparison m11a = hkVector4Comparison::convert(_mm_cmple_ps(queryAabb.m_min.m_quad, child11.m_max.m_quad));
        hkVector4Comparison m11b = hkVector4Comparison::convert(_mm_cmple_ps(child11.m_min.m_quad, queryAabb.m_max.m_quad));
        hkVector4Comparison both11; both11.setAnd(m11a, m11b);
        if (N == 0 ? both11.allAreSet<hkVector4ComparisonMask::MASK_XYZ>() : hknpQueryAabbNmpUtil::checkOverlapWithNmp(queryAabb, child11, leafAabb))
        {
                QuadTreeWalkerStackElement& e = stack[stackSize++];
                e.m_level = level;
                e.m_x = x * 2 + 1;
                e.m_z = z * 2 + 1;
                e.m_aabb = child11;
            }
        if (N == 0 ? ovl01(queryAabb.m_min, queryAabb.m_max, child01.m_min, child01.m_max) : hknpQueryAabbNmpUtil::checkOverlapWithNmp(queryAabb, child01, leafAabb))
        {
                QuadTreeWalkerStackElement& e = stack[stackSize++];
                e.m_level = level;
                e.m_x = x * 2;
                e.m_z = z * 2 + 1;
                e.m_aabb = child01;
            }
    }
}

namespace
{
    struct QuadEvaluator
    {
        __forceinline void getQuadInfoAt(int x, int z)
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

        QuadTreeWalker(const hknpHeightFieldShape* __restrict shape, const hkVector4& aabbMin, const hkVector4& aabbMax);   // __restrict as in the debug-info name

        Element& top() { return *(m_stack + m_stackSize - 1); }

        __forceinline void calcNextMinMax(int level, int x, int z, hkVector4& minY, hkVector4& maxY)
        {
            if (level >= m_shape->m_minMaxTreeCoarseness)
            {
                m_shape->getCoarseMinMax(level, x, z, &minY, &maxY);
            }
        }

        // Q14: stand-in walker step (evaluate the leaf on top and pop it)
        __forceinline Element* evalTop()
        {
            m_evaluator.getQuadInfoAt(top().m_x, top().m_z);
            m_quadHeights = m_evaluator.m_quadHeights;
            m_quadShapeTag = m_evaluator.m_quadShapeTag;
            m_quadTriangleFlip = m_evaluator.m_quadTriangleFlip;
            m_stackSize--;
            return &m_stack[m_stackSize];
        }

        // Q14: stand-in for the walker's next-leaf search against a box
        __forceinline Element* getNextLeafAabb(const hkAabb& aabb, hkAabb* __restrict leafAabb)
        {
            while (m_stackSize)
            {
                if (top().m_level == 0)
                {
                    if (top().m_x < m_shape->m_intSizeX && top().m_z < m_shape->m_intSizeZ)
                    {
                        return evalTop();
                    }
                    m_stackSize--;
                    continue;
                }

                hkVector4 maxY; hkVector4 minY;
                minY.setBroadcast<1>((m_stack[m_stackSize - 1].m_aabb.m_min));
                maxY.setBroadcast<1>((m_stack[m_stackSize - 1].m_aabb.m_max));
                calcNextMinMax(top().m_level - 1, top().m_x, top().m_z, minY, maxY);

                hknpHeightFieldShapeUtils::descendQuadTreeWithAabb<0>(m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY, top().m_x, top().m_z, top().m_level - 1, aabb, leafAabb);
            }
            return 0;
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

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hkUint16 m_shapeMaterialId;
        hknpShapeKey m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    // Q14: stand-in constructor; the body ids and the hit's shape key are always set by the caller
    __forceinline hknpCollisionResult() { clear(); }

    __forceinline void clear()
    {
        m_queryType = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_hitResult = 0;
    }

    hkVector4 m_position;
    hkVector4 m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint32 m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

// Q14: hit report without filter data (no shape tag codec)
__forceinline void addHit(hknpCollisionQueryCollector* collector, const hknpBody* queryBody, const hknpBody* targetBody, hknpShapeKey targetShapeKey)
{
    hknpCollisionResult hit;
    hit.m_queryType = 5;
    hit.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id : hknpBodyId::invalid();
    hit.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId::invalid();
    hit.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    collector->addHit(hit);
}

// Q14: hit report with the decoded filter data
__forceinline void addHit(hknpCollisionQueryCollector* collector, const hknpBody* queryBody, const hknpBody* targetBody, hknpShapeKey targetShapeKey,
    const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData)
{
    hknpCollisionResult hit;
    hit.m_queryType = 5;
    hit.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id : hknpBodyId::invalid();
    hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
    hit.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId::invalid();
    hit.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
    collector->addHit(hit);
}

template <typename T, int N>
void hknpHeightFieldShape_queryAabb(const hknpCollisionQueryContext& queryContext, const hknpAabbQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hkAabb& intAabb, const hknpHeightFieldShape* targetShape,
    const hknpShapeQueryInfo& targetShapeInfo, const hknpQueryFilterData& targetShapeFilterData, T* collector, hkAabb* nmp);

// src: PC_PDB_2019 0x1414f46c0
template <>
void hknpHeightFieldShape_queryAabb<hknpCollisionQueryCollector, 0>(const hknpCollisionQueryContext& queryContext,
    const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hkAabb& intAabb, const hknpHeightFieldShape* targetShape,
    const hknpShapeQueryInfo& targetShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
    hknpCollisionQueryCollector* collector, hkAabb* nmp)
{
    typedef QuadTreeWalker<0, 0>::Element Element;
    QuadTreeWalker<0, 0> quadTreeWalker(targetShape, intAabb.m_min, intAabb.m_max);

    while (const Element* leaf = quadTreeWalker.getNextLeafAabb(intAabb, 0))
    {
        const hknpShapeKey primitiveKey0 = targetShape->shapeKeyFromCoordinates(leaf->m_x, leaf->m_z, 0);
        const hknpShapeKey targetShapeKey0 = targetShapeInfo.m_shapeKeyPath.makeKey(primitiveKey0, targetShape->m_numShapeKeyBits);
        const hknpShapeKey targetShapeKey1 = targetShapeInfo.m_shapeKeyPath.makeKey(primitiveKey0 + 1, targetShape->m_numShapeKeyBits);

        if (queryContext.m_shapeTagCodec)
        {
            const hknpShapeTagCodec* shapeTagCodec = queryContext.m_shapeTagCodec;
            hknpQueryFilterData targetChildShapeFilterData0 = targetShapeFilterData;
            hknpQueryFilterData targetChildShapeFilterData1 = targetShapeFilterData;
            shapeTagCodec->decode(quadTreeWalker.m_quadShapeTag, 5, targetShapeInfo.m_body, targetShapeInfo.m_rootShape,
                targetShape, targetShapeKey0, nullptr, &targetChildShapeFilterData0);
            shapeTagCodec->decode(quadTreeWalker.m_quadShapeTag, 5, targetShapeInfo.m_body, targetShapeInfo.m_rootShape,
                targetShape, targetShapeKey1, nullptr, &targetChildShapeFilterData1);

            if (query.m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = query.m_filterData;
                shapeFilterInputA.m_body = queryShapeInfo.m_body;
                shapeFilterInputA.m_rootShape = queryShapeInfo.m_rootShape;
                shapeFilterInputA.m_parentShape = queryShapeInfo.m_parentShape;
                shapeFilterInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
                shapeFilterInputA.m_shape = nullptr;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_body = targetShapeInfo.m_body;
                shapeFilterInputB.m_rootShape = targetShapeInfo.m_rootShape;
                shapeFilterInputB.m_parentShape = targetShape;
                shapeFilterInputB.m_shape = nullptr;
                shapeFilterInputB.m_shapeKey = targetShapeKey0;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData0;
                if (!query.m_filter->isCollisionEnabled(5, true, shapeFilterInputA, shapeFilterInputB))
                {
                    continue;
                }

                shapeFilterInputB.m_filterData = targetChildShapeFilterData1;
                shapeFilterInputB.m_shapeKey = targetShapeKey1;
                if (!query.m_filter->isCollisionEnabled(5, true, shapeFilterInputA, shapeFilterInputB))
                {
                    continue;
                }
            }

            addHit(collector, queryShapeInfo.m_body, targetShapeInfo.m_body, targetShapeKey0, query.m_filterData, targetChildShapeFilterData0);
            addHit(collector, queryShapeInfo.m_body, targetShapeInfo.m_body, targetShapeKey1, query.m_filterData, targetChildShapeFilterData1);
        }
        else
        {
            addHit(collector, queryShapeInfo.m_body, targetShapeInfo.m_body, targetShapeKey0);
            addHit(collector, queryShapeInfo.m_body, targetShapeInfo.m_body, targetShapeKey1);
        }
    }
}
}   // namespace ns_hknpHeightFieldShape_queryAabb_hknpCollisionQueryCollector_0
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1414f6100  Havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshapeutils.inl:415
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpHeightFieldShapeUtils_descendQuadTreeWithClosestPoint_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape

namespace hkAabbUtil {
void calcAabb(const hkTransformf &, const hkAabb &, hkAabb &);
}

namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
  hkAabb m_aabb;
  int m_level, m_x, m_z;
  float m_minSquaredDist;
};
static __forceinline void orderByX(hkVector4f &a, hkVector4f &b) {
  hkVector4f left = a;
  hkVector4f right = b;
  hkVector4f ax, bx;
  bx.setBroadcast<0>(right);
  ax.setBroadcast<0>(left);
  hkVector4fComparison mask = bx.greater(ax);
  hkVector4f lo;
  lo.setSelect(mask, left, right);
  a.setSelect(mask, right, left);
  b = lo;
}
static __forceinline void sortByX(hkVector4f *values) {
  orderByX(values[0], values[2]);
  orderByX(values[1], values[3]);
  orderByX(values[0], values[1]);
  orderByX(values[2], values[3]);
  orderByX(values[1], values[2]);
}
template <int Mode>
void descendQuadTreeWithClosestPoint(
    QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
    const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
    const hkSimdFloat32 &maxSquaredDist, const hkVector4f &cvxHalfExtent,
    const hkVector4f &cvxCenter, const hkVector4f &intToFloatScale,
    const hkTransformf &heightfieldToWorld);
// src: PC_PDB_2019 0x1414f6100
template <>
void descendQuadTreeWithClosestPoint<1>(
    QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
    const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
    const hkSimdFloat32 &maxSquaredDist, const hkVector4f &cvxHalfExtent,
    const hkVector4f &cvxCenter, const hkVector4f &intToFloatScale,
    const hkTransformf &heightfieldToWorld) {
  const hkVector4f &aabbMax = aabb.m_max;
  const hkVector4f &aabbMin = aabb.m_min;
  --stackSize;
  hkVector4f distSquared[4];
  hkVector4fComparison mask[4];
  mask[0].set(hkVector4ComparisonMask::MASK_NONE);
  mask[1].set(hkVector4ComparisonMask::MASK_X);
  mask[2].set(hkVector4ComparisonMask::MASK_XZ);
  mask[3].set(hkVector4ComparisonMask::MASK_Z);
  hkAabb subAabb[4];
  hkVector4f center;
  center = aabbMax;
  center.add(aabbMin);
  center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
  for (int i = 0; i < 4; ++i) {
    subAabb[i].m_min.setSelect(mask[i], center, aabbMin);
    subAabb[i].m_max.setSelect(mask[i], aabbMax, center);
    subAabb[i].m_min.setComponent<1>(minY.getComponent(i));
    subAabb[i].m_max.setComponent<1>(maxY.getComponent(i));
    hkAabb scaledAabb;
    scaledAabb.m_min.setMul(subAabb[i].m_min, intToFloatScale);
    scaledAabb.m_max.setMul(subAabb[i].m_max, intToFloatScale);
    hkAabb scaledAabbWS;
    hkAabbUtil::calcAabb(heightfieldToWorld, scaledAabb, scaledAabbWS);
    scaledAabbWS.m_min.sub(cvxHalfExtent);
    scaledAabbWS.m_max.add(cvxHalfExtent);
    hkVector4f nearest;
    nearest.setMin(scaledAabbWS.m_max, cvxCenter);
    nearest.setMax(scaledAabbWS.m_min, nearest);
    nearest.sub(cvxCenter);
    distSquared[i].setAll(nearest.lengthSquared<3>());
    distSquared[i].setInt24W(i);
  }
  sortByX(distSquared);
  for (int i = 0; i < 4; ++i) {
    hkSimdFloat32 distSq = distSquared[i].getComponent<0>();
    if (distSq > maxSquaredDist)
      continue;
    int index = distSquared[i].getInt16W();
    QuadTreeWalkerStackElement &newElement = stack[stackSize++];
    distSq.store<1>(&newElement.m_minSquaredDist);
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x + (((index + 1) >> 1) & 1);
    newElement.m_z = 2 * z + ((index >> 1) & 1);
    newElement.m_aabb = subAabb[index];
  }
}

} // namespace hknpHeightFieldShapeUtils
}   // namespace ns_hknpHeightFieldShapeUtils_descendQuadTreeWithClosestPoint_1
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414fa660  Havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshapeutils.inl:640
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpHeightFieldShapeUtils_TriangleEvaluator_evalHeightAndDiffHeight {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector4/hkVector4f.h

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (TShape, TCache, I0) are ours; bytes no
// member names are gaps named by their offset)
class hknpHeightFieldShape;
namespace hknpHeightFieldShapeUtils { template <int I0> struct HeightCacheT; }

namespace hknpHeightFieldShapeUtils
{
    // src: PDB 1.10.155 (the class template, from its instance hknpHeightFieldShapeUtils::QuadCollector<hknpHeightFieldShape, hknpHeightFieldShapeUtils::HeightCacheT<3> > (the parameter names are ours), the constructor, the members used, at their offsets, the size, 0x6d0, gaps named by their offset)
    template <class TShape, class TCache>
    struct QuadCollector
    {
        QuadCollector(const TShape* obj);

        const TShape* m_obj;
        unsigned char unknown008[0x6c8];
    };
}

namespace hknpHeightFieldShapeUtils
{
    // src: PDB 1.10.155 (the class template, from its instance hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape, hknpHeightFieldShapeUtils::HeightCacheT<3> > (the parameter names are ours), base, the constructor, the members used, at their offsets, the size, 0x6f0, gaps named by their offset)
    template <class TShape, class TCache>
    struct TriangleEvaluator : public hknpHeightFieldShapeUtils::QuadCollector<TShape, TCache>
    {
        TriangleEvaluator(const TShape* obj);

        hkVector4f m_heights;
        unsigned short m_shapeTag;
        unsigned int m_triangleFlip;
        unsigned char unknown6e8[0x8];

        hkVector4f evalHeightAndDiffHeight(const hkVector4f& fracPos);
    };
}

namespace hknpHeightFieldShapeUtils
{

// src: PDB 1.10.155 0x1414e83e0
// @f4-second-body 0x1414e83e0
// __forceinline: plain inline leaves the call here (measured); the library marks such helpers to inline
__forceinline hkVector4f evalQuadTriangles(const hkVector4f& fracPos, const hkVector4f& samp, const hkVector4fComparison& flipMask)
{
    hkVector4f permSamp;
    permSamp.setPermutation<hkVectorPermutation::ZWXY>(samp);

    hkVector4f flippedSamples;
    flippedSamples.setSelect(flipMask, samp, permSamp);

    hkSimdFloat32 u = fracPos.getComponent<0>();
    hkSimdFloat32 v;

    hkVector4f oneMinusFrac;
    oneMinusFrac.setSub(hkVector4f::getConstant<HK_QUADREAL_1>(), fracPos);

    hkVector4f flippedFrac;
    flippedFrac.setSelect(flipMask, fracPos, oneMinusFrac);

    v = flippedFrac.getComponent<2>();

    hkVector4fComparison cmp;
    cmp = u.greater(v);

    hkVector4f c1;
    c1.set(flippedSamples.getComponent<3>() - flippedSamples.getComponent<2>(),
           flippedSamples.getComponent<2>() - flippedSamples.getComponent<0>(),
           hkSimdFloat32::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkVector4f c2;
    c2.set(flippedSamples.getComponent<1>() - flippedSamples.getComponent<0>(),
           flippedSamples.getComponent<3>() - flippedSamples.getComponent<1>(),
           hkSimdFloat32::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkVector4f Ds;
    Ds.setSelect(cmp, c2, c1);

    hkSimdFloat32 dhdx = Ds.getComponent<0>();
    hkSimdFloat32 dhdz = Ds.getComponent<1>();

    hkSimdFloat32 height = flippedSamples.getComponent<0>() + dhdx * u + v * dhdz;

    dhdz.setSelect(flipMask, dhdz, -dhdz);

    hkVector4f result;
    result.set(dhdx, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), dhdz, height);
    return result;
}

// src: PC_PDB_2019 0x1414fa660
template <>
hkVector4f TriangleEvaluator<hknpHeightFieldShape, HeightCacheT<3> >::evalHeightAndDiffHeight(const hkVector4f& fracPos)
{
    hkVector4fComparison flipSelect;
    flipSelect.set(m_triangleFlip ? hkVector4ComparisonMask::MASK_XYZW : hkVector4ComparisonMask::MASK_NONE);

    return evalQuadTriangles(fracPos, m_heights, flipSelect);
}

}
}   // namespace ns_hknpHeightFieldShapeUtils_TriangleEvaluator_evalHeightAndDiffHeight
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1414fc900  Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape.cpp:252
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_QuadTreeWalker_1_0_getNextLeafExtendedRay {
// src: PC_PDB_2019 0x1414fc900
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#define HKMASKALIGN_SPECIAL_MEMBERS

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& BtoA, const hkAabb& aabb, hkAabb& aabbOut);
}

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    hkUint64 m_pad;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint8 m_edgeWeldingMap[40];
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_padComp;
};

struct hknpMinMaxQuadTree
{
    hkArray<hkUint8> m_coarseTreeData;
    hkVector4f m_offset;
    hkReal m_multiplier;
    hkReal m_invMultiplier;
    hkUint32 m_pad[2];
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual void vslot02() const = 0;
    virtual void vslot03() const = 0;
    virtual void vslot04() const = 0;
    virtual void vslot05() const = 0;
    virtual void vslot06() const = 0;
    virtual void vslot07() const = 0;
    virtual void vslot08() const = 0;
    virtual void vslot09() const = 0;
    virtual void vslot10() const = 0;
    virtual void vslot11() const = 0;
    virtual void vslot12() const = 0;
    virtual void vslot13() const = 0;
    virtual void vslot14() const = 0;
    virtual void vslot15() const = 0;
    virtual void vslot16() const = 0;
    virtual void vslot17() const = 0;
    virtual void vslot18() const = 0;
    virtual void vslot19() const = 0;
    virtual void vslot20() const = 0;
    virtual void vslot21() const = 0;
    virtual void vslot22() const = 0;
    virtual void vslot23() const = 0;
    virtual void vslot24() const = 0;
    virtual void vslot25() const = 0;
    virtual void vslot26() const = 0;
    virtual void vslot27() const = 0;
    virtual void getQuadHeightsAndInfo(int x, int z, hkVector4f* heightsOut, hkUint16* flipOut, hkUint32* shapeTagOut) const = 0;
    virtual void getCoarseMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const;

    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
    int m_numBitsX;
    int m_numBitsZ;
    hknpMinMaxQuadTree m_minMaxTree;
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
};

namespace hknpHeightFieldShapeUtils
{
    struct QuadTreeWalkerStackElement
    {
        hkAabb m_aabb;
        int m_level;
        int m_x;
        int m_z;
        hkReal m_minSquaredDist;
    };

    struct NoCacheT {};

    template <typename ShapeType, typename CacheType>
    struct QuadCollector
    {
        const ShapeType* m_shape;
        hkUint64 m_pad;
        hkVector4f m_heights;
        hkUint16 m_info;
        hkUint32 m_shapeTag;

        __forceinline void collect4Heights(int x, int z)
        {
            m_shape->getQuadHeightsAndInfo(x, z, &m_heights, &m_info, &m_shapeTag);
        }
    };

    template <typename ShapeType, typename CacheType>
    struct TriangleEvaluator
    {
        hkVector4f m_heights;
        hkUint16 m_info;
        hkUint32 m_shapeTag;
        QuadCollector<ShapeType, CacheType> m_collector;

        __forceinline void gatherHeightsAndInfo(int x, int z)
        {
            m_collector.collect4Heights(x, z);
            m_heights = m_collector.m_heights;
            m_info = m_collector.m_info;
            m_shapeTag = m_collector.m_shapeTag;
        }
    };

    static __forceinline hkVector4fComparison compareKeys(hkVector4f a, hkVector4f b)
    {
        return a.getComponent<0>().less(b.getComponent<0>());
    }

    static __forceinline void sortByX(hkVector4f& a, hkVector4f& b)
    {
        const hkVector4f va = a;
        const hkVector4f vb = b;
        const hkVector4fComparison cmp = compareKeys(va, vb);
        a.setSelect(cmp, vb, va);
        b.setSelect(cmp, va, vb);
    }

    static __forceinline void descendQuadTreeWithExtendedRay(
        QuadTreeWalkerStackElement* stack,
        int& stackSize,
        const hkAabb& aabb,
        const hkVector4f& minY,
        const hkVector4f& maxY,
        int x,
        int z,
        int nextLevel,
        const hkcdRay& ray,
        const hkVector4f& rayHalfExtent,
        const hkSimdFloat32& earlyOutHitFraction,
        const hkVector4f& intToFloatScale,
        const hkTransformf& heightfieldToWorld)
    {
        --stackSize;
        hkVector4fComparison masks[4];
        masks[0].set(hkVector4ComparisonMask::MASK_NONE);
        masks[1].set(hkVector4ComparisonMask::MASK_X);
        masks[2].set(hkVector4ComparisonMask::MASK_XZ);
        masks[3].set(hkVector4ComparisonMask::MASK_Z);

        hkVector4f center;
        aabb.getCenter(center);

        hkAabb childAabbs[4];
        hkVector4f sortKeys[4];

        for (int i = 0; i < 4; ++i)
        {
            childAabbs[i].m_min.setSelect(masks[i], center, aabb.m_min);
            childAabbs[i].m_max.setSelect(masks[i], aabb.m_max, center);
            childAabbs[i].m_min.setComponent<1>(minY.getComponent(i));
            childAabbs[i].m_max.setComponent<1>(maxY.getComponent(i));

            hkAabb scaledAabb;
            scaledAabb.m_min.setMul(intToFloatScale, childAabbs[i].m_min);
            scaledAabb.m_max.setMul(intToFloatScale, childAabbs[i].m_max);

            hkAabb worldAabb;
            hkAabbUtil::calcAabb(heightfieldToWorld, scaledAabb, worldAabb);

            worldAabb.m_min.sub(rayHalfExtent);
            worldAabb.m_max.add(rayHalfExtent);
            worldAabb.m_min.sub(ray.m_origin);
            worldAabb.m_max.sub(ray.m_origin);
            hkVector4f t1 = ray.m_invDirection;
            hkVector4f t0 = ray.m_invDirection;
            t0.mul(worldAabb.m_min);
            t1.mul(worldAabb.m_max);

            hkVector4f nearT; nearT.setMin(t0, t1);
            hkVector4f farT;  farT.setMax(t0, t1);

            hkSimdFloat32 tNear = nearT.horizontalMax<3>();
            tNear.setMax(tNear, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
            hkSimdFloat32 tFar = farT.horizontalMin<3>();
            tFar.setMin(tFar, earlyOutHitFraction);

            sortKeys[i].setAll(tNear);
            sortKeys[i].setInt24W(tNear.isLessEqual(tFar) ? i : 8);
        }

        {
            hkVector4f& s0 = sortKeys[0];
            hkVector4f& s2 = sortKeys[2];
            sortByX(s0, s2);
        }
        sortByX(sortKeys[1], sortKeys[3]);
        sortByX(sortKeys[0], sortKeys[1]);
        sortByX(sortKeys[2], sortKeys[3]);
        sortByX(sortKeys[1], sortKeys[2]);

        for (int i = 0; i < 4; ++i)
        {
            const int childIdx = sortKeys[i].getInt16W();
            if (childIdx < 4)
            {
                QuadTreeWalkerStackElement& newElem = stack[stackSize++];
                newElem.m_level = nextLevel;
                newElem.m_x = x * 2 + (((childIdx + 1) >> 1) & 1);
                newElem.m_z = z * 2 + ((childIdx >> 1) & 1);
                newElem.m_aabb = childAabbs[childIdx];
            }
        }
    }
}

namespace
{
    template <bool USE_EXTENDED, bool USE_CACHE>
    class QuadTreeWalker
    {
    public:
        enum ENodeEval
        {
            EVAL_OUTSIDE = 0,
            EVAL_INTERNAL = 1,
            EVAL_LEAF = 2
        };

        __forceinline hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& top()
        {
            return *(m_stack + m_stackSize - 1);
        }

        __forceinline ENodeEval evalTop()
        {
            const hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& t = top();
            if (t.m_level == 0)
            {
                if (t.m_x < m_shape->m_intSizeX && t.m_z < m_shape->m_intSizeZ)
                {
                    return EVAL_LEAF;
                }
                return EVAL_OUTSIDE;
            }
            return EVAL_INTERNAL;
        }

        __forceinline void calcNextMinMax(hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut)
        {
            const hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& t = m_stack[m_stackSize - 1];
            minOut->setBroadcast<1>(t.m_aabb.m_min);
            maxOut->setBroadcast<1>(t.m_aabb.m_max);
            const hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& t2 = top();
            const int nextLevel = t2.m_level - 1;
            if (nextLevel >= m_shape->m_minMaxTreeCoarseness)
            {
                m_shape->getCoarseMinMax(nextLevel, t2.m_x, t2.m_z, minOut, maxOut);
            }
        }

        __forceinline hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement* getNextLeafExtendedRay(
            const hkcdRay& ray,
            const hkVector4f& rayHalfExtent,
            const hkSimdFloat32& earlyOutHitFraction,
            const hkVector4f& intToFloatScale,
            const hkTransformf& heightfieldToWorld)
        {
            while (m_stackSize > 0)
            {
                const ENodeEval eval = evalTop();
                if (eval == EVAL_LEAF)
                {
                    const hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& t = top();
                    m_triEval.m_collector.collect4Heights(t.m_x, t.m_z);
                    hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement* res = &m_stack[--m_stackSize];
                    m_triEval.m_heights = m_triEval.m_collector.m_heights;
                    m_triEval.m_info = m_triEval.m_collector.m_info;
                    m_triEval.m_shapeTag = m_triEval.m_collector.m_shapeTag;
                    return res;
                }
                if (eval == EVAL_OUTSIDE)
                {
                    --m_stackSize;
                    continue;
                }
                hkVector4f maxY;
                hkVector4f minY;
                calcNextMinMax(&minY, &maxY);

                const hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& elem = top();
                const int nextLevel = elem.m_level - 1;
                const int parentZ = elem.m_z;
                const int parentX = elem.m_x;
                const hkAabb& parentAabb = m_stack[m_stackSize - 1].m_aabb;

                hknpHeightFieldShapeUtils::descendQuadTreeWithExtendedRay(
                    m_stack, m_stackSize, parentAabb, minY, maxY,
                    parentX, parentZ, nextLevel,
                    ray, rayHalfExtent, earlyOutHitFraction, intToFloatScale, heightfieldToWorld);
            }
            return 0;
        }

        hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement m_stack[48];
        int m_stackSize;
        const hknpHeightFieldShape* m_shape;
        hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape, hknpHeightFieldShapeUtils::NoCacheT> m_triEval;
    };
}

hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement* QuadTreeWalker_1_0_getNextLeafExtendedRay(
    QuadTreeWalker<true, false>* walker,
    const hkcdRay& ray,
    const hkVector4f& rayHalfExtent,
    const hkSimdFloat32& earlyOutHitFraction,
    const hkVector4f& intToFloatScale,
    const hkTransformf& heightfieldToWorld)
{
    return walker->getNextLeafExtendedRay(ray, rayHalfExtent, earlyOutHitFraction, intToFloatScale, heightfieldToWorld);
}
}   // namespace ns_QuadTreeWalker_1_0_getNextLeafExtendedRay
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_MASKTOCMP_F")
