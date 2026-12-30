// Functions of shared/nvflex/utility in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <float.h>
#include <stdlib.h>
#include <new>
#include <emmintrin.h>
#include "havok_base.h"
#include <intrin.h>
#include <string.h>
#include "hknpCollisionTypes.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/FlexCollisionPlane.h"
#include "types/FlexCollisionCapsule.h"
#include "types/FlexCollisionSphere.h"
#include "types/FlexCollisionTriangleMesh.h"
#include "types/FlexCollisionSDF.h"
#include "types/FlexCollisionGeometry.h"

// @f4 0x1402751e0  shared/nvflex/utility.cpp:902
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NVFlex_convertCompressedMeshShape {
#define NIPOINT3_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class hknpShapeCollectorWithInplaceTriangle;
class hknpCapsuleShape;
struct FlexTriangleMesh;


// src: Havok 2014.1.0 SDK, hknpShape (layout and virtual slots from the PDB
// record for this row); a private stand-in until include/ has the type.
// Unnamed slots are named by byte offset.
class hknpShape
{
  public:
    struct GetShapeKeysConfig
    {
        GetShapeKeysConfig() : unknown000(-1), unknown004(0), unknown008(0), getClassType(0) {}
        unsigned int unknown000;
        unsigned int unknown004;
        void *unknown008;
        unsigned int getClassType;
    };

    virtual ~hknpShape() {}
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual hknpShapeType::Enum getType() const;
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
    virtual int getShapeKeys(unsigned int *keys, int numKeys, unsigned int previousKey,
                             const GetShapeKeysConfig &config) const;
    virtual int getLeafShapes(const unsigned int *keys, int numKeys,
                              hknpShapeCollectorWithInplaceTriangle *collector) const;

    uint8_t unknown008_[8];
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    hkRefCountedProperties* m_properties;
    uint8_t unknown028_[8];
};

class hknpCompressedMeshShapeData;
class hknpCompressedMeshShape : public hknpShape
{
    uint8_t unknown030_[0x30];

  public:
    hknpCompressedMeshShapeData* dataAt060;
    uint8_t unknown068_[0x38];
};

class hknpInplaceTriangleShape : public hknpShape
{
  public:
    struct RelativeVectors
    {
        uint16_t count;
        uint16_t offset;
        __m128 *Data() { return reinterpret_cast<__m128 *>(reinterpret_cast<char *>(this) + offset); }
    };

    hknpInplaceTriangleShape() {}
    hknpInplaceTriangleShape(float radius);

    RelativeVectors vertices;
    uint8_t unknown034_[0xc];
    RelativeVectors planes;
    uint8_t unknown044_[0xac];

    bool IsQuad() { return vertices.Data()[3].m128_u16[6] == 3; }
};

// Layout offsets from this function's listing (the PDB has no record for
// this collector): the stand-in is unproven beyond those offsets.
class hknpShapeCollectorWithInplaceTriangle
{
  public:
    ~hknpShapeCollectorWithInplaceTriangle() {}
    hkTransformf transform;
    hkVector4f scale;
    unsigned int flags;
    hknpShape *shape;
    uint16_t tag;
    uint16_t unknown062_;
    hknpInplaceTriangleShape *triangle;
    hknpShape *parent;
    unsigned int key;
    unsigned int numKeys;
    uint8_t unknown080_[0x100];
    unsigned int childCount;
    hkVector4f corners[4];
    uint8_t unknown1d0_[0x240];
    uint64_t keyPath[2];
    unsigned int leafKey;
    uint16_t triangleFlags;
    uint8_t unknown426_[0x12];
    float radius;
    uint8_t unknown43c_[0x814];
    __declspec(align(16)) unsigned char triangleStorage[sizeof(hknpInplaceTriangleShape)];
};

class BSCRC32
{
  public:
    static void GenerateCRC(unsigned int &crc, const void *data, unsigned int length, unsigned int seed);
};

struct BSTScatterEntry
{
    NiPoint3 key;
    unsigned int index;
    BSTScatterEntry *next;
};
extern BSTScatterEntry BSTScatterTableKernel_deadbeef_NiPoint3_uint; // the scatter table's sentinel entry

// The table subobject at offset 8 of the map (the kernels are called on it).
class BSTDefaultScatterTable
{
  public:
    unsigned int unknown000;
    unsigned int capacity;
    unsigned int available;
    unsigned int nextFree;
    BSTScatterEntry *sentinel;
    uint64_t unknown018;
    BSTScatterEntry *entries;
};

extern void BSTScatterTableKernel_NoOpFunctor_NiPoint3_uint(const NiPoint3 *key,
                          const unsigned int *index); // the scatter clear's no-op previous-value functor
extern bool BSTScatterTableKernel_SetAt_NiPoint3_NoOpPreviousValueFunctor(BSTDefaultScatterTable *table, BSTScatterEntry *entries, unsigned int hash,
                          const NiPoint3 *key, const unsigned int *index, bool *inserted); // the scatter set-at kernel
extern void BSTScatterTableBase_Rehash_NiPoint3_uint(BSTDefaultScatterTable *table);                                  // the scatter table rehash

template <typename TMapKey, typename TMapValue, typename TMapTable> class BSTHashMap
{
  public:
    uint64_t unknown000;
    TMapTable table;

    BSTHashMap()
    {
        table.capacity = table.available = 0;
        table.nextFree = 0;
        table.sentinel = &BSTScatterTableKernel_deadbeef_NiPoint3_uint;
        table.entries = 0;
    }
    ~BSTHashMap();

    __forceinline void Clear()
    {
        if (table.entries)
        {
            unsigned int i = table.capacity;
            if (i)
            {
                // Q14: Traverse the table by the address of each next field.
                uintptr_t nextAddress = reinterpret_cast<uintptr_t>(&table.entries->next);
                do
                {
                    --i;
                    BSTScatterEntry **link = reinterpret_cast<BSTScatterEntry **>(nextAddress);
                    if (*link)
                    {
                        BSTScatterEntry *entry =
                            reinterpret_cast<BSTScatterEntry *>(nextAddress - offsetof(BSTScatterEntry, next));
                        BSTScatterTableKernel_NoOpFunctor_NiPoint3_uint(&entry->key, &entry->index);
                        *link = 0;
                    }
                    nextAddress += sizeof(BSTScatterEntry);
                } while (i);
            }
        }
        else
            table.capacity = 0;
        table.available = table.capacity;
        table.nextFree = table.capacity;
    }

    __forceinline BSTScatterEntry *Find(const NiPoint3 &key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, &key, sizeof(key), 0);
        BSTScatterEntry *result = 0;
        if (table.entries)
        {
            BSTScatterEntry *entry = &table.entries[hash & (table.capacity - 1)];
            if (entry && entry->next)
            {
                BSTScatterEntry *sentinel = table.sentinel;
                do
                {
                    if (entry->key.x == key.x && entry->key.y == key.y && entry->key.z == key.z)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019 0x141736ea0
static_assert(sizeof(FlexCollisionGeometry) == 16 && __alignof(FlexCollisionGeometry) == 8, "collision geometry");
namespace NVFlex
{
class PinnedArrayAllocator
{
  public:
    void *pBuffer;
    unsigned int uiAllocSize;
};

struct Quaternion
{
    float x;
    float y;
    float z;
    float w;
};

struct Triangle
{
    unsigned int a;
    unsigned int b;
    unsigned int c;
};

// src: PC_PDB_2019 0x140279ac0
struct CollisionObjectInfo
{
    unsigned ng, ns, g0, s0, idx;
    hknpBodyId bodyId;
    bool keepInCache, isStatic;
};
static_assert(sizeof(CollisionObjectInfo) == 28, "collision record");
static_assert(offsetof(CollisionObjectInfo, isStatic) == 25, "weld flag");
namespace timer
{
class CPU
{
};
} // namespace timer

template <typename TTimerType> class Timer
{
  public:
    Timer(const char *name);
    ~Timer();

  private:
    const char *name;
    double enterTime;
    bool disabled;
};

class CollisionGeometryCache
{
  public:
    FlexTriangleMesh *FindTriangleMesh(const hknpShape *shape, unsigned int key);
    FlexTriangleMesh *CreateTriangleMesh(const hknpShape *shape, unsigned int key);
};

void getConvexShape(
    CollisionGeometryCache *cache, BSTArray<NiPoint3, BSTArrayHeapAllocator> *vertices,
    BSTArray<Triangle, BSTArrayHeapAllocator> *indices, NiPoint3 *lower, NiPoint3 *upper, const hknpConvexShape &shape,
    const hkTransformf &trans, float scale, float flexRadius, bool bodyIsInCache, CollisionObjectInfo &objectInfo,
    BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMins, BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMaxs,
    BSTArray<NiPoint4, PinnedArrayAllocator> &positions, BSTArray<Quaternion, PinnedArrayAllocator> &rotations,
    BSTArray<NiPoint4, PinnedArrayAllocator> &prevPositions, BSTArray<Quaternion, PinnedArrayAllocator> &prevRotations,
    BSTArray<int, PinnedArrayAllocator> &offsets, BSTArray<int, PinnedArrayAllocator> &flags, const hknpShape *shapePtr,
    unsigned int key);
void getCapsuleShape(const hknpCapsuleShape &shape, const hkTransformf &trans, float scale, bool bodyIsInCache,
                     CollisionObjectInfo &objectInfo, BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
                     BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMins,
                     BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMaxs,
                     BSTArray<NiPoint4, PinnedArrayAllocator> &positions,
                     BSTArray<Quaternion, PinnedArrayAllocator> &rotations,
                     BSTArray<NiPoint4, PinnedArrayAllocator> &prevPositions,
                     BSTArray<Quaternion, PinnedArrayAllocator> &prevRotations,
                     BSTArray<int, PinnedArrayAllocator> &offsets, BSTArray<int, PinnedArrayAllocator> &flags);
void getCollisionShapeGeometry(
    const hknpShape &shape, const hkTransformf &trans, float scale, bool bodyIsInCache, CollisionObjectInfo &objectInfo,
    BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMins, BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMaxs,
    BSTArray<NiPoint4, PinnedArrayAllocator> &positions, BSTArray<Quaternion, PinnedArrayAllocator> &rotations,
    BSTArray<NiPoint4, PinnedArrayAllocator> &prevPositions, BSTArray<Quaternion, PinnedArrayAllocator> &prevRotations,
    BSTArray<int, PinnedArrayAllocator> &offsets, BSTArray<int, PinnedArrayAllocator> &flags);
void getMeshShape(
    const hknpShape &shape, FlexTriangleMesh *mesh, const hkTransformf &trans, float scale, bool bodyIsInCache,
    CollisionObjectInfo &objectInfo, BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMins, BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMaxs,
    BSTArray<NiPoint4, PinnedArrayAllocator> &positions, BSTArray<Quaternion, PinnedArrayAllocator> &rotations,
    BSTArray<NiPoint4, PinnedArrayAllocator> &prevPositions, BSTArray<Quaternion, PinnedArrayAllocator> &prevRotations,
    BSTArray<int, PinnedArrayAllocator> &offsets, BSTArray<int, PinnedArrayAllocator> &flags);
void convertCompressedMeshShape(
    CollisionGeometryCache *cache, const hknpCompressedMeshShape &shape, const hkTransformf &trans, float scale,
    float flexRadius, bool bodyIsInCache, CollisionObjectInfo &objectInfo,
    BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMins, BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMaxs,
    BSTArray<NiPoint4, PinnedArrayAllocator> &positions, BSTArray<Quaternion, PinnedArrayAllocator> &rotations,
    BSTArray<NiPoint4, PinnedArrayAllocator> &prevPositions, BSTArray<Quaternion, PinnedArrayAllocator> &prevRotations,
    BSTArray<int, PinnedArrayAllocator> &offsets, BSTArray<int, PinnedArrayAllocator> &flags);
} // namespace NVFlex

extern "C" void flexUpdateTriangleMesh(FlexTriangleMesh *mesh, void *vertices, void *indices, unsigned int numVertices,
                                       unsigned int numIndices, NiPoint3 *lower, NiPoint3 *upper, int flags);

extern hkTransformf g_vectorfConstants_29_m128_f32_0;
extern hkVector4f g_vectorfConstants_3_m128_f32_0;
extern hkSimdFloat32 g_vectorfConstants_35_m128_f32_0;
extern __m128 g_vectorfConstants_2_m128_f32_0;
extern __m128 hkVector4fComparison_maskToComparison_4_utility;
extern __m128 hkVector4fComparison_maskToComparison_8_utility;
extern __m128 hkVector4fComparison_maskToComparison_16_utility;
extern float fHk2BSScaleSC_utility;

static inline __m128 Dot3(__m128 a, __m128 b)
{
    __m128 p = _mm_mul_ps(a, b);
    return _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(p, p, 0), _mm_shuffle_ps(p, p, 0x55)), _mm_shuffle_ps(p, p, 0xaa));
}

static inline float ToFlexComponent(__m128 point, __m128 mask)
{
    __m128 component = _mm_and_ps(point, _mm_load_ps(mask.m128_f32));
    component = _mm_or_ps(_mm_shuffle_ps(component, component, 0x4e), component);
    return _mm_cvtss_f32(_mm_or_ps(component, _mm_shuffle_ps(component, component, 0xb1))) * fHk2BSScaleSC_utility;
}

typedef BSTHashMap<NiPoint3, unsigned int, BSTDefaultScatterTable> VertexMap;
extern VertexMap vertexToIndexMap_utility;
extern unsigned S2_utility;
extern void atexit_NVFlex_convertCompressedMeshShape_vertexToIndexMap();
static_assert(sizeof(BSTScatterEntry) == 24 && offsetof(BSTScatterEntry, next) == 16, "vertex table entry");
static_assert(sizeof(hknpInplaceTriangleShape) == 240, "triangle constructor copies 15 vectors");
static_assert(sizeof(hknpCompressedMeshShape) == 160, "mesh shape");
static_assert(offsetof(hknpShapeCollectorWithInplaceTriangle, triangleStorage) == 0xc50, "triangle storage");
// src: PC_PDB_2019 0x1402751e0
void NVFlex::convertCompressedMeshShape(NVFlex::CollisionGeometryCache *cache, const hknpCompressedMeshShape &shape,
                                        const hkTransformf &trans, float scale, float flexRadius, bool bodyIsInCache,
                                        NVFlex::CollisionObjectInfo &objectInfo,
                                        BSTArray<FlexCollisionGeometry, NVFlex::PinnedArrayAllocator> &geometries,
                                        BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator> &aabbMins,
                                        BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator> &aabbMaxs,
                                        BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator> &positions,
                                        BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator> &rotations,
                                        BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator> &prevPositions,
                                        BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator> &prevRotations,
                                        BSTArray<int, NVFlex::PinnedArrayAllocator> &offsets,
                                        BSTArray<int, NVFlex::PinnedArrayAllocator> &flags)
{
    Timer<timer::CPU> t("NVFlex::convertCompressedMeshShape");
    // Q14: Use the original storage, initialization guard and exit callback for the static vertex map.
    VertexMap &vertexToIndexMap = vertexToIndexMap_utility;
    if (!(S2_utility & 1))
    {
        S2_utility |= 1;
        new (&vertexToIndexMap) VertexMap();
        atexit(atexit_NVFlex_convertCompressedMeshShape_vertexToIndexMap);
    }
    bool weld = objectInfo.isStatic; // whether vertices weld through the static map
    if (weld)
    {
        vertexToIndexMap.Clear();
    }

    FlexTriangleMesh *triangleMesh = cache->FindTriangleMesh(&shape, -1);
    BSTArray<NiPoint3, BSTArrayHeapAllocator> vertices;
    {
        BSTArray<Triangle, BSTArrayHeapAllocator> indices;
        NiPoint3 lower(FLT_MAX, FLT_MAX, FLT_MAX);
        NiPoint3 upper(-FLT_MAX, -FLT_MAX, -FLT_MAX);
        unsigned int shapeKey = -1;

        hkTransformf worldTrans;
        hkVector4f hkv;
        unsigned int triVerts[4];

        unsigned int available = shape.getShapeKeys(&shapeKey, 1, shapeKey, hknpShape::GetShapeKeysConfig());
        // Q14: Initialize the counter after the first shape-key query.
        unsigned int convexNumber = 0;
        while (available && shapeKey != -1)
        {
            hknpShapeCollectorWithInplaceTriangle collector;
            collector.key = -1;
            collector.triangle = reinterpret_cast<hknpInplaceTriangleShape *>(collector.triangleStorage);
            collector.numKeys = 0;
            collector.childCount = 0;
            ::new (collector.triangleStorage) hknpInplaceTriangleShape(0.01f);
            collector.transform = g_vectorfConstants_29_m128_f32_0;
            collector.shape = 0;
            collector.parent = 0;
            collector.key = -1;
            collector.scale = g_vectorfConstants_3_m128_f32_0;
            collector.numKeys = 0;
            collector.childCount = 0;
            collector.flags = 8;
            hkSimdFloat32 epsilon;
            epsilon.m_real = g_vectorfConstants_35_m128_f32_0.m_real;
            if (g_vectorfConstants_29_m128_f32_0.getRotation().isApproximatelyEqualSimd(g_vectorfConstants_29_m128_f32_0.getRotation(), epsilon))
            {
                collector.flags |= 4;
                __m128 delta = _mm_sub_ps(_mm_load_ps(reinterpret_cast<const float *>(&g_vectorfConstants_29_m128_f32_0.getTranslation())),
                                          g_vectorfConstants_2_m128_f32_0);
                __m128 absolute = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(delta), 1), 1));
                if ((_mm_movemask_ps(
                         _mm_cmple_ps(absolute, _mm_load_ps(reinterpret_cast<const float *>(&g_vectorfConstants_35_m128_f32_0)))) &
                     7) == 7)
                    collector.flags |= 1;
            }
            collector.keyPath[0] = ~uint64_t(0);
            collector.keyPath[1] = ~uint64_t(0);
            collector.leafKey = -1;
            if (!shape.getLeafShapes(&shapeKey, 1, &collector))
                break;

            hknpShape *leafShape = collector.shape;
            if (!leafShape && triangleMesh)
            {
                available = shape.getShapeKeys(&shapeKey, 1, shapeKey, hknpShape::GetShapeKeysConfig());
                continue;
            }
            if (leafShape)
            {
                worldTrans.setMul(trans, collector.transform);
                leafShape = collector.shape;
            }
            else if (!triangleMesh)
            {
                // Materialize a triangle from the collector when no leaf was supplied.
                if (collector.flags & 0x10)
                {
                    // Snapshot the flags before writing the relative vertex and plane arrays.
                    const uint16_t shapeFlags = collector.triangleFlags;
                    hknpInplaceTriangleShape *triangleShape = collector.triangle;
                    __m128 *triangleVertices = triangleShape->vertices.Data();
                    __m128 *trianglePlanes = triangleShape->planes.Data();
                    __m128 a = _mm_sub_ps(collector.corners[1].m_quad, collector.corners[0].m_quad);
                    __m128 b = _mm_sub_ps(collector.corners[2].m_quad, collector.corners[0].m_quad);
                    __m128 crossed = _mm_sub_ps(_mm_mul_ps(a, _mm_shuffle_ps(b, b, 0xc9)),
                                                _mm_mul_ps(b, _mm_shuffle_ps(a, a, 0xc9)));
                    __m128 normal = _mm_shuffle_ps(crossed, crossed, 0xc9);
                    __m128 length = Dot3(normal, normal);
                    __m128 distance = _mm_sub_ps(_mm_setzero_ps(), Dot3(collector.corners[0].m_quad, normal));
                    __m128 upperHalf = _mm_unpackhi_ps(normal, distance);
                    __m128 plane = _mm_shuffle_ps(normal, upperHalf, 0xc4);
                    __m128 estimate = _mm_rsqrt_ps(length);
                    __m128 inverse =
                        _mm_mul_ps(_mm_sub_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_floatThree),
                                              _mm_mul_ps(_mm_mul_ps(estimate, length), estimate)),
                                   _mm_mul_ps(estimate, *reinterpret_cast<const __m128 *>(hkMath::hkSse_floatHalf)));
                    plane = _mm_mul_ps(plane, _mm_andnot_ps(_mm_cmple_ps(length, _mm_setzero_ps()), inverse));
                    for (unsigned int i = 0; i < 4; ++i)
                        triangleVertices[i] = collector.corners[i].m_quad;
                    for (unsigned int i = 0; i < 4; ++i)
                        triangleVertices[i].m128_u32[3] = 0x3f000000 + i;
                    trianglePlanes[0] = plane;
                    trianglePlanes[2] = plane;
                    trianglePlanes[3] = plane;
                    trianglePlanes[1] = _mm_xor_ps(plane, _mm_castsi128_ps(_mm_shuffle_epi32(
                                                              _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0)));
                    triangleShape->m_flags = shapeFlags;
                    triangleShape->m_convexRadius = collector.radius;
                    triangleShape->m_userData = collector.parent->m_userData;
                    if (!(triangleShape->m_flags & 0x1000))
                        triangleShape->vertices.Data()[3] = triangleShape->vertices.Data()[0];
                    leafShape = triangleShape;
                    collector.shape = leafShape;
                }
                collector.tag = static_cast<uint16_t>(collector.keyPath[0]);
            }

            switch (leafShape->getType())
            {
                case hknpShapeType::TRIANGLE:
                    if (!triangleMesh)
                    {
                        hknpInplaceTriangleShape *triangleShape = static_cast<hknpInplaceTriangleShape *>(leafShape);
                        for (ptrdiff_t i = 0; i < 4; ++i)
                        {
                            if (i >= 3 && !triangleShape->IsQuad())
                                continue;
                            hkv = *&triangleShape->vertices.Data()[i];
                            NiPoint3 hashVert(hkv.getComponent<0>(), hkv.getComponent<1>(), hkv.getComponent<2>());
                            // The game does separate existence and index lookups for welded vertices.
                            bool missing = true;
                            if (weld)
                                missing = vertexToIndexMap.Find(hashVert) == 0;
                            if (missing)
                            {
                                const unsigned int vertexIndex = vertices.size;
                                if (weld)
                                {
                                    const unsigned int newIndex = vertexIndex;
                                    unsigned int crc;
                                    BSCRC32::GenerateCRC(crc, &hashVert, sizeof(hashVert), 0);
                                    // Q14: Keep the calculated hash across table growth and insertion retries.
                                    const unsigned int hash = crc;
                                    bool inserted;
                                    while (!BSTScatterTableKernel_SetAt_NiPoint3_NoOpPreviousValueFunctor(&vertexToIndexMap.table, vertexToIndexMap.table.entries, hash,
                                                          &hashVert, &newIndex, &inserted))
                                        BSTScatterTableBase_Rehash_NiPoint3_uint(&vertexToIndexMap.table);
                                }
                                triVerts[i] = vertexIndex;
                                hkv.setTransformedPos(collector.transform, hkv);
                                NiPoint3 transformed;
                                transformed.x = ToFlexComponent(hkv.m_quad, hkVector4fComparison_maskToComparison_4_utility);
                                transformed.y = ToFlexComponent(hkv.m_quad, hkVector4fComparison_maskToComparison_8_utility);
                                transformed.z = ToFlexComponent(hkv.m_quad, hkVector4fComparison_maskToComparison_16_utility);
                                const float lowerx = lower.x < transformed.x ? lower.x : transformed.x;
                                const float lowery = lower.y < transformed.y ? lower.y : transformed.y;
                                const float lowerz = lower.z < transformed.z ? lower.z : transformed.z;
                                lower = NiPoint3(lowerx, lowery, lowerz);
                                const float upperx = upper.x > transformed.x ? upper.x : transformed.x;
                                const float uppery = upper.y > transformed.y ? upper.y : transformed.y;
                                const float upperz = upper.z > transformed.z ? upper.z : transformed.z;
                                upper = NiPoint3(upperx, uppery, upperz);
                                unsigned int added;
                                {
                                    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&vertices);
                                    added = vertices.AddUninitialized(functor, vertices.capacity, sizeof(NiPoint3));
                                }
                                if (added == -1)
                                    continue;
                                NiPoint3 *slot = static_cast<NiPoint3 *>(vertices.data) + added;
                                if (slot)
                                    *slot = transformed;
                            }
                            else
                            {
                                if (BSTScatterEntry *foundEntry = vertexToIndexMap.Find(hashVert))
                                    triVerts[i] = foundEntry->index;
                            }
                        }
                        unsigned int faceAdded;
                        {
                            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> faceFunctor(&indices);
                            faceAdded = indices.AddUninitialized(faceFunctor, indices.capacity, sizeof(Triangle));
                        }
                        Triangle *face = static_cast<Triangle *>(indices.data) + faceAdded;
                        if (face)
                        {
                            face->a = triVerts[0];
                            face->b = triVerts[1];
                            face->c = triVerts[2];
                        }
                        if (triangleShape->IsQuad())
                        {
                            unsigned int quadAdded;
                            {
                                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> quadFunctor(&indices);
                                quadAdded = indices.AddUninitialized(quadFunctor, indices.capacity, sizeof(Triangle));
                            }
                            Triangle *quadFace = static_cast<Triangle *>(indices.data) + quadAdded;
                            if (quadFace)
                            {
                                quadFace->a = triVerts[0];
                                quadFace->b = triVerts[2];
                                quadFace->c = triVerts[3];
                            }
                        }
                    }
                    break;
                case hknpShapeType::CONVEX:
                    ++convexNumber;
                    {
                        // The two skips in the original compare the exact bits of the world x coordinate.
                        unsigned int positionBits;
                        if (convexNumber == 35)
                        {
                            float positionX = float(worldTrans.getTranslation().getComponent<0>());
                            memcpy(&positionBits, &positionX, sizeof(positionBits));
                            if (positionBits != 0xc40b5274u)
                                goto processConvex;
                            break;
                        }
                        else if (convexNumber == 1)
                        {
                            float positionX = float(worldTrans.getTranslation().getComponent<0>());
                            memcpy(&positionBits, &positionX, sizeof(positionBits));
                            if (positionBits == 0x43d906fcu)
                                break;
                        }
                    }
                processConvex:
                    getConvexShape(0, &vertices, &indices, &lower, &upper,
                                   *reinterpret_cast<const hknpConvexShape *>(leafShape), worldTrans,
                                   float(collector.scale.getComponent<0>()) * scale, flexRadius, bodyIsInCache,
                                   objectInfo, geometries, aabbMins, aabbMaxs, positions, rotations, prevPositions,
                                   prevRotations, offsets, flags, &shape, shapeKey);
                    break;
                case hknpShapeType::CAPSULE:
                    getCapsuleShape(*reinterpret_cast<const hknpCapsuleShape *>(leafShape), worldTrans,
                                    float(collector.scale.getComponent<0>()) * scale, bodyIsInCache, objectInfo,
                                    geometries, aabbMins, aabbMaxs, positions, rotations, prevPositions, prevRotations,
                                    offsets, flags);
                    break;
                case hknpShapeType::CONVEX_POLYTOPE:
                case hknpShapeType::SPHERE:
                case hknpShapeType::SCALED_CONVEX:
                    getCollisionShapeGeometry(*leafShape, worldTrans, float(collector.scale.getComponent<0>()) * scale,
                                              bodyIsInCache, objectInfo, geometries, aabbMins, aabbMaxs, positions,
                                              rotations, prevPositions, prevRotations, offsets, flags);
                    break;
            }
            available = shape.getShapeKeys(&shapeKey, 1, shapeKey, hknpShape::GetShapeKeysConfig());
        }

        if (!triangleMesh && indices.size > 0)
        {
            triangleMesh = cache->CreateTriangleMesh(&shape, -1);
            flexUpdateTriangleMesh(triangleMesh, vertices.data, indices.data, vertices.size, indices.size, &lower,
                                   &upper, 0);
        }
        if (triangleMesh)
            getMeshShape(shape, triangleMesh, trans, scale, bodyIsInCache, objectInfo, geometries, aabbMins, aabbMaxs,
                         positions, rotations, prevPositions, prevRotations, offsets, flags);
        if (indices.QBuffer())
        {
            indices.Deallocate();
            indices.size = 0;
        }
    }
    if (vertices.QBuffer())
    {
        vertices.Deallocate();
        vertices.size = 0;
    }
}
}   // namespace ns_NVFlex_convertCompressedMeshShape
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140277800  shared/nvflex/utility.cpp:1044
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_NVFlex_getConvexShape {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141736ea0

namespace NVFlex
{
class PinnedArrayAllocator
{
  public:
    bool Allocate(uint32_t count, uint32_t size);
    bool Reallocate(uint32_t minimum, uint32_t front, uint32_t shift, uint32_t back, uint32_t size);
    void Deallocate();

    void *data;
    uint32_t capacity;
};

struct Triangle
{
    uint32_t a, b, c;
};

struct Quaternion
{
    float x, y, z, w;
};

// src: PC_PDB_2019 0x140279ac0
struct CollisionObjectInfo
{
    unsigned ng, ns, g0, s0, idx;
    hknpBodyId bodyId;
    bool keepInCache, isStatic;
};
static_assert(sizeof(CollisionObjectInfo) == 28, "collision record");
static_assert(offsetof(CollisionObjectInfo, isStatic) == 25, "weld flag");

namespace timer
{
class CPU;
}

template <class Clock> class Timer
{
  public:
    explicit Timer(const char *name);
    ~Timer();

  private:
    const char *name;
    double start;
    bool enabled;
};
} // namespace NVFlex

#define NIPOINT4_SPECIAL_MEMBERS
typedef NiPoint4 FlexVector;
typedef NiPoint3 Point;
typedef NVFlex::Triangle Face;

struct FlexCapsuleGeometry
{
    float radius, halfLength;
};

union FlexCollisionGeometry {
    FlexCapsuleGeometry capsule;
    float data[4];
    struct
    {
        struct FlexTriangleMesh *mesh;
        float scale;
    } triangleMesh;
};
typedef hkRotationf Basis;

inline Basis MakeBasis(__m128 x, __m128 y, __m128 z)
{
    Basis basis;
    basis.getColumn<0>().getQuad() = x;
    basis.getColumn<1>().getQuad() = y;
    basis.getColumn<2>().getQuad() = z;
    return basis;
}

inline const hkVector4f &HavokVector(const __m128 &vector)
{
    return reinterpret_cast<const hkVector4f &>(vector);
}

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
  public:
    BSTArray() {}
    BSTArray(uint32_t count, uint32_t reserved);
    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    T &operator[](uint32_t index) { return static_cast<T *>(data)[index]; }
    uint32_t Add();
    uint32_t Append()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return AddUninitialized(functor, capacity, sizeof(T));
    }
    void AppendZeroQuaternion()
    {
        uint32_t index = Append();
        if (index != uint32_t(-1))
        {
            T *slot = &(*this)[index];
            if (slot)
            {
                slot->x = 0.f;
                slot->y = 0.f;
                slot->z = 0.f;
                slot->w = 0.f;
            }
        }
    }

    T *Grow(bool checkIndex)
    {
        uint32_t index = Append();
        return checkIndex && index == ~0u ? 0 : static_cast<T *>(data) + index;
    }
};

