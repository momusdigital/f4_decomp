// Functions of Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "hkcdRay.h"
#include "havok_base.h"
#include <emmintrin.h>
#include "shared/ChildBounds.h"
#include "shared/ChildCollection.h"
#include "shared/ChildData.h"
#include "shared/ChildListener.h"
#include "shared/ChildShape.h"
#include "shared/DispatchField.h"
#include "shared/DispatchSource.h"
#include "shared/Filter.h"
#include "shared/Shape.h"
#include "shared/Walker.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeKeyPath.h"
#include "shared/hknpShapeQueryInfo.h"
#include "types/hknpCollisionQueryType.h"

// @f4 0x1414e3ae0  Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape.cpp:341
namespace ns_hknpHeightFieldShapeCinfo_ctor {
extern __m128 g_vectorfConstants_3_m128_f32_0;

struct hknpHeightFieldShapeCinfo
{
    uint32_t m_dispatchType;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    __m128 data;
    uint32_t m_xRes;
    uint32_t m_zRes;
    uint32_t m_minMaxTreeCoarseness;
    uint32_t m_minHeight;
    float m_maxHeight;

    void initTail(__m128 values)
    {
        m_xRes = 2;
        m_zRes = 2;
        m_minHeight = 0;
        data = values;
        m_maxHeight = -1.0f;
        m_minMaxTreeCoarseness = 2;
    }
};

hknpHeightFieldShapeCinfo* hknpHeightFieldShapeCinfo_ctor(hknpHeightFieldShapeCinfo* object)
{
    object->m_dispatchType = 3;
    object->initTail(g_vectorfConstants_3_m128_f32_0);
    return object;
}
}   // namespace ns_hknpHeightFieldShapeCinfo_ctor

// @f4 0x1414e3b20  Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape.cpp:354
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHeightFieldShape_ctor_hknpHeightFieldShapeCinfo {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpCompositeShape
{
public:
    hknpCompositeShape();
    virtual ~hknpCompositeShape();

protected:
    enum ShapeFlags { HEIGHT_FIELD_FLAGS = 0x208 };

    char m_referenceData[8];
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    char m_compositeData[0x4c];
};

class hknpHeightFieldShapeCinfo
{
public:
    hkUint8 m_dispatchType;
    hkVector4f m_scale;
    int m_xRes;
    int m_zRes;
    int m_minMaxTreeCoarseness;
    float m_minHeight;
    float m_maxHeight;
};

class hknpMinMaxQuadTree
{
    struct Level;
    hkArrayBase<Level> m_levels;
    char m_treeData[0x20];
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    hknpHeightFieldShape(const hknpHeightFieldShapeCinfo& cinfo);

private:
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

// src: PC_PDB_2019 0x1414e3b20
hknpHeightFieldShape::hknpHeightFieldShape(const hknpHeightFieldShapeCinfo& cinfo)
{
    m_flags |= HEIGHT_FIELD_FLAGS;
    m_dispatchType = cinfo.m_dispatchType;
    m_intSizeX = cinfo.m_xRes - 1;
    m_intSizeZ = cinfo.m_zRes - 1;
    m_intToFloatScale = cinfo.m_scale;
    m_floatToIntScale.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(m_intToFloatScale);

    m_numBitsX = 32 - hkMath::countLeadingZeros(m_intSizeX);
    m_numBitsZ = 32 - hkMath::countLeadingZeros(m_intSizeZ);
    m_numShapeKeyBits = static_cast<hkUint8>(m_numBitsZ + 1 + m_numBitsX);

    m_aabb.m_min.set(0.0f, cinfo.m_minHeight, 0.0f, 0.0f);
    m_aabb.m_max.set(static_cast<float>(m_intSizeX), cinfo.m_maxHeight,
                    static_cast<float>(m_intSizeZ), 0.0f);
    m_aabb.m_min.mul(m_intToFloatScale);
    m_aabb.m_max.mul(m_intToFloatScale);
    m_minMaxTreeCoarseness = cinfo.m_minMaxTreeCoarseness;
    m_includeShapeKeyInSdfContacts = false;
}
}   // namespace ns_hknpHeightFieldShape_ctor_hknpHeightFieldShapeCinfo
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414e3d50  Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape.cpp:409
namespace ns_hknpHeightFieldShape_buildMinMaxTree {
extern const hkSimdFloat32 g_vectorfConstants_3_m128_f32_0;  // HK_QUADREAL_1

class hknpMinMaxQuadTree
{
public:
    struct MinMaxLevel
    {
        hkArray<hkUint32> m_minMaxData;
        hkUint16 m_xResolution;
        hkUint16 m_zResolution;
    };

    void init(int xResolution, int zResolution, const hkSimdFloat32& minHeight, const hkSimdFloat32& maxHeight);
    __forceinline void setMinMax(int x, int z, const hkSimdFloat32& minHeight, const hkSimdFloat32& maxHeight);
    void updateRegion(int minX, int minZ, int maxX, int maxZ, float* minHeight, float* maxHeight);

    hkArray<MinMaxLevel> m_levels;
    hkVector4f m_heightOffset;
    float m_heightScale;
    float m_inverseHeightScale;
};

class hknpHeightFieldShape
{
public:
    void buildMinMaxTree();

private:
    void hknpHeightFieldShape_getCellMinMax(int x, int z, int level, int stride, hkSimdFloat32& minHeight, hkSimdFloat32& maxHeight) const;

    unsigned char m_compositeShapeStorage[0x60];
    hkAabb m_aabb;
    hkVector4f m_inverseScale;
    hkVector4f m_scale;
    int m_xResolution;
    int m_zResolution;
    int m_xKeyBits;
    int m_zKeyBits;
    hknpMinMaxQuadTree m_minMaxTree;
    int m_minMaxTreeCoarseness;
};

__forceinline void hknpMinMaxQuadTree::setMinMax(
    int x, int z, const hkSimdFloat32& minHeight, const hkSimdFloat32& maxHeight)
{
    MinMaxLevel& level = m_levels[0];
    const int index = 4 * (x / 2 * level.m_zResolution + z / 2);
    const int child = (x & 1) + 2 * (z & 1);
    const hkSimdFloat32 inverseScale = hkSimdFloat32::fromFloat(m_inverseHeightScale);
    const hkSimdFloat32 offset = m_heightOffset.getComponent<0>();
    const hkSimdFloat32 relativeMin = minHeight - offset;
    const hkSimdFloat32 relativeMax = maxHeight - offset;
    const hkSimdFloat32 scaledMin = relativeMin * inverseScale - g_vectorfConstants_3_m128_f32_0;
    const hkSimdFloat32 scaledMax = relativeMax * inverseScale + g_vectorfConstants_3_m128_f32_0;
    hkUint16 quantizedMin;
    hkUint16 quantizedMax;
    scaledMin.storeSaturateUint16(&quantizedMin);
    scaledMax.storeSaturateUint16(&quantizedMax);

    switch (child) {
    case 0:
        level.m_minMaxData[index] = (level.m_minMaxData[index] & 0xffff0000u) | quantizedMin;
        level.m_minMaxData[index + 2] = (level.m_minMaxData[index + 2] & 0xffff0000u) | quantizedMax;
        break;
    case 1:
        level.m_minMaxData[index] = (level.m_minMaxData[index] & 0xffffu) | (hkUint32(quantizedMin) << 16);
        level.m_minMaxData[index + 2] = (level.m_minMaxData[index + 2] & 0xffffu) | (hkUint32(quantizedMax) << 16);
        break;
    case 2:
        level.m_minMaxData[index + 1] = (level.m_minMaxData[index + 1] & 0xffffu) | (hkUint32(quantizedMin) << 16);
        level.m_minMaxData[index + 3] = (level.m_minMaxData[index + 3] & 0xffffu) | (hkUint32(quantizedMax) << 16);
        break;
    case 3:
        level.m_minMaxData[index + 1] = (level.m_minMaxData[index + 1] & 0xffff0000u) | quantizedMin;
        level.m_minMaxData[index + 3] = (level.m_minMaxData[index + 3] & 0xffff0000u) | quantizedMax;
        break;
    }
}

// src: PC_PDB_2019 0x1414e3d50
void hknpHeightFieldShape::buildMinMaxTree()
{
    const int targetCoarseness = m_minMaxTreeCoarseness;
    const int grid = 1 << targetCoarseness;
    int xGridRes = (m_xResolution - 1 + grid) / grid;
    int zGridRes = (m_zResolution - 1 + grid) / grid;
    if (xGridRes & 1) {
        ++xGridRes;
    }
    if (zGridRes & 1) {
        ++zGridRes;
    }

    struct HeightRange
    {
        hkSimdFloat32 m_max;
        hkSimdFloat32 m_min;
    } max;
    m_minMaxTreeCoarseness = 0xffff;
    hknpHeightFieldShape_getCellMinMax(0, 0, -1, 1, max.m_min, max.m_max);
    m_minMaxTreeCoarseness = targetCoarseness;
    m_minMaxTree.init(xGridRes, zGridRes, max.m_min, max.m_max);

    for (int ix = 0; ix < xGridRes; ++ix) {
        for (int iz = 0; iz < zGridRes; ++iz) {
            hknpHeightFieldShape_getCellMinMax(ix, iz, m_minMaxTreeCoarseness, grid, max.m_min, max.m_max);
            m_minMaxTree.setMinMax(ix, iz, max.m_min, max.m_max);
        }
    }

    float minHeight;
    float maxHeight;
    m_minMaxTree.updateRegion(0, 0, m_minMaxTree.m_levels[0].m_xResolution - 1,
        m_minMaxTree.m_levels[0].m_zResolution - 1, &minHeight, &maxHeight);
    m_aabb.m_min.set(0.0f, minHeight, 0.0f, 0.0f);
    m_aabb.m_max.set(float(m_xResolution), maxHeight, float(m_zResolution), 0.0f);
    m_aabb.m_min.mul(m_scale);
    m_aabb.m_max.mul(m_scale);
}
}   // namespace ns_hknpHeightFieldShape_buildMinMaxTree

// @f4 0x1414e40d0  Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape.cpp:756
namespace ns_hknpHeightFieldShape_getCoarseMinMax {
// src: PC_PDB_2019 (hknpMinMaxQuadTree; getMinMax kept copy 0x1414fb320, body as its verified source)
// getMinMax is __forceinline as Havok's HK_FORCE_INLINE (src: reasoned: an inline Havok member with HK_RESTRICT
// outputs; the game inlines it here although it is too large for the /Ob1 heuristic)
class hknpMinMaxQuadTree
{
public:
    struct MinMaxLevel
    {
        hkUint32* m_minMaxTerrainCells;
        hkUint64 m_uiUnknown08;   // meaning unknown
        hkUint16 m_xRes;
        hkUint16 m_zRes;
    };

    __forceinline void getMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const
    {
        const MinMaxLevel& coarseLevel = m_coarseTreeData[level];
        if (x < coarseLevel.m_xRes && z < coarseLevel.m_zRes)
        {
            const int index = (x * coarseLevel.m_zRes + z) * 4;
            hkIntVector minMax;
            minMax.loadNotAligned<4>(&coarseLevel.m_minMaxTerrainCells[index]);

            const hkSimdFloat32 multiplier = hkSimdFloat32::fromFloat(m_multiplier);
            hkIntVector minIntVector;
            hkIntVector maxIntVector;
            hkVector4f minF;
            hkVector4f maxF;

            minIntVector.setConvertLowerU16ToU32(minMax);
            minIntVector.convertU32ToF32(minF);
            minOut->setAddMul(m_offset, minF, multiplier);
            maxIntVector.setConvertUpperU16ToU32(minMax);
            maxIntVector.convertU32ToF32(maxF);
            maxOut->setAddMul(m_offset, maxF, multiplier);
        }
    }

    hkArray<MinMaxLevel, hkContainerHeapAllocator> m_coarseTreeData;
    hkVector4f m_offset;
    float m_multiplier;
    float m_invMultiplier;
};

// src: PC_PDB_2019 (hknpCompositeShape, 0x60 bytes; only the size matters here)
class hknpCompositeShape
{
public:
    virtual ~hknpCompositeShape();

    unsigned char m_shapeData[0x58];
};

// src: PC_PDB_2019 (hknpHeightFieldShape, 240 bytes)
class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual void getCoarseMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const;

    hkVector4f m_aabbMin;               // 0x60 hkAabb m_aabb
    hkVector4f m_aabbMax;               // 0x70
    hkVector4f m_floatToIntScale;       // 0x80
    hkVector4f m_intToFloatScale;       // 0x90
    int m_intSizeX;                     // 0xa0
    int m_intSizeZ;                     // 0xa4
    int m_numBitsX;                     // 0xa8
    int m_numBitsZ;                     // 0xac
    hknpMinMaxQuadTree m_minMaxTree;    // 0xb0
    int m_minMaxTreeCoarseness;         // 0xe0
    hkBool m_includeShapeKeyInSdfContacts;   // 0xe4
};

// src: PC_PDB_2019 0x1414e40d0
void hknpHeightFieldShape::getCoarseMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const
{
    m_minMaxTree.getMinMax(level - m_minMaxTreeCoarseness, x, z, minOut, maxOut);
}
}   // namespace ns_hknpHeightFieldShape_getCoarseMinMax

// @f4 0x1414e41d0  Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape.cpp:456
namespace ns_hknpHeightFieldShape_calcAabb {
// src: PC_PDB_2019 0x1414e41d0

extern __m128 g_vectorfConstants_2_m128_f32_0;    // zero in every lane

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkAabb
{
public:
    hkVector4f m_min;   // 0x00
    hkVector4f m_max;   // 0x10
};

class hkTransformf
{
public:
    hkVector4f m_rotation0;     // 0x00
    hkVector4f m_rotation1;     // 0x10
    hkVector4f m_rotation2;     // 0x20
    hkVector4f m_translation;   // 0x30
};

namespace hkAabbUtil
{
    void calcAabb( hkTransformf const& transform, hkAabb const& aabb,
                   hkSimdFloat32 const& margin, hkAabb& aabbOut );
}

class hknpHeightFieldShape
{
public:
    virtual void calcAabb( hkTransformf const& transform, hkAabb& aabbOut ) const;

    unsigned char m_shapeData[ 0x58 ];  // 0x08
    hkAabb m_aabb;                      // 0x60
};

void hknpHeightFieldShape::calcAabb( hkTransformf const& transform, hkAabb& aabbOut ) const
{
    hkSimdFloat32 margin;
    margin.m_real = g_vectorfConstants_2_m128_f32_0;
    hkAabbUtil::calcAabb( transform, m_aabb, margin, aabbOut );
}
}   // namespace ns_hknpHeightFieldShape_calcAabb

// @f4 0x1414e4210  Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape.cpp:565
namespace ns_hknpHeightFieldShape_getShapeKeys {
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_numBits;
};

struct hknpShapeKeyMask : hkBaseObject
{
    virtual void setShapeKeyEnabled(hkUint32 key, bool enabled) = 0;
    virtual bool commitChanges() = 0;
    virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
    virtual int calcSize() const = 0;
};

struct hknpShapeType
{
    enum Enum : int;
};
struct hknpCdBody;
class hknpShapeSignals;
class hkcdVertex;
namespace hkcdGsk
{
struct Cache;
}
template <typename T>
class hkBlockStream
{
public:
    class Writer;
};

class hknpShape : public hkReferencedObject
{
public:
    struct GetShapeKeysConfig
    {
        hknpShapeKeyPath m_parentShapeKeyPath;
        const hknpShapeKeyMask* m_mask;
        int m_levelOfDetail;
    };
    struct SdfQuery;
    struct SdfContactPoint;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int count, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int index, hkVector4f& plane, int& minHalfAngle) const;
    virtual int getFaceVertices(int index, hkVector4f& plane, hkcdVertex vertices[]) const;
    virtual int getSupportingFace(hkVector4fParameter surfacePoint, hkVector4fParameter direction,
                                  const hkcdGsk::Cache* cache, bool useB, hkUint32 previousFace,
                                  hkVector4f& plane, int& minHalfAngle) const;
    virtual hkReal calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contacts) const;
    virtual int getSignedDistanceContacts(const hknpCdBody& body, hkReal maxDistance, int vertexIdOffset,
                                          hkBlockStream<SdfContactPoint>::Writer& contacts) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32* shapeKeysOut, int capacity, hkUint32 previousKey,
                             const GetShapeKeysConfig& config) const;

    hkUint8 getNumShapeKeyBits() const { return m_numShapeKeyBits; }

private:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_shapeState[0x1d];
};

class hknpCompositeShape : public hknpShape
{
private:
    hkUint8 m_compositeShapeState[0x30];
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    int getShapeKeys(hkUint32* shapeKeysOut, int capacity, hkUint32 previousKey,
                     const GetShapeKeysConfig& config) const override;

private:
    hkAabb m_aabb;
    hkVector4f m_inverseScale;
    hkVector4f m_scale;
    int m_maxX;
    int m_maxZ;
    int m_numBitsX;
    int m_numBitsZ;
};

// src: PC_PDB_2019 0x1414e4210
int hknpHeightFieldShape::getShapeKeys(hkUint32* shapeKeysOut, int capacity, hkUint32 previousKey,
                                       const GetShapeKeysConfig& config) const
{
    int numKeysInBuffer = 0;
    int x;
    int z;
    int triIndex;
    if (previousKey == ~hkUint32(0))
    {
        x = 0;
        z = 0;
        triIndex = 0;
    }
    else
    {
        const int numBitsX = m_numBitsX;
        previousKey >>= static_cast<hkUint8>(32 - getNumShapeKeyBits());
        triIndex = previousKey & 1;
        x = (previousKey >> 1) & ((1u << numBitsX) - 1);
        z = previousKey >> (numBitsX + 1);
        if (++triIndex > 1)
        {
            triIndex = 0;
            ++x;
            if (x > m_maxX)
            {
                ++z;
                x = 0;
                if (z > m_maxZ)
                    return 0;
            }
        }
    }

    do
    {
        const hkUint32 primitiveKey = (hkUint32(z) << (m_numBitsX + 1)) + triIndex + x * 2;
        if (!config.m_mask ||
            config.m_mask->isShapeKeyEnabled(((primitiveKey + 1) << static_cast<hkUint8>(32 - getNumShapeKeyBits())) - 1))
        {
            const hknpShapeKeyPath& parent = config.m_parentShapeKeyPath;
            const int parentBits = parent.m_numBits;
            const int numBits = getNumShapeKeyBits() + parentBits;
            const hkUint32 childKey = ((primitiveKey + 1) << (32ull - static_cast<hkUint64>(numBits))) - 1;
            ++numKeysInBuffer;
            *shapeKeysOut = childKey | (hknpShapeKeyPath_usedBitsMaskTable[parentBits] & parent.m_key);
            if (numKeysInBuffer == capacity)
                return capacity;
            ++shapeKeysOut;
        }
        if (++triIndex > 1)
        {
            triIndex = 0;
            ++x;
            if (x > m_maxX)
            {
                ++z;
                x = 0;
                if (z > m_maxZ)
                    break;
            }
        }
    } while (true);
    return numKeysInBuffer;
}
}   // namespace ns_hknpHeightFieldShape_getShapeKeys

