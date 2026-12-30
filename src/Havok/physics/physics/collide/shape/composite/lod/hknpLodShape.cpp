// Functions of Havok/physics/physics/collide/shape/composite/lod/hknpLodShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hknpCollisionTypes.h"
#include "shared/hkFixedInplaceArray.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpQueryFilterData.h"
#include "types/hknpCompositeShape.h"
#include "types/hknpShapeKeyMask.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpShapeSignals.h"
#include "types/hknpCollisionQuery.h"

// @f4 0x141f92910  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2300
extern "C" const volatile __m128i xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f;
extern "C" const volatile __m128i xmm_33333333333333333333333333333333;
extern "C" const volatile __m128i xmm_55555555555555555555555555555555;

int hkMath_countBitsSet_hknpLodShape(unsigned int value) {
    __m128i m55 = _mm_load_si128((const __m128i*)&xmm_55555555555555555555555555555555);
    __m128i m33 = _mm_load_si128((const __m128i*)&xmm_33333333333333333333333333333333);
    __m128i m0f = _mm_load_si128((const __m128i*)&xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f);
    __m128i x = _mm_cvtsi32_si128((int)value);
    __m128i y = x;
    x = _mm_and_si128(x, m55);
    y = _mm_srli_epi16(y, 1);
    y = _mm_and_si128(y, m55);
    y = _mm_add_epi8(y, x);
    x = y;
    y = _mm_and_si128(y, m33);
    x = _mm_srli_epi16(x, 2);
    x = _mm_and_si128(x, m33);
    x = _mm_add_epi8(x, y);
    __m128i z = x;
    z = _mm_srli_epi16(z, 4);
    z = _mm_add_epi8(z, x);
    z = _mm_and_si128(z, m0f);
    __m128i zero = _mm_setzero_si128();
    z = _mm_sad_epu8(z, zero);
    x = _mm_shuffle_epi32(z, 0x4e);
    x = _mm_add_epi32(x, z);
    return _mm_cvtsi128_si32(x);
}

// @f4 0x141f92980  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:856
int hkMath_min2_int_int_hknpLodShape(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}

// @f4 0x141f92b10  Havok/physics/physics/collide/shape/composite/lod/hknpLodShape.cpp:55
namespace ns_hknpLodShape_ctor_hkFinishLoadedObjectFlag {

class hknpShape
{
public:
    hknpShape(hkFinishLoadedObjectFlag flag);
    virtual ~hknpShape();