typedef BSTArray<NiPoint3, BSTArrayHeapAllocator> VertexArray;
typedef BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator> TriangleArray;
typedef BSTArray<int, BSTArrayHeapAllocator> IndexArray;
typedef BSTArray<FlexCollisionGeometry, NVFlex::PinnedArrayAllocator> FlexGeometryArray;
typedef BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator> FlexVectorArray;
typedef BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator> FlexRotationArray;
typedef BSTArray<int, NVFlex::PinnedArrayAllocator> FlexIndexArray;

extern const float fHk2BSScaleSC_utility;
extern const __m128 hkVector4fComparison_maskToComparison_4_utility, hkVector4fComparison_maskToComparison_8_utility, hkVector4fComparison_maskToComparison_16_utility;

inline float Component(__m128 value, __m128 mask, float units = fHk2BSScaleSC_utility)
{
    __m128 part = _mm_and_ps(value, _mm_load_ps(mask.m128_f32));
    part = _mm_or_ps(_mm_shuffle_ps(part, part, 0x4e), part);
    return _mm_cvtss_f32(_mm_or_ps(part, _mm_shuffle_ps(part, part, 0xb1))) * units;
}
inline float BoundComponent(__m128 value, __m128 mask, float units)
{
    __m128 part = _mm_and_ps(mask, value);
    part = _mm_or_ps(_mm_shuffle_ps(part, part, 0x4e), part);
    return _mm_cvtss_f32(_mm_or_ps(_mm_shuffle_ps(part, part, 0xb1), part)) * units;
}
inline __m128 LengthSquared(__m128 vec)
{
    __m128 sq = _mm_mul_ps(vec, vec);
    return _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(sq, sq, 0), _mm_shuffle_ps(sq, sq, 0x55)),
                      _mm_shuffle_ps(sq, sq, 0xaa));
}
inline __m128 RefinedInverse(__m128 sq)
{
    __m128 inv = _mm_rsqrt_ps(sq);
    const __m128 half = *reinterpret_cast<const __m128 *>(hkMath::hkSse_floatHalf);
    const __m128 three = *reinterpret_cast<const __m128 *>(hkMath::hkSse_floatThree);
    __m128 corrected = _mm_mul_ps(_mm_mul_ps(half, inv), _mm_sub_ps(three, _mm_mul_ps(_mm_mul_ps(inv, sq), inv)));
    return corrected;
}
inline __m128 Cross(const __m128 &a, __m128 b)
{
    __m128 delta = _mm_sub_ps(_mm_mul_ps(a, _mm_shuffle_ps(b, b, 0xc9)), _mm_mul_ps(_mm_shuffle_ps(a, a, 0xc9), b));
    return _mm_shuffle_ps(delta, delta, 0xc9);
}