// @f4 0x1414e4390  Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape.cpp:639
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHeightFieldShape_getLeafShapes {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;
class hknpShapeSignals;
class hknpShapeProperties;
class hknpTriangleShape;
struct hknpSolverInfo;
class hkcdVertex;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpCollisionQueryCollector;
struct hknpRayCastQuery;
struct hknpAabbQuery;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;
struct hkGeometry;
struct hkDiagonalizedMassProperties;
template <typename T> class hkBlockStream { public: class Writer; };
namespace hkcdGsk { struct Cache; }


struct hknpShapeType { enum Enum : int; };

class hknpShape : public hkReferencedObject
{
public:
    struct GetShapeKeysConfig;
    struct SdfQuery;
    struct SdfContactPoint;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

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
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const hkcdGsk::Cache*,
                                  bool, hkUint32, hkVector4f&, int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(const hknpCdBody&, float, int, hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32*, int, hkUint32, const GetShapeKeysConfig&) const;
    virtual int getLeafShapes(const hkUint32*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(hknpCollisionQueryContext*, const hknpRayCastQuery&, const hknpQueryFilterData&,
                             const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(hknpCollisionQueryContext*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                               const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkArray<hkUint32>*, hkAabb*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                               const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*, hkAabb*) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo&, const hknpCdBody&, int) const;
    virtual void buildMassProperties(const MassConfig&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, hkGeometry*) const;
    virtual void checkConsistency() const;

protected:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hknpShapeProperties* m_properties;
};


template <typename T>
struct hknpSparseCompactMap
{
    hkArray<hkUint16> m_primaryKeyToIndex;
    hkArray<T> m_values;
    int m_numSecondaryKeyBits;
};

class hknpCompositeShape : public hknpShape
{
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};


class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual int getLeafShapes(const hkUint32* keys, int numKeys, hknpShapeCollector* collector) const;
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, hkUint16* shapeTag, hkUint32* diagonal) const;

private:
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
    int m_numBitsX;
};


struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_numBits;
};

struct hknpShapeTagPathEntry
{
    hkUint16 m_shapeTag;
    const hknpShape* m_parentShape;
    const hknpShape* m_shape;
    hkUint32 m_shapeKey;
};

template <typename T, int Capacity>
struct hkFixedInplaceArray
{
    T m_data[Capacity];
    int m_size;
};


struct hknpShapeCollector
{
    enum
    {
        HAS_SCALE = 8,
        HAS_TRIANGLES = 16,
        TRIANGLE_SHAPE_FLAGS = 0x9c3,
        MAX_TRIANGLES = 10,
        VERTICES_PER_TRIANGLE = 4
    };

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkUint32 m_flags;
    const hknpShape* m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath;
    hkVector4f m_vertices[MAX_TRIANGLES * VERTICES_PER_TRIANGLE];
    hkUint16 m_shapeTags[MAX_TRIANGLES];
    hkUint16 m_trianglesFlags[MAX_TRIANGLES];
    float m_convexRadius;
};

namespace hknpHeightFieldShapeUtils
{

    struct NoCacheT {};

    template <typename Shape, typename Cache>
    struct TriangleEvaluator
    {
        const Shape* m_shape;
        hkVector4f m_heights;
        hkUint16 m_shapeTag;
        hkUint32 m_diagonal;

        explicit TriangleEvaluator(const Shape* shape) : m_shape(shape) {}

        void gatherHeightsAndInfo(int x, int z)
        {
            m_shape->getQuadInfoAt(x, z, &m_heights, &m_shapeTag, &m_diagonal);
        }
    };
}


int hknpHeightFieldShape::getLeafShapes(const hkUint32* keys, int numKeys, hknpShapeCollector* collector) const
{
    collector->m_flags &= ~hknpShapeCollector::HAS_SCALE;
    collector->m_flags |= hknpShapeCollector::HAS_TRIANGLES;

    hkUint32 primitiveKey = *keys;
    const hkVector4f scale = collector->m_scaleOut;
    collector->m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
    hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape, hknpHeightFieldShapeUtils::NoCacheT> evaluator(this);
    collector->m_parentShape = this;
    int numKeysProcessed = 0;
    const int maxKeys = hkMath::min2(numKeys, int(hknpShapeCollector::MAX_TRIANGLES));

    float* __restrict pConvex = &collector->m_convexRadius;
    *pConvex = 0.0f;
    primitiveKey >>= static_cast<hkUint8>(32 - m_numShapeKeyBits);
    for (;;)
    {
        const int x = (primitiveKey >> 1) & ((1u << m_numBitsX) - 1);
        int triIndex = primitiveKey & 1;
        const int z = primitiveKey >> (m_numBitsX + 1);
        evaluator.gatherHeightsAndInfo(x, z);

        hkIntVector grid;
        grid.set(x, 0, z, 0);
        hkVector4f coord;
        grid.convertU32ToF32(coord);


        hkVector4f corn01, corn10, corn00, corn11;
        corn01.setAdd(coord, hkVector4f::getConstant<HK_QUADREAL_0010>());
        corn10.setAdd(coord, hkVector4f::getConstant<HK_QUADREAL_1000>());
        corn00 = coord;
        corn11.setAdd(coord, hkVector4f::getConstant<HK_QUADREAL_1010>());
        corn00.setComponent<1>(evaluator.m_heights.getComponent<0>());
        corn10.setComponent<1>(evaluator.m_heights.getComponent<1>());
        corn01.setComponent<1>(evaluator.m_heights.getComponent<2>());
        corn11.setComponent<1>(evaluator.m_heights.getComponent<3>());

        const hkVector4f intToFloatScale = m_intToFloatScale;

        do
        {
            hkVector4f v0, v2, v1;
            if (triIndex == 0)
            {
                v0 = corn00;
                v2 = corn01;
                v1 = evaluator.m_diagonal ? corn11 : corn10;
            }
            else
            {
                v0 = corn11;
                v2 = corn10;
                v1 = evaluator.m_diagonal ? corn00 : corn01;
            }

            hkVector4f* __restrict vertices = &collector->m_vertices[hknpShapeCollector::VERTICES_PER_TRIANGLE * numKeysProcessed];
            v0.mul(intToFloatScale);
            v2.mul(intToFloatScale);
            v1.mul(intToFloatScale);
            v0.mul(scale);
            v2.mul(scale);
            v1.mul(scale);
            collector->m_trianglesFlags[numKeysProcessed] = hknpShapeCollector::TRIANGLE_SHAPE_FLAGS;
            collector->m_shapeTags[numKeysProcessed] = evaluator.m_shapeTag;
            vertices[0] = v0;
            vertices[1] = v2;
            vertices[2] = v1;

            ++numKeysProcessed;
            if (numKeysProcessed == maxKeys)
                return numKeysProcessed;

            const hkUint32 nextKeyShifted = keys[numKeysProcessed] >> static_cast<hkUint8>(32 - m_numShapeKeyBits);
            const bool nextKeySameQuad = ((nextKeyShifted ^ primitiveKey) & ~1u) == 0;
            primitiveKey = nextKeyShifted;
            if (!nextKeySameQuad)
                break;

            triIndex = 1;
        } while (true);
    }
}
}   // namespace ns_hknpHeightFieldShape_getLeafShapes
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414e5ed0  Havok/physics/internal/collide/shape/composite/heightfield/hknpheightfieldshapequeries.cxx:965
namespace ns_hknpHeightFieldShape_queryAabbImpl_hkArray {
// Havok height-field shape: AABB overlap queries, with the integer AABB
// conversion used by the height-field midphase.  Types and field names
// follow the shipped symbol data.

typedef int hkBool32;

struct hkVector4Comparison {
    __m128 m_mask;

    void setAnd(const hkVector4Comparison& a, const hkVector4Comparison& b) {
        m_mask = _mm_and_ps(a.m_mask, b.m_mask);
    }
    bool anyIsSet() const {
        return (_mm_movemask_ps(m_mask) & 0x7) != 0;
    }
    hkBool32 allSetXYZ() const {
        return (_mm_movemask_ps(m_mask) & 0x7) == 0x7;
    }
};

struct hkVector4f {
    __m128 m_quad;

    void setMin(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_min_ps(a.m_quad, b.m_quad);
    }
    void setMax(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_max_ps(a.m_quad, b.m_quad);
    }
    void setMul(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    hkVector4Comparison less(const hkVector4f& a) const {
        hkVector4Comparison cmp;
        cmp.m_mask = _mm_cmplt_ps(m_quad, a.m_quad);
        return cmp;
    }
    hkVector4Comparison lessEqual(const hkVector4f& a) const {
        hkVector4Comparison cmp;
        cmp.m_mask = _mm_cmple_ps(m_quad, a.m_quad);
        return cmp;
    }
    void setSelect(const hkVector4Comparison& cmp, const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_or_ps(_mm_and_ps(cmp.m_mask, a.m_quad), _mm_andnot_ps(cmp.m_mask, b.m_quad));
    }
};

struct hkAabb {
    hkVector4f m_min;
    hkVector4f m_max;

    void setIntersection(const hkAabb& aabb0, const hkAabb& aabb1) {
        m_min.setMax(aabb0.m_min, aabb1.m_min);
        m_max.setMin(aabb0.m_max, aabb1.m_max);
    }
    bool isEmpty() const {
        hkVector4Comparison cmp = m_max.less(m_min);
        return cmp.anyIsSet();
    }
    hkBool32 overlapsUpdateSmallestNonExtraHitAabb(const hkAabb& other, hkAabb& smallestNonHitAabbInOut) const {
        hkVector4Comparison mincomp = m_min.lessEqual(other.m_max);
        hkVector4Comparison maxcomp = other.m_min.lessEqual(m_max);

        hkVector4f newMax;
        newMax.setMin(smallestNonHitAabbInOut.m_max, other.m_min);
        hkVector4f newMin;
        newMin.setMax(smallestNonHitAabbInOut.m_min, other.m_max);

        smallestNonHitAabbInOut.m_min.setSelect(mincomp, smallestNonHitAabbInOut.m_min, newMin);
        smallestNonHitAabbInOut.m_max.setSelect(maxcomp, smallestNonHitAabbInOut.m_max, newMax);
        return 1;
    }
};

struct HeapAlloc {
};

template <typename T, typename Allocator>
struct Array {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

class hknpCollisionFilter;
struct hknpCollisionQuery {
    const hknpCollisionFilter* m_filter;
    unsigned char m_filterData[16];
    unsigned char m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery {
    hkAabb m_aabb;
};

class hknpBody;
class hknpShape;
class hkTransformf;
struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    unsigned int m_shapeKeyPathKey;
    int m_shapeKeyPathSize;
    const hkTransformf* m_shapeToWorld;
};

struct hknpQueryFilterData {
    unsigned int m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

struct hknpHeightFieldShape {
    unsigned char m_compositeShape[0x60];
    hkAabb m_aabb;                   // +0x60
    hkVector4f m_floatToIntScale;    // +0x80
    hkVector4f m_intToFloatScale;    // +0x90

    void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                       const hknpShapeQueryInfo* queryShapeInfo, const hknpQueryFilterData* targetShapeFilterData,
                       const hknpShapeQueryInfo* targetShapeInfo,
                       Array<unsigned int, HeapAlloc>* hits, hkAabb* nmpInOut) const;
};

typedef Array<unsigned int, HeapAlloc> hknpShapeKeyArray;

// Ascends the height-field quad tree for one integer AABB; the templated
// variant that maintains a smallest-non-hit AABB takes it as the last argument.
void hknpHeightFieldShape_queryAabb_1(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                   const hknpShapeQueryInfo* queryShapeInfo, const hkAabb* intAabb,
                   const hknpHeightFieldShape* heightField, const hknpShapeQueryInfo* targetShapeInfo,
                   const hknpQueryFilterData* targetShapeFilterData, hknpShapeKeyArray* hits,
                   hkAabb* smallestNonHitAabb);
void hknpHeightFieldShape_queryAabb_0(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                   const hknpShapeQueryInfo* queryShapeInfo, const hkAabb* intAabb,
                   const hknpHeightFieldShape* heightField, const hknpShapeQueryInfo* targetShapeInfo,
                   const hknpQueryFilterData* targetShapeFilterData, hknpShapeKeyArray* hits,
                   hkAabb* smallestNonHitAabb);

// Height-field AABB query: rejects a query box that misses the shape, otherwise
// converts the overlap box to the shape's integer grid and descends the tree.
// Real name: Shape::queryAabbImpl  // src: PC_PDB_2019 0x1414e5ed0
void hknpHeightFieldShape_queryAabbImpl_hkArray(const hknpHeightFieldShape* heightFieldThis,hknpCollisionQueryContext* queryContext,
                                         const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                                         const hknpQueryFilterData& targetShapeFilterData,
                                         const hknpShapeQueryInfo& targetShapeInfo,
                                         hknpShapeKeyArray* hits, hkAabb* nmpInOut) {
    const hknpHeightFieldShape* heightField = heightFieldThis;
    hkAabb intersectAabb;
    intersectAabb.setIntersection(heightField->m_aabb, query.m_aabb);
    if (intersectAabb.isEmpty()) {
        if (nmpInOut != nullptr) {
            // No overlap: shrink the caller's search box so that a repeat
            // query of it cannot hit the shape either.
            query.m_aabb.overlapsUpdateSmallestNonExtraHitAabb(heightField->m_aabb, *nmpInOut);
        }
        return;
    }

    hkAabb intAabb;
    intAabb.m_min.setMul(heightField->m_floatToIntScale, intersectAabb.m_min);
    intAabb.m_max.setMul(heightField->m_floatToIntScale, intersectAabb.m_max);
    if (nmpInOut != nullptr) {
        hkAabb nmp;
        nmp.m_min.setMul(heightField->m_floatToIntScale, nmpInOut->m_min);
        nmp.m_max.setMul(heightField->m_floatToIntScale, nmpInOut->m_max);
        hknpHeightFieldShape_queryAabb_1(queryContext, &query, &queryShapeInfo, &intAabb, heightField, &targetShapeInfo,
                      &targetShapeFilterData, hits, &nmp);
        nmpInOut->m_min.setMul(heightField->m_intToFloatScale, nmp.m_min);
        nmpInOut->m_max.setMul(heightField->m_intToFloatScale, nmp.m_max);
    } else {
        hknpHeightFieldShape_queryAabb_0(queryContext, &query, &queryShapeInfo, &intAabb, heightField, &targetShapeInfo,
                      &targetShapeFilterData, hits, nullptr);
    }
}
}   // namespace ns_hknpHeightFieldShape_queryAabbImpl_hkArray

// @f4 0x1414e6090  Havok/physics/internal/collide/shape/composite/heightfield/hknpheightfieldshapequeries.cxx:1014
namespace ns_hknpHeightFieldShape_queryAabbImpl_hknpCollisionQueryCollector {
// Havok height-field shape: AABB overlap queries, with the integer AABB
// conversion used by the height-field midphase.  Types and field names
// follow the shipped symbol data.

typedef int hkBool32;

struct hkVector4Comparison {
    __m128 m_mask;

    void setAnd(const hkVector4Comparison& a, const hkVector4Comparison& b) {
        m_mask = _mm_and_ps(a.m_mask, b.m_mask);
    }
    bool anyIsSet() const {
        return (_mm_movemask_ps(m_mask) & 0x7) != 0;
    }
    hkBool32 allSetXYZ() const {
        return (_mm_movemask_ps(m_mask) & 0x7) == 0x7;
    }
};

struct hkVector4f {
    __m128 m_quad;

    void setMin(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_min_ps(a.m_quad, b.m_quad);
    }
    void setMax(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_max_ps(a.m_quad, b.m_quad);
    }
    void setMul(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    hkVector4Comparison less(const hkVector4f& a) const {
        hkVector4Comparison cmp;
        cmp.m_mask = _mm_cmplt_ps(m_quad, a.m_quad);
        return cmp;
    }
    hkVector4Comparison lessEqual(const hkVector4f& a) const {
        hkVector4Comparison cmp;
        cmp.m_mask = _mm_cmple_ps(m_quad, a.m_quad);
        return cmp;
    }
    void setSelect(const hkVector4Comparison& cmp, const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_or_ps(_mm_and_ps(cmp.m_mask, a.m_quad), _mm_andnot_ps(cmp.m_mask, b.m_quad));
    }
};

struct hkAabb {
    hkVector4f m_min;
    hkVector4f m_max;

    void setIntersection(const hkAabb& aabb0, const hkAabb& aabb1) {
        m_min.setMax(aabb0.m_min, aabb1.m_min);
        m_max.setMin(aabb0.m_max, aabb1.m_max);
    }
    bool isEmpty() const {
        hkVector4Comparison cmp = m_max.less(m_min);
        return cmp.anyIsSet();
    }
    hkBool32 overlapsUpdateSmallestNonExtraHitAabb(const hkAabb& other, hkAabb& smallestNonHitAabbInOut) const {
        hkVector4Comparison mincomp = m_min.lessEqual(other.m_max);
        hkVector4Comparison maxcomp = other.m_min.lessEqual(m_max);

        hkVector4f newMax;
        newMax.setMin(smallestNonHitAabbInOut.m_max, other.m_min);
        hkVector4f newMin;
        newMin.setMax(smallestNonHitAabbInOut.m_min, other.m_max);

        smallestNonHitAabbInOut.m_min.setSelect(mincomp, smallestNonHitAabbInOut.m_min, newMin);
        smallestNonHitAabbInOut.m_max.setSelect(maxcomp, smallestNonHitAabbInOut.m_max, newMax);
        return 1;
    }
};

struct HeapAlloc {
};

template <typename T, typename Allocator>
struct Array {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

class hknpCollisionFilter;
struct hknpCollisionQuery {
    const hknpCollisionFilter* m_filter;
    unsigned char m_filterData[16];
    unsigned char m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery {
    hkAabb m_aabb;
};

class hknpBody;
class hknpShape;
class hkTransformf;
struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    unsigned int m_shapeKeyPathKey;
    int m_shapeKeyPathSize;
    const hkTransformf* m_shapeToWorld;
};

struct hknpQueryFilterData {
    unsigned int m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

struct hknpHeightFieldShape {
    unsigned char m_compositeShape[0x60];
    hkAabb m_aabb;                   // +0x60
    hkVector4f m_floatToIntScale;    // +0x80
    hkVector4f m_intToFloatScale;    // +0x90

