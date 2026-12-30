// Functions of Havok/cloth/cloth/collide/shape/convexgeometry/hclConvexGeometryShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include "shared/hkStridedVertices.h"
#include "types/hkGeometry.h"
#include "types/hclShape.h"

// @f4 0x141f82920  Havok/cloth/cloth/collide/shape/convexgeometry/hclConvexGeometryShape.cpp:488
namespace ns_hclConvexGeometryShape_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern void* hclConvexGeometryShape_vftable[];extern void* hkBaseObject_vftable[];
struct hclConvexGeometryShape{void* vtable;unsigned long long unk08,unk10;ArrayStorage first,second,third;void hclConvexGeometryShape_dtor();};
void hclConvexGeometryShape::hclConvexGeometryShape_dtor(){vtable=hclConvexGeometryShape_vftable;third.release(64);second.release(1);first.release(2);vtable=hkBaseObject_vftable;}
}   // namespace ns_hclConvexGeometryShape_dtor

// @f4 0x141f82a00  Havok/cloth/cloth/collide/shape/convexgeometry/hclConvexGeometryShape.cpp:446
extern "C" void hkgpConvexHull_ctor(void* self);
extern "C" void createConvexGeometry(void* self, void* a, void* b, uint8_t c);
extern "C" void hkgpConvexHull_dtor(void* self);

extern "C" void hclConvexGeometryShape_createConvexGeometry(void* a, void* b, uint8_t c)
{
    uint8_t buf[0x30];
    hkgpConvexHull_ctor(buf);
    createConvexGeometry(buf, a, b, c);
    hkgpConvexHull_dtor(buf);
}

// @f4 0x141f82a60  Havok/cloth/cloth/collide/shape/convexgeometry/hclConvexGeometryShape.cpp:452
namespace ns_hclConvexGeometryShape_createConvexGeometry_hkArray {
// Builds a temporary 0x30-byte object, fills it from a_source/a_arg (createConvexGeometry), hands it to a_target
// (hkgpConvexHull_fetchPlanes) and destroys it.

struct Temp
{
	void hkgpConvexHull_ctor() throw();
	void hkgpConvexHull_dtor() throw();
	void createConvexGeometry(void* a_source, void* a_arg, bool a_flag) throw();
	void hkgpConvexHull_fetchPlanes(void* a_target) throw();

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
};

void hclConvexGeometryShape_createConvexGeometry_hkArray(void* stridedVertsIn, void* convexGeometryOut, void* planeEquationsOut, bool offlineProcess)
{
	Temp hull;
	hull.hkgpConvexHull_ctor();
	hull.createConvexGeometry(stridedVertsIn, convexGeometryOut, offlineProcess);
	hull.hkgpConvexHull_fetchPlanes(planeEquationsOut);
	hull.hkgpConvexHull_dtor();
}
}   // namespace ns_hclConvexGeometryShape_createConvexGeometry_hkArray

// @f4 0x141f82d50  Havok/cloth/cloth/collide/shape/convexgeometry/hclConvexGeometryShape.cpp:491
namespace ns_hclConvexGeometryShape_createTransformedShape {
class hclConvexGeometryShape;
struct hkTransformf
{
    __m128 r0, r1, r2, r3;
};

struct hclShapeBufferStorage
{
    char pad[0x50];
    char sub[0x40];     // 0x50
    hkTransformf m;   // 0x90
};

void hkString_memCpy(hclShapeBufferStorage* out, void* src, uint32_t size) throw();
void hkTransformf_setInverse(void* dst, const hkTransformf* m) throw();

hclShapeBufferStorage* hclConvexGeometryShape_createTransformedShape(void* src, const hkTransformf* transform, hclShapeBufferStorage* buffer)
{
    hkString_memCpy(buffer, src, 0x120);
    buffer->m = *transform;
    hkTransformf_setInverse(buffer->sub, transform);
    return buffer;
}
}   // namespace ns_hclConvexGeometryShape_createTransformedShape