    unsigned char m_padding08_10[0x10 - 0x08];
    unsigned short m_flags;
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpCompositeShape(hkFinishLoadedObjectFlag flag);
    virtual ~hknpCompositeShape();
};

inline hknpCompositeShape::hknpCompositeShape(hkFinishLoadedObjectFlag flag)
    : hknpShape(flag)
{
    if (flag.m_finishing)
        m_flags |= 4;
}

class hknpLodShape : public hknpCompositeShape
{
public:
    hknpLodShape(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x141f92b10
hknpLodShape::hknpLodShape(hkFinishLoadedObjectFlag flag)
    : hknpCompositeShape(flag)
{
}
}   // namespace ns_hknpLodShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f92b50  Havok/physics/physics/collide/shape/composite/lod/hknpLodShape.cpp:60
namespace ns_hknpLodShape_dtor {
struct hknpLodShape;

struct hknpLodShape
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    unsigned char m30; // +0x30
    uint8_t pad31[0x2f];
    int m_numLevelsOfDetail; // +0x60
    uint8_t pad64[0x44];
    unsigned char ma8; // +0xa8
};

extern unsigned char hknpLodShape_vftable[];
void hknpSparseCompactMap_unsigned_short_dtor(void*);
void hkReferencedObject_removeReferences(void*, int, int);
void hknpShape_dtor(void*);

void hknpLodShape_dtor(hknpLodShape* apArg1)
{
    int value = apArg1->m_numLevelsOfDetail;
    apArg1->m0 = hknpLodShape_vftable;
    hkReferencedObject_removeReferences(&apArg1->ma8, value, 8);
    hknpSparseCompactMap_unsigned_short_dtor(&apArg1->m30);
    hknpShape_dtor(apArg1);
}
}   // namespace ns_hknpLodShape_dtor

// @f4 0x141f92ba0  Havok/physics/physics/collide/shape/composite/lod/hknpLodShape.cpp:220
namespace ns_hknpLodShape_getType {
class hknpLodShape { public: virtual int calcSize() const; };
// src: PC_PDB_2019 0x141f92ba0
int hknpLodShape::calcSize() const { return hknpShapeType::LOD; }
}   // namespace ns_hknpLodShape_getType

// @f4 0x141f92bb0  Havok/physics/physics/collide/shape/composite/lod/hknpLodShape.cpp:70
namespace ns_hknpLodShape_calcAabb {
struct hknpLodShape;

struct hknpLodShape
{
    uint8_t pad0[0x120];
    unsigned char m120; // +0x120
};

void hkAabbUtil_calcAabb_hkTransformf(void*, void*);

void hknpLodShape_calcAabb(hknpLodShape* apArg1, void* transform)
{
    hkAabbUtil_calcAabb_hkTransformf(transform, &apArg1->m120);
}
}   // namespace ns_hknpLodShape_calcAabb

// @f4 0x141f92bd0  Havok/physics/physics/collide/shape/composite/lod/hknpLodShape.cpp:75
namespace ns_hknpLodShape_calcSize {
class hknpLodShape
{
public:
    virtual ~hknpLodShape();
    virtual void slot1() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void getType() = 0;
    virtual int calcSize() const;
};

// src: PC_PDB_2019 0x141f92bd0
// calcSize returns the size of the shape in bytes.
int hknpLodShape::calcSize() const
{
    return 320;
}
}   // namespace ns_hknpLodShape_calcSize

// @f4 0x141f92be0  Havok/physics/physics/collide/shape/composite/lod/hknpLodShape.cpp:139
namespace ns_hknpLodShape_selectLevelOfDetail {
// src: PC_PDB_2019 0x141f92be0
extern const __m128 g_vectorfConstants_18_m128_f32_0;

struct hknpBody {
    char pad[0x76];
    unsigned short m_tim;
};

struct hknpCdBodyBase {
    const hknpBody* m_body;
    char pad[40];
};

struct hknpCdBody : public hknpCdBodyBase {
    char pad[16];
};


class hknpLodShape : public hknpCompositeShape {
public:
    struct LevelOfDetailInfo {
        float m_maxDistance;
        float m_pad;
    };

    int m_numLevelsOfDetail;
    LevelOfDetailInfo m_infos[8];

    virtual int selectLevelOfDetail(const hknpSolverInfo& si, const hknpCdBody& partner, int previousLevelOfDetail) const;
};

int hknpLodShape::selectLevelOfDetail(const hknpSolverInfo& si, const hknpCdBody& partner, int previousLevelOfDetail) const
{
    __m128 st = _mm_cvtsi32_ss(_mm_setzero_ps(), partner.m_body->m_tim);
    __m128 v_tim = _mm_shuffle_ps(st, st, 0);

    float f = 0.3f;
    __m128 s = _mm_load_ss(&f);
    __m128 v_factor = _mm_shuffle_ps(s, s, 0);

    __m128 v_target = _mm_mul_ps(v_factor, v_tim);

    for (int i = m_numLevelsOfDetail - 1; i > 0; --i)
    {
        __m128 v_thresh = _mm_load_ss(&m_infos[i].m_maxDistance);
        v_thresh = _mm_shuffle_ps(v_thresh, v_thresh, 0);
        if (i == previousLevelOfDetail)
        {
            v_thresh = _mm_mul_ps(v_thresh, g_vectorfConstants_18_m128_f32_0);
        }
        if (_mm_ucomilt_ss(v_thresh, v_target))
        {
            return i;
        }
    }
    return 0;
}
}   // namespace ns_hknpLodShape_selectLevelOfDetail

// @f4 0x141f92c50  Havok/physics/physics/collide/shape/composite/lod/hknpLodShape.cpp:81
namespace ns_hknpLodShape_getShapeKeys {
// hknpLodShape::getShapeKeys: a level-of-detail composite hands the shape key query to the child shape that the
// config's level of detail selects (capped at the last level). The child's key path gets that level appended
// (m_size grows by the shape's key bits, m_key receives the level index in those bits with every lower bit set),
// the previous key is offset by the same bits, and the child's getShapeKeys is called with a copy of the config.

// hknpShapeKeyPath::getMask's table: entry n (0..32) has the top n bits set.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[33];

struct hkcdGsk;
template <typename T> class hkBlockStream;


struct hkcdGsk
{
    struct Cache;
};

template <typename T> class hkBlockStream
{
public:
    struct Writer;
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;   // 00: the path, unused low bits set
    int m_size;       // 04: bits of the path in use

    // Appends aSubKey in aNumBits bits to the path, with every lower bit set (a wildcard for the levels below).
    void push(hkUint32 aSubKey, int aNumBits)
    {
        // Q14: the update of m_size through a reference stays an add in memory; the shift count is the separately
        // computed new size, taken as 64 bits so cl keeps the sum in a register and subtracts it in 8 bits.
        int& sizeRef = m_size;
        const int oldSize = m_size;
        sizeRef += aNumBits;
        m_key = (((aSubKey + 1) << (32 - (hkUint64)(oldSize + aNumBits))) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[oldSize]);
    }
};

class hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;