    void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                       const hknpShapeQueryInfo* queryShapeInfo, const hknpQueryFilterData* targetShapeFilterData,
                       const hknpShapeQueryInfo* targetShapeInfo,
                       Array<unsigned int, HeapAlloc>* hits, hkAabb* nmpInOut) const;
};

typedef Array<unsigned int, HeapAlloc> hknpShapeKeyArray;

// Ascends the height-field quad tree for one integer AABB; the templated
// variant that maintains a smallest-non-hit AABB takes it as the last argument.
void hknpHeightFieldShape_queryAabb_hknpCollisionQueryCollector_1(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                   const hknpShapeQueryInfo* queryShapeInfo, const hkAabb* intAabb,
                   const hknpHeightFieldShape* heightField, const hknpShapeQueryInfo* targetShapeInfo,
                   const hknpQueryFilterData* targetShapeFilterData, hknpShapeKeyArray* hits,
                   hkAabb* smallestNonHitAabb);
void hknpHeightFieldShape_queryAabb_hknpCollisionQueryCollector_0(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                   const hknpShapeQueryInfo* queryShapeInfo, const hkAabb* intAabb,
                   const hknpHeightFieldShape* heightField, const hknpShapeQueryInfo* targetShapeInfo,
                   const hknpQueryFilterData* targetShapeFilterData, hknpShapeKeyArray* hits,
                   hkAabb* smallestNonHitAabb);

// Height-field AABB query: rejects a query box that misses the shape, otherwise
// converts the overlap box to the shape's integer grid and descends the tree.
// Real name: Shape::queryAabbImpl  // src: PC_PDB_2019 0x1414e6090
void hknpHeightFieldShape_queryAabbImpl_hknpCollisionQueryCollector(const hknpHeightFieldShape* heightFieldThis,hknpCollisionQueryContext* queryContext,
                                         const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                                         const hknpQueryFilterData& targetShapeFilterData,
                                         const hknpShapeQueryInfo& targetShapeInfo,
                                         hknpShapeKeyArray* collector, hkAabb* nmpInOut) {
    const hknpHeightFieldShape* heightField = heightFieldThis;
    hkAabb intersectAabb;
    intersectAabb.setIntersection(heightField->m_aabb, query.m_aabb);
    if (intersectAabb.isEmpty()) {
        if (nmpInOut != nullptr) {
            // No overlap: shrink the caller's search box so that a repeat
            // query of it cannot hit the shape either.
            query.m_aabb.overlapsUpdateSmallestNonExtraHitAabb(heightField->m_aabb, *nmpInOut);
        }
        return;
    }

    hkAabb intAabb;
    intAabb.m_min.setMul(heightField->m_floatToIntScale, intersectAabb.m_min);
    intAabb.m_max.setMul(heightField->m_floatToIntScale, intersectAabb.m_max);
    if (nmpInOut != nullptr) {
        hkAabb nmp;
        nmp.m_min.setMul(heightField->m_floatToIntScale, nmpInOut->m_min);
        nmp.m_max.setMul(heightField->m_floatToIntScale, nmpInOut->m_max);
        hknpHeightFieldShape_queryAabb_hknpCollisionQueryCollector_1(queryContext, &query, &queryShapeInfo, &intAabb, heightField, &targetShapeInfo,
                      &targetShapeFilterData, collector, &nmp);
        nmpInOut->m_min.setMul(heightField->m_intToFloatScale, nmp.m_min);
        nmpInOut->m_max.setMul(heightField->m_intToFloatScale, nmp.m_max);
    } else {
        hknpHeightFieldShape_queryAabb_hknpCollisionQueryCollector_0(queryContext, &query, &queryShapeInfo, &intAabb, heightField, &targetShapeInfo,
                      &targetShapeFilterData, collector, nullptr);
    }
}
}   // namespace ns_hknpHeightFieldShape_queryAabbImpl_hknpCollisionQueryCollector

// @f4 0x1414e6ac0  Havok/physics/internal/collide/shape/composite/heightfield/hknpheightfieldshapequeries.cxx:310
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpHeightFieldShape_castShapeImpl {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2

struct hknpCollisionQueryContext;
struct hknpQueryFilterData;
namespace hknpShapeType {
enum Enum : int;
}

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject {
  public:
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf &, hkAabb &) const;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

struct hknpShapeCastQuery {
    char m_filterData[0x20];
    const hknpShape *m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy, m_startTolerance, m_hitTolerance;
};

class hknpBody;
class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    hkUint32 m_shapeKey, m_numShapeKeyBits;
    const hkTransformf *m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    float m_shapeConvexRadius;
    unsigned m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
};

class hknpCollisionQueryCollector {
  public:
    void *m_vtable;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpHeightFieldShape : public hknpShape {
  public:
    char m_compositeData[0x60 - sizeof(hknpShape)];
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;

    static void castShapeImpl(hknpCollisionQueryContext *, const hknpShapeCastQuery &,
                              const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &,
                              const hknpShapeQueryInfo &, bool, hknpCollisionQueryCollector *,
                              hknpCollisionQueryCollector *);
};

static inline void setTransformWithScale(hkTransformf &result, const hkTransformf &base,
                                   const hknpShapeQueryInfo &info) {
    result.getColumn(0).setMul(info.m_shapeScale.getComponent<0>(), base.getColumn(0));
    result.getColumn(1).setMul(info.m_shapeScale.getComponent<1>(), base.getColumn(1));
    result.getColumn(2).setMul(info.m_shapeScale.getComponent<2>(), base.getColumn(2));
    result.getColumn(3).setAdd(base.getColumn(3), info.m_shapeScaleOffset);
}

static __forceinline void setCastRay(hkcdRay &ray, hkVector4f &halfExtents, const hkAabb &bounds,
                                     const hkVector4f &origin, const hkVector4f &direction,
                                     const hkSimdFloat32 &fraction) {
    hkVector4f dir;
    dir.setXYZ_W(direction, fraction);
    dir.zeroIfTrue(dir.equalZero());
    hkVector4f &inverse = halfExtents;
    inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
    inverse.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_direction = dir;
    ray.m_origin = origin;
    ray.m_invDirection = inverse;
    bounds.getHalfExtents(halfExtents);
}

extern void
hknpHeightFieldShape_castShape_0(struct hknpCollisionQueryContext *queryContext, struct hknpShapeCastQuery const *query,
              struct hknpShapeQueryInfo const *queryShapeInfo, struct hkcdRay const &rayInTargetSpace,
              class hkVector4f const &rayHalfExtentsInTargetSpace, struct hkcdRay const &ray,
              class hkVector4f const &rayHalfExtents, class hknpHeightFieldShape const *targetShape,
              struct hknpQueryFilterData const *targetShapeFilterData,
              struct hknpShapeQueryInfo const *targetShapeInfo, class hkTransformf const &queryToTarget,
              class hkTransformf const &targetToWorld, bool queryAndTargetSwapped,
              class hknpCollisionQueryCollector *collector,
              class hknpCollisionQueryCollector *startCollector);
extern void
hknpHeightFieldShape_castShape_1(struct hknpCollisionQueryContext *queryContext, struct hknpShapeCastQuery const *query,
              struct hknpShapeQueryInfo const *queryShapeInfo, struct hkcdRay const &rayInTargetSpace,
              class hkVector4f const &rayHalfExtentsInTargetSpace, struct hkcdRay const &ray,
              class hkVector4f const &rayHalfExtents, class hknpHeightFieldShape const *targetShape,
              struct hknpQueryFilterData const *targetShapeFilterData,
              struct hknpShapeQueryInfo const *targetShapeInfo, class hkTransformf const &queryToTarget,
              class hkTransformf const &targetToWorld, bool queryAndTargetSwapped,
              class hknpCollisionQueryCollector *collector,
              class hknpCollisionQueryCollector *startCollector);

// src: PC_PDB_2019 0x1414e6ac0
void hknpHeightFieldShape::castShapeImpl(
    hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
    const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
    bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector,
    hknpCollisionQueryCollector *startCollector) {
    const hknpHeightFieldShape *heightField = static_cast<const hknpHeightFieldShape *>(targetShape);
    hkcdRay rayInTargetSpace;
    hkVector4f rayHalfExtentsInTargetSpace;
    hkTransformf queryToTarget;
    queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);
    hkSimdFloat32 aabbExpansion;
    aabbExpansion.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(),
                         hkSimdFloat32::fromFloat(query.m_startTolerance));
    hkAabb intAabb;
    {
        hkTransformf queryToTargetWithScale;
        setTransformWithScale(queryToTargetWithScale, queryToTarget, queryShapeInfo);
        hkAabb localQueryAabb;
        query.m_shape->calcAabb(queryToTargetWithScale, localQueryAabb);
        localQueryAabb.expandBy(aabbExpansion);
        intAabb.m_min.setMul(localQueryAabb.m_min, heightField->m_floatToIntScale);
        intAabb.m_max.setMul(localQueryAabb.m_max, heightField->m_floatToIntScale);
    }
    hkVector4f origin, direction;
    intAabb.getCenter(origin);
    direction.setMul(query.m_ray.m_direction, heightField->m_floatToIntScale);
    setCastRay(rayInTargetSpace, rayHalfExtentsInTargetSpace, intAabb, origin, direction,
               collector->m_earlyOutThreshold);

    hkVector4f gridOrigin = rayInTargetSpace.m_origin;
    hkVector4f gridHalfExtents = rayHalfExtentsInTargetSpace;
    hkVector4f gridDirection = rayInTargetSpace.m_direction;
    if (!targetShapeInfo.m_shapeIsScaled) {
        hknpHeightFieldShape_castShape_0(queryContext, &query, &queryShapeInfo, rayInTargetSpace,
                      rayHalfExtentsInTargetSpace, rayInTargetSpace, rayHalfExtentsInTargetSpace,
                      heightField, &targetShapeFilterData, &targetShapeInfo, queryToTarget,
                      *targetShapeInfo.m_shapeToWorld, queryAndTargetSwapped, collector, startCollector);
    } else {
        hkVector4f invScale;
        hkTransformf queryToWorldWithScale, targetToWorldWithScale;
        setTransformWithScale(queryToWorldWithScale, *queryShapeInfo.m_shapeToWorld, queryShapeInfo);
        setTransformWithScale(targetToWorldWithScale, *targetShapeInfo.m_shapeToWorld, targetShapeInfo);
        hkVector4f queryAabbHalfExtentsWs;
        hkcdRay rayInWorldSpace;
        hkAabb queryAabbWs;
        query.m_shape->calcAabb(queryToWorldWithScale, queryAabbWs);
        queryAabbWs.expandBy(aabbExpansion);
        hkVector4f rayStartWs, rayDirectionWs;
        queryAabbWs.getCenter(rayStartWs);
        rayDirectionWs._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(),
                                      query.m_ray.m_direction);
        setCastRay(rayInWorldSpace, queryAabbHalfExtentsWs, queryAabbWs, rayStartWs, rayDirectionWs,
                   collector->m_earlyOutThreshold);