// @f4 0x141f82dc0  Havok/cloth/cloth/collide/shape/convexgeometry/hclConvexGeometryShape.cpp:160
// A ray-clipping volume: the two traversal paths (grid and cell list) share
// its transform, bounds and cell storage. The grid side length sits at 0x110.
struct hclConvexGeometryShape {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t m_tetrahedraGrid_m_data;
    uint64_t unk020;
    uint64_t m_gridCells_m_data;
    uint64_t unk030;
    uint64_t m_tetrahedraEquations_m_data;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint16_t m_gridRes;
    void getClosestPoint(const float* origin, const float* extent, int32_t unkR9, int64_t unkStack1, int64_t unkStack2, float* out);
};

void hclConvexGeometryShape_getClosestPoint_ConvexGridSizeN(hclConvexGeometryShape* volume, const float* origin, const float* extent,
                   int32_t unkR9, int64_t unkStack1, int64_t unkStack2, float* out);
void hclConvexGeometryShape_getClosestPoint_ConvexGridSizeOne(hclConvexGeometryShape* volume, const float* origin, const float* extent,
                   int32_t unkR9, int64_t unkStack1, int64_t unkStack2, float* out);

// Clips the ray against the volume, choosing the grid walk for volumes wider
// than one cell and the flat cell list otherwise.
void hclConvexGeometryShape::getClosestPoint(const float* origin, const float* extent,
                   int32_t unkR9, int64_t unkStack1, int64_t unkStack2, float* out) {
    if (m_gridRes > 1) {
        hclConvexGeometryShape_getClosestPoint_ConvexGridSizeN(this, origin, extent, unkR9, unkStack1, unkStack2, out);
    } else {
        hclConvexGeometryShape_getClosestPoint_ConvexGridSizeOne(this, origin, extent, unkR9, unkStack1, unkStack2, out);
    }
}

// @f4 0x141f82e80  Havok/cloth/cloth/collide/shape/convexgeometry/hclConvexGeometryShape.cpp:177
int hkcdIntersectAabbTriangle(const __m128* point, const __m128* a, const __m128* b, const __m128* c);

// True when the point transformed by the matrix has no positive component.
inline bool IsTransformedNonPositive(const __m128* point, const __m128* matrix)
{
    __m128 v = *point;
    __m128 result = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), matrix[1]);
    result = _mm_add_ps(result, _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), matrix[0]));
    result = _mm_add_ps(result, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xAA), matrix[2]));
    result = _mm_add_ps(result, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xFF), matrix[3]));
    if (_mm_movemask_ps(_mm_cmple_ps(result, _mm_setzero_ps())) == 0xF)
        return true;
    return false;
}

// True when the point passes the triangle test against any face of the tetrahedron abcd, or, failing that, when the
// point transformed by the matrix has no positive component.
bool overlapBoxTetrahdron(const __m128* point, const __m128* a, const __m128* b, const __m128* c, const __m128* d,
                   const __m128* matrix)
{
    if (hkcdIntersectAabbTriangle(point, a, b, c))
        return true;
    if (hkcdIntersectAabbTriangle(point, b, c, d))
        return true;
    if (hkcdIntersectAabbTriangle(point, c, d, a))
        return true;
    if (hkcdIntersectAabbTriangle(point, a, b, d))
        return true;
    return IsTransformedNonPositive(point, matrix);
}

// @f4 0x141f82f60  Havok/cloth/cloth/collide/shape/convexgeometry/hclConvexGeometryShape.cpp:198
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf  hkMath_hkSse_floatHalf