    struct GetShapeKeysConfig
    {
        hknpShapeKeyPath m_parentShapeKeyPath;   // 00
        const hknpShapeKeyMask* m_mask;          // 08
        int m_levelOfDetail;                     // 10
    };

    virtual int calcSize() const;                                                                              // 20
    virtual hknpShapeType::Enum getType() const;                                                               // 28
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;                               // 30
    virtual hknpShapeSignals* getMutationSignals();                                                            // 38
    virtual int getNumberOfSupportVertices() const;                                                            // 40
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* verticesOut, int numVertices) const;             // 48
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* supportingVertexOut) const;     // 50
    virtual void convertVertexIdsToVertices(const int* vertexIds, hkcdVertex* verticesOut) const;             // 58
    virtual int getNumberOfFaces() const;                                                                      // 60
    virtual void getFaceInfo(int faceIndex, hkVector4f& faceNormalOut, int& numVerticesOut) const;            // 68
    virtual int getFaceVertices(int faceIndex, hkVector4f& faceNormalOut, hkcdVertex* const verticesOut) const;   // 70
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& up, const hkcdGsk::Cache* cache,
                                  bool useCache, unsigned int numCacheVertices, hkVector4f& faceNormalOut,
                                  int& numVerticesOut) const;                                                  // 78
    virtual float calcMinAngleBetweenFaces() const;                                                            // 80
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contactPointsOut) const;           // 88
    virtual int getSignedDistanceContacts(const hknpCdBody& body, float distance, int shapeFlags,
                                          hkBlockStream<SdfContactPoint>::Writer& contactPointsOut) const;        // 90
    virtual hknpShapeKeyMask* createShapeKeyMask() const;                                                      // 98
    virtual int getShapeKeys(hkUint32* shapeKeysOut, int capacity, hkUint32 previousKey,
                             const GetShapeKeysConfig& config) const;                                          // A0

    hkUint16 m_flags;                       // 10
    hkUint8 m_numShapeKeyBits;              // 12
    hkUint8 m_dispatchType;                 // 13
    float m_convexRadius;                            // 14: not touched by the constructor
    hkUint64 m_userData;                    // 18
    hkRefCountedProperties* m_properties;   // 20
    hkUint64 unk28;                         // 28: not touched by the constructor
};

class hknpCompositeShape : public hknpShape
{
public:
    virtual const hkClass* getClassType() const;   // 10

    // 30..58: a sparse map the constructor builds in place (0x28 bytes); the last dword is -1 afterwards.
    hkUint64 unk30;
    hkUint64 unk38;
    hkUint64 unk40;
    hkUint64 unk48;
    hkUint64 unk50;
    int m_shapeTagCodecInfo;
};

class hknpLodShape : public hknpCompositeShape
{
public:
    struct LevelOfDetailInfo
    {
        float m_maxDistance;                // 00
        int m_shapeIndex;                   // 04
    };

    virtual int calcSize() const;                                                               // 20
    virtual hknpShapeType::Enum getType() const;                                                // 28
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;               // 30
    virtual int getShapeKeys(hkUint32* shapeKeysOut, int capacity, hkUint32 previousKey,
                             const GetShapeKeysConfig& config) const;                           // A0