// Q14: Pass the second edge first to keep the face loads in their original order.
// The normal follows the winding of the triangle, edgeA crossed with edgeB.
inline __m128 FaceCross(const __m128 &edgeB, const __m128 &edgeA)
{
    __m128 delta = _mm_sub_ps(_mm_mul_ps(edgeA, _mm_shuffle_ps(edgeB, edgeB, 0xc9)),
                              _mm_mul_ps(_mm_shuffle_ps(edgeA, edgeA, 0xc9), edgeB));
    return _mm_shuffle_ps(delta, delta, 0xc9);
}

struct Bounds
{
    __m128 lower, upper;
};
class hknpShape;
struct ShapeDispatch
{
    void *methods[6];
    void (*getBounds)(const hknpShape *, const hkTransformf *, Bounds *);
};
struct RelativeVertices
{
    uint16_t count, offset;
    // Offsets are in bytes relative to this header. Each vertex occupies 16 bytes.
    const __m128 &operator[](ptrdiff_t i) const
    {
        return *reinterpret_cast<const __m128 *>(reinterpret_cast<const char *>(this) + (offset + i * sizeof(__m128)));
    }
    const __m128 *Data() const
    {
        return reinterpret_cast<const __m128 *>(reinterpret_cast<const char *>(this) + offset);
    }
};
class hknpShape
{
  public:
    ShapeDispatch *ops;
    uintptr_t references;
    uint32_t type;
    float radius;
    uintptr_t userData;
    hkRefCountedProperties* properties;
    uintptr_t padding;
};