extern const __declspec(align(16)) int hkMath_hkSse_floatThree[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatHalf[4];

// src: PC_PDB_2019 0x141f82f60
void _getPlaneEquation(
    const hkVector4f* v0, const hkVector4f* v1, const hkVector4f* v2,
    const hkVector4f* inPoint, hkVector4f* planeEquation)
{
    const __m128 zero = _mm_setzero_ps();
    __m128 second = _mm_sub_ps(v1->m_quad, v0->m_quad);
    __m128 first = _mm_sub_ps(v2->m_quad, v1->m_quad);

    __m128 shFirst = _mm_shuffle_ps(first, first, 0xc9);
    __m128 shSecond = _mm_shuffle_ps(second, second, 0xc9);
    __m128 c0 = _mm_mul_ps(shFirst, second);
    __m128 c1 = _mm_mul_ps(shSecond, first);
    __m128 cross = _mm_shuffle_ps(_mm_sub_ps(c0, c1), _mm_sub_ps(c0, c1), 0xc9);

    __m128 sq = _mm_mul_ps(cross, cross);
    __m128 s0 = _mm_shuffle_ps(sq, sq, 0);
    __m128 s1 = _mm_shuffle_ps(sq, sq, 0x55);
    __m128 s2 = _mm_shuffle_ps(sq, sq, 0xaa);
    __m128 len2 = _mm_add_ps(_mm_add_ps(s1, s0), s2);

    __m128 negLen = _mm_sub_ps(zero, len2);
    __m128 r = _mm_rsqrt_ps(len2);
    __m128 maskLE = _mm_cmple_ps(len2, zero);
    __m128 maskGT = _mm_cmplt_ps(negLen, zero);
    __m128 y = _mm_mul_ps(_mm_mul_ps(r, len2), r);
    __m128 scale = _mm_mul_ps(r, *(__m128*)hkMath_hkSse_floatHalf);
    __m128 refine = _mm_mul_ps(_mm_sub_ps(*(__m128*)hkMath_hkSse_floatThree, y), scale);

    __m128 normal = _mm_and_ps(_mm_mul_ps(_mm_andnot_ps(maskLE, refine), cross), maskGT);
    __m128 inv = _mm_andnot_ps(maskGT, cross);
    normal = _mm_or_ps(normal, inv);
    planeEquation->m_quad = normal;

    __m128 prod = _mm_mul_ps(v0->m_quad, normal);
    __m128 d0 = _mm_shuffle_ps(prod, prod, 0);
    __m128 d1 = _mm_shuffle_ps(prod, prod, 0x55);
    __m128 d2 = _mm_shuffle_ps(prod, prod, 0xaa);
    __m128 negDot = _mm_sub_ps(zero, _mm_add_ps(_mm_add_ps(d1, d0), d2));
    _mm_store_ss((float*)((char*)&planeEquation->m_quad + 12), negDot);

    // Apply the inPoint sign flip through the SDK helpers.
    hkSimdFloat32 dist = planeEquation->dot4xyz1(*inPoint);
    planeEquation->setFlipSign(*planeEquation, -dist);
}
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f83080  Havok/cloth/cloth/collide/shape/convexgeometry/hclConvexGeometryShape.cpp:352
// src: PC_PDB_2019 0x141f83080
void _intersectPlanes(hkVector4fParameter plane0, hkVector4fParameter plane1, hkVector4fParameter plane2, hkVector4f& intersectPoint)
{
    hkVector4f b;
    b.set(-plane0.getComponent<3>(), -plane1.getComponent<3>(), -plane2.getComponent<3>());
    hkMatrix3f A;
    A.setRows(plane0, plane1, plane2);
    hkResult result = A.invert(1.192092896e-07F);
    if (result == HK_SUCCESS)
    {
        intersectPoint._setRotatedDir(A, b);
    }
}

// @f4 0x141f83180  Havok/cloth/cloth/collide/shape/convexgeometry/hclConvexGeometryShape.cpp:410
namespace ns_createConvexGeometry {
// src: PC_PDB_2019 0x141f83180
// _createConvexGeometry (Havok/Cloth/Cloth/Collide/Shape/ConvexGeometry/hclConvexGeometryShape.cpp): builds the convex
// hull of the vertices, simplifies it when it has more than 256 triangles, and writes it out as a geometry.

// src: Havok SDK (hkBool)
class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = b ? 1 : 0; }

    char m_bool;
};


// src: PC_PDB_2019 (hkgpConvexHull, only what this function uses)
class hkgpConvexHull
{
public:
    enum Inputs
    {
        SOURCE_VERTICES = 0,
        INTERNAL_VERTICES = 1
    };

    // src: PC_PDB_2019 (hkgpConvexHull::BuildConfig, the two flags this function sets)
    struct BuildConfig
    {
        BuildConfig();

        hkBool m_allowLowerDimensions;   // 00
        char pad01[0xe - 0x1];
        hkBool m_ensurePlaneEnclosing;   // 0e
        char pad0f[0x10 - 0xf];
    };