    int m_numLevelsOfDetail;                        // 60
    LevelOfDetailInfo m_infos[8];                   // 64
    const hknpShape* m_shapes[8];                   // A8
    hkUint32 m_shapesMemorySizes[8];                // E8
    int m_indexCurrentShapeOnSpu;                   // 108
    const hknpShape* m_currentShapePpuAddress;      // 110
    hkAabb m_maximumAabb;                           // 120
};

// src: PC_PDB_2019 0x141f92c50
int hknpLodShape::getShapeKeys(hkUint32* shapeKeysOut, int capacity, hkUint32 previousKey, const GetShapeKeysConfig& config) const
{
    const int lod = hkMath::min2(config.m_levelOfDetail, m_numLevelsOfDetail - 1);
    GetShapeKeysConfig childConfig = config;
    childConfig.m_parentShapeKeyPath.push(lod, m_numShapeKeyBits);
    const hkUint32 childPreviousKey = ((previousKey + 1) << m_numShapeKeyBits) - 1;
    return m_shapes[lod]->getShapeKeys(shapeKeysOut, capacity, childPreviousKey, childConfig);
}
}   // namespace ns_hknpLodShape_getShapeKeys

// @f4 0x141f92d20  Havok/physics/physics/collide/shape/composite/lod/hknpLodShape.cpp:121
namespace ns_hknpLodShape_getLeafShapes {
struct hknpShapeCollector;

class hknpShape {
public:
    virtual void vfunc00();
    virtual void vfunc08();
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
    virtual int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;

    uint64_t unk08;
    uint16_t m_flags_m_storage;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType_m_storage;
    uint32_t m_convexRadius;
};

class hknpCompositeShape : public hknpShape {
public:
    uint64_t pad18[9];
};

class hknpLodShape : public hknpCompositeShape {
public:
    virtual int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;

    int m_numLevelsOfDetail;
    uint32_t m_infos[16];
    uint32_t padA4;
    const hknpShape* m_shapes[8];
};


// src: PC_PDB_2019 0x141f92d20
int hknpLodShape::getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const {
    hkFixedInplaceArray<unsigned int, 10> strippedKeys;
    int count = numKeys < 10 ? numKeys : 10;
    for (int i = 0; i < count; ++i) {
        strippedKeys.expandOne() = ((keys[i] + 1) << m_numShapeKeyBits) - 1;
    }
    uint8_t shift = static_cast<uint8_t>(32 - m_numShapeKeyBits);
    int lodIndex = static_cast<int>(keys[0] >> shift);
    return m_shapes[lodIndex]->getLeafShapes(strippedKeys.m_data, count, collector);
}
}   // namespace ns_hknpLodShape_getLeafShapes

// @f4 0x141f92dd0  Havok/physics/physics/collide/shape/composite/lod/hknpLodShape.cpp:173
namespace ns_hknpLodShape_queryAabbImpl_hkArray {
// Used-bits mask of a shape key for each key size in bits.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionFilter;
class hknpShape;

// src: PDB 1.10.155
struct hknpShapeKeyPath
{
    unsigned int m_key;   // 0x0
    int m_size;           // 0x4: number of key bits used

    void appendSubKey(unsigned int subKey, int numBits)
    {
        const int total = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - total)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }
};



// src: PDB 1.10.155
struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;   // 0x20
};

// src: PDB 1.10.155
struct hknpShapeQueryInfo
{
    hkPadSpu<hknpBody const*> m_body;                        // 0x0
    hkPadSpu<hknpShape const*> m_rootShape;                  // 0x8
    hkPadSpu<hknpShape const*> m_parentShape;                // 0x10
    hknpShapeKeyPath m_shapeKeyPath;                         // 0x18
    hkPadSpu<hkTransformf const*> m_shapeToWorld;            // 0x20
    hkPadSpu<hknpShapeKeyMask const*> m_shapeKeyMask;        // 0x28
    hkPadSpu<float> m_shapeConvexRadius;                     // 0x30
    hkPadSpu<unsigned int> m_shapeIsScaled;                  // 0x34
    hkPadSpu<unsigned int> m_shapeScaleMode;                 // 0x38
    hkVector4f m_shapeScale;                                 // 0x40
    hkVector4f m_shapeScaleOffset;                           // 0x50
};