        hkVector4f scale;
        scale.m_quad = targetShapeInfo.m_shapeScale.m_quad;
        gridOrigin.sub(targetShapeInfo.m_shapeScaleOffset);
        invScale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(scale);
        rayInTargetSpace.m_direction.m_quad = _mm_mul_ps(invScale.m_quad, gridDirection.m_quad);
        hkVector4f scaledOrigin = gridOrigin;
        scaledOrigin.mul(invScale);
        hkVector4f scaledHalfExtents = gridHalfExtents;
        scaledHalfExtents.mul(invScale);
        rayInTargetSpace.m_origin = scaledOrigin;
        rayHalfExtentsInTargetSpace = scaledHalfExtents;
        hknpHeightFieldShape_castShape_1(queryContext, &query, &queryShapeInfo, rayInTargetSpace,
                      rayHalfExtentsInTargetSpace, rayInWorldSpace, queryAabbHalfExtentsWs, heightField,
                      &targetShapeFilterData, &targetShapeInfo, queryToTarget, targetToWorldWithScale,
                      queryAndTargetSwapped, collector, startCollector);
    }
}
}   // namespace ns_hknpHeightFieldShape_castShapeImpl
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414e7050  Havok/physics/internal/collide/shape/composite/heightfield/hknpheightfieldshapequeries.cxx:754
namespace ns_hknpHeightFieldShape_getClosestPointsImpl {
extern const hkSimdFloat32 g_vectorfConstants_18_m128_f32_0;

struct hknpBody;
struct hknpCollisionQueryContext;
struct hknpShapeType { enum Enum : int; };
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpShapeKeyMask;

class hknpShape : public hkReferencedObject
{
public:
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& bounds) const;
};

struct hknpQueryFilterData
{
    hkUint16 m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpCollisionQuery
{
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<hkReal> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_numBits;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<hkReal> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline void setTransformWithScale(const hkTransformf& transform, hkTransformf& scaledTransform) const
    {
        scaledTransform.getRotation().getColumn<0>().setMul(m_shapeScale.getComponent<0>(), transform.getColumn<0>());
        scaledTransform.getRotation().getColumn<1>().setMul(m_shapeScale.getComponent<1>(), transform.getColumn<1>());
        scaledTransform.getRotation().getColumn<2>().setMul(m_shapeScale.getComponent<2>(), transform.getColumn<2>());
        scaledTransform.getTranslation().setAdd(transform.getTranslation(), m_shapeScaleOffset);
    }
};

class hknpHeightFieldShape
{
public:
    static void getClosestPointsImpl(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpHeightFieldShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);
};

void hknpHeightFieldShape_getClosestPoints_0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
    const hkVector4f&, const hkVector4f&, const hknpHeightFieldShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpHeightFieldShape_getClosestPoints_1(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
    const hkVector4f&, const hkVector4f&, const hknpHeightFieldShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);

// src: PC_PDB_2019 0x1414e7050
void hknpHeightFieldShape::getClosestPointsImpl(hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpHeightFieldShape* targetShape, const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    if (!targetShapeInfo.m_shapeIsScaled)
    {
        hkTransformf queryToTargetWithScale;
        queryShapeInfo.setTransformWithScale(queryToTarget, queryToTargetWithScale);
        hkAabb localQueryAabb;
        query.m_shape->calcAabb(queryToTargetWithScale, localQueryAabb);
        hkVector4f localQueryAabbHalfExtents;
        hkVector4f localQueryAabbCenter;
        localQueryAabbCenter.setAdd(localQueryAabb.m_min, localQueryAabb.m_max);
        localQueryAabbCenter.mul(g_vectorfConstants_18_m128_f32_0);
        localQueryAabbHalfExtents.setSub(localQueryAabb.m_max, localQueryAabb.m_min);
        localQueryAabbHalfExtents.mul(g_vectorfConstants_18_m128_f32_0);
        hknpHeightFieldShape_getClosestPoints_0(queryContext, query, queryShapeInfo, localQueryAabbCenter, localQueryAabbHalfExtents,
            targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
    else
    {
        hkTransformf queryToWorldWithScale;
        queryShapeInfo.setTransformWithScale(*queryShapeInfo.m_shapeToWorld, queryToWorldWithScale);
        hkAabb queryAabbWs;
        query.m_shape->calcAabb(queryToWorldWithScale, queryAabbWs);
        hkVector4f queryAabbCenterWs;
        queryAabbCenterWs.setAdd(queryAabbWs.m_max, queryAabbWs.m_min);
        queryAabbCenterWs.mul(g_vectorfConstants_18_m128_f32_0);
        hkVector4f queryAabbHalfExtentsWs;
        queryAabbHalfExtentsWs.setSub(queryAabbWs.m_max, queryAabbWs.m_min);
        queryAabbHalfExtentsWs.mul(g_vectorfConstants_18_m128_f32_0);
        hknpHeightFieldShape_getClosestPoints_1(queryContext, query, queryShapeInfo, queryAabbCenterWs, queryAabbHalfExtentsWs,
            targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpHeightFieldShape_getClosestPointsImpl

// @f4 0x1414e7410  Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape.cpp:775
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate {
#define g_vectorfConstants g_vectorfConstants_2

class hknpHeightFieldShape {
public:
    char compositeShape[96];
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    unsigned calcClosestDistanceSquaredLowerEstimate(const hkAabb &, const hkSimdFloat32 &, hkSimdFloat32 *__restrict) const;
};
extern unsigned hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_0(const hknpHeightFieldShape *, const hkTransformf &, const hkAabb &, int,
    const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, hkSimdFloat32 *);

// src: PC_PDB_2019 0x1414e7410
unsigned hknpHeightFieldShape::calcClosestDistanceSquaredLowerEstimate(
    const hkAabb &queryAabb,
    const hkSimdFloat32 &maxSquaredDist, hkSimdFloat32 *__restrict distSquaredOut) const {
    hkVector4f queryCenter, queryHalfExtents;
    queryAabb.getHalfExtents(queryHalfExtents);
    queryAabb.getCenter(queryCenter);

    hkSimdFloat32 y = queryCenter.getComponent<1>();
    hkSimdFloat32 lo = m_aabb.m_min.getComponent<1>();
    hkSimdFloat32 half = queryHalfExtents.getComponent<1>();
    hkSimdFloat32 hi = m_aabb.m_max.getComponent<1>();
    hkSimdFloat32 proj;
    proj.setMin(hi + half, y);
    proj.setMax(lo - half, proj);
    hkSimdFloat32 dist;
    dist.setAbs(y - proj);
    hkSimdFloat32 distSq = dist * dist;
    if (distSq > maxSquaredDist)
        return 0;

    hkSimdFloat32 hfHeight = hi - lo;
    dist.add(hfHeight);
    dist.mul(dist);
    dist.sub(distSq);
    hkSimdFloat32 expand = dist.sqrt();

    hkVector4f queryMin, queryMax;
    queryMin.load<4>(&queryAabb.m_min(0));
    queryMax.load<4>(&queryAabb.m_max(0));
    hkAabb intersectAabb, intAabb;
    intersectAabb.m_min.setMax(m_aabb.m_min, queryMin);
    intersectAabb.m_min.setMin(m_aabb.m_max, intersectAabb.m_min);
    intersectAabb.m_max.setMax(m_aabb.m_min, queryMax);
    intersectAabb.m_max.setMin(m_aabb.m_max, intersectAabb.m_max);
    intersectAabb.expandBy(expand);
    intAabb.m_min.setMul(m_floatToIntScale, intersectAabb.m_min);
    intAabb.m_max.setMul(m_floatToIntScale, intersectAabb.m_max);

    hkVector4f intDist;
    intDist.setSub(intAabb.m_max, intAabb.m_min);
    hkSimdFloat32 maxXZdist;
    maxXZdist.setMax(intDist.getComponent<0>(), intDist.getComponent<2>());
    const int level = 32 - hkMath::countLeadingZeros(
        hkUint32(_mm_cvtsi128_si32(_mm_cvttps_epi32(maxXZdist.m_real)) + 1));
    return hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_0(this, hkTransformf::getIdentity(), intAabb, level,
                         queryCenter, queryHalfExtents, maxSquaredDist, distSquaredOut);
}
}   // namespace ns_hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414e7600  Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape.cpp:831
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

namespace hkAabbUtil {
void calcAabb(const hkTransformf &, const hkAabb &, hkAabb &);
}
class hknpHeightFieldShape {
public:
    char compositeShape[96];
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    unsigned calcClosestDistanceSquaredLowerEstimateWithScale(const hkTransformf &, const hkTransformf &,
        const hkAabb &, const hkSimdFloat32 &, hkSimdFloat32 *__restrict) const;
};
extern unsigned hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_1(const hknpHeightFieldShape *, const hkTransformf &, const hkAabb &, int,
    const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, hkSimdFloat32 *);

// src: PC_PDB_2019 0x1414e7600
unsigned hknpHeightFieldShape::calcClosestDistanceSquaredLowerEstimateWithScale(
    const hkTransformf &heightfieldToWorld, const hkTransformf &worldToHeightfield, const hkAabb &queryAabbWs,
    const hkSimdFloat32 &maxSquaredDist, hkSimdFloat32 *__restrict distSquaredOut) const {
    hkVector4f centerWs, halfExtentsWs;
    hkVector4f center, halfExtents;
    queryAabbWs.getHalfExtents(halfExtents);
    queryAabbWs.getCenter(center);
    centerWs = center;
    halfExtentsWs = halfExtents;
    hkAabb heightfieldAabbWs;
    hkAabbUtil::calcAabb(heightfieldToWorld, m_aabb, heightfieldAabbWs);
    hkSimdFloat32 y = center.getComponent<1>();
    hkSimdFloat32 lo = heightfieldAabbWs.m_min.getComponent<1>();
    hkSimdFloat32 hi = heightfieldAabbWs.m_max.getComponent<1>();
    hkSimdFloat32 half = halfExtents.getComponent<1>();
    hkSimdFloat32 proj;
    proj.setMin(hi + half, y);
    proj.setMax(lo - half, proj);
    hkSimdFloat32 dist;
    dist.setAbs(y - proj);
    hkSimdFloat32 distSq = dist * dist;
    if (distSq > maxSquaredDist)
        return 0;
    hkSimdFloat32 hfHeight = hi - lo;
    dist.add(hfHeight);
    dist.mul(dist);
    dist.sub(distSq);
    hkSimdFloat32 expand = dist.sqrt();
    hkAabb intersectAabbWs, intersectAabb, intAabb;
    intersectAabbWs.m_min.setMax(heightfieldAabbWs.m_min, queryAabbWs.m_min);
    intersectAabbWs.m_min.setMin(heightfieldAabbWs.m_max, intersectAabbWs.m_min);
    intersectAabbWs.m_max.setMax(heightfieldAabbWs.m_min, queryAabbWs.m_max);
    intersectAabbWs.m_max.setMin(heightfieldAabbWs.m_max, intersectAabbWs.m_max);
    intersectAabbWs.expandBy(expand);
    hkAabbUtil::calcAabb(worldToHeightfield, intersectAabbWs, intersectAabb);
    intAabb.m_min.setMul(m_floatToIntScale, intersectAabb.m_min);
    intAabb.m_max.setMul(m_floatToIntScale, intersectAabb.m_max);
    hkVector4f intDist;
    intDist.setSub(intAabb.m_max, intAabb.m_min);
    hkSimdFloat32 maxXZdist;
    maxXZdist.setMax(intDist.getComponent<0>(), intDist.getComponent<2>());
    const int level = 32 - hkMath::countLeadingZeros(hkUint32(_mm_cvtsi128_si32(_mm_cvttps_epi32(maxXZdist.m_real)) + 1));
    return hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_1(this, heightfieldToWorld, intAabb, level, centerWs, halfExtentsWs, maxSquaredDist, distSquaredOut);
}
}   // namespace ns_hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1414e7880  Havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshapeutils.inl:136
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHeightFieldShapeUtils_descendQuadTreeWithRay {
// src: rebuilt from the listing, PDB line map and PDB layouts (hknpheightfieldshapeutils.inl is not in the SDK tree); aabb.getCenter follows Havok 2014 SDK Common/Base/Types/Geometry/Aabb/hkAabb.inl:125-129; the inlined bundle ray/AABB test follows Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:124-170
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif


namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement
{
	hkAabb m_aabb;   // 0x0
	int m_level;   // 0x20
	int m_x;   // 0x24
	int m_z;   // 0x28
	float m_minSquaredDist;   // 0x2c
};

void descendQuadTreeWithRay(QuadTreeWalkerStackElement* stack, int* stackSize, const hkAabb& aabb, const hkVector4f& minY, const hkVector4f& maxY, int x, int z, int nextlevel, const hkcdRay& ray, int rotOffset, const hkSimdFloat32& earlyOutHitFraction, const hkVector4fComparison& mask0, const hkVector4fComparison& mask1, const hkVector4fComparison& mask2, const hkVector4fComparison& mask3)
{
	(*stackSize)--;

	hkVector4f center;
	aabb.getCenter(center);

	hkAabb aabb0;
	aabb0.m_min.setSelect(mask0, center, aabb.m_min);
	aabb0.m_max.setSelect(mask0, aabb.m_max, center);
	aabb0.m_min.setComponent<1>(minY.getComponent<0>());
	aabb0.m_max.setComponent<1>(maxY.getComponent<0>());

	hkAabb aabb1;
	aabb1.m_min.setSelect(mask1, center, aabb.m_min);
	aabb1.m_max.setSelect(mask1, aabb.m_max, center);
	aabb1.m_min.setComponent<1>(minY.getComponent<1>());
	aabb1.m_max.setComponent<1>(maxY.getComponent<1>());

	hkAabb aabb2;
	aabb2.m_min.setSelect(mask2, center, aabb.m_min);
	aabb2.m_max.setSelect(mask2, aabb.m_max, center);
	aabb2.m_min.setComponent<1>(minY.getComponent<2>());
	aabb2.m_max.setComponent<1>(maxY.getComponent<2>());

	hkAabb aabb3;
	aabb3.m_min.setSelect(mask3, center, aabb.m_min);
	aabb3.m_max.setSelect(mask3, aabb.m_max, center);
	aabb3.m_min.setComponent<1>(minY.getComponent<3>());
	aabb3.m_max.setComponent<1>(maxY.getComponent<3>());

	int hits;
	{
		// hkcdIntersectRayBundleAabb(ray, aabb0, aabb1, aabb2, aabb3, earlyOutHitFraction)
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

		hkVector4f dNear0; dNear0.setMin(dNearTemp0, dFarTemp0);
		hkVector4f dFar0;  dFar0.setMax(dNearTemp0, dFarTemp0);
		hkVector4f dNear1; dNear1.setMin(dNearTemp1, dFarTemp1);
		hkVector4f dFar1;  dFar1.setMax(dNearTemp1, dFarTemp1);
		hkVector4f dNear2; dNear2.setMin(dNearTemp2, dFarTemp2);
		hkVector4f dFar2;  dFar2.setMax(dNearTemp2, dFarTemp2);
		hkVector4f dNear3; dNear3.setMin(dNearTemp3, dFarTemp3);
		hkVector4f dFar3;  dFar3.setMax(dNearTemp3, dFarTemp3);

		_MM_TRANSPOSE4_PS(dNear0.m_quad, dNear1.m_quad, dNear2.m_quad, dNear3.m_quad);
		_MM_TRANSPOSE4_PS(dFar0.m_quad, dFar1.m_quad, dFar2.m_quad, dFar3.m_quad);

		hkVector4f fraction; fraction.setAll(earlyOutHitFraction);

		dNear0.setMax(dNear0, dNear1);
		dNear2.setMax(dNear2, hkVector4f::getZero());

		dFar0.setMin(dFar0, dFar1);
		dFar2.setMin(dFar2, fraction);

		dNear0.setMax(dNear0, dNear2);
		dFar0.setMin(dFar0, dFar2);

		hkVector4fComparison nearLtFar = dNear0.lessEqual(dFar0);
		hits = nearLtFar.getMask();
	}

	if (hits & 4)
	{
		QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
		newElement.m_level = nextlevel;
		newElement.m_x = x * 2 + (((rotOffset - 1) >> 1) & 1);
		newElement.m_z = z * 2 + (((rotOffset - 2) >> 1) & 1);
		newElement.m_aabb = aabb2;
	}
	if (hits & 2)
	{
		QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
		newElement.m_level = nextlevel;
		newElement.m_x = x * 2 + (((rotOffset - 2) >> 1) & 1);
		newElement.m_z = z * 2 + (((rotOffset + 1) >> 1) & 1);
		newElement.m_aabb = aabb1;
	}
	else if (hits & 8)
	{
		QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
		newElement.m_level = nextlevel;
		newElement.m_x = x * 2 + ((rotOffset >> 1) & 1);
		newElement.m_z = z * 2 + (((rotOffset - 1) >> 1) & 1);
		newElement.m_aabb = aabb3;
	}
	if (hits & 1)
	{
		QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
		newElement.m_level = nextlevel;
		newElement.m_x = x * 2 + (((rotOffset + 1) >> 1) & 1);
		newElement.m_z = z * 2 + ((rotOffset >> 1) & 1);
		newElement.m_aabb = aabb0;
	}
}
}
}   // namespace ns_hknpHeightFieldShapeUtils_descendQuadTreeWithRay
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414e7d50  Havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshapeutils.inl:42
namespace ns_hknpHeightFieldShapeUtils_fillQueryResult {
// Havok height-field shape query result assembly.
// Types and field names from the 1.10.155 PDB.

struct hkVector4f {
    __m128 m_quad;
};

struct hkRotationf {
    hkVector4f m_col[3];
};

struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

struct hkSimdFloat32 {
    __m128 m_real;

    float getReal() const {
        return _mm_cvtss_f32(m_real);
    }
};

struct hknpBodyId {
    unsigned int m_value;

    hknpBodyId() {}
    hknpBodyId(unsigned int value) : m_value(value) {}
    hknpBodyId(const hknpBodyId& other) : m_value(other.m_value) {}
    hknpBodyId& operator=(const hknpBodyId& other) {
        m_value = other.m_value;
        return *this;
    }
};

struct hknpMaterialId {
    unsigned __int16 m_value;
};

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

class hknpShape;
struct hknpBody {
    hkTransformf m_transform;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    unsigned __int64 m_aabb[2];
    hknpBodyId m_id;
};

struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    unsigned int m_shapeKeyPathKey;
    int m_shapeKeyPathSize;
    const hkTransformf* m_shapeToWorld;
};

class hknpCollisionFilter;
struct hknpCollisionQuery {
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    unsigned __int8 m_levelOfDetail;
};

struct hknpRayCastQuery : hknpCollisionQuery {
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        unsigned int m_shapeKey;
        unsigned int m_shapeCollisionFilterInfo;
        unsigned __int64 m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    unsigned int m_hitResult;
};

// src: PDB 1.10.155
void hkVector4f_setTransformedPos_hkTransformf(hkVector4f* out, const hkTransformf* transform, const hkVector4f* position);  // hkVector4f::setTransformedPos
void hkVector4f_setRotatedDir_hkMatrix3f(hkVector4f* out, const hkRotationf* rotation, const hkVector4f* direction);  // hkVector4f::setRotatedDir

// Fills one collision query result from the shape query data.
// Real name: hknpHeightFieldShapeUtils::fillQueryResult  // src: PC_PDB_2019 0x1414e7d50
void hknpHeightFieldShapeUtils_fillQueryResult(hknpCollisionResult* resultOut, int queryType, const hkVector4f& pos,
                   const hkVector4f& normal, const hknpRayCastQuery& ray,
                   const hknpShapeQueryInfo& shapeInfo, const hkSimdFloat32& hitFraction,
                   unsigned int shapeKey, int bitsPerKey, const hknpQueryFilterData& shapeFilterData,
                   unsigned int hitResult) {
    resultOut->m_queryType = queryType;
    hkVector4f_setTransformedPos_hkTransformf(&resultOut->m_position, shapeInfo.m_shapeToWorld, &pos);
    hkVector4f_setRotatedDir_hkMatrix3f(&resultOut->m_normal, &shapeInfo.m_shapeToWorld->m_rotation, &normal);
    resultOut->m_fraction = hitFraction.getReal();
    resultOut->m_queryBodyInfo.m_shapeMaterialId = ray.m_filterData.m_materialId;
    resultOut->m_queryBodyInfo.m_shapeCollisionFilterInfo = ray.m_filterData.m_collisionFilterInfo;
    resultOut->m_queryBodyInfo.m_shapeUserData = ray.m_filterData.m_userData;
    resultOut->m_hitBodyInfo.m_bodyId = shapeInfo.m_body ? shapeInfo.m_body->m_id : hknpBodyId(0x7FFFFFFF);
    resultOut->m_hitBodyInfo.m_shapeKey = shapeKey;
    resultOut->m_hitBodyInfo.m_shapeMaterialId = shapeFilterData.m_materialId;
    resultOut->m_hitBodyInfo.m_shapeCollisionFilterInfo = shapeFilterData.m_collisionFilterInfo;
    resultOut->m_hitBodyInfo.m_shapeUserData = shapeFilterData.m_userData;
    resultOut->m_hitResult = hitResult;
}
}   // namespace ns_hknpHeightFieldShapeUtils_fillQueryResult

// @f4 0x1414e7e20  Havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshapeutils.inl:65
namespace ns_hknpHeightFieldShapeUtils_rayCastFindStartCell {
namespace hknpHeightFieldShapeUtils
{
struct RayCastStartCell
{
    hkVector4f m_min;
    hkVector4f m_max;
    int m_level;
    int m_x;
    int m_z;
};

// src: PC_PDB_2019 0x1414e7e20
void rayCastFindStartCell(RayCastStartCell& startOut, hkVector4fParameter from,
                          hkVector4fParameter to, int sizeX, int sizeZ,
                          hkFloat32 minHeight, hkFloat32 maxHeight)
{
    const hkQuadFloat32Union& fromCoords = reinterpret_cast<const hkQuadFloat32Union&>(from.m_quad);
    const hkQuadFloat32Union& toCoords = reinterpret_cast<const hkQuadFloat32Union&>(to.m_quad);

    const int fromX = static_cast<int>(fromCoords.r[0]);
    const int maxX = sizeX - 1;
    const int x1 = hkMath::clamp(fromX, 0, maxX);
    const int fromZ = static_cast<int>(fromCoords.r[2]);
    const int maxZ = sizeZ - 1;
    const int z1 = hkMath::clamp(fromZ, 0, maxZ);
    const int x2 = hkMath::clamp(static_cast<int>(toCoords.r[0]), 0, maxX);
    const int z2 = hkMath::clamp(static_cast<int>(toCoords.r[2]), 0, maxZ);

    const hkUint32 leadingEqualBitsX = hkMath::countLeadingZeros(hkUint32(x1 ^ x2));
    const hkUint32 leadingEqualBitsZ = hkMath::countLeadingZeros(hkUint32(z1 ^ z2));
    const int level = 32 - hkMath::min2(leadingEqualBitsX, leadingEqualBitsZ);
    const int x = x1 >> level;
    const int z = z1 >> level;
    const int gridSize = 1 << level;

    startOut.m_level = level;
    startOut.m_x = x;
    startOut.m_z = z;
    startOut.m_min.set(static_cast<hkFloat32>(gridSize * x), minHeight,
                       static_cast<hkFloat32>(gridSize * z));
    startOut.m_max.set(static_cast<hkFloat32>(gridSize * (x + 1)), maxHeight,
                       static_cast<hkFloat32>(gridSize * (z + 1)));
}
}
}   // namespace ns_hknpHeightFieldShapeUtils_rayCastFindStartCell

// @f4 0x1414e8050  Havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshapeutils.inl:87
namespace ns_hknpHeightFieldShapeUtils_createRotationMasks {
struct hkVector4f { __m128 m_quad; };
struct hkVector4fComparison { __m128 m_mask; };

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
};

extern const unsigned int hkVector4fComparison_maskToComparison_hknpHeightFieldShape[];

inline void set(hkVector4fComparison& c, int mask)
{
    c.m_mask = *(const __m128*)&hkVector4fComparison_maskToComparison_hknpHeightFieldShape[mask << 2];
}

// src: PC_PDB_2019 0x1414e8050
void createRotationMasks(const hkcdRay& ray, int& rotOffsetOut, hkVector4fComparison& mask0Out,
                         hkVector4fComparison& mask1Out, hkVector4fComparison& mask2Out,
                         hkVector4fComparison& mask3Out)
{
    int minMasks[4] = { 0, 1, 5, 4 };
    int signs = _mm_movemask_ps(_mm_cmplt_ps(ray.m_direction.m_quad, _mm_setzero_ps())) & 5;
    rotOffsetOut = 0;
    switch (signs)
    {
    case 1: rotOffsetOut = 1; break;
    case 5: rotOffsetOut = 2; break;
    case 4: rotOffsetOut = 3; break;
    case 0: rotOffsetOut = 0; break;
    }
    set(mask0Out, minMasks[rotOffsetOut]);
    set(mask1Out, minMasks[(rotOffsetOut + 1) & 3]);
    set(mask2Out, minMasks[(rotOffsetOut - 2) & 3]);
    set(mask3Out, minMasks[(rotOffsetOut - 1) & 3]);
}
}   // namespace ns_hknpHeightFieldShapeUtils_createRotationMasks

// @f4 0x1414e8170  Havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshapeutils.inl:479
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHeightFieldShapeUtils_rayTriangleQuadCheckHelper {
// src: rebuilt from the listing, PDB line map and PDB layouts (hknpheightfieldshapeutils.inl is not in the SDK tree); the inlined ray/AABB test follows Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-32 and :59-75
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkcdRayCastResult
{
	enum Enum { NO_HIT = 0, BACK_FACE_HIT = 1 << 0, FRONT_FACE_HIT = 1 << 1, INSIDE_HIT = 1 << 2 };   // src: Havok 2014 SDK Geometry/Internal/Types/hkcdRay.h:111
	unsigned int m_value;   // 0x0
	hkcdRayCastResult(Enum e) { m_value = e; }
	explicit hkcdRayCastResult(int v) { m_value = (unsigned int)v; }   // src: hkcdRay.h:131-132
};
struct hkcdRay
{
	hkVector4f m_origin;   // 0x0
	hkVector4f m_direction;   // 0x10
	hkVector4f m_invDirection;   // 0x20
};
struct hkcdRayQueryFlags
{
	enum Enum {};
};

namespace hkcdRayCastTriangle {
	hkcdRayCastResult safeUsingDynamicTolerance(const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkFlags<hkcdRayQueryFlags::Enum, unsigned int> flags, hkSimdFloat32& fractionInOut, hkVector4f& nonUnitNormalOut);   // callee 0x1417b85c0
}

namespace hknpHeightFieldShapeUtils {
void rayTriangleQuadCheckHelper(const hkcdRay& ray, hkAabb& aabb, const hkVector4f& heights, const hkVector4fComparison& flipSelect, const hkVector4f& floatToIntScale, hkFlags<hkcdRayQueryFlags::Enum, unsigned int> flags, const hkSimdFloat32& earlyOutFraction, hkSimdFloat32* earlyOutHitFractionOut0, hkSimdFloat32* earlyOutHitFractionOut1, hkVector4f* normalOut0, hkcdRayCastResult* hit0, hkVector4f* normalOut1, hkcdRayCastResult* hit1)
{
	*hit0 = hkcdRayCastResult(hkcdRayCastResult::NO_HIT);
	*hit1 = hkcdRayCastResult(hkcdRayCastResult::NO_HIT);

	aabb.m_min.setComponent<1>(heights.horizontalMin<4>());
	aabb.m_max.setComponent<1>(heights.horizontalMax<4>());

	hkSimdFloat32 fraction = earlyOutFraction;
	{
		// hkcdIntersectRayAabb(ray, aabb, &fraction)
		hkAabb relAabb;
		relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
		relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
		hkVector4f dNearTemp; dNearTemp.setMul(relAabb.m_min, ray.m_invDirection);
		hkVector4f dFarTemp;  dFarTemp.setMul(relAabb.m_max, ray.m_invDirection);
		hkVector4f dNear; dNear.setMin(dNearTemp, dFarTemp);
		hkVector4f dFar;  dFar.setMax(dNearTemp, dFarTemp);
		hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
		hkSimdFloat32 farMin = dFar.horizontalMin<3>();
		nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
		farMin.setMin(farMin, fraction);
		if (!nearMax.isLessEqual(farMin))
		{
			return;
		}
	}

	hkVector4f c0 = aabb.m_min;
	c0.setComponent<1>(heights.getComponent<0>());
	hkVector4f c1 = aabb.m_min;
	c1.setComponent<1>(heights.getComponent<1>());
	c1.setComponent<0>(aabb.m_max.getComponent<0>());
	hkVector4f c2 = aabb.m_max;
	c2.setComponent<1>(heights.getComponent<3>());
	hkVector4f c3 = aabb.m_min;
	c3.setComponent<1>(heights.getComponent<2>());
	c3.setComponent<2>(aabb.m_max.getComponent<2>());

	hkVector4f cFlip;
	cFlip.setSelect(flipSelect, c2, c1);
	*earlyOutHitFractionOut0 = ray.m_direction.getComponent<3>();
	*earlyOutHitFractionOut1 = ray.m_direction.getComponent<3>();
	*hit0 = hkcdRayCastTriangle::safeUsingDynamicTolerance(ray, c0, c3, cFlip, flags, *earlyOutHitFractionOut0, *normalOut0);
	cFlip.setSelect(flipSelect, c0, c3);
	*hit1 = hkcdRayCastTriangle::safeUsingDynamicTolerance(ray, c2, c1, cFlip, flags, *earlyOutHitFractionOut1, *normalOut1);
}
}
}   // namespace ns_hknpHeightFieldShapeUtils_rayTriangleQuadCheckHelper
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414e83e0  Havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshapeutils.inl:585
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHeightFieldShapeUtils_evalQuadTriangles {
// src: rebuilt from the listing and PDB facts (hknpheightfieldshapeutils.inl is not in the SDK tree); the quad-triangle branch logic follows Havok 2013 SDK Physics2012/Collide/Shape/HeightField/SampledHeightField/hkpSampledHeightFieldShape.inl:166-99
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hknpHeightFieldShapeUtils {
hkVector4f evalQuadTriangles(const hkVector4f& fracPos, const hkVector4f& samp, const hkVector4fComparison& flipMask)
{
	hkVector4f permSamp;
	permSamp.setPermutation<hkVectorPermutation::ZWXY>(samp);

	hkVector4f flippedSamples;
	flippedSamples.setSelect(flipMask, samp, permSamp);

	hkVector4f oneMinusFrac;
	oneMinusFrac.setSub(hkVector4f::getConstant<HK_QUADREAL_1>(), fracPos);

	const hkSimdFloat32 u = fracPos.getComponent<0>();

	hkVector4f flippedFrac;
	flippedFrac.setSelect(flipMask, fracPos, oneMinusFrac);

	hkVector4fComparison cmp;
	cmp = u.greater(flippedFrac.getComponent<2>());

	hkVector4f c1;
	c1.set(flippedSamples.getComponent<1>() - flippedSamples.getComponent<0>(),
		flippedSamples.getComponent<3>() - flippedSamples.getComponent<1>(),
		hkSimdFloat32::getConstant<HK_QUADREAL_0>(),
		hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	hkVector4f c2;
	c2.set(flippedSamples.getComponent<3>() - flippedSamples.getComponent<2>(),
		flippedSamples.getComponent<2>() - flippedSamples.getComponent<0>(),
		hkSimdFloat32::getConstant<HK_QUADREAL_0>(),
		hkSimdFloat32::getConstant<HK_QUADREAL_0>());

	hkVector4f Ds;
	Ds.setSelect(cmp, c1, c2);

	const hkSimdFloat32 v = flippedFrac.getComponent<2>();
	hkSimdFloat32 dhdx = Ds.getComponent<0>();
	hkSimdFloat32 dhdz = Ds.getComponent<1>();
	hkSimdFloat32 height = flippedSamples.getComponent<0>() + u * dhdx + v * dhdz;
	dhdz.setSelect(flipMask, dhdz, -dhdz);

	Ds.set(dhdx, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), dhdz, height);
	return Ds;
}
}
}   // namespace ns_hknpHeightFieldShapeUtils_evalQuadTriangles
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414e9aa0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:450
namespace ns_hknpClosestPointFuncs_convexVsConvex_hknpHeightFieldShape {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    hkRefCountedProperties* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void init()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void hkDeallocateStack(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_38_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_3_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_33_m128_f32_0;
extern "C" const float real_3fb33333;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}

struct hknpCollisionQueryContext;

namespace anon {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x1414e9aa0
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexTargetShape = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexTargetShape->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexTargetShape->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_38_m128_f32_0);
        hkVector4f hi; hi.setXYZ_W(g_vectorfConstants_3_m128_f32_0, g_vectorfConstants_33_m128_f32_0);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f q0; q0.setSubMul(d0, e0, t.getComponent<0>());
            hkVector4f q1; q1.setSubMul(d1, e1, t.getComponent<1>());
            hkVector4f q2; q2.setSubMul(d2, e2, t.getComponent<2>());

            hkSimdFloat32 l1 = q1.dot<3>(q1);
            hkSimdFloat32 l0 = q0.dot<3>(q0);
            hkVector4f q01; q01.setSelect(l0.less(l1), q0, q1);
            hkSimdFloat32 lb = q01.dot<3>(q01);
            hkSimdFloat32 l2 = q2.dot<3>(q2);
            q01.setSelect(lb.less(l2), q01, q2);
            closest.m_quad = _mm_sub_ps((&p.m_quad)[0], q01.m_quad);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = real_3fb33333;
        input.m_coreCollisionTolerance.m_real = g_vectorfConstants_33_m128_f32_0.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.init();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        hkDeallocateStack(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        hkDeallocateStack(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon
}   // namespace ns_hknpClosestPointFuncs_convexVsConvex_hknpHeightFieldShape

// @f4 0x1414ea500  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:588
namespace ns_hknpClosestPointFuncs_externMeshVsShape_hknpHeightFieldShape {
class hknpCollisionQueryCollector;
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct hknpShapeKeyPath
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void appendSubKey(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// The query being run (0x38 bytes).
class hknpCollisionFilter;
class hknpShape;
class hknpBody;
struct hknpClosestPointsQuery
{
    hknpCollisionFilter* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    hknpBody* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
class hkTransformf;
class hknpShapeKeyMask;
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    hknpBody* unk00;                // 0x00
    hknpShape* unk08;                // 0x08
    hknpShape* unk10;                // 0x10
    hknpShapeKeyPath path;     // 0x18
    hkTransformf* unk20;                // 0x20
    hknpShapeKeyMask* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

void hknpTriangleShape_setVertices(ChildShape* child, ChildData* data, ChildData* out0,
                   ChildData* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker* walker, hknpClosestPointsQuery* query, hknpShapeQueryInfo* context,
                   const Filter* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape_hknpHeightFieldShape(Walker* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                   const Filter* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    Shape* queryEms = (Shape*)query.shape;
    ChildCollection* queryEmsSource = queryEms->children;
    for (int i = 0; i < queryEmsSource->GetCount(); ++i)
    {
        ChildData triangleVertices;
        queryEmsSource->GetChild(i, &triangleVertices);
        ChildShape* queryTriangleShape = queryContext->childShape;
        ChildBounds bounds;
        hknpTriangleShape_setVertices(queryTriangleShape, &triangleVertices, &bounds.lower, &bounds.upper);
        queryTriangleShape->filterInfo = targetShape->filterInfo;

        hknpShapeQueryInfo triangleShapeInfo(queryShapeInfo);
        triangleShapeInfo.path.appendSubKey(i, queryEms->keyBits);

        hknpClosestPointsQuery childQuery = query;
        childQuery.shape = queryTriangleShape;

        if (queryContext->listener)
        {
            unsigned short queryEmsTriangleShapeTag = queryEmsSource->GetChildKey(i);
            queryContext->listener->OnChild(queryEmsTriangleShapeTag, 4, queryShapeInfo.unk00, queryShapeInfo.unk08, queryEms, triangleShapeInfo.path.key, queryTriangleShape,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext->dispatcher, queryContext, &childQuery, &triangleShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_hknpHeightFieldShape

// @f4 0x1414ea740  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:635
namespace ns_hknpClosestPointFuncs_compoundVsShape_hknpHeightFieldShape {
// sets the first transform to the one from the query space into the instance space (not bound yet)
extern void hkTransformf_setMul(hkTransformf* self, const hkTransformf& a, const hkTransformf& b);

// aTc = aTb * bTc
inline void _mulTransformTransform(hkTransformf& out, const hkTransformf& aTb, const hkTransformf& bTc)
{
    const __m128 c0 = aTb.getColumn(0).m_quad;
    const __m128 c1 = aTb.getColumn(1).m_quad;
    const __m128 c2 = aTb.getColumn(2).m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4f& b = bTc.getColumn(i);
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.getColumn(i).m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.getColumn(3).m_quad = _mm_add_ps(out.getColumn(3).m_quad, aTb.getColumn(3).m_quad);
}

extern const hkVector4f g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)
extern const hkVector4f g_vectorfConstants_35_m128_f32_0;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransformf m_transform;            // 00 (w of the first column holds flags)
    hkVector4f m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, int numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4f m_shapeScale;             // 40
    hkVector4f m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct QueryTarget {
    uint64_t q00;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t q30;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void overrideInitialFilterData();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransformf& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void QueryStaticCompoundShapeInstances(hknpCollisionQueryContext* queryContext, const QueryTarget& query, const hknpShapeQueryInfo& queryShapeInfo,
    const void* targetShape, const void* targetShapeFilterData, const void* targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    void* collector)
{
    const hknpStaticCompoundShape* queryCmp = (const hknpStaticCompoundShape*)query.m_shape;
    for (hknpStaticCompoundShape::Iterator iter(*queryCmp); iter.isValid(); iter.next()) {
        const hknpShapeInstance& queryChild = queryCmp->m_instances[iter.getIndex()];

        hkTransformf queryChildToTarget;
        hkTransformf_setMul(&queryChildToTarget, queryToTarget, queryChild.m_transform);

        hkTransformf queryChildToWorld;
        _mulTransformTransform(queryChildToWorld, *queryShapeInfo.m_shapeToWorld, queryChild.m_transform);

        const hknpShape* childShape = queryChild.m_shape;
        hknpShapeQueryInfo instanceShapeInfo = queryShapeInfo;
        instanceShapeInfo.m_shapeKeyPath.appendSubKey(iter.getIndex(), queryCmp->m_numShapeKeyBits);
        instanceShapeInfo.m_shapeToWorld = &queryChildToWorld;
        instanceShapeInfo.m_shapeAabb = 0;
        instanceShapeInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 diff = _mm_sub_ps(queryChild.m_scale.m_quad, g_vectorfConstants_3_m128_f32_0.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        __m128 scale = queryChild.m_scale.m_quad;
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, g_vectorfConstants_35_m128_f32_0.m_quad)) & 7) != 7) {
            instanceShapeInfo.m_shapeIsScaled = 1;
            instanceShapeInfo.m_shapeHasFlippedFaces = ~(queryChild.m_transform.getColumn(0).m_quad.m128_u32[3] >> 5) & 1;
            instanceShapeInfo.m_shapeScale.m_quad = scale;
            instanceShapeInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        QueryTarget childQuery = query;
        childQuery.m_shape = childShape;
        if (queryContext->m_shapeTagCodec)
            queryContext->m_shapeTagCodec->decode(queryChild.m_shapeTag, 4, queryShapeInfo.m_body, queryShapeInfo.m_rootShape, queryCmp,
                instanceShapeInfo.m_shapeKeyPath.m_key, childShape, &childQuery.m_filterData);

        queryContext->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext, childQuery, instanceShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
            queryChildToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_hknpHeightFieldShape

// @f4 0x1414eaa80  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:694
void hknpClosestPointFuncs_getClosestPointsFlipped_hknpHeightFieldShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_hknpHeightFieldShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_hknpHeightFieldShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_hknpHeightFieldShape(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape_hknpHeightFieldShape(object, source, count, context, value, index, flags, mode, data);
}

// @f4 0x1414f69a0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpHeightFieldShape {
// src: PC_PDB_2019 0x1414f69a0

class hkVector4f {
public:
    __m128 m_quad;
    hkVector4f() {}
    hkVector4f(const hkVector4f& o) : m_quad(o.m_quad) {}
    hkVector4f& operator=(const hkVector4f& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& o) : m_real(o.m_real) {}
    hkSimdFloat32& operator=(const hkSimdFloat32& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf {
public:
    hkMatrix3f m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128i z = _mm_setzero_si128();
        __m128i s = _mm_insert_epi16(z, 0x8000, 1);
        __m128 c0 = t.m_rotation.m_col0.m_quad;
        __m128 c1 = t.m_rotation.m_col1.m_quad;
        __m128 c2 = t.m_rotation.m_col2.m_quad;
        __m128 r2 = _mm_unpackhi_ps(c0, c1);
        __m128 r0 = _mm_unpacklo_ps(c0, c1);
        __m128 row2 = _mm_shuffle_ps(r2, c2, _MM_SHUFFLE(3, 2, 1, 0));
        m_rotation.m_col2.m_quad = row2;
        __m128 row0 = _mm_movelh_ps(r0, c2);
        __m128 row1 = _mm_shuffle_ps(_mm_movehl_ps(row0, r0), c2, _MM_SHUFFLE(3, 1, 1, 0));
        m_rotation.m_col0.m_quad = row0;
        m_rotation.m_col1.m_quad = row1;
        __m128 negT = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(s, 0)), t.m_translation.m_quad);
        __m128 tx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 ty = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 tz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(ty, row1), _mm_mul_ps(tx, row0)), _mm_mul_ps(tz, row2));
    }
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

class hknpCollisionFilter;
struct hknpCollisionQuery {
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape;
class hknpBody;

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    const hknpShape* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody* m_body;
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32 m_earlyOutThreshold;

    hknpCollisionQueryCollector() {
        m_hints = 0;
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
    }
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    virtual void vf00();
    hknpCollisionQueryCollector* m_childCollector;

    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
};

extern "C" void hknpClosestPointFuncs_compoundVsShape_hknpHeightFieldShape(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void swap(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void hknpClosestPointFuncs_getClosestPointsFlipped_hknpHeightFieldShape(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    targetToQuery.setInverse(queryToTarget);

    hknpClosestPointsQuery flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    hknpClosestPointFuncs_compoundVsShape_hknpHeightFieldShape(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        targetToQuery,
        !queryAndTargetSwapped,
        &flippedCollector);

    swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpHeightFieldShape

// @f4 0x1414f88c0  Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape.cpp:88
namespace ns_QuadTreeWalker_0_1_ctor {
class hknpHeightFieldShape {
public:
  char shapeHeader[96];
  struct Bounds {
    hkVector4f m_min, m_max;
  } m_aabb;
  hkVector4f m_floatToIntScale, m_intToFloatScale;
  int m_intSizeX, m_intSizeZ;
};

namespace {
struct StackEntry {
  hkVector4f m_min, m_max;
  int m_level, m_x, m_z, m_child;
};
namespace hknpHeightFieldShapeUtils {
__forceinline void rayCastFindStartCell(StackEntry &startOut,
                                        const hkVector4f &from,
                                        const hkVector4f &to, int sizeX,
                                        int sizeZ, float minHeight,
                                        float maxHeight) {
  int x1 = hkMath::clamp(int(from(0)), 0, sizeX - 1);
  int z1 = hkMath::clamp(int(from(2)), 0, sizeZ - 1);
  int x2 = hkMath::clamp(int(to(0)), 0, sizeX - 1);
  int z2 = hkMath::clamp(int(to(2)), 0, sizeZ - 1);
  unsigned leadingEqualBitsX = hkMath::countLeadingZeros(x1 ^ x2);
  unsigned leadingEqualBitsZ = hkMath::countLeadingZeros(z1 ^ z2);
  int level = 32 - hkMath::min2(leadingEqualBitsX, leadingEqualBitsZ);
  x1 >>= level;
  z1 >>= level;
  int gridSize = 1 << level;
  startOut.m_level = level;
  startOut.m_x = x1;
  startOut.m_z = z1;
  startOut.m_min.set(float(x1 * gridSize), minHeight, float(z1 * gridSize),
                     0.f);
  startOut.m_max.set(float((x1 + 1) * gridSize), maxHeight,
                     float((z1 + 1) * gridSize), 0.f);
}
} // namespace hknpHeightFieldShapeUtils
template <int flipX, int flipZ> class QuadTreeWalker {
  StackEntry m_stack[48];
  int m_stackSize;
  const hknpHeightFieldShape *m_shape;
  hkVector4f m_query[2];
  const hknpHeightFieldShape *m_heightField;

public:
  QuadTreeWalker(const hknpHeightFieldShape *__restrict shape,
                 const hkVector4f &posA, const hkVector4f &posB);
};
template <>
// src: PC_PDB_2019 0x1414f88c0
QuadTreeWalker<0, 1>::QuadTreeWalker(
    const hknpHeightFieldShape *__restrict shape, const hkVector4f &posA,
    const hkVector4f &posB)
    : m_heightField(shape) {
  hkVector4f lo, hi;
  m_shape = shape;
  lo.setMul(m_shape->m_aabb.m_min, shape->m_floatToIntScale);
  hi.setMul(m_shape->m_aabb.m_max, shape->m_floatToIntScale);
  hknpHeightFieldShapeUtils::rayCastFindStartCell(
      m_stack[0], posA, posB, m_shape->m_intSizeX, m_shape->m_intSizeZ,
      lo.getComponent<1>().getReal(), hi.getComponent<1>().getReal());
  m_stack[0].m_child = 0;
  m_stackSize = 1;
}
} // namespace
}   // namespace ns_QuadTreeWalker_0_1_ctor

// @f4 0x1414f8ea0
namespace ns_hknpHeightFieldShape_scalar_deleting_dtor {
struct hknpHeightFieldShape
{
    void* vtable;
    uint8_t unk08;
    uint8_t unk09;
    uint16_t allocSize;
    uint8_t unk0c[0x24];
    uint8_t unk30[0x80];
    uint8_t unkB0[0x40];
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* block, unsigned int size);
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

void hknpMinMaxQuadTree_dtor(void* member);
void hknpSparseCompactMap_unsigned_short_dtor(void* member);
void hknpShape_dtor(hknpHeightFieldShape* object);

hknpHeightFieldShape* hknpHeightFieldShape_scalar_deleting_dtor(hknpHeightFieldShape* object, unsigned int deleteFlags)
{
    hknpMinMaxQuadTree_dtor(&object->unkB0);
    hknpSparseCompactMap_unsigned_short_dtor(&object->unk30);
    hknpShape_dtor(object);
    if (deleteFlags & 1)
    {
        unsigned int size = 0xf0;
        if (object->allocSize != 0xffff)
            size = object->allocSize;
        hkMemoryAllocator* allocator = *(hkMemoryAllocator**)((uint8_t*)TlsGetValue(hkMemoryRouter_s_memoryRouter) + 0x58);
        allocator->unk10(object, size);
    }
    return object;
}
}   // namespace ns_hknpHeightFieldShape_scalar_deleting_dtor

// @f4 0x1414f8f20  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkGeometry_Triangle_expandOne {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase {
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f& hkArrayBase_hkGeometry_Triangle_expandOne(hkArrayBase* array, hkMemoryAllocator& alloc)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(alloc, array, sizeof(hkVector4f));
    }
    return array->m_data[array->m_size++];
}
}   // namespace ns_hkArrayBase_hkGeometry_Triangle_expandOne

// @f4 0x1414f8f70  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkVector4f_expandOne {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase {
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f& hkArrayBase_hkVector4f_expandOne(hkArrayBase* array, hkMemoryAllocator& alloc)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(alloc, array, sizeof(hkVector4f));
    }
    return array->m_data[array->m_size++];
}
}   // namespace ns_hkArrayBase_hkVector4f_expandOne

// @f4 0x1414f8fc0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_unsigned_int_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1414f8fc0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<unsigned int>::_pushBack(hkMemoryAllocator& alloc, unsigned int const& t);
}   // namespace ns_hkArrayBase_unsigned_int_pushBack

// @f4 0x1414f9010  Havok/physics/physics/collide/shape/convex/triangle/hknpTriangleShape.inl:49
namespace ns_hknpTriangleShape_setVertices_hknpHeightFieldShape {
class hkcdVertex : public hkVector4f {};

template <typename T>
class hkRelArray
{
public:
    T* begin()
    {
        return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset);
    }

private:
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject
{
protected:
    hkUint64 uiUnknown10;   // meaning unknown
    hkUint64 uiUnknown18;   // meaning unknown
    hkUint64 uiUnknown20;   // meaning unknown
    hkUint64 uiUnknown28;   // meaning unknown
};

class hknpConvexShape : public hknpShape
{
protected:
    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
protected:
    hkRelArray<hkVector4f> m_planes;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    void _setVertices(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c);
};

// src: PC_PDB_2019 0x1414f9010
void hknpTriangleShape::_setVertices(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c)
{
    hkVector4f* __restrict verts = m_vertices.begin();
    hkVector4f* planes = m_planes.begin();

    hkVector4f normal;
    hkVector4UtilImpl<hkFloat32>::setNormalOfTriangle(normal, a, b, c);
    const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();

    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
    plane.mul(invNormalLen);

    verts[0] = a;
    verts[1] = b;
    verts[2] = c;
    verts[3] = a;
    verts[0].setInt24W(0);
    verts[1].setInt24W(1);
    verts[2].setInt24W(2);
    verts[3].setInt24W(0);

    planes[0] = plane;
    planes[1].setNeg<4>(plane);
    planes[2] = plane;
    planes[3] = plane;
}
}   // namespace ns_hknpTriangleShape_setVertices_hknpHeightFieldShape

// @f4 0x1414f9170  Havok/physics/physics/collide/query/hknpCollisionResult.inl:346
namespace ns_hknpAabbQueryUtil_addHit_hkArray_hkContainerHeapAllocator {
class hknpBody;
struct IntArray {
    int32_t* data;
    uint32_t unk08;
    uint32_t unk0c;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray* array, uint32_t allocatorTag);

void hknpAabbQueryUtil_addHit_hknpHeightFieldShape(const hknpBody* queryBody, const hknpBody* targetBody, unsigned int targetShapeKey, IntArray* results)
{
    if (results->unk08 == (results->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, results, 4);

    results->data[(int64_t)(int32_t)results->unk08] = targetShapeKey;
    results->unk08++;
}
}   // namespace ns_hknpAabbQueryUtil_addHit_hkArray_hkContainerHeapAllocator

// @f4 0x1414f91c0  Havok/physics/physics/collide/query/hknpCollisionResult.inl:381
namespace ns_hknpAabbQueryUtil_addHit_hknpCollisionQueryCollector {
// src: Havok handle types and collision layout
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyId>
{
    __forceinline hknpBodyId() {}
    __forceinline explicit hknpBodyId(int value)
        : hkHandle(value)
    {}
};

struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialId>
{
    __forceinline explicit hknpMaterialId(int value)
        : hkHandle(value)
    {}
};

struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionId>
{};

struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, hknpBodyQualityId>
{};

class hknpShape;

// src: reasoned bounds and key layout
struct hkAabb16
{
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key2;
};

// src: PC_PDB_2019 body layout
class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};

// src: initial fraction used in an AABB hit
extern const hkReal real_7f7fffee;

// src: collision result passed to the hit collector
struct hknpCollisionQueryType
{
    enum Enum
    {
        AABB_QUERY = 5
    };
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        __forceinline BodyInfo()
            : m_materialId(hknpMaterialId::InvalidValue),
              m_shapeKey(0xffffffff),
              m_collisionFilterInfo(0),
              m_userData(0)
        {}

        hknpBodyId m_bodyId;
        hknpMaterialId m_materialId;
        hkUint32 m_shapeKey;
        hkUint32 m_collisionFilterInfo;
        hkUint64 m_userData;
    };

    __forceinline hknpCollisionResult()
        : m_position(_mm_setzero_ps()),
          m_normal(_mm_setzero_ps()),
          m_fraction(real_7f7fffee),
          m_hitFlags(0)
    {}

    hkVector4f m_position;
    hkVector4f m_normal;
    hkReal m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkEnum<hknpCollisionQueryType::Enum, hkUint32> m_queryType;
    hkUint32 m_hitFlags;
};

// src: PC_PDB_2019 collector layout and virtual hit dispatch
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& result) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PC_PDB_2019 0x1414f91c0
struct hknpAabbQueryUtil
{
    static void addHit(const hknpBody* __restrict queryBody,
                       const hknpBody* __restrict targetBody,
                       unsigned int targetShapeKey,
                       hknpCollisionQueryCollector* collector);
};

// src: PC_PDB_2019 0x1414f91c0
void hknpAabbQueryUtil::addHit(const hknpBody* __restrict queryBody,
                             const hknpBody* __restrict targetBody,
                             unsigned int targetShapeKey,
                             hknpCollisionQueryCollector* collector)
{
    // Q14: The result has an explicitly aligned stack allocation.
    __declspec(align(16)) hknpCollisionResult result;
    result.m_queryType = hknpCollisionQueryType::AABB_QUERY;
    result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id
                                              : hknpBodyId(hknpBodyId::InvalidValue);
    result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id
                                              : hknpBodyId(hknpBodyId::InvalidValue);
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    collector->addHit(result);
}
}   // namespace ns_hknpAabbQueryUtil_addHit_hknpCollisionQueryCollector

// @f4 0x1414f9270  Havok/physics/physics/collide/query/hknpCollisionResult.inl:331
namespace ns_hknpAabbQueryUtil_addHit_hknpQueryFilterData_hkArray {
class hknpBody;
struct IntArray;

struct IntArray_f9270 {
    int32_t* data;
    uint32_t unk08;
    uint32_t unk0c;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);

void hknpAabbQueryUtil_addHit_hknpQueryFilterData(const hknpBody* queryBody, void* queryShapeFilterData, const hknpBody* targetBody, unsigned int targetShapeKey, void* targetShapeFilterData, IntArray_f9270* results)
{
    if (results->unk08 == (results->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray*)results, 4);

    results->data[(int64_t)(int32_t)results->unk08] = targetShapeKey;
    results->unk08++;
}
}   // namespace ns_hknpAabbQueryUtil_addHit_hknpQueryFilterData_hkArray

// @f4 0x1414f92c0  Havok/physics/physics/collide/query/hknpCollisionResult.inl:361
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpAabbQueryUtil_addHit_hknpQueryFilterData_hknpCollisionQueryCollector {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 compressed mesh shape AABB query (hknpCompressedMeshShape.cpp): every primitive of a section whose
// box overlaps the query AABB is reported, after the shape key mask and the collision filter, either as a key in an
// hkArray or as a full hit to a collector.

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
	public:

		hkUint8 m_pad0[0x60];
		hknpBodyId m_id;
};

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

// Masks of the first N bits of a shape key path.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

class hknpShape;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKeyPath(const hknpShapeKeyPath& other) : m_key(other.m_key), m_size(other.m_size) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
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
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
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
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
	hkAabb m_aabb;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hknpShapeKey m_shapeKey;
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
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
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

// Shared hit reporting of the AABB queries (hknpAabbQueryUtil).
struct hknpAabbQueryUtil
{
	static __forceinline hknpBodyId getBodyId(const hknpBody* body)
	{
		return body ? body->m_id : hknpBodyId::invalid();
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody,
		hkUint32 shapeKey, hkArray<hkUint32, hkContainerHeapAllocator>* hits)
	{
		hits->pushBack(shapeKey);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody,
		hkUint32 shapeKey, hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
		hit.m_queryBodyInfo.m_bodyId = getBodyId(queryBody);
		hit.m_hitBodyInfo.m_bodyId = getBodyId(targetBody);
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		collector->addHit(hit);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryFilterData,
		const hknpBody* __restrict targetBody, hkUint32 shapeKey, const hknpQueryFilterData& targetFilterData,
		hkArray<hkUint32, hkContainerHeapAllocator>* hits)
	{
		hits->pushBack(shapeKey);
	}

	static void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryFilterData,
		const hknpBody* __restrict targetBody, hkUint32 shapeKey, const hknpQueryFilterData& targetFilterData,
		hknpCollisionQueryCollector* collector);
};

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
	public:

		hkUint16 m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		float m_convexRadius;
		hkUint64 m_userData;
		const hkRefCountedProperties* m_properties;
};

// A bit per element: words, then the number of bits.
class hkBitField
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitField m_quadIsFlat;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		__forceinline int getLeafData() const { return m_data >> 1; }

		__forceinline int getChildOffset() const { return m_data & 0xfe; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset();
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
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

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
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
	hkArray<Section> m_sections;
	hkArray<Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
	enum { IS_TWO_LEVEL = 1 };

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;
};

class hknpCompressedMeshShapeKeyMask;

// src: PC_PDB_2019 0x1414f92c0
void hknpAabbQueryUtil::addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryFilterData,
	const hknpBody* __restrict targetBody, hkUint32 shapeKey, const hknpQueryFilterData& targetFilterData,
	hknpCollisionQueryCollector* collector)
{
	hknpCollisionResult hit;
	hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
	hit.m_queryBodyInfo.m_bodyId = getBodyId(queryBody);
	hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
	hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
	hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
	hit.m_hitBodyInfo.m_bodyId = getBodyId(targetBody);
	hit.m_hitBodyInfo.m_shapeKey = shapeKey;
	hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
	hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
	hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
	collector->addHit(hit);
}
}   // namespace ns_hknpAabbQueryUtil_addHit_hknpQueryFilterData_hknpCollisionQueryCollector
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414f93b0  Havok/physics/physics/collide/shape/composite/heightfield/hknpMinMaxQuadTree.inl:114
namespace ns_hknpMinMaxQuadTree_buildTree {
struct hknpMinMaxQuadTree;

struct MinMaxLevel
{
    uint8_t pad[0x10];
    uint16_t m_xRes;    // 0x10
    uint16_t m_yRes;    // 0x12
};

struct hknpMinMaxQuadTree
{
    MinMaxLevel* m_coarseTreeData;   // hkArray data
    int m_size;
    int m_capacityAndFlags;
    uint32_t pad;
    float m_offset[4];
    float m_multiplier;
    float m_invMultiplier;