    // src: PC_PDB_2019 (hkgpConvexHull::SimplifyConfig)
    struct SimplifyConfig
    {
        SimplifyConfig();

        int m_maxVertices;                     // 00
        hkBool m_ensureContainment;            // 04
        float m_minArea;                       // 08
        float m_minEdgeLength;                 // 0c
        hkBool m_removeUnreferencedVertices;   // 10
        hkBool m_forceRebuild;                 // 11
    };

    int build(const hkStridedVertices& points, const BuildConfig& config);
    void buildIndices(float weldTolerance, hkBool hashMassProperties);
    int getNumVertices() const;
    int getNumTriangles() const;
    hkResult simplify(const SimplifyConfig& config);   // simplifies the hull to the configuration
    void generateGeometry(Inputs inputs, hkGeometry& geometryOut, int material, bool triangulate) const;
};

void _createConvexGeometry(hkgpConvexHull& convexHull, const hkStridedVertices& stridedVertsIn, hkGeometry& convexGeometryOut,
    bool offlineProcess)
{
    hkgpConvexHull::BuildConfig buildConfig;
    buildConfig.m_allowLowerDimensions = true;
    buildConfig.m_ensurePlaneEnclosing = offlineProcess;
    convexHull.build(stridedVertsIn, buildConfig);
    convexHull.buildIndices(0.99999f, false);

    if (convexHull.getNumTriangles() > 256)
    {
        hkgpConvexHull::SimplifyConfig simplifyConfig;
        simplifyConfig.m_minArea = offlineProcess ? 1e-5f : 0.0f;
        simplifyConfig.m_removeUnreferencedVertices = offlineProcess;
        simplifyConfig.m_ensureContainment = offlineProcess;
        simplifyConfig.m_maxVertices = 128;
        simplifyConfig.m_forceRebuild = convexHull.getNumVertices() != stridedVertsIn.m_numVertices;
        convexHull.simplify(simplifyConfig);
    }

    convexHull.generateGeometry(hkgpConvexHull::INTERNAL_VERTICES, convexGeometryOut, -1, true);
}
}   // namespace ns_createConvexGeometry