// src: PDB 1.10.155
class hknpShape
{
public:
    virtual void vfunc00();
    virtual void vfunc01();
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
    virtual void vfunc24();
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, hknpAabbQuery const& query,
                               hknpShapeQueryInfo const& queryShapeInfo,
                               hknpQueryFilterData const& targetShapeFilterData,
                               hknpShapeQueryInfo const& targetShapeInfo,
                               hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;

protected:
    char m_shapePadding[0x12 - sizeof(void*)];   // 0x8
    unsigned __int8 m_numShapeKeyBits;           // 0x12
};

// src: PDB 1.10.155
class hknpLodShape : public hknpShape
{
public:
    struct LevelOfDetailInfo
    {
        float m_maxDistance;
        float m_maxShrink;
    };

    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, hknpAabbQuery const& query,
                               hknpShapeQueryInfo const& queryShapeInfo,
                               hknpQueryFilterData const& targetShapeFilterData,
                               hknpShapeQueryInfo const& targetShapeInfo,
                               hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;

    char m_lodPadding[0x60 - 0x18];         // 0x18
    int m_numLevelsOfDetail;                // 0x60
    LevelOfDetailInfo m_infos[8];           // 0x64
    const hknpShape* m_shapes[8];           // 0xa8
};

// src: PC_PDB_2019 0x141f92dd0
void hknpLodShape::queryAabbImpl(hknpCollisionQueryContext* queryContext, hknpAabbQuery const& query,
                                 hknpShapeQueryInfo const& queryShapeInfo,
                                 hknpQueryFilterData const& targetShapeFilterData,
                                 hknpShapeQueryInfo const& targetShapeInfo,
                                 hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const
{
    int lod = m_numLevelsOfDetail - 1;
    if ((int)query.m_levelOfDetail < lod)
        lod = query.m_levelOfDetail;

    hknpShapeKeyPath targetChildShapeKeyPath = targetShapeInfo.m_shapeKeyPath;
    targetChildShapeKeyPath.appendSubKey(lod, m_numShapeKeyBits);

    hknpShapeQueryInfo targetLodShapeInfo = targetShapeInfo;
    targetLodShapeInfo.m_shapeKeyMask = 0;
    targetLodShapeInfo.m_shapeIsScaled = targetShapeInfo.m_shapeIsScaled;
    targetLodShapeInfo.m_shapeScaleMode = targetShapeInfo.m_shapeScaleMode;
    targetLodShapeInfo.m_shapeConvexRadius = targetShapeInfo.m_shapeConvexRadius;
    targetLodShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;

    m_shapes[lod]->queryAabbImpl(queryContext, query, queryShapeInfo, targetShapeFilterData, targetLodShapeInfo, hits, nmpInOut);
}
}   // namespace ns_hknpLodShape_queryAabbImpl_hkArray

// @f4 0x141f92f30  Havok/physics/physics/collide/shape/composite/lod/hknpLodShape.cpp:190
namespace ns_hknpLodShape_queryAabbImpl_hknpCollisionQueryCollector {
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[256];

struct hknpShapeKeyPath {
    hkUint32 m_key;
    int m_size;

    void appendSubKey(hkUint32 subKey, int numBits)
    {
        const int total = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - total)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }
};

class hkTransformf;
struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    hkUint32 m_shapeConvexRadius;
    hkUint32 m_shapeIsScaled;
    hkUint32 m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionQueryCollector;




struct hknpAabbQuery : public hknpCollisionQuery {
};


struct hknpShape {
    virtual void v0();
    virtual void v1();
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
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hkAabb* nmpInOut) const;
};

struct hknpLodShape {
    uint8_t pad[0x12];
    hkUint8 m_numShapeKeyBits;
    uint8_t pad1[0x60 - 0x13];
    int m_numLevelsOfDetail;
    uint8_t pad2[168 - 100];
    const hknpShape* m_shapes[8];

    // src: PC_PDB_2019 0x141f92f30
    void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hkAabb* nmpInOut) const;
};