    void updateRegion(int minX, int minY, int maxX, int maxY, float* newMinOut, float* newMaxOut);
    void buildTree(float* newMinOut, float* newMaxOut);
};

// src: PC_PDB_2019 0x1414f93b0
void hknpMinMaxQuadTree::buildTree(float* newMinOut, float* newMaxOut)
{
    updateRegion(0, 0, m_coarseTreeData[0].m_xRes - 1, m_coarseTreeData[0].m_yRes - 1, newMinOut, newMaxOut);
}
}   // namespace ns_hknpMinMaxQuadTree_buildTree

// @f4 0x1414fa250  Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape.cpp:104
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_QuadTreeWalker_0_1_calcNextMinMax {
// src: PC_PDB_2019 0x1414fa250
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree

class hknpHeightFieldShape {
public:
    virtual void VFunc0();
    virtual void VFunc1();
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
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void selectLevelOfDetail();
    virtual void buildMassProperties();
    virtual void buildSurfaceGeometry();
    virtual void checkConsistency();
    virtual void getQuadInfoAt();
    virtual void getMinMax4(int level, int x, int y, hkVector4f* minYOut, hkVector4f* maxYOut);

    uint8_t pad08[0xd8];
    int m_minLevel;
};

namespace {

template <int A, int B>
class QuadTreeWalker {
public:
    struct StackEntry {
        hkVector4f m_min;
        hkVector4f m_max;
        int m_level;
        int m_x;
        int m_y;
        int m_pad;
    };

    const StackEntry& top() const {
        return m_stack[m_stackSize - 1];
    }

    void calcNextMinMax(int rotOffset, hkVector4f* __restrict minYOut, hkVector4f* __restrict maxYOut);

    StackEntry m_stack[48];
    int m_stackSize;
    int m_pad904;
    hknpHeightFieldShape* m_shape;
};

template <>
void QuadTreeWalker<0, 1>::calcNextMinMax(int rotOffset, hkVector4f* __restrict minYOut, hkVector4f* __restrict maxYOut) {
    hkVector4f minY;
    minY.setBroadcast<1>(top().m_min);
    hkVector4f maxY;
    maxY.setBroadcast<1>(top().m_max);
    *minYOut = minY;
    *maxYOut = maxY;
    int nextlevel = m_stack[m_stackSize - 1].m_level - 1;
    if (nextlevel >= m_shape->m_minLevel) {
        m_shape->getMinMax4(nextlevel, m_stack[m_stackSize - 1].m_x, m_stack[m_stackSize - 1].m_y, minYOut, maxYOut);
        hkVector4f permMin;
        hkVector4f permMax;
        switch (rotOffset) {
            case 1:
                permMin.setPermutation<hkVectorPermutation::YZWX>(*minYOut);
                permMax.setPermutation<hkVectorPermutation::YZWX>(*maxYOut);
                break;
            case 2:
                permMin.setPermutation<hkVectorPermutation::ZWXY>(*minYOut);
                permMax.setPermutation<hkVectorPermutation::ZWXY>(*maxYOut);
                break;
            case 3:
                permMin.setPermutation<hkVectorPermutation::WXYZ>(*minYOut);
                permMax.setPermutation<hkVectorPermutation::WXYZ>(*maxYOut);
                break;
            default:
                return;
        }
        *minYOut = permMin;
        *maxYOut = permMax;
    }
}

} // namespace
}   // namespace ns_QuadTreeWalker_0_1_calcNextMinMax
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1414fa4b0  Havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshapeutils.inl:544
namespace ns_hknpHeightFieldShapeUtils_QuadCollector_collect4Heights {
class hknpHeightFieldShape
{
public:
    virtual void unk00();
    virtual void LocalUnk08();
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
    virtual void unkC0();
    virtual void unkC8();
    virtual void selectLevelOfDetail();
    virtual void buildMassProperties();
    virtual void buildSurfaceGeometry();
    virtual void checkConsistency();
    virtual void get4Heights(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut) const;
};

namespace hknpHeightFieldShapeUtils {

template <int T>
struct HeightCacheT;

template <>
struct HeightCacheT<3>
{
    struct CacheEntry
    {
        int32_t x;
        int32_t z;
    };