// @f4 0x141f83280  Havok/cloth/cloth/collide/shape/convexgeometry/hclConvexGeometryShape.cpp:78
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hclConvexGeometryShape_getClosestPoint_ConvexGridSizeN {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2

struct ConvexGridSizeN;
extern const hkVector4fComparison hkVector4fComparison_maskToComparison_4_hclConvexGeometryShape;
extern const hkVector4f magicQuad_hclConvexGeometryShape;
class hclConvexGeometryShape : public hclShape
{
    friend struct ConvexGridSizeN;
    hkArray<unsigned short> m_tetrahedraGrid;
    hkArray<unsigned char> m_gridCells;
    hkArray<hkMatrix4f> m_tetrahedraEquations;
    hkTransformf m_localFromWorld, m_worldFromLocal;
    hkAabb m_objAabb;
    hkVector4f m_geomCentroid, m_invCellSize;
    unsigned short m_gridRes;
    template <class GridSize>
    void _getClosestPoint(const hkVector4f& worldPos, const hkSimdFloat32& particleRadius,
                          unsigned short particleIndex, hkVector4f& pointOnSurface, hkVector4f& normal,
                          hkSimdFloat32& signedDistance) const;
};
struct ConvexGridSizeN
{
    const hclConvexGeometryShape* m_shape;
    unsigned short m_currentGridCell, m_numTetrahedra;
    inline ConvexGridSizeN(const hclConvexGeometryShape* shape, const hkVector4f& local) : m_shape(shape)
    {
        hkVector4f grid;
        grid.setSub(local, m_shape->m_objAabb.m_min);
        grid.mul(m_shape->m_invCellSize);
        hkVector4f clamped;
        hkVector4f zero;
        zero.setZero();
        const hkVector4fComparison negative =
            hkVector4fComparison::convert(_mm_cmplt_ps(grid.m_quad, zero.m_quad));
        clamped.setSelect(negative, zero, grid);
        clamped.add(magicQuad_hclConvexGeometryShape);
        hkIntVector bits;
        bits.m_quad = _mm_castps_si128(clamped.m_quad);
        hkIntVector yBits, zBits;
        yBits.setShiftLeft128<4>(bits);
        zBits.setShiftLeft128<8>(bits);
        unsigned x = hkUint16(bits.getU32<0>() >> 6);
        unsigned y = hkUint16(yBits.getU32<0>() >> 6);
        unsigned z = hkUint16(zBits.getU32<0>() >> 6);
        unsigned res = m_shape->m_gridRes;
        if (x >= res)
            x = res - 1;
        if (y >= res)
            y = res - 1;
        if (z >= res)
            z = res - 1;
        unsigned cell = (x * res + y) * res + z;
        m_currentGridCell = m_shape->m_tetrahedraGrid[static_cast<int>(cell)];
        m_numTetrahedra = m_shape->m_tetrahedraGrid[static_cast<int>(cell + 1)] - m_currentGridCell;
        hkMath::prefetch128(&m_shape->m_gridCells[m_currentGridCell]);
    }
    inline unsigned short getNumTetrahedra() const { return m_numTetrahedra; }
    inline void next(hkMatrix4f& result)
    {
        result = m_shape->m_tetrahedraEquations[m_shape->m_gridCells[m_currentGridCell]];
        ++m_currentGridCell;
        hkMath::forcePrefetch<256>(&m_shape->m_tetrahedraEquations[m_shape->m_gridCells[m_currentGridCell]]);
    }
};
// src: PC_PDB_2019 0x141f83280
template <class GridSize>
void hclConvexGeometryShape::_getClosestPoint(const hkVector4f& worldPos, const hkSimdFloat32& particleRadius,
                                              unsigned short particleIndex, hkVector4f& pointOnSurface,
                                              hkVector4f& normal, hkSimdFloat32& signedDistance) const
{
    hkVector4f local;
    local._setTransformedPos(m_localFromWorld, worldPos);
    signedDistance = hkSimdFloat32::getConstant<HK_QUADREAL_256>();
    hkVector4f radii;
    radii.setAll(particleRadius);
    hkAabb bounds;
    bounds.m_min.setSub(m_objAabb.m_min, radii);
    bounds.m_max.setAdd(m_objAabb.m_max, radii);
    if (!bounds.containsPoint(local))
        return;

    const hkVector4fComparison xMask = hkVector4fComparison_maskToComparison_4_hclConvexGeometryShape;
    hkVector4f zeros;
    zeros.setZero();
    hkVector4f radiusX;
    radiusX.setSelect(xMask, radii, zeros);
    local.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
    GridSize cells(this, local);
    for (unsigned short i = 0; i < cells.getNumTetrahedra(); ++i)
    {
        hkMatrix4f tetrahedronEquations;
        cells.next(tetrahedronEquations);
        hkVector4f distances;
        tetrahedronEquations.multiplyVector(local, distances);
        hkVector4fComparison inside = distances.lessEqual(radiusX);
        if (inside.allAreSet())
        {
            hkVector4f ray, face;
            ray.setSub(local, m_geomCentroid);
            ray.normalize<3>();
            tetrahedronEquations.getRow(0, face);
            hkSimdFloat32 d = distances.getComponent<0>();
            hkSimdFloat32 t = -distances.getComponent<0>() / face.dot<3>(ray);
            normal = face;
            signedDistance = d;
            pointOnSurface.setAddMul(local, ray, t);
            normal._setRotatedDir(m_worldFromLocal.getRotation(), normal);
            pointOnSurface._setTransformedPos(m_worldFromLocal, pointOnSurface);
            return;
        }
        if (!inside.anyIsSet<hkVector4ComparisonMask::MASK_X>())
            return;
    }
}
template void hclConvexGeometryShape::_getClosestPoint<ConvexGridSizeN>(const hkVector4f&,
                                                                        const hkSimdFloat32&, unsigned short,
                                                                        hkVector4f&, hkVector4f&,
                                                                        hkSimdFloat32&) const;
}   // namespace ns_hclConvexGeometryShape_getClosestPoint_ConvexGridSizeN
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f83650  Havok/cloth/cloth/collide/shape/convexgeometry/hclConvexGeometryShape.cpp:78
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hclConvexGeometryShape_getClosestPoint_ConvexGridSizeOne {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2

struct ConvexGridSizeOne;
extern const hkVector4fComparison hkVector4fComparison_maskToComparison_4_hclConvexGeometryShape;
class hclConvexGeometryShape : public hclShape {
  friend struct ConvexGridSizeOne;
  hkArray<unsigned short> m_tetrahedraGrid;
  hkArray<unsigned char> m_gridCells;
  hkArray<hkMatrix4f> m_tetrahedraEquations;
  hkTransformf m_localFromWorld, m_worldFromLocal;
  hkAabb m_objAabb;
  hkVector4f m_geomCentroid, m_invCellSize;
  unsigned short m_gridRes;
  template <class GridSize>
  void _getClosestPoint(const hkVector4f &worldPos,
                        const hkSimdFloat32 &particleRadius,
                        unsigned short particleIndex,
                        hkVector4f &pointOnSurface, hkVector4f &normal,
                        hkSimdFloat32 &signedDistance) const;
};
struct ConvexGridSizeOne {
  const hclConvexGeometryShape *m_shape;
  const hkMatrix4f *m_currentTetrahedra;
  hkUint16 m_numTetrahedra;
  ConvexGridSizeOne(const hclConvexGeometryShape *shape, const hkVector4f &)
      : m_shape(shape), m_currentTetrahedra(m_shape->m_tetrahedraEquations.begin()),
        m_numTetrahedra(hkUint16(m_shape->m_tetrahedraEquations.getSize())) {}
  int getNumTetrahedra() const { return m_numTetrahedra; }
  void next(hkMatrix4f &result) { result = *m_currentTetrahedra++; }
};
// src: PC_PDB_2019 0x141f83650
template <class GridSize>
void hclConvexGeometryShape::_getClosestPoint(
    const hkVector4f &worldPos, const hkSimdFloat32 &particleRadius,
    unsigned short particleIndex, hkVector4f &pointOnSurface,
    hkVector4f &normal, hkSimdFloat32 &signedDistance) const {
  hkVector4f local;
  local._setTransformedPos(m_localFromWorld, worldPos);
  signedDistance = hkSimdFloat32::getConstant<HK_QUADREAL_256>();
  hkVector4f radii;
  radii.setAll(particleRadius);
  hkAabb bounds = m_objAabb;
  bounds.expandBy(particleRadius);
  hkVector4fComparison hi = local.lessEqual(bounds.m_max);
  hkVector4fComparison lo = bounds.m_min.lessEqual(local);
  hi.setAnd(lo, hi);
  if (!hi.allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
    return;

  const hkVector4fComparison xMask = hkVector4fComparison_maskToComparison_4_hclConvexGeometryShape;
  hkVector4f zeros;
  zeros.setZero();
  radii.setSelect(xMask, radii, zeros);
  local.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
  GridSize cells(this, local);
  for (unsigned short i = 0; i < cells.getNumTetrahedra(); ++i) {
    hkMatrix4f tetrahedronEquations;
    cells.next(tetrahedronEquations);
    hkVector4f distances;
    tetrahedronEquations.multiplyVector(local, distances);
    hkVector4fComparison inside = distances.lessEqual(radii);
    if (inside.allAreSet()) {
      hkVector4f ray, face;
      ray.setSub(local, m_geomCentroid);
      ray.normalize<3>();
      tetrahedronEquations.getRow(0, face);
      hkSimdFloat32 d = distances.getComponent<0>();
      hkSimdFloat32 t = -d / face.dot<3>(ray);
      normal = face;
      signedDistance = d;
      pointOnSurface.setAddMul(local, ray, t);
      normal._setRotatedDir(m_worldFromLocal.getRotation(), normal);
      pointOnSurface._setTransformedPos(m_worldFromLocal, pointOnSurface);
      return;
    }
    if (!inside.anyIsSet<hkVector4ComparisonMask::MASK_X>())
      return;
  }
}
template void hclConvexGeometryShape::_getClosestPoint<ConvexGridSizeOne>(
    const hkVector4f &, const hkSimdFloat32 &, unsigned short, hkVector4f &,
    hkVector4f &, hkSimdFloat32 &) const;
}   // namespace ns_hclConvexGeometryShape_getClosestPoint_ConvexGridSizeOne
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