void hknpLodShape::queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hkAabb* nmpInOut) const
{
    int lod = m_numLevelsOfDetail - 1;
    if ((int)query.m_levelOfDetail < lod)
        lod = query.m_levelOfDetail;

    hknpShapeKeyPath targetChildShapeKeyPath = targetShapeInfo.m_shapeKeyPath;
    targetChildShapeKeyPath.appendSubKey(lod, m_numShapeKeyBits);

    hknpShapeQueryInfo targetLodShapeInfo = targetShapeInfo;
    targetLodShapeInfo.m_shapeKeyMask = 0;
    targetLodShapeInfo.m_shapeIsScaled = targetShapeInfo.m_shapeIsScaled;
    targetLodShapeInfo.m_shapeScaleMode = targetShapeInfo.m_shapeScaleMode;
    targetLodShapeInfo.m_shapeConvexRadius = targetShapeInfo.m_shapeConvexRadius;
    targetLodShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;

    m_shapes[lod]->queryAabbImpl(queryContext, query, queryShapeInfo, targetShapeFilterData, targetLodShapeInfo, collector, nmpInOut);
}
}   // namespace ns_hknpLodShape_queryAabbImpl_hknpCollisionQueryCollector

// @f4 0x141f93090  Havok/physics/physics/collide/shape/composite/lod/hknpLodShape.cpp:207
namespace ns_hknpLodShape_castRayImpl {
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[256];

struct hknpShapeKeyPath {
    hkUint32 m_key;
    int m_size;

    void appendSubKey(hkUint32 subKey, int numBits)
    {
        const int total = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - total)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }
};

class hkTransformf;
struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    hkUint32 m_shapeConvexRadius;
    hkUint32 m_shapeIsScaled;
    hkUint32 m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryCollector;


struct hknpRayCastQuery {
    hknpCollisionQuery base;
    uint8_t m_ray[0x30];
    hkUint32 m_flags;
    uint8_t pad[0x0c];
};


struct hknpShape {
    virtual void v0();
    virtual void v1();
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
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;
};

struct hknpLodShape {
    uint8_t pad[0x12];
    hkUint8 m_numShapeKeyBits;
    uint8_t pad1[0x60 - 0x13];
    int m_numLevelsOfDetail;
    uint8_t pad2[168 - 100];
    const hknpShape* m_shapes[8];

    // src: PC_PDB_2019 0x141f93090
    void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;
};

void hknpLodShape::castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const
{
    int lod = m_numLevelsOfDetail - 1;
    if ((int)query.base.m_levelOfDetail < lod)
        lod = query.base.m_levelOfDetail;

    hknpShapeKeyPath targetChildShapeKeyPath = targetShapeInfo.m_shapeKeyPath;
    targetChildShapeKeyPath.appendSubKey(lod, m_numShapeKeyBits);

    hknpShapeQueryInfo targetLodShapeInfo = targetShapeInfo;
    targetLodShapeInfo.m_shapeKeyMask = 0;
    targetLodShapeInfo.m_shapeIsScaled = targetShapeInfo.m_shapeIsScaled;
    targetLodShapeInfo.m_shapeScaleMode = targetShapeInfo.m_shapeScaleMode;
    targetLodShapeInfo.m_shapeConvexRadius = targetShapeInfo.m_shapeConvexRadius;
    targetLodShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;

    m_shapes[lod]->castRayImpl(queryContext, query, targetShapeFilterData, targetLodShapeInfo, collector);
}
}   // namespace ns_hknpLodShape_castRayImpl

// @f4 0x141f931d0  Havok/physics/physics/collide/shape/composite/lod/hknpLodShape.cpp:228
struct IndexedObject {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0(void* arg, void* range, void* extra);
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t count;
    uint32_t unk64;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    IndexedObject* items[1];
};

struct Range {
    uint64_t unk00;
    uint64_t unk08;
    int32_t limit;
};

void* hknpLodShape_buildSurfaceGeometry(Container* container, void* result, Range* range, void* extra)
{
    int32_t index = (int32_t)container->count - 1;
    if (range->limit < index)
        index = range->limit;

    IndexedObject* item = container->items[index];
    item->unke0(result, range, extra);
    return result;
}

// @f4 0x141f93230  Havok/physics/physics/collide/shape/composite/lod/hknpLodShape.h:101
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpLodShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f932a0
namespace ns_hknpLodShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpLodShape_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpLodShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x140 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpLodShape_scalar_deleting_dtor