    CacheEntry keys[8][8];
    hkVector4f heights[8][8];
    unsigned short shapeTags[8][8];
    unsigned char triangleFlips[8][8];

    bool get(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut)
    {
        int32_t xIndex = x & 7;
        int32_t zIndex = z & 7;

        if (keys[xIndex][zIndex].x != x || keys[xIndex][zIndex].z != z)
        {
            return false;
        }

        *heightOut = heights[xIndex][zIndex];
        *shapeTagOut = shapeTags[xIndex][zIndex];
        *triangleFlipOut = triangleFlips[xIndex][zIndex] != 0;
        return true;
    }

    void put(int x, int z, const hkVector4f& height, unsigned short tag, unsigned int flip)
    {
        int32_t xIndex = x & 7;
        int32_t zIndex = z & 7;

        keys[xIndex][zIndex].x = x;
        keys[xIndex][zIndex].z = z;
        heights[xIndex][zIndex] = height;
        shapeTags[xIndex][zIndex] = tag;
        triangleFlips[xIndex][zIndex] = flip != 0;
    }
};

template <class Shape, class Cache>
struct QuadCollector;

template <>
struct QuadCollector<hknpHeightFieldShape, HeightCacheT<3> >
{
    const hknpHeightFieldShape* m_obj;
    uint64_t unk08;
    HeightCacheT<3> m_cache;