class __declspec(align(16)) hknpConvexShape : public hknpShape
{
  public:
    RelativeVertices vertices;
};
static_assert(sizeof(hknpConvexShape) == 64, "Convex shape layout");
struct hkGeometry : hkReferencedObject
{
    struct Triangle
    {
        int m_indices[3];
        int m_material;
    };

    virtual ~hkGeometry();
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

struct hkStridedVertices
{
    const void *m_vertices;
    int m_numVertices, m_striding;
};

class hkGeometryUtility
{
  public:
    static void createConvexGeometry(const hkStridedVertices &, hkGeometry &, hkArray<hkVector4f> &);
};

namespace hkcdTriangleUtil
{
unsigned int isDegenerate(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &);
}
struct FlexTriangleMesh;

namespace NVFlex
{
class CollisionGeometryCache
{
  public:
    FlexTriangleMesh *FindTriangleMesh(const hknpShape *, unsigned int);
    FlexTriangleMesh *CreateTriangleMesh(const hknpShape *, unsigned int);
};

void getHullEdges2d(VertexArray &vertices, IndexArray &perimeter);
void convertVerticesConvex(const hknpConvexShape &, float, bool, CollisionObjectInfo &, FlexGeometryArray &,
                           FlexIndexArray &);
void getMeshShape(const hknpShape &, FlexTriangleMesh *, const hkTransformf &, float, bool, CollisionObjectInfo &,
                  FlexGeometryArray &, FlexVectorArray &, FlexVectorArray &, FlexVectorArray &, FlexRotationArray &,
                  FlexVectorArray &, FlexRotationArray &, FlexIndexArray &, FlexIndexArray &);
} // namespace NVFlex
extern float fBS2HkScaleSC_utility;
extern Point NiPoint3_ZERO;
extern "C" void flexUpdateTriangleMesh(FlexTriangleMesh *, void *, void *, unsigned, unsigned, Point *, Point *, int);

static inline __m128 Dot(__m128 a, __m128 b)
{
    __m128 product = _mm_mul_ps(a, b);
    return _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(product, product, 0x55), _mm_shuffle_ps(product, product, 0)),
                      _mm_shuffle_ps(product, product, 0xaa));
}
static inline __m128 Unit(__m128 v)
{
    __m128 sq = LengthSquared(v);
    return _mm_mul_ps(v, _mm_andnot_ps(_mm_cmple_ps(sq, _mm_setzero_ps()), RefinedInverse(sq)));
}
static inline float Length(__m128 v)
{
    __m128 sq = LengthSquared(v);
    return _mm_cvtss_f32(_mm_andnot_ps(_mm_cmple_ps(sq, _mm_setzero_ps()), _mm_mul_ps(sq, RefinedInverse(sq))));
}
static inline Basis ProjectedBasis(__m128 normal, __m128 edge, float &inverseLength)
{
    __m128 x = _mm_sub_ps(edge, _mm_mul_ps(Dot(edge, normal), normal));
    inverseLength = 1.f / Length(x);
    x = _mm_mul_ps(x, _mm_set1_ps(inverseLength));
    __m128 y = Cross(normal, x);
    Basis basis = MakeBasis(x, y, normal);
    basis._setTranspose(basis);
    return basis;
}
// The transform here is always the identity. Keep the three column products in
// the four-vertex loop so the compiler can share their loads across iterations.
static __forceinline void IncludeIdentityVertex(__m128 point, __m128 &lo, __m128 &hi, const hkRotationf &identity)
{
    __m128 rotated = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(point, point, 0x55),
                                                      _mm_load_ps(g_vectorfConstants[HK_QUADREAL_0100].m128_f32)),
                                           _mm_mul_ps(_mm_shuffle_ps(point, point, 0), identity.getColumn<0>().m_quad)),
                                _mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), g_vectorfConstants[HK_QUADREAL_0010]));
    lo = _mm_min_ps(lo, rotated);
    hi = _mm_max_ps(hi, rotated);
}
static inline void Visit(const int &index, unsigned char *visited, hkArray<int> &unique)
{
    if (!visited[index])
    {
        visited[index] = true;
        unique.pushBack(index);
    }
}
struct SimdScalar
{
    __m128 value;
    int operator<(const SimdScalar &other) const { return _mm_ucomilt_ss(value, other.value); }
    int operator>(const SimdScalar &other) const { return _mm_ucomigt_ss(value, other.value); }
};