    void collect4Heights(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut);
};

}

// src: PC_PDB_2019 0x1414fa4b0
void hknpHeightFieldShapeUtils::QuadCollector<hknpHeightFieldShape, hknpHeightFieldShapeUtils::HeightCacheT<3> >::collect4Heights(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut)
{
    if (!m_cache.get(x, z, heightOut, shapeTagOut, triangleFlipOut))
    {
        m_obj->get4Heights(x, z, heightOut, shapeTagOut, triangleFlipOut);
        m_cache.put(x, z, *heightOut, *shapeTagOut, *triangleFlipOut);
    }
}
}   // namespace ns_hknpHeightFieldShapeUtils_QuadCollector_collect4Heights

// @f4 0x1414fa890  Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape.cpp:134
namespace ns_QuadTreeWalker_0_1_evalTop {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

template <class T>
struct hknpSparseCompactMap
{
    hkUint32 m_secondaryKeyMask;
    hkUint32 m_sencondaryKeyBits;
    hkArray<hkUint16> m_primaryKeyToIndex;
    hkArray<T> m_valueAndSecondaryKeys;
};

class hknpCompositeShape : public hknpShape
{
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, hkUint16* shapeTag,
                               hkUint32* triangleFlip) const = 0;
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
};

namespace hknpHeightFieldShapeUtils
{
struct NoCacheT;

// Member names inferred; offsets confirmed by the game's out-of-line gatherHeightsAndInfo.
template <class Shape, class Cache>
struct TriangleEvaluator
{
    const Shape* m_shape;
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkUint32 m_triangleFlip;

    void gatherHeightsAndInfo(int x, int z)
    {
        m_shape->getQuadInfoAt(x, z, &m_heights, &m_shapeTag, &m_triangleFlip);
    }
};
}

namespace
{
// Walker member names and enumerators are inferred from traversal.
enum ENodeEval { Skip, Descend, Leaf };

struct Node
{
    hkAabb m_aabb;
    int m_level;
    int m_x;
    int m_z;
};

template <int, int>
struct QuadTreeWalker
{
    Node m_stack[48]; // Fixed-capacity traversal stack.
    int m_stackSize;
    const hknpHeightFieldShape* m_shape;
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkUint32 m_triangleFlip;
    hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape,
        hknpHeightFieldShapeUtils::NoCacheT> m_evaluator;

    ENodeEval evalTop();
};

// src: PC_PDB_2019 0x1414fa890
template <>
ENodeEval QuadTreeWalker<0, 1>::evalTop()
{
    const Node& top = (m_stack + m_stackSize)[-1];
    if (top.m_level == 0)
    {
        if (top.m_x < m_shape->m_intSizeX && top.m_z < m_shape->m_intSizeZ)
        {
            m_evaluator.gatherHeightsAndInfo(top.m_x, top.m_z);
            m_heights = m_evaluator.m_heights;
            m_shapeTag = m_evaluator.m_shapeTag;
            m_triangleFlip = m_evaluator.m_triangleFlip;
            return Leaf;
        }
        return Skip;
    }
    return Descend;
}
}
}   // namespace ns_QuadTreeWalker_0_1_evalTop

// @f4 0x1414faa30  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_expandOne {
class hkGeometry
{
public:
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1414faa30
template <>
hkGeometry::Triangle& hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkGeometry::Triangle));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_expandOne

// @f4 0x1414faa80  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_expandOne {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkVector4f
{
public:
    __m128 m_quad;
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1414faa80
template <>
hkVector4f& hkArray<hkVector4f, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkVector4f));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_expandOne

// @f4 0x1414faad0  Havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshapeutils.inl:634
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpHeightFieldShapeUtils_TriangleEvaluator_gatherHeightsAndInfo_HeightCacheT {
// Havok's HK_FORCE_INLINE is __forceinline on MSVC (hkBaseDefs.h 1.10.155-era Havok).
#define HK_FORCE_INLINE __forceinline

class hknpHeightFieldShape
{
public:
    virtual void dtr_hkBaseObject() = 0;                     // 0x00
    virtual void firstVirtualTableFunction() = 0;            // 0x08
    virtual void getClassType() = 0;                         // 0x10
    virtual void deleteThisReferencedObject() = 0;           // 0x18
    virtual void getType() = 0;                              // 0x20
    virtual void calcSize() = 0;                             // 0x28
    virtual void calcAabb() = 0;                             // 0x30
    virtual void getMutationSignals() = 0;                   // 0x38
    virtual void getNumberOfSupportVertices() = 0;           // 0x40
    virtual void getSupportVertices() = 0;                   // 0x48
    virtual void getSupportingVertex() = 0;                  // 0x50
    virtual void convertVertexIdsToVertices() = 0;           // 0x58
    virtual void getNumberOfFaces() = 0;                     // 0x60
    virtual void getFaceInfo() = 0;                          // 0x68
    virtual void getFaceVertices() = 0;                      // 0x70
    virtual void getSupportingFace() = 0;                    // 0x78
    virtual void calcMinAngleBetweenFaces() = 0;             // 0x80
    virtual void getSignedDistances() = 0;                   // 0x88
    virtual void getSignedDistanceContacts() = 0;            // 0x90
    virtual void createShapeKeyMask() = 0;                   // 0x98
    virtual void getShapeKeys() = 0;                         // 0xA0
    virtual void getLeafShapes() = 0;                        // 0xA8
    virtual void castRayImpl() = 0;                          // 0xB0
    virtual void queryPointImpl() = 0;                       // 0xB8
    virtual void queryAabbImpl() = 0;                        // 0xC0
    virtual void queryAabbImpl_2() = 0;                      // 0xC8
    virtual void selectLevelOfDetail() = 0;                  // 0xD0
    virtual void buildMassProperties() = 0;                  // 0xD8
    virtual void buildSurfaceGeometry() = 0;                 // 0xE0
    virtual void checkConsistency() = 0;                     // 0xE8
    // src: PDB 1.10.155
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut,
                               unsigned int* triangleFlipOut) = 0;  // 0xF0
};

namespace hknpHeightFieldShapeUtils
{

// src: PDB 1.10.155
template <int N>
struct HeightCacheT
{
    struct CacheElement
    {
        int m_x;
        int m_z;
    };

    CacheElement m_elements[8][8];
    hkVector4f m_heights[8][8];
    unsigned short m_shapeTags[8][8];
    hkBool m_triangleFlips[8][8];

    bool get(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut)
    {
        int ix = x & 7;
        int iz = z & 7;
        if (m_elements[ix][iz].m_x != x || m_elements[ix][iz].m_z != z)
            return false;
        heightOut->m_quad = m_heights[ix][iz].m_quad;
        *shapeTagOut = m_shapeTags[ix][iz];
        *triangleFlipOut = (bool)m_triangleFlips[ix][iz] ? 1u : 0u;
        return true;
    }

    void put(int x, int z, const hkVector4f* heights, unsigned short shapeTag, unsigned int triangleFlip)
    {
        int ix = x & 7;
        int iz = z & 7;
        m_elements[ix][iz].m_x = x;
        m_elements[ix][iz].m_z = z;
        m_heights[ix][iz].m_quad = heights->m_quad;
        m_shapeTags[ix][iz] = shapeTag;
        m_triangleFlips[ix][iz] = hkBool(triangleFlip != 0);
    }
};

// src: PDB 1.10.155
template <class SHAPE, class CACHE>
struct QuadCollector
{
    SHAPE* m_obj;
    CACHE m_cache;

    // src: PC_PDB_2019 0x1414fac00
    HK_FORCE_INLINE void collect4Heights(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut,
                                         unsigned int* triangleFlipOut)
    {
        if (!m_cache.get(x, z, heightOut, shapeTagOut, triangleFlipOut))
        {
            m_obj->getQuadInfoAt(x, z, heightOut, shapeTagOut, triangleFlipOut);
            m_cache.put(x, z, heightOut, *shapeTagOut, *triangleFlipOut);
        }
    }
};

// src: PDB 1.10.155
template <class SHAPE, class CACHE>
struct __declspec(align(16)) TriangleEvaluator : QuadCollector<SHAPE, CACHE>
{
    hkVector4f m_heights;
    unsigned short m_shapeTag;
    unsigned int m_triangleFlip;

    void gatherHeightsAndInfo(int x, int z);
};

// src: PC_PDB_2019 0x1414faad0
void TriangleEvaluator<hknpHeightFieldShape, HeightCacheT<3> >::gatherHeightsAndInfo(int x, int z)
{
    this->collect4Heights(x, z, &this->m_heights, &this->m_shapeTag, &this->m_triangleFlip);
}

}  // namespace hknpHeightFieldShapeUtils
}   // namespace ns_hknpHeightFieldShapeUtils_TriangleEvaluator_gatherHeightsAndInfo_HeightCacheT
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1414fac00  Havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshapeutils.inl:634
namespace ns_hknpHeightFieldShapeUtils_TriangleEvaluator_gatherHeightsAndInfo_NoCacheT {
typedef void (*Callback6V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpHeightFieldShapeUtils_TriangleEvaluator_gatherHeightsAndInfo(uint64_t *self,uint64_t x,uint64_t z)
{
  ((Callback6V)(*(uint64_t *)(*(int64_t *)*self + 0xf0)))((uint64_t)((int64_t *)*self), (uint64_t)(x), (uint64_t)(z), (uint64_t)(self + 2), (uint64_t)(self + 4), (uint64_t)((int64_t)self + 0x24));
  return;
}
}   // namespace ns_hknpHeightFieldShapeUtils_TriangleEvaluator_gatherHeightsAndInfo_NoCacheT

// @f4 0x1414fac40  Havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshapeutils.inl:656
namespace ns_hknpHeightFieldShapeUtils_HeightCacheT_3_get {
struct __declspec(align(16)) hkVector4f
{
    __m128 m_quad;
};

struct __declspec(align(16)) HeightCache
{
    struct Key
    {
        int m_iKey0;
        int m_iKey1;
    };

    Key m_keys[8][8];               // 0x000
    hkVector4f m_values[8][8];            // 0x200
    unsigned short m_words[8][8];   // 0x600
    unsigned char m_flags[8][8];    // 0x680
};

// src: PC_PDB_2019 0x1414fac40
bool hknpHeightFieldShapeUtils_HeightCacheT_3_get(HeightCache* apCache, int x, int z, hkVector4f& outHeight,
                   unsigned short& shapeTag, int& triangleFlip)
{
    int xm = x & 7;
    int zm = z & 7;

    if (apCache->m_keys[xm][zm].m_iKey0 != x || apCache->m_keys[xm][zm].m_iKey1 != z)
        return false;

    outHeight.m_quad = _mm_load_ps((const float*)&apCache->m_values[xm][zm]);
    shapeTag = apCache->m_words[xm][zm];
    triangleFlip = apCache->m_flags[xm][zm] != 0;
    return true;
}
}   // namespace ns_hknpHeightFieldShapeUtils_HeightCacheT_3_get

// @f4 0x1414facd0  Havok/physics/physics/collide/shape/convex/hknpConvexShapeUtil.inl:415
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConvexShapeUtil_getClosestPointsToTriangleWithScale {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdVertex : public hkVector4f {};
class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpCollisionResult {
  struct BodyInfo {
    BodyInfo() {
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() : m_fraction(3.40282e38f), m_queryType(0), m_hitResult(0) {
    m_position.setZero();
    m_normal.setZero();
  }
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape* m_shape;
  hkUint16 m_aabb[8];
  hknpBodyId m_id;
};
struct hknpShapeKeyPath {
  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

// Each product becomes one lane of the packed dot products. Only XYZ contributes.
static __forceinline void sumComponents(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c,
                                        hkVector4f &out) {
  hkMatrix3f rows;
  rows.setCols(a, b, c);
  rows._setTranspose(rows);
  rows.getColumn<0>().m_quad = _mm_add_ps(rows.getColumn<0>().m_quad, rows.getColumn<1>().m_quad);
  rows.getColumn<2>().add(rows.getColumn<0>());
  out = rows.getColumn<2>();
}

static __forceinline void closestResidual(hkVector4f pa, hkVector4f pb, hkVector4f pc, const hkVector4f &ab,
                                          const hkVector4f &bc, const hkVector4f &ca,
                                          const hkVector4f &fractions, hkVector4f &closest) {
  pa.m_quad = _mm_sub_ps(pa.m_quad, _mm_mul_ps(ab.m_quad, _mm_shuffle_ps(fractions.m_quad, fractions.m_quad,
                                                                         _MM_SHUFFLE(0, 0, 0, 0))));
  pb.m_quad = _mm_sub_ps(pb.m_quad, _mm_mul_ps(bc.m_quad, _mm_shuffle_ps(fractions.m_quad, fractions.m_quad,
                                                                         _MM_SHUFFLE(1, 1, 1, 1))));
  pc.m_quad = _mm_sub_ps(pc.m_quad, _mm_mul_ps(ca.m_quad, _mm_shuffle_ps(fractions.m_quad, fractions.m_quad,
                                                                         _MM_SHUFFLE(2, 2, 2, 2))));
  hkVector4f delta;
  const hkSimdFloat32 distB = pb.lengthSquared<3>();
  const hkSimdFloat32 distA = pa.lengthSquared<3>();
  const hkVector4fComparison maskAB = distA.less(distB);
  delta.setSelect(maskAB, pa, pb);
  const hkVector4fComparison maskC = delta.lengthSquared<3>().less(pc.lengthSquared<3>());
  closest.setSelect(maskC, delta, pc);
}

static __forceinline void hkcdPointTriangleProject(hkVector4f p, const hkVector4f &a, const hkVector4f &b,
                                            const hkVector4f &c, hkVector4f &closest) {
  hkVector4f lower, upper;
  lower.setXYZ_W(hkVector4f::getZero(), hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>());
  upper.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_1>(), hkVector4f::getConstant<HK_QUADREAL_MAX>());
  hkVector4f ab, bc, ca, pa, pb, pc;
  ab.m_quad = _mm_sub_ps(b.m_quad, a.m_quad);
  bc.m_quad = _mm_sub_ps(c.m_quad, b.m_quad);
  ca.m_quad = _mm_sub_ps(a.m_quad, c.m_quad);
  pa.m_quad = _mm_sub_ps(p.m_quad, a.m_quad);
  pb.m_quad = _mm_sub_ps(p.m_quad, b.m_quad);
  pc.m_quad = _mm_sub_ps(p.m_quad, c.m_quad);

  // The three signed areas test whether the projection lies inside the triangle.
  hkVector4f face, sideA, sideB, sideC, areas;
  face.setCross(ab, bc);
  sideA.setCross(ab, pa);
  sideB.setCross(bc, pb);
  sideC.setCross(ca, pc);
  {
    hkVector4f prodA, prodB, prodC;
    prodA.setMul(sideA, face);
    prodB.setMul(sideB, face);
    prodC.setMul(sideC, face);
    sumComponents(prodA, prodB, prodC, areas);
  }
  if (areas.greater(lower).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
    hkSimdFloat32 denom;
    denom = face.lengthSquared<3>();
    const hkSimdFloat32 &numerator = face.dot<3>(pa);
    hkSimdFloat32 projection;
    projection.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(numerator, denom);
    closest.m_quad = _mm_sub_ps(p.m_quad, _mm_mul_ps(face.m_quad, projection.m_real));
  } else {
    // Project onto all three edges and clamp each fraction to its segment.
    hkVector4f projections, lengths, fractions;
    {
      hkVector4f prodA, prodB, prodC;
      prodA.setMul(ab, ab);
      prodB.setMul(bc, bc);
      prodC.setMul(ca, ca);
      sumComponents(prodA, prodB, prodC, lengths);
    }
    {
      hkVector4f prodA, prodB, prodC;
      prodA.setMul(pa, ab);
      prodB.setMul(pb, bc);
      prodC.setMul(pc, ca);
      sumComponents(prodA, prodB, prodC, projections);
    }
    hkVector4f divisor;
    divisor.m_quad = _mm_load_ps(lengths.m_quad.m128_f32);
    fractions.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(projections, divisor);
    fractions.setClamped(fractions, lower, upper);
    closestResidual(pa, pb, pc, ab, bc, ca, fractions, closest);
    closest.m_quad = _mm_sub_ps(p.m_quad, closest.m_quad);
  }
}

static inline void scaleVertex(hkVector4f &result, const hkVector4f &vertex, const hknpShapeQueryInfo &shape) {
  hkVector4f scaled;
  scaled.setAddMul(shape.m_shapeScaleOffset, shape.m_shapeScale, vertex);
  result.setXYZ_W(scaled, vertex);
}

class hknpConvexShapeUtil {
public:
  static bool getClosestPointsToTriangleWithScale(const hkcdVertex &, const hknpQueryFilterData &,
                                                  const hknpShapeQueryInfo &, const hkcdVertex *,
                                                  const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                                                  const hkTransformf &,
                                                  hknpCollisionQueryCollector *__restrict);
};
// src: PC_PDB_2019 0x1414facd0
bool hknpConvexShapeUtil::getClosestPointsToTriangleWithScale(
    const hkcdVertex &queryShapeVertex, const hknpQueryFilterData &queryShapeFilterData,
    const hknpShapeQueryInfo &queryShapeInfo, const hkcdVertex *targetShapeVertices,
    const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
    const hkTransformf &queryToTarget, hknpCollisionQueryCollector *__restrict collector) {
  hkVector4f scaledQueryVertex = queryShapeVertex;
  if (queryShapeInfo.m_shapeIsScaled) {
    scaledQueryVertex.mul(queryShapeInfo.m_shapeScale);
    scaledQueryVertex.add(queryShapeInfo.m_shapeScaleOffset);
    scaledQueryVertex.setXYZ_W(scaledQueryVertex, queryShapeVertex);
  }

  hkcdVertex scaledTargetVertices[3];
  if (targetShapeInfo.m_shapeIsScaled) {
    for (int i = 0; i < 3; ++i)
      scaleVertex(scaledTargetVertices[i], targetShapeVertices[i], targetShapeInfo);
    targetShapeVertices = scaledTargetVertices;
  }

  hkVector4f positionInShape, closest, dir;
  positionInShape._setTransformedPos(queryToTarget, scaledQueryVertex);
  hkcdPointTriangleProject(positionInShape, targetShapeVertices[0], targetShapeVertices[1], targetShapeVertices[2], closest);
  dir.m_quad = _mm_sub_ps(positionInShape.m_quad, closest.m_quad);
  hkSimdFloat32 distanceSq = dir.lengthSquared<3>();
  if (distanceSq.isLess(collector->m_earlyOutThreshold * collector->m_earlyOutThreshold)) {
    hknpCollisionResult hit;
    hit.m_queryType = hknpCollisionQueryType::GET_CLOSEST_POINTS;
    dir.mul(distanceSq.sqrtInverse());
    distanceSq.sqrt().store<1>(&hit.m_fraction);
    hit.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, closest);
    hit.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), dir);

    hit.m_queryBodyInfo.m_bodyId = queryShapeInfo.m_body.val() ? queryShapeInfo.m_body->m_id : hknpBodyId();
    hit.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
    hit.m_queryBodyInfo.m_shapeMaterialId = queryShapeFilterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryShapeFilterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = queryShapeFilterData.m_userData;

    hit.m_hitBodyInfo.m_bodyId = targetShapeInfo.m_body.val() ? targetShapeInfo.m_body->m_id : hknpBodyId();
    hit.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

    collector->addHit(hit);
  }
  return false;
}
}   // namespace ns_hknpConvexShapeUtil_getClosestPointsToTriangleWithScale
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414fb320  Havok/physics/physics/collide/shape/composite/heightfield/hknpMinMaxQuadTree.inl:31
namespace ns_hknpMinMaxQuadTree_getMinMax {
extern __declspec(align(16)) const float hkIntVector_convertU32ToF32_two16[4];

// Each lane is split into two signed-convertible 16-bit halves.
static __forceinline void convertU32ToF32(const hkIntVector& vector, hkVector4f& vOut)
{
    hkQuadUint hi = _mm_srli_epi32(vector.m_quad, 16);
    hkQuadUint lo = _mm_srli_epi32(_mm_slli_epi32(vector.m_quad, 16), 16);
    __m128 fHi = _mm_mul_ps(_mm_cvtepi32_ps(hi), *reinterpret_cast<const __m128*>(hkIntVector_convertU32ToF32_two16));
    __m128 fLo = _mm_cvtepi32_ps(lo);
    __m128 result = _mm_add_ps(fHi, fLo);
    vOut.m_quad = result;
}

class hknpMinMaxQuadTree
{
public:
    struct MinMaxLevel
    {
        hkUint32* m_minMaxTerrainCells;
        hkUint64 m_uiUnknown08;   // meaning unknown
        hkUint16 m_xRes;
        hkUint16 m_zRes;
    };

    void getMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const;

    hkArray<MinMaxLevel, hkContainerHeapAllocator> m_coarseTreeData;
    hkVector4f m_offset;
    float m_multiplier;
    float m_invMultiplier;
};

// src: PC_PDB_2019 0x1414fb320
void hknpMinMaxQuadTree::getMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const
{
    const MinMaxLevel& coarseLevel = m_coarseTreeData[level];
    if (x < coarseLevel.m_xRes && z < coarseLevel.m_zRes)
    {
        const int index = (x * coarseLevel.m_zRes + z) * 4;
        hkIntVector minMax;
        minMax.loadNotAligned<4>(&coarseLevel.m_minMaxTerrainCells[index]);

        const hkSimdFloat32 multiplier = hkSimdFloat32::fromFloat(m_multiplier);
        hkIntVector minIntVector;
        hkIntVector maxIntVector;
        hkVector4f minF;
        hkVector4f maxF;

        minIntVector.setConvertLowerU16ToU32(minMax);
        convertU32ToF32(minIntVector, minF);
        minOut->setAddMul(m_offset, minF, multiplier);
        maxIntVector.setConvertUpperU16ToU32(minMax);
        convertU32ToF32(maxIntVector, maxF);
        maxOut->setAddMul(m_offset, maxF, multiplier);

    }
}
}   // namespace ns_hknpMinMaxQuadTree_getMinMax

// @f4 0x1414fdb00  Havok/geometry/internal/algorithms/intersect/hkcdintersectrayaabb.inl:119

extern const hkVector4f g_vectorfConstants_2_m128_f32_0;

// src: PC_PDB_2019 0x1414fdb00
int hkcdIntersectRayBundleAabb(const hkcdRay& ray, const hkAabb& aabb0, const hkAabb& aabb1,
    const hkAabb& aabb2, const hkAabb& aabb3, const hkSimdFloat32& earlyOutHitFraction)
{
    hkVector4f dFarTemp0, dFarTemp1, dFarTemp2, dFarTemp3, dNearTemp0, dNearTemp1, dNearTemp2, dNearTemp3;
    hkVector4f dFar0, dFar1, dFar2, dFar3, dNear0, dNear1, dNear2, dNear3;

    dNearTemp0.setSub(aabb0.m_min, ray.m_origin);
    dNearTemp0.mul(ray.m_invDirection);
    dFarTemp0.setSub(aabb0.m_max, ray.m_origin);
    dFarTemp0.mul(ray.m_invDirection);

    dNearTemp1.setSub(aabb1.m_min, ray.m_origin);
    dNearTemp1.mul(ray.m_invDirection);
    dFarTemp1.setSub(aabb1.m_max, ray.m_origin);
    dFarTemp1.mul(ray.m_invDirection);

    dNearTemp2.setSub(aabb2.m_min, ray.m_origin);
    dNearTemp2.mul(ray.m_invDirection);
    dFarTemp2.setSub(aabb2.m_max, ray.m_origin);
    dFarTemp2.mul(ray.m_invDirection);

    dNearTemp3.setSub(aabb3.m_min, ray.m_origin);
    dNearTemp3.mul(ray.m_invDirection);
    dFarTemp3.setSub(aabb3.m_max, ray.m_origin);
    dFarTemp3.mul(ray.m_invDirection);


    dNear0.setMin(dNearTemp0, dFarTemp0);
    dFar0.setMax(dNearTemp0, dFarTemp0);
    dNear1.setMin(dNearTemp1, dFarTemp1);
    dFar1.setMax(dNearTemp1, dFarTemp1);
    dNear2.setMin(dNearTemp2, dFarTemp2);
    dFar2.setMax(dNearTemp2, dFarTemp2);
    dNear3.setMin(dNearTemp3, dFarTemp3);
    dFar3.setMax(dNearTemp3, dFarTemp3);

    hkVector4f hitFraction;
    hitFraction.setAll(earlyOutHitFraction);

    hkVector4Util::transpose(dNear0, dNear1, dNear2, dNear3);

    hkVector4Util::transpose(dFar0, dFar1, dFar2, dFar3);

    dNear0.setMax(dNear0, dNear1);
    dNear2.setMax(dNear2, g_vectorfConstants_2_m128_f32_0);
    dNear0.setMax(dNear0, dNear2);

    dFar0.setMin(dFar0, dFar1);
    dFar2.setMin(dFar2, hitFraction);
    dFar0.setMin(dFar0, dFar2);

    return dNear0.lessEqual(dFar0).getMask();
}

// @f4 0x1414fdcf0  Havok/common/base/container/string/hkString.inl:317
namespace ns_hkString_memSet16 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/String/hkString.h and hkString.inl,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h

typedef __m128 hkQuadFloat32;

namespace hkString
{
    // src: PC_PDB_2019 0x1414fdcf0
    void memSet16(void* dst, const void* value, int numQuads);
}

// src: PC_PDB_2019 0x1414fdcf0 (function name)
void hkString::memSet16(void* dst, const void* value, int numQuads)
{
    const hkQuadFloat32* valueQuad = reinterpret_cast<const hkQuadFloat32*>(value);
    hkQuadFloat32* dstQuad = reinterpret_cast<hkQuadFloat32*>(dst);
    {
        hkQuadFloat32 v = *(valueQuad);
        for (int i = numQuads - 1; i >= 0; i--)
        {
            *(dstQuad++) = v;
        }
    }
}
}   // namespace ns_hkString_memSet16

// @f4 0x1414fdda0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1414fdda0
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<unsigned int, hkContainerHeapAllocator>::pushBack(unsigned int const& e);
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_pushBack

// @f4 0x1414fddf0  Havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshapeutils.inl:669
namespace ns_hknpHeightFieldShapeUtils_HeightCacheT_3_put {
// Record one sample of a height field into the shape's lookup cache. The cache is indexed by the
// low three bits of each grid coordinate, so samples that fall outside the cached window share a
// slot with the window entry they map onto. The element stores the raw grid coordinates it was
// written under, which lets a lookup tell a genuine hit from a wrap-around collision. The height
// is taken from the wider row of the height array, offset by four columns from the element row.
// The shape tag and the triangle-flip flag travel with the sample so a lookup can rebuild the
// triangle orientation without consulting the shape.
// src: PC_PDB_2019 0x1414fddf0

class hkVector4f {
public:
    __m128 m_quad;

    hkVector4f& operator=(const hkVector4f& arOther) {
        m_quad = arOther.m_quad;
        return *this;
    }
};

class hkBool {
public:
    char m_bool;
};

class hknpHeightFieldShapeUtils {
public:
    struct CacheElement {
        int m_x;
        int m_z;
    };

    template<int tShapeTag>
    struct HeightCacheT {
        CacheElement m_elements[8][8];
        hkVector4f m_heights[8][8];
        unsigned short m_shapeTags[8][8];
        hkBool m_triangleFlips[8][8];
    };
};

extern "C" void hknpHeightFieldShapeUtils_HeightCacheT_3_put(hknpHeightFieldShapeUtils::HeightCacheT<2>* pCache, int x, int z, const hkVector4f& height, unsigned short shapeTag, unsigned int triangleFlip) {
    const int xm = x & 7;
    const int zm = z & 7;

    pCache->m_elements[xm][zm].m_x = x;
    pCache->m_elements[xm][zm].m_z = z;
    pCache->m_heights[xm][zm] = height;
    pCache->m_shapeTags[xm][zm] = shapeTag;
    pCache->m_triangleFlips[xm][zm].m_bool = (triangleFlip != 0);
}
}   // namespace ns_hknpHeightFieldShapeUtils_HeightCacheT_3_put

// @f4 0x1414fdf90  Havok/physics/physics/collide/shape/composite/heightfield/hknpMinMaxQuadTree.inl:76
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpMinMaxQuadTree_setMinMax {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpMinMaxQuadTree::setMinMax (0x1414fdf90, 419 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?setMinMax@hknpMinMaxQuadTree@@QEAAXHHAEBVhkSimdFloat32@@0@Z
// signature:  public: void __cdecl hknpMinMaxQuadTree::setMinMax(int,int,class hkSimdFloat32 const &,class hkSimdFloat32 const &)
// params:     int x, int z, hkSimdFloat32 const & min, hkSimdFloat32 const & max
// locals:     coarseLevel, invMultiplier, floatMin, index, floatMax  (names only: the PDB facts carry no local types)
// inlined:    storeSaturateUint16, operator+, operator*, operator-, getComponent, fromFloat, operator[]
// lines:      35 statement groups from the dev PDB line table (1.10.155 rva 0x14fdf80, relocations only)
//   +0x00..+0x09 hknpminmaxquadtree.inl:76  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x0a..+0x11 hknpminmaxquadtree.inl:85  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x12..+0x16 hknpminmaxquadtree.inl:82  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x17..+0x1e hknpminmaxquadtree.inl:78  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x1f..+0x27 hknpminmaxquadtree.inl:80  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x28..+0x2b hknpminmaxquadtree.inl:85  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x2c..+0x2f hknpminmaxquadtree.inl:82  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x30..+0x31 hknpminmaxquadtree.inl:77  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x32..+0x35 hknpminmaxquadtree.inl:92  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x36..+0x38 hknpminmaxquadtree.inl:85  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x39..+0x3a hknpminmaxquadtree.inl:77  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x3b..+0x44 hknpminmaxquadtree.inl:85  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x45..+0x4b hknpminmaxquadtree.inl:80  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x4c..+0x57 hknpminmaxquadtree.inl:92  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x58..+0x5a hknpminmaxquadtree.inl:86  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x5b..+0x5c hknpminmaxquadtree.inl:80  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x5d..+0x61 hknpminmaxquadtree.inl:89  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x62..+0x68 hknpminmaxquadtree.inl:86  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x69..+0x6b hknpminmaxquadtree.inl:80  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x6c..+0x74 hknpminmaxquadtree.inl:86  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x75..+0x84 hknpminmaxquadtree.inl:89  4 ins  INLINED from hknpminmaxquadtree.inl
//   +0x85..+0x96 hknpminmaxquadtree.inl:90  4 ins  INLINED from hknpminmaxquadtree.inl
//   +0x97..+0xb2 hknpminmaxquadtree.inl:92  8 ins  INLINED from hknpminmaxquadtree.inl
//   +0xb3..+0xc9 hknpminmaxquadtree.inl:106  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0xca..+0xe6 hknpminmaxquadtree.inl:107  7 ins  INLINED from hknpminmaxquadtree.inl
//   +0xe7..+0xf1 hknpminmaxquadtree.inl:110  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0xf2..+0x10b hknpminmaxquadtree.inl:102  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0x10c..+0x121 hknpminmaxquadtree.inl:103  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0x122..+0x12c hknpminmaxquadtree.inl:110  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x12d..+0x144 hknpminmaxquadtree.inl:98  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0x145..+0x15a hknpminmaxquadtree.inl:99  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0x15b..+0x165 hknpminmaxquadtree.inl:110  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x166..+0x17b hknpminmaxquadtree.inl:94  5 ins  INLINED from hknpminmaxquadtree.inl
//   +0x17c..+0x197 hknpminmaxquadtree.inl:95  7 ins  INLINED from hknpminmaxquadtree.inl
//   +0x198..+0x1a2 hknpminmaxquadtree.inl:110  3 ins  INLINED from hknpminmaxquadtree.inl
//   statement order: 76 85 82 78 80 85 82 77 92 85 77 85 80 92 86 80 89 86 80 86 89 90 92 106 107 110 102 103 110 98 99 110 94 95 110
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpHeightFieldShape.obj  (module hknpHeightFieldShape.obj, compiler 17.0.61219.0, build_diff relocations only, tier high)
// source:     Havok/Physics/Internal/Collide/Shape/Composite/HeightField/hknpHeightFieldShape.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION _UNICODE UNICODE
// class hdr:  havok/source/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h:21
// types:      2 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hknpMinMaxQuadTree;
// havok/source/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h:21  (size 0x30)
struct hknpMinMaxQuadTree
{
    struct MinMaxLevel;
    // havok/source/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h:26  (size 0x18)
    struct MinMaxLevel
    {
        hkArray<unsigned int,hkContainerHeapAllocator> m_minMaxData;   // 0x0
        unsigned short m_xRes;   // 0x10
        unsigned short m_zRes;   // 0x12
    };
    void setMinMax(int x, int z, hkSimdFloat32 const & min, hkSimdFloat32 const & max);   // the target
    hkArray<hknpMinMaxQuadTree::MinMaxLevel,hkContainerHeapAllocator> m_coarseTreeData;   // 0x0
    hkVector4f m_offset;   // 0x10
    float m_multiplier;   // 0x20
    float m_invMultiplier;   // 0x24
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hknpMinMaxQuadTree hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 48 ? 1 : -1];
typedef char hkl_off0_m_coarseTreeData[offsetof(hkl_t0, m_coarseTreeData) == 0 ? 1 : -1];
typedef char hkl_off0_m_offset[offsetof(hkl_t0, m_offset) == 16 ? 1 : -1];
typedef char hkl_off0_m_multiplier[offsetof(hkl_t0, m_multiplier) == 32 ? 1 : -1];
typedef char hkl_off0_m_invMultiplier[offsetof(hkl_t0, m_invMultiplier) == 36 ? 1 : -1];
typedef hknpMinMaxQuadTree::MinMaxLevel hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 24 ? 1 : -1];
typedef char hkl_off1_m_minMaxData[offsetof(hkl_t1, m_minMaxData) == 0 ? 1 : -1];
typedef char hkl_off1_m_xRes[offsetof(hkl_t1, m_xRes) == 16 ? 1 : -1];
typedef char hkl_off1_m_zRes[offsetof(hkl_t1, m_zRes) == 18 ? 1 : -1];
void hknpMinMaxQuadTree::setMinMax(int x, int z, hkSimdFloat32 const & min, hkSimdFloat32 const & max)
{
	hknpMinMaxQuadTree::MinMaxLevel& coarseLevel = m_coarseTreeData[0];
	const int index = (coarseLevel.m_zRes * (x / 2) + (z / 2)) * 4;
	hkSimdFloat32 invMultiplier = hkSimdFloat32::fromFloat(m_invMultiplier);
	hkSimdFloat32 offset = m_offset.getComponent<0>();
	hkSimdFloat32 floatMin = (min - offset) * invMultiplier - hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkSimdFloat32 floatMax = (max - offset) * invMultiplier + hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkUint16 vmin;
	hkUint16 vmax;
	floatMin.storeSaturateUint16(&vmin);
	floatMax.storeSaturateUint16(&vmax);
	switch ((x & 1) + (z & 1) * 2)
	{
	case 0:
		coarseLevel.m_minMaxData[index + 0] = (coarseLevel.m_minMaxData[index + 0] & 0xffff0000u) | vmin;
		coarseLevel.m_minMaxData[index + 2] = (coarseLevel.m_minMaxData[index + 2] & 0xffff0000u) | vmax;
		break;
	case 1:
		coarseLevel.m_minMaxData[index + 0] = ((unsigned int)vmin << 16) | (coarseLevel.m_minMaxData[index + 0] & 0xffffu);
		coarseLevel.m_minMaxData[index + 2] = ((unsigned int)vmax << 16) | (coarseLevel.m_minMaxData[index + 2] & 0xffffu);
		break;
	case 2:
		coarseLevel.m_minMaxData[index + 1] = ((unsigned int)vmin << 16) | (coarseLevel.m_minMaxData[index + 1] & 0xffffu);
		coarseLevel.m_minMaxData[index + 3] = ((unsigned int)vmax << 16) | (coarseLevel.m_minMaxData[index + 3] & 0xffffu);
		break;
	case 3:
		coarseLevel.m_minMaxData[index + 1] = (coarseLevel.m_minMaxData[index + 1] & 0xffff0000u) | vmin;
		coarseLevel.m_minMaxData[index + 3] = (coarseLevel.m_minMaxData[index + 3] & 0xffff0000u) | vmax;
		break;
	}
}
}   // namespace ns_hknpMinMaxQuadTree_setMinMax
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