template <int shuffle> inline SimdScalar Lane(__m128 v)
{
    SimdScalar out = {_mm_shuffle_ps(v, v, shuffle)};
    return out;
}
inline SimdScalar MinYZ(__m128 v)
{
    return Lane<0x55>(v) < Lane<0xaa>(v) ? Lane<0x55>(v) : Lane<0xaa>(v);
}
inline SimdScalar MinXYZ(__m128 v)
{
    return Lane<0>(v) < MinYZ(v) ? Lane<0>(v) : MinYZ(v);
}
inline SimdScalar MaxYZ(__m128 v)
{
    return Lane<0x55>(v) > Lane<0xaa>(v) ? Lane<0x55>(v) : Lane<0xaa>(v);
}
inline SimdScalar MaxXYZ(__m128 v)
{
    return Lane<0>(v) > MaxYZ(v) ? Lane<0>(v) : MaxYZ(v);
}
namespace NVFlex
{
// Q14: Return the four components by value so the local rotation can expire
// before the position and rotation buffers are updated.
inline hkVector4f QuaternionVector(const Basis &basis)
{
    hkQuaternionf rotation;
    rotation.set(basis);
    return rotation.m_vec;
}

// src: PC_PDB_2019 0x140277800
void getConvexShape(CollisionGeometryCache *cache, VertexArray *vertices_p, TriangleArray *indices_p,
                    NiPoint3 *lower_p, NiPoint3 *upper_p, const hknpConvexShape &s,
                    const hkTransformf &trans, float scale, float flexRadius, bool bodyIsInCache,
                    CollisionObjectInfo &objectInfo, FlexGeometryArray &geometries, FlexVectorArray &aabbMins,
                    FlexVectorArray &aabbMaxs, FlexVectorArray &positions, FlexRotationArray &rotations,
                    FlexVectorArray &prevPositions, FlexRotationArray &prevRotations, FlexIndexArray &offsets,
                    FlexIndexArray &flags, const hknpShape *parent, unsigned key)
{
    Timer<timer::CPU> t("NVFlex::getConvexShape");
    Bounds aabb;
    const hknpConvexShape *shape = &s;
    const hkTransformf *transform = &trans;
    const RelativeVertices &source = shape->vertices;
    const int count = s.vertices.count;
    if (count >= 4)
    {
        const __m128 signMask =
            _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
        __m128 lo = g_vectorfConstants[HK_QUADREAL_MAX], hi = _mm_xor_ps(lo, signMask);
        const __m128 *points = source.Data();
        for (int remaining = source.count; remaining > 0; remaining -= 4)
        {
            const hkRotationf rotation = hkRotationf::getIdentity();
            const __m128 first = points[0], second = points[1], third = points[2], fourth = points[3];
            points += 4;
            IncludeIdentityVertex(first, lo, hi, rotation);
            IncludeIdentityVertex(second, lo, hi, rotation);
            IncludeIdentityVertex(third, lo, hi, rotation);
            IncludeIdentityVertex(fourth, lo, hi, rotation);
        }
        // Apply the identity translation to the lower bound first.
        _mm_store_ps(lo.m128_f32, _mm_add_ps(lo, g_vectorfConstants[HK_QUADREAL_0001]));
        hi = _mm_add_ps(hi, g_vectorfConstants[HK_QUADREAL_0001]);
        const __m128 extent = _mm_sub_ps(hi, lo);
        float smallest = _mm_cvtss_f32(MinXYZ(extent).value);
        float largest = _mm_cvtss_f32(MaxXYZ(extent).value);
        FlexTriangleMesh *mesh = cache ? cache->FindTriangleMesh(parent ? parent : shape, key) : 0;
        VertexArray vertices_np;
        TriangleArray indices_np;
        VertexArray &vertices = vertices_p ? *vertices_p : vertices_np;
        TriangleArray &faces = indices_p ? *indices_p : indices_np;
        Point lower_np(FLT_MAX, FLT_MAX, FLT_MAX), upper_np(-FLT_MAX, -FLT_MAX, -FLT_MAX);
        Point &low = lower_p ? *lower_p : lower_np;
        Point &high = upper_p ? *upper_p : upper_np;
        if (shape->radius == 0 && smallest >= 1.0e-7f)
            goto simpleShape;
        if (largest < smallest * 42.0f)
        {
            bool found = false;
            __m128 normal;
            // The original walks the entire range and keeps the last valid normal.
            int candidate = count - 2;
            for (; candidate > 0; --candidate)
            {
                points = source.Data();
                hkSimdFloat32 tolerance;
                tolerance.m_real = _mm_set1_ps(1.e-7f);
                if (!hkcdTriangleUtil::isDegenerate(HavokVector(points[0]), HavokVector(points[candidate]),
                                                    HavokVector(points[count - 1]), tolerance))
                {
                    found = true;
                    hkVector4f n, edge0, edge1;
                    edge0.m_quad = _mm_sub_ps(source[candidate], source[0]);
                    edge1.m_quad = _mm_sub_ps(source[ptrdiff_t(count) - 1], source[0]);
                    n.setCross(edge0, edge1);
                    n.normalize<3>();
                    normal = n.m_quad;
                }
            }
            if (!found)
                goto finishArrays;
            // The countdown ends at zero. This can leave a zero projection edge and needs runtime review.
            float inverseLength;
            Basis R = ProjectedBasis(normal, _mm_sub_ps(source[candidate], source[0]), inverseLength);
            float minHeight = 0, maxHeight = 0;
            // Q14: MSVC 2012 uses R15 for the index and R12 for the byte offset
            // when the entry guard and the pointer-sized end test are separate.
            ptrdiff_t i = 1;
            const ptrdiff_t endIndex = count;
            while (i < count)
            {
                hkVector4f outMe;
                outMe.getQuad() = _mm_sub_ps(source[i], source[0]);
                outMe.setRotatedDir(R, outMe);
                float z = outMe(2);
                if (z < minHeight)
                    minHeight = z;
                if (z > maxHeight)
                    maxHeight = z;
                if (maxHeight - minHeight > 0.002f)
                {
                    goto simpleShape;
                }
                if (++i >= endIndex)
                    break;
            }
        }

        {
            float radius = shape->radius * scale;
            hkStridedVertices vertData;
            hkArray<hkVector4f> planes;
            vertData.m_vertices = s.vertices.Data();
            vertData.m_numVertices = source.count;
            vertData.m_striding = sizeof(hkVector4f);
            hkGeometry outGeom;
            hkGeometryUtility::createConvexGeometry(vertData, outGeom, planes);
            const int triangleCount = outGeom.m_triangles.getSize();
            hkArray<unsigned char> visited(outGeom.m_vertices.getSize(), 0);
            hkArray<int> usedVertIdx;
            __m128 faceNormal = _mm_set_ps(0.f, 0.f, 0.f, -2.f);

            for (int i = 0; i < triangleCount; ++i)
            {
                __m128 corners[3];
                for (int j = 0; j < 3; ++j)
                    corners[j] = outGeom.m_vertices[outGeom.m_triangles[i].m_indices[j]].getQuad();
                // Q14: Pass the broadcast tolerance directly so MSVC prepares R9 before storing it.
                if (hkcdTriangleUtil::isDegenerate(HavokVector(corners[0]), HavokVector(corners[1]),
                                                   HavokVector(corners[2]),
                                                   hkSimdFloat32::convert(_mm_set1_ps(1.e-6f))))
                    continue;
                __m128 normal = Unit(FaceCross(_mm_sub_ps(corners[2], corners[0]),
                                                 _mm_sub_ps(corners[1], corners[0])));
                // Broadcast the saved normal's X component to test the -2 sentinel.
                if (_mm_cvtss_f32(_mm_shuffle_ps(faceNormal, faceNormal, 0)) == -2.0f)
                    faceNormal = normal;
                float rounding = shape->radius;
                hkVector4f expansion;
                expansion.set(rounding, rounding, rounding, 0.0f);
                // Scale the working normal in place, keeping the saved unit normal intact.
                normal = _mm_mul_ps(normal, expansion.getQuad());
                const hkGeometry::Triangle &faceIndices = outGeom.m_triangles[i];
                Visit(faceIndices.m_indices[0], visited.begin(), usedVertIdx);
                Visit(faceIndices.m_indices[1], visited.begin(), usedVertIdx);
                Visit(faceIndices.m_indices[2], visited.begin(), usedVertIdx);
                if (!mesh)
                {
                    unsigned base = vertices.size;
                    for (unsigned j = 0; j < 3; ++j)
                    {
                        corners[j] = _mm_add_ps(corners[j], normal);
                        Point v;
                        v.x = Component(corners[j], hkVector4fComparison_maskToComparison_4_utility);
                        v.y = Component(corners[j], hkVector4fComparison_maskToComparison_8_utility);
                        v.z = Component(corners[j], hkVector4fComparison_maskToComparison_16_utility);
                        const float lowx = low.x < v.x ? low.x : v.x;
                        const float lowy = low.y < v.y ? low.y : v.y;
                        const float lowz = low.z < v.z ? low.z : v.z;
                        low.x = lowx;
                        low.y = lowy;
                        low.z = lowz;
                        const float highx = high.x > v.x ? high.x : v.x;
                        const float highy = high.y > v.y ? high.y : v.y;
                        const float highz = high.z > v.z ? high.z : v.z;
                        high.x = highx;
                        high.y = highy;
                        high.z = highz;
                        Point *point = vertices.Grow(true);
                        if (point)
                        {
                            point->x = v.x;
                            point->y = v.y;
                            point->z = v.z;
                        }
                    }
                    Face tri = {base, base + 1, base + 2};
                    Face *face = faces.Grow(false);
                    if (face)
                    {
                        face->b = tri.b;
                        face->c = tri.c;
                        face->a = tri.a;
                    }
                }
            }
            if (cache && faces.size)
            {
                mesh = cache->CreateTriangleMesh(parent ? parent : shape, key);
                flexUpdateTriangleMesh(mesh, vertices.data, faces.data, vertices.size, faces.size, &low, &high, 0);
            }
            if (mesh)
                getMeshShape(s, mesh, trans, scale, bodyIsInCache, objectInfo, geometries, aabbMins, aabbMaxs, positions, rotations,
                             prevPositions, prevRotations, offsets, flags);
            if (radius > fBS2HkScaleSC_utility * flexRadius && usedVertIdx.getSize() > 2)
            {
                __m128 origin = outGeom.m_vertices[usedVertIdx[0]].getQuad();
                __m128 edge = _mm_sub_ps(outGeom.m_vertices[usedVertIdx[1]].getQuad(), origin);
                float invLength;
                Basis R = ProjectedBasis(faceNormal, edge, invLength);
                VertexArray pts2d(usedVertIdx.getSize(), usedVertIdx.getSize());
                pts2d[0] = NiPoint3_ZERO;
                pts2d[0].z = static_cast<float>(usedVertIdx[0]);
                for (int i = 1; i < usedVertIdx.getSize(); ++i)
                {
                    hkVector4f outMe;
                    outMe.getQuad() =
                        _mm_sub_ps(outGeom.m_vertices[usedVertIdx[i]].getQuad(), outGeom.m_vertices[usedVertIdx[0]].getQuad());
                    outMe.setRotatedDir(R, outMe);
                    pts2d[i].x = outMe(0);
                    float amount = invLength;
                    pts2d[i].x *= invLength;
                    float yCoord = _mm_cvtss_f32(_mm_set1_ps(outMe(1)));
                    pts2d[i].y = yCoord;
                    pts2d[i].y *= amount;
                    pts2d[i].z = static_cast<float>(usedVertIdx[i]);
                }
                IndexArray perimeter;
                getHullEdges2d(pts2d, perimeter);
                // The position and rotation buffers are distinct and do not overlap the conversion constant.
                const float *__restrict unitScale = &fHk2BSScaleSC_utility;
                unsigned previous = perimeter.size - 1;
                for (unsigned i = 0; static_cast<int>(i) < static_cast<int>(perimeter.size) && i != previous; ++i)
                {
                    unsigned index = objectInfo.ns + objectInfo.s0;
                    unsigned capsule = objectInfo.ng + objectInfo.g0;
                    if (!bodyIsInCache)
                    {
                        aabbMins.Append();
                        aabbMaxs.Append();
                        offsets.Append();
                        positions.Append();
                        rotations.AppendZeroQuaternion();
                        prevPositions.Append();
                        prevRotations.AppendZeroQuaternion();
                        geometries.Append();
                        flags.Append();
                        ++objectInfo.ng;
                    }
                    ++objectInfo.ns;
                    hkVector4f m_a, transformedEnd;
                    m_a.setTransformedPos(trans, outGeom.m_vertices[perimeter[i]]);
                    transformedEnd.setTransformedPos(trans, outGeom.m_vertices[perimeter[previous]]);

                    hkVector4f middle;
                    middle.setAdd(m_a, transformedEnd);
                    middle.m_quad = _mm_mul_ps(middle.m_quad, _mm_set1_ps(0.5f));
                    __m128 center = middle.m_quad;
                    __m128 axis = _mm_sub_ps(m_a.getQuad(), center);
                    float halfLength = Length(axis);
                    axis = _mm_mul_ps(axis, _mm_set1_ps(1.f / halfLength));
                    __m128 axisYZX = _mm_shuffle_ps(axis, axis, 0xc9);
                    __m128 ref = _mm_set_ps(0.f, 0.f, 0.f, 1.f);
                    __m128 refYZX = _mm_shuffle_ps(ref, ref, 0xc9);
                    __m128 ba = _mm_mul_ps(axis, refYZX);
                    __m128 ab = _mm_mul_ps(ref, axisYZX);
                    __m128 delta = _mm_sub_ps(ab, ba);
                    __m128 tangent = _mm_shuffle_ps(delta, delta, 0xc9);
                    float tangentLength = Length(tangent);
                    Basis axisBasis = hkRotationf::getIdentity();
                    if (tangentLength > 1.0e-6)
                    {
                        tangent = _mm_mul_ps(tangent, _mm_set1_ps(1.f / tangentLength));
                        __m128 lhs = _mm_mul_ps(axis, _mm_shuffle_ps(tangent, tangent, 0xc9));
                        __m128 rhs = _mm_mul_ps(tangent, axisYZX);
                        __m128 normal = _mm_sub_ps(lhs, rhs);
                        Basis R2 = MakeBasis(axis, tangent, _mm_shuffle_ps(normal, normal, 0xc9));
                        axisBasis.mul(R2);
                    }
                    // Q14: Keep X by value to preserve the original capsule store addressing.
                    const float px = Component(center, hkVector4fComparison_maskToComparison_4_utility);
                    const float &py = Component(center, hkVector4fComparison_maskToComparison_8_utility);
                    const float &pz = Component(center, hkVector4fComparison_maskToComparison_16_utility);
                    const hkVector4f orientation = QuaternionVector(axisBasis);
                    const float units = fHk2BSScaleSC_utility;
                    // Q14: Read W after acquiring the position buffer on each path.
                    if (bodyIsInCache)
                    {
                        Quaternion q;
                        const NiPoint4::NiPoint4Struct &current = positions[index].v;
                        const float qw = orientation.m_quad.m128_f32[3];
                        NiPoint4::NiPoint4Struct &prior = prevPositions[index].v;
                        // Q14: The three temporaries hold position Y, Z, W until the
                        // previous position is saved, then quaternion X, Y, Z.
                        float c2 = _mm_cvtss_f32(_mm_load_ss(&current.w));
                        const float *__restrict currentZ = &current.z;
                        float c1 = _mm_cvtss_f32(_mm_load_ss(currentZ));
                        const float *__restrict currentY = &current.y;
                        float c0 = _mm_cvtss_f32(_mm_load_ss(currentY));
                        const float x0 = current.x;
                        prior.x = x0;
                        prior.y = c0;
                        prior.z = c1;
                        prior.w = c2;
                        c0 = orientation.m_quad.m128_f32[0];
                        c1 = orientation.m_quad.m128_f32[1];
                        c2 = orientation.m_quad.m128_f32[2];
                        prevRotations[index] = rotations[index];
                        positions[index].Set(px, py, pz, 1.f);
                        q.w = qw;
                        q.x = c0;
                        q.y = c1;
                        q.z = c2;
                        rotations[index] = q;
                    }
                    else
                    {
                        NiPoint4 *__restrict currentPositions = static_cast<NiPoint4 *>(positions.data);
                        const float qw = orientation.m_quad.m128_f32[3];
                        FlexCollisionGeometry g;
                        const float &qx = orientation.m_quad.m128_f32[0];
                        g.capsule.halfLength = fHk2BSScaleSC_utility * halfLength;
                        float qy = orientation.m_quad.m128_f32[1];
                        float qz = orientation.m_quad.m128_f32[2];
                        currentPositions[index].Set(px, py, pz, 1.0f);
                        // Q14: Read X between the current and previous position writes.
                        Quaternion q = {qx, qy, qz, qw};
                        NiPoint4 *__restrict previousPosition = static_cast<NiPoint4 *>(prevPositions.data) + index;
                        previousPosition->Set(px, py, pz, 1.0f);
                        Quaternion *__restrict currentRotation = &rotations[index];
                        *currentRotation = q;
                        Quaternion *__restrict previousRotations = static_cast<Quaternion *>(prevRotations.data);
                        previousRotations[index] = q;
                        g.capsule.radius = radius * (*unitScale);
                        offsets[index] = static_cast<int>(capsule);
                        geometries[capsule] = g;
                        flags[index] = 1;
                    }
                    // Q14: Keep the scale in the low lane for the last two upper-bound components.
                    const __m128 unitLane = _mm_set_ss(units);
                    hkVector4f boundsRadius;
                    boundsRadius.set(radius, radius, radius, 0.0f);
                    __m128 padding = boundsRadius.getQuad();
                    // Read both endpoints again after forming the orientation.
                    __m128 lo = _mm_sub_ps(_mm_min_ps(m_a.getQuad(), transformedEnd.getQuad()), padding);
                    __m128 hi = _mm_add_ps(_mm_max_ps(m_a.getQuad(), transformedEnd.getQuad()), padding);
                    const float &lox = Component(lo, hkVector4fComparison_maskToComparison_4_utility, units);
                    const float &loy = BoundComponent(lo, hkVector4fComparison_maskToComparison_8_utility, units);
                    const float &loz = BoundComponent(lo, hkVector4fComparison_maskToComparison_16_utility, units);
                    const float &hix = Component(hi, hkVector4fComparison_maskToComparison_4_utility, units);
                    __m128 upperY = _mm_and_ps(hkVector4fComparison_maskToComparison_8_utility, hi);
                    upperY = _mm_or_ps(_mm_shuffle_ps(upperY, upperY, 0x4e), upperY);
                    const float &hiy = _mm_cvtss_f32(
                        _mm_mul_ss(_mm_or_ps(_mm_shuffle_ps(upperY, upperY, 0xb1), upperY), unitLane));
                    __m128 upperZ = _mm_and_ps(hkVector4fComparison_maskToComparison_16_utility, hi);
                    upperZ = _mm_or_ps(_mm_shuffle_ps(upperZ, upperZ, 0x4e), upperZ);
                    const float &hiz = _mm_cvtss_f32(
                        _mm_mul_ss(_mm_or_ps(_mm_shuffle_ps(upperZ, upperZ, 0xb1), upperZ), unitLane));
                    NiPoint4 &lo4 = aabbMins[index];
                    lo4.v.x = lox;
                    lo4.v.y = loy;
                    lo4.v.z = loz;
                    lo4.v.w = 0.0f;
                    NiPoint4 &hi4 = aabbMaxs[index];
                    hi4.v.x = hix;
                    hi4.v.y = hiy;
                    hi4.v.z = hiz;
                    hi4.v.w = 0.0f;
                    previous = i;
                }
            }
        }
        goto finishArrays;
    simpleShape: {
        unsigned index = objectInfo.s0 + objectInfo.ns;
        if (!bodyIsInCache)
        {
            aabbMins.Append();
            aabbMaxs.Append();
            offsets.Append();
            positions.Append();
            rotations.Add();
            prevPositions.Append();
            prevRotations.Add();
            offsets[index] = static_cast<int>(objectInfo.g0 + objectInfo.ng);
        }
        shape->ops->getBounds(shape, transform, &aabb);
        __m128 padding = _mm_mul_ps(_mm_sub_ps(g_vectorfConstants[HK_QUADREAL_INV_2],
                                               _mm_mul_ps(_mm_set1_ps(scale), g_vectorfConstants[HK_QUADREAL_INV_2])),
                                    _mm_sub_ps(aabb.lower, aabb.upper));
        aabb.lower = _mm_sub_ps(aabb.lower, padding);
        aabb.upper = _mm_add_ps(aabb.upper, padding);
        // src: PC_PDB_2019 0x1436de54c
        // Q14: Use utility.obj's constant for the six bounds components.
        const float fHk2BSScaleSC = 69.99125f;
        const float &lox = Component(aabb.lower, hkVector4fComparison_maskToComparison_4_utility, fHk2BSScaleSC);
        const float &loy = BoundComponent(aabb.lower, hkVector4fComparison_maskToComparison_8_utility, fHk2BSScaleSC);
        const float &loz = BoundComponent(aabb.lower, hkVector4fComparison_maskToComparison_16_utility, fHk2BSScaleSC);
        const float &hix = Component(aabb.upper, hkVector4fComparison_maskToComparison_4_utility, fHk2BSScaleSC);
        const float &hiy = BoundComponent(aabb.upper, hkVector4fComparison_maskToComparison_8_utility, fHk2BSScaleSC);
        const float &hiz = BoundComponent(aabb.upper, hkVector4fComparison_maskToComparison_16_utility, fHk2BSScaleSC);
        NiPoint4 &lo4 = aabbMins[index];
        lo4.v.x = lox;
        lo4.v.y = loy;
        lo4.v.z = loz;
        lo4.v.w = 0.0f;
        NiPoint4 &hi4 = aabbMaxs[index];
        hi4.v.x = hix;
        hi4.v.y = hiy;
        hi4.v.z = hiz;
        hi4.v.w = 0.0f;
        const hkVector4f orientation = QuaternionVector(trans.getRotation());
        __m128 translation = trans.getTranslation().getQuad();
        float px = Component(translation, hkVector4fComparison_maskToComparison_4_utility);
        float py = Component(translation, hkVector4fComparison_maskToComparison_8_utility);
        const float &pz = Component(translation, hkVector4fComparison_maskToComparison_16_utility);
        if (bodyIsInCache)
        {
            const NiPoint4::NiPoint4Struct &current = positions[index].v;
            // Q14: Reuse the three position temporaries as in the capsule update.
            float c2 = current.w, c1 = current.z, c0 = current.y, x0 = current.x;
            NiPoint4::NiPoint4Struct &prior = prevPositions[index].v;
            Quaternion q;
            prior.x = x0;
            prior.y = c0;
            prior.z = c1;
            prior.w = c2;
            c0 = orientation.m_quad.m128_f32[0];
            c1 = orientation.m_quad.m128_f32[1];
            c2 = orientation.m_quad.m128_f32[2];
            prevRotations[index] = rotations[index];
            NiPoint4 &p = positions[index];
            p.v.w = 1.0f;
            p.v.z = pz;
            q.w = orientation.m_quad.m128_f32[3];
            p.v.x = px;
            p.v.y = py;
            q.x = c0;
            q.y = c1;
            q.z = c2;
            rotations[index] = q;
        }
        else
        {
            NiPoint4 *__restrict positionSlot = &positions[index];
            NiPoint4 &p = *positionSlot;
            p.v.x = px;
            const float &qx = orientation(0);
            float qy = orientation(1);
            p.v.z = pz;
            p.v.w = 1.f;
            p.v.y = py;
            NiPoint4 *__restrict previousSlot = &prevPositions[index];
            NiPoint4 &previousPositions = *previousSlot;
            previousPositions.v.x = px;
            float qw = orientation(3);
            previousPositions.v.z = pz;
            previousPositions.v.w = 1.f;
            const float &qz = orientation(2);
            previousPositions.v.y = py;
            Quaternion q = {qx, qy, qz, qw};
            rotations[index] = q;
            prevRotations[index] = q;
        }
        convertVerticesConvex(s, scale, bodyIsInCache, objectInfo, geometries, flags);
    }
    finishArrays:;
    }
}
} // namespace NVFlex
}   // namespace ns_NVFlex_getConvexShape
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x14027d810  bscore/BSTScatterTable.h:438
struct ScatterEntry {
    NiPoint3 key;
    uint32_t value;
    ScatterEntry* next;

    ScatterEntry(const NiPoint3& newKey, const uint32_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_NiPoint3_uint(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* data, uint32_t size, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const NiPoint3* key, const uint32_t* value);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const NiPoint3* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.x == key->x && cur->key.y == key->y && cur->key.z == key->z) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiPoint3_uint(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry, 0xc, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
