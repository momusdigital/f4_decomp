// Functions of Havok/common/internal/convexhull/hkGeometryUtility in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <intrin.h>
#include <float.h>
#include <limits.h>
#include <locale.h>
#include <windows.h>
#include "havok_base.h"
#include "types/hkgpConvexHull.h"

// @f4 0x14169e4a0  Havok/common/internal/convexhull/hkGeometryUtility.cpp:23
namespace ns_hkGeometryUtility_createConvexGeometry {
struct Stream {
    char data[0x30];
};

struct Options {
    uint8_t flag;
    char data[0xf];
};

void hkgpConvexHull_ctor(Stream* self) throw();
void hkgpConvexHull_dtor(Stream* self) throw();
void hkgpConvexHull_BuildConfig_ctor(Options* self) throw();
int hkgpConvexHull_build_hkStridedVertices(Stream* self, void* a, Options* options);
void hkgpConvexHull_generateGeometry(Stream* self, int a, void* b, int c, bool d);

void hkGeometryUtility_createConvexGeometry(void* stridedVertsIn, void* geometryOut)
{
    Stream hull;
    hkgpConvexHull_ctor(&hull);
    Options config;
    hkgpConvexHull_BuildConfig_ctor(&config);
    config.flag = 1;
    if (hkgpConvexHull_build_hkStridedVertices(&hull, stridedVertsIn, &config) != -1)
        hkgpConvexHull_generateGeometry(&hull, hkgpConvexHull::INTERNAL_VERTICES, geometryOut, -1, true);
    hkgpConvexHull_dtor(&hull);
}
}   // namespace ns_hkGeometryUtility_createConvexGeometry

// @f4 0x14169e520  Havok/common/internal/convexhull/hkGeometryUtility.cpp:35
namespace ns_hkGeometryUtility_createConvexGeometry_hkArray {
// Havok geometry-processing convex hull (src: RTTI ??_7hkgpConvexHull@@6B@ in its constructor and
// destructor callees). Fields below the workspace pointer are opaque to this unit.
class hkgpConvexHullImpl;
struct hkgpConvexHull {
    void* vftable;
    unsigned int m_memSizeAndRefCount;
    unsigned int pad0c;
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;
    void* unk28;
};

// hkArray-style vertex list: { data, count, capacityAndFlags }.
struct HullPointList {
    void* data;
    int count;
    int capacity;
};

// 16-byte settings block initialized by FUN_141850 (word 0, float 0.99999, dword 0x1000100, word 0, byte 0);
// this unit only sets the first flag byte to 1 after construction.
struct HullSettings {
    unsigned char flag;
    unsigned char pad01;
    unsigned short pad02;
    float unk04;
    unsigned int unk08;
    unsigned short unk0c;
    unsigned char pad0e;
    unsigned char pad0f;
};

// Descriptor with two embedded vertex lists read by the second build step.
struct hkGeometry {
    unsigned char pad00[0x10];
    HullPointList m_vertices;
    HullPointList m_triangles;
};

void hkgpConvexHull_ctor(hkgpConvexHull* hull);
void hkgpConvexHull_BuildConfig_ctor(HullSettings* settings);
int hkgpConvexHull_build_hkStridedVertices(hkgpConvexHull* hull, HullPointList* points, HullSettings* settings);
void hkgpConvexHull_generateGeometry(hkgpConvexHull* hull, int mode, hkGeometry* desc, int arg4, bool flag);
void hkgpConvexHull_buildIndices(hkgpConvexHull* hull, float tolerance, bool flag);
void hkgpConvexHull_fetchPlanes(hkgpConvexHull* hull, HullPointList* out);
void hkgpConvexHull_dtor(hkgpConvexHull* hull);

// Builds a convex hull over a vertex list: constructs the hull and its settings block, runs the build
// step (result -1 means the build failed and the post-processing and copy are skipped), then copies
// the hull's result into the caller's output list. The hull object is released on both paths.
void hkGeometryUtility_createConvexGeometry_hkArray(HullPointList* stridedVertsIn, hkGeometry& geometryOut, HullPointList* planeEquationsOut) {
    hkgpConvexHull hull;
    HullSettings config;
    hkgpConvexHull_ctor(&hull);
    hkgpConvexHull_BuildConfig_ctor(&config);
    config.flag = 1;
    if (hkgpConvexHull_build_hkStridedVertices(&hull, stridedVertsIn, &config) != -1) {
        hkgpConvexHull_generateGeometry(&hull, ::hkgpConvexHull::INTERNAL_VERTICES, &geometryOut, -1, true);
        hkgpConvexHull_buildIndices(&hull, 0.99998999f, false);
        hkgpConvexHull_fetchPlanes(&hull, planeEquationsOut);
    }
    hkgpConvexHull_dtor(&hull);
}
}   // namespace ns_hkGeometryUtility_createConvexGeometry_hkArray

// @f4 0x14169e5d0  Havok/common/internal/convexhull/hkGeometryUtility.cpp:51
namespace ns_hkGeometryUtility_createVerticesFromPlaneEquations {
extern void hkPlaneEquationUtil_getConvexVerticesFromPlaneEquations(void*, void*, void*);

void hkGeometryUtility_createVerticesFromPlaneEquations(void* planeEquationsIn, void* vertsOut)
{
    BSSpinLock lock;
    hkPlaneEquationUtil_getConvexVerticesFromPlaneEquations(&lock, planeEquationsIn, vertsOut);
}
}   // namespace ns_hkGeometryUtility_createVerticesFromPlaneEquations

// @f4 0x14169e5f0  Havok/common/internal/convexhull/hkGeometryUtility.cpp:57
namespace ns_hkGeometryUtility_createGeometryFromPlaneEquations {
struct StackObj30
{
    void* m0;
    int m8;
    int mc;
};

struct StackObj20
{
    void* m0;
    int m8;
    unsigned int mc;
};

struct hkGeometry;
struct hkMemoryAllocator;

struct hkGeometry
{
    uint8_t pad0[0x18];
    int m_vertices_m_size;
    uint8_t pad1c[0xc];
    int m_triangles_m_size;
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkGeometryUtility_createConvexGeometry(void*, void*);
void hkPlaneEquationUtil_getConvexVerticesFromPlaneEquations(void*, void*, void*);

void hkGeometryUtility_createGeometryFromPlaneEquations(void* planeEquationsIn, hkGeometry& geometryOut)
{
    __int64 tmp;
    StackObj20 verts;
    StackObj30 stridedVertices;
    verts.mc = 0x80000000;
    verts.m0 = 0;
    verts.m8 = 0;
    hkPlaneEquationUtil_getConvexVerticesFromPlaneEquations(&tmp, planeEquationsIn, &verts);
    int count = verts.m8;
    if (count > 0)
    {
        stridedVertices.m0 = verts.m0;
        stridedVertices.m8 = count;
        stridedVertices.mc = 0x10;
        hkGeometryUtility_createConvexGeometry(&stridedVertices, &geometryOut);
    }
    else
    {
        geometryOut.m_triangles_m_size = 0;
        geometryOut.m_vertices_m_size = 0;
    }
    unsigned int capacity = verts.mc;
    verts.m8 = 0;
    if ((int)capacity >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(verts.m0, (capacity & 0x3fffffff) * 0x10);
    }
}
}   // namespace ns_hkGeometryUtility_createGeometryFromPlaneEquations

// @f4 0x14169e6a0  Havok/common/internal/convexhull/hkGeometryUtility.cpp:449
struct Result {char value; Result(){} };
struct Matrix { __m128 c0,c1,c2; };
extern const __m128 g_vectorfConstants_29_m128_f32_0,g_vectorfConstants_30_m128_f32_0,g_vectorfConstants_31_m128_f32_0;
Result makeEigenvectors(Matrix&,int);
Result hkGeometryUtility_getAxesFromCovariance(Matrix& m,__m128* o0,__m128* o1,__m128* o2){
 Result result=makeEigenvectors(m,30);
 if(result.value==0){*o0=g_vectorfConstants_29_m128_f32_0;*o1=g_vectorfConstants_30_m128_f32_0;*o2=g_vectorfConstants_31_m128_f32_0;return result;}
 *o0=m.c0;*o1=m.c1;*o2=m.c2;
 __m128 a=*o0,b=*o1;
 __m128 left=_mm_mul_ps(_mm_shuffle_ps(b,b,0xc9),a);
 __m128 right=_mm_mul_ps(_mm_shuffle_ps(a,a,0xc9),b);
 __m128 cross=_mm_sub_ps(left,right);
 cross=_mm_shuffle_ps(cross,cross,0xc9);
 __m128 product=_mm_mul_ps(cross,*o2);
 __m128 det=_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(product,product,0x55),_mm_shuffle_ps(product,product,0)),_mm_shuffle_ps(product,product,0xaa));
 __m128i negative=_mm_castps_si128(_mm_cmplt_ps(det,_mm_setzero_ps()));
 __m128 sign=_mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(negative,31),31));
 *o2=_mm_xor_ps(sign,*o2);
 return result;
}

// @f4 0x14169ef10  Havok/common/internal/convexhull/hkGeometryUtility.cpp:1409
void hkGeometryUtility_createMinBoundingSphere(void* apThis);

void* hkGeometryUtility_createMinBoundingSphere_float(void* apThis)
{
	hkGeometryUtility_createMinBoundingSphere(apThis);
	return apThis;
}

// @f4 0x14169ef30  Havok/common/internal/convexhull/hkGeometryUtility.cpp:80
struct VecArray {
    __m128* data;
    int size;
    int capacity;

    void hkGeometryUtility_expandPlanes(float w);
};

void VecArray::hkGeometryUtility_expandPlanes(float w) {
    __m128 splat = _mm_load_ss(&w);
    splat = _mm_shuffle_ps(splat, splat, 0);
    __m128 zero = _mm_setzero_ps();
    __m128 hi = _mm_unpackhi_ps(zero, splat);
    __m128 offset = _mm_shuffle_ps(zero, hi, 0xc4);
    for (int i = 0; i < size; ++i) {
        data[i] = _mm_sub_ps(data[i], offset);
    }
}

// @f4 0x1416a05d0  Havok/common/internal/convexhull/hkGeometryUtility.cpp:668
// The starting bound of the box search (a vector constant of the unit; not named in the shared map).
extern const hkQuadFloat32 xmm_7eccccbf7eccccbf7eccccbf7eccccbf;

// Fits a box with the given axes around the vertices: its half extents along the axes and its centre.
// src: PC_PDB_2019 0x1416a05d0
void makeOBBUsingAxes(const char* vertexArray, int numVertices, int striding,
                      hkVector4f* extents, const hkMatrix3f* axes, hkVector4f* position)
{
    hkVector4f minVf(xmm_7eccccbf7eccccbf7eccccbf7eccccbf);
    hkVector4f maxVf; maxVf.setNeg<4>(minVf);
    __m128 minV = minVf.m_quad;
    __m128 maxV = maxVf.m_quad;

    const char* vertex = vertexArray;

    const hkVector4f& ax0 = axes->getColumn<0>();
    const hkVector4f& ax1 = axes->getColumn<1>();
    const hkVector4f& ax2 = axes->getColumn<2>();
    for (int i = 0; i < numVertices; i++)
    {
        hkVector4f pos;
        pos.load<3>((const hkFloat32*)vertex);
        vertex += striding;

        hkVector4f dots;
        hkVector4UtilImpl<hkFloat32>::dot3_1vs3(pos, ax0, ax1, ax2, dots);

        minV = _mm_min_ps(minV, dots.m_quad);
        maxV = _mm_max_ps(maxV, dots.m_quad);
    }

    hkVector4f maxVec(maxV);
    hkVector4f minVec(minV);
    hkVector4f center;
    center.setAdd(maxVec, minVec);
    center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    extents->setSub(maxVec, minVec);
    extents->mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f cy; cy.setBroadcast<1>(center);
    hkVector4f cx; cx.setBroadcast<0>(center);
    hkVector4f cz; cz.setBroadcast<2>(center);
    position->setMul(cx, axes->getColumn<0>());
    position->addMul(cy, axes->getColumn<1>());
    position->addMul(cz, axes->getColumn<2>());
}

// @f4 0x1416a0700  Havok/common/internal/convexhull/hkGeometryUtility.cpp:708
// makeOBBUsingAxes (pdb name); not bound in the symbol map
void makeOBBUsingAxes_hkGeometryUtility(const hkFloat32* vertexArray, int numVertices, int striding, hkVector4f& extents,
                   const hkVector4f* axes, hkVector4f& position);

// src: PC_PDB_2019 0x1416a0700
hkSimdFloat32 getVolumeFromAxes(const hkFloat32* vertexArray, int numVertices, int striding, const hkVector4f* axes)
{
    hkVector4f tempAxes[3];
    tempAxes[1] = axes[1];
    tempAxes[0] = axes[0];
    tempAxes[0].normalize<3>();
    const hkQuadFloat32 prod = _mm_mul_ps(_mm_load_ps((const float*)&axes[1]), axes[0].m_quad);
    const hkQuadFloat32 xySum = _mm_add_ps(_mm_shuffle_ps(prod, prod, 0x55), _mm_shuffle_ps(prod, prod, 0x00));
    const hkQuadFloat32 zPart = _mm_shuffle_ps(prod, prod, 0xaa);
    const hkQuadFloat32 dotQuad = _mm_add_ps(zPart, xySum);
    tempAxes[1].subMul(hkSimdFloat32::convert(dotQuad), axes[0]);
    tempAxes[1].normalize<3>();
    tempAxes[2].setCross(axes[0], axes[1]);
    tempAxes[2].normalize<3>();

    hkVector4f extents;
    hkVector4f position;
    makeOBBUsingAxes_hkGeometryUtility(vertexArray, numVertices, striding, extents, tempAxes, position);

    return extents.horizontalMul<3>();
}

// @f4 0x1416a0b80  Havok/common/internal/convexhull/hkGeometryUtility.cpp:775
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_takeStepAxes {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x1416a0b80
// takeStepAxes: build a stepped, orthonormal frame from two input axes.

void takeStepAxes(const hkVector4f* axesIn, const hkVector4f* direction,
                  hkVector4fParameter stepLength, hkVector4f* axesOut)
{
    for (int i = 0; i < 2; ++i)
    {
        axesOut[i] = axesIn[i];
        axesOut[i].addMul(direction[i], stepLength);
    }

    axesOut[0].normalize<3>();
    hkSimdFloat32 d = axesOut[1].dot3(axesOut[0]);
    axesOut[1].setSubMul(axesOut[1], axesOut[0], d);
    axesOut[1].normalize<3>();
    axesOut[2].setCross(axesOut[0], axesOut[1]);
    axesOut[2].normalize<3>();
}
}   // namespace ns_takeStepAxes
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416a0d20  Havok/common/internal/convexhull/hkGeometryUtility.cpp:798
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

extern hkSimdFloat32 getVolumeFromAxes(const float* vertexArray, int numVertices, int striding,
                                       const hkVector4f* axes);

// takeStepAxes keeps the step length by reference at all five call sites.
// @f4-second-body 0x1416a0b80
static void takeStepAxes(const hkVector4f* axesIn, const hkVector4f* direction,
                         const hkVector4f& stepLength, hkVector4f* axesOut)
{
    for (int i = 0; i < 2; ++i)
    {
        axesOut[i] = axesIn[i];
        axesOut[i].addMul(direction[i], stepLength);
    }
    axesOut[0].normalize<3>();
    axesOut[1].subMul(axesOut[0].dot<3>(axesOut[1]), axesOut[0]);
    axesOut[1].normalize<3>();
    axesOut[2].setCross(axesOut[0], axesOut[1]);
    axesOut[2].normalize<3>();
}

// src: PC_PDB_2019 0x1416a0d20
hkVector4f lineMinimize(const float* vertexArray, int numVertices, int striding, const hkVector4f* axes,
                        const hkVector4f& stepIn, const hkVector4f* direction, int maxIter)
{
    hkVector4f a, b, c;
    a.setZero();
    hkVector4f tempAxes[3];
    hkSimdFloat32 fa, fTemp;
    hkSimdFloat32 fb, fc;
    {
        const hkSimdFloat32 initial = getVolumeFromAxes(vertexArray, numVertices, striding, axes);
        fb.setZero();
        fc.setZero();
        takeStepAxes(axes, direction, stepIn, tempAxes);
        const hkSimdFloat32 trial = getVolumeFromAxes(vertexArray, numVertices, striding, tempAxes);
        fa = initial;
        fTemp = trial;
    }

    // Expand an improving step, or bisect until the middle sample is best.
    if (fTemp < fa)
    {
        b = stepIn;
        fb = fTemp;
        c = b;
        for (int i = 0; i < maxIter; ++i)
        {
            c.mul(hkSimdFloat32::fromFloat(1.2f));
            hkVector4f step;
            step.m_quad = c.m_quad;
            takeStepAxes(axes, direction, step, tempAxes);
            fc = getVolumeFromAxes(vertexArray, numVertices, striding, tempAxes);
            if (fb < fc)
                break;
            b = c;
            fb = fc;
            if (i == maxIter - 1)
                return c;
        }
    }
    else
    {
        c = stepIn;
        fc = fTemp;
        b = c;
        for (int i = 0; i < maxIter; ++i)
        {
            b.m_quad = _mm_add_ps(b.m_quad, a.m_quad);
            b.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            hkVector4f step;
            step.m_quad = b.m_quad;
            takeStepAxes(axes, direction, step, tempAxes);
            fb = getVolumeFromAxes(vertexArray, numVertices, striding, tempAxes);
            if (fb < fa && fb < fc)
                break;
            if (i == maxIter - 1)
            {
                hkVector4f failure;
                failure.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>());
                return failure;
            }
        }
    }

    if (hkSimdFloat32::convert(a.m_quad) > hkSimdFloat32::convert(b.m_quad) ||
        hkSimdFloat32::convert(b.m_quad) > hkSimdFloat32::convert(c.m_quad) || fa < fb || fc < fb)
    {
        hkVector4f failure;
        failure.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>());
        return failure;
    }

    // Refine the wider side of the bracket by the golden section.
    const hkSimdFloat32 fraction = hkSimdFloat32::fromFloat(0.38196602f);
    for (int i = 0; i < maxIter; ++i)
    {
        hkVector4f left, right;
        left.setSub(b, a);
        right.setSub(c, b);
        if (hkSimdFloat32::convert(left.m_quad) > hkSimdFloat32::convert(right.m_quad))
        {
            hkVector4f x;
            x.setSubMul(b, left, fraction);
            hkVector4f step;
            step.m_quad = x.m_quad;
            takeStepAxes(axes, direction, step, tempAxes);
            const hkSimdFloat32 fx = getVolumeFromAxes(vertexArray, numVertices, striding, tempAxes);
            if (fx < fb)
            {
                c = b;
                fb = fx;
                b = x;
            }
            else
                a = x;
        }
        else
        {
            hkVector4f x;
            x.setAddMul(b, right, fraction);
            hkVector4f step;
            step.m_quad = x.m_quad;
            takeStepAxes(axes, direction, step, tempAxes);
            const hkSimdFloat32 fx = getVolumeFromAxes(vertexArray, numVertices, striding, tempAxes);
            if (fx < fb)
            {
                a = b;
                fb = fx;
                b = x;
            }
            else
                c = x;
        }
    }
    return b;
}
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416a1090  Havok/common/internal/convexhull/hkGeometryUtility.cpp:928
namespace ns_doSteepestDescent {
extern const hkReal real_38d1b717;
extern const hkReal real_3a83126f;

hkSimdReal getVolumeFromAxes(const void* vertexArray, int numVertices, int striding, const hkMatrix3& axes);
void getVolumeGradient(const void* vertexArray, int numVertices, int striding, const hkMatrix3& axes,
                  hkSimdRealParameter FDstep, hkVector4* gradient);
void takeStepAxes(const hkMatrix3& axes, const hkVector4* gradient, hkSimdRealParameter stepSize,
                  hkMatrix3& axesOut);
hkSimdReal lineMinimize(const void* vertexArray, int numVertices, int striding, const hkMatrix3& axes,
                       hkSimdRealParameter stepSize, const hkVector4* gradient, int maxIter);

// src: PC_PDB_2019 0x1416a1090
hkSimdReal doSteepestDescent(const void* vertexArray, int numVertices, int striding, const hkMatrix3& axesIn,
                            hkMatrix3& axesOut, int maxIter)
{
    hkSimdReal stepSize;
    hkSimdReal FDstep;
    const hkReal finiteDifferenceStep = real_38d1b717;
    FDstep.setFromFloat(finiteDifferenceStep);
    const hkReal initialStep = real_3a83126f;
    stepSize.setFromFloat(initialStep);
    hkSimdReal volume = getVolumeFromAxes(vertexArray, numVertices, striding, axesIn);
    axesOut = axesIn;

    hkVector4 gradient[2];
    for (int iteration = 0; iteration < maxIter; ++iteration)
    {
        const hkMatrix3 previousAxes = axesOut;
        getVolumeGradient(vertexArray, numVertices, striding, axesOut, FDstep, gradient);

        stepSize = lineMinimize(vertexArray, numVertices, striding, axesOut, stepSize, gradient, maxIter);
        const hkSimdReal acceptedStep = stepSize;
        if (acceptedStep.isLessZero())
            break;

        takeStepAxes(axesOut, gradient, stepSize, axesOut);
        const hkSimdReal previousVolume = volume;
        volume = getVolumeFromAxes(vertexArray, numVertices, striding, axesOut);
        if (previousVolume.isLess(volume))
        {
            volume = previousVolume;
            axesOut = previousAxes;
            break;
        }
        if (acceptedStep.isLess(hkSimdReal::fromFloat(10.0f * FLT_EPSILON)))
            break;
    }

    return volume;
}
}   // namespace ns_doSteepestDescent

// @f4 0x1416a12c0  Havok/common/internal/convexhull/hkGeometryUtility.cpp:1138
namespace ns_MinBoundingSphereFinder_Find {
// Common/Base/Types/Geometry/Sphere/hkSphere.h: a center, with the radius in w.
class hkSphere {
public:
    hkSphere() {}
    hkSphere(const hkVector4& pt, hkReal radius) { m_pos = pt; m_pos(3) = radius; }

    hkVector4 m_pos;
};

extern const hkSimdReal epsilon_hkGeometryUtility;   // radius tolerance added to the result

namespace {

// Welzl's minimum bounding sphere search over a point set.
struct MinBoundingSphereFinder {
    // The sphere through up to four support points: center in xyz, squared radius in w. Only m_sphere is read
    // here; the other members are sized from the 0xb0 stride of m_simplex.
    struct SimplexBoundingSphere {
        hkVector4 m_sphere;
        hkVector4 m_support[4];
        hkVector4 m_basis[4];
        hkVector4 m_scratch;
        int m_numSupport;
    };

    void FindRecurse(hkVector4f* points, int numPoints, int numSupport);
    hkSphere Find();

    hkVector4f* m_points;
    int m_numPoints;
    int m_current;
    SimplexBoundingSphere m_simplex[5];
};

// src: PC_PDB_2019 0x1416a12c0
// The smallest sphere around the points, its radius widened by the tolerance; an empty set gives radius -1.
hkSphere MinBoundingSphereFinder::Find()
{
    hkSphere result;
    if (m_numPoints > 0) {
        FindRecurse(m_points, m_numPoints, 0);
        const hkVector4& sphere = m_simplex[m_current].m_sphere;
        hkSimdReal radius = sphere.getComponent<3>().sqrt() + epsilon_hkGeometryUtility;
        result.m_pos.setXYZ_W(sphere, radius);
    } else {
        result.m_pos.setZero();
        result.m_pos(3) = -1.0f;
    }
    return result;
}

}
}   // namespace ns_MinBoundingSphereFinder_Find

// @f4 0x1416a1380  Havok/common/internal/convexhull/hkGeometryUtility.cpp:1159
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_MinBoundingSphereFinder_FindRecurse {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace
{
class MinBoundingSphereFinder
{
public:
    void FindRecurse(hkVector4f* vertices, int numVertices, int supportSize);

    // src: PC_PDB_2019
    struct SimplexBoundingSphere
    {
        hkVector4f m_center;
        hkVector4f m_origin;
        hkSimdFloat32 m_radiusSquared;
        hkVector4f m_supportVertices[4];
        hkVector4f m_supportEdges[4];
    };

private:
    // src: Reasoned from the sphere stack and active support size.
    hkVector4f* m_vertices;
    int m_numVertices;
    int m_supportSize;
    SimplexBoundingSphere m_spheres[5];
};
}

void MinBoundingSphereFinder_SimplexBoundingSphere_operator_assign(MinBoundingSphereFinder::SimplexBoundingSphere* destination,
                   const MinBoundingSphereFinder::SimplexBoundingSphere* source);
void MinBoundingSphereFinder_SimplexBoundingSphere_Expand(MinBoundingSphereFinder::SimplexBoundingSphere* sphere, const hkVector4f& vertex);

namespace
{
// src: PC_PDB_2019 0x1416a1380
void MinBoundingSphereFinder::FindRecurse(hkVector4f* vertices, int numVertices, int supportSize)
{
    if (supportSize > 0)
    {
        SimplexBoundingSphere& sphere = m_spheres[supportSize];
        MinBoundingSphereFinder_SimplexBoundingSphere_operator_assign(&sphere, &m_spheres[supportSize - 1]);
        MinBoundingSphereFinder_SimplexBoundingSphere_Expand(&sphere, vertices[-1]);
    }

    m_supportSize = supportSize;
    if (supportSize >= 4)
        return;

    for (int index = 0; index < numVertices; ++index)
    {
        const SimplexBoundingSphere& sphere = m_spheres[m_supportSize];
        hkVector4f offset;
        offset.setSub(vertices[index], sphere.m_center);
        if (offset.lengthSquared<3>().isGreaterEqual(sphere.m_radiusSquared))
        {
            const hkVector4f vertex = vertices[index];
            for (int previous = index; previous > 0; --previous)
                vertices[previous] = vertices[previous - 1];

            vertices[0] = vertex;
            FindRecurse(vertices + 1, index, supportSize + 1);
        }
    }
}
}
}   // namespace ns_MinBoundingSphereFinder_FindRecurse
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416a1b50  Havok/common/internal/convexhull/hkGeometryUtility.cpp:1348
namespace ns_MinBoundingSphereFinder_SimplexBoundingSphere_GetFirstExternalVert {
extern hkSimdFloat32 g_vectorfConstants_33_m128_f32_0;

namespace {
struct MinBoundingSphereFinder {
    struct SimplexBoundingSphere {
        hkVector4f m_center;
        hkVector4f unk10;
        hkSimdFloat32 m_radiusSq;

        int GetFirstExternalVert(const hkArrayBase<hkVector4f>& verts, const hkVector4f& orientation) const;
    };
};

// src: PC_PDB_2019 0x1416a1b50
int MinBoundingSphereFinder::SimplexBoundingSphere::GetFirstExternalVert(const hkArrayBase<hkVector4f>& verts, const hkVector4f& orientation) const
{
    hkSimdFloat32 best = g_vectorfConstants_33_m128_f32_0;
    int result = -1;
    for (int i = 0; i < verts.getSize(); i++) {
        hkVector4f d;
        d.setSub(verts[i], m_center);
        hkSimdFloat32 distSq = d.lengthSquared<3>();
        if (distSq.isGreaterEqual(m_radiusSq)) {
            hkSimdFloat32 score = verts[i].dot<3>(orientation);
            if (score.isLess(best)) {
                best = score;
                result = i;
            }
        }
    }
    return result;
}
}
}   // namespace ns_MinBoundingSphereFinder_SimplexBoundingSphere_GetFirstExternalVert

// @f4 0x1416a1c30  Havok/common/base/memory/router/hkMemoryRouter.h:302
namespace ns_hkAlignedAllocate_hkVector4f {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ThreadContext {
    char unk00[0x58];
    void* allocator;  // 58
};

void* hkMemoryRouter_alignedAlloc(void* allocator, unsigned int size, unsigned int alignment);

// src: Windows import (TlsGetValue); allocates count 16-byte items with the alignment from this thread allocator. Name unknown.
void* hkAlignedAllocate_hkVector4f(unsigned int alignment, unsigned int numberOfObjects)
{
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return hkMemoryRouter_alignedAlloc(context->allocator, numberOfObjects << 4, alignment);
}
}   // namespace ns_hkAlignedAllocate_hkVector4f

// @f4 0x1416a1c70  Havok/common/base/memory/router/hkMemoryRouter.h:310
namespace ns_hkAlignedDeallocate_hkVector4f {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryRouter_alignedFree(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void hkAlignedDeallocate_hkVector4f(void* ptr) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_alignedFree(r->m_heap, ptr);
}
}   // namespace ns_hkAlignedDeallocate_hkVector4f

// @f4 0x1416a1ca0  Havok/common/base/memory/router/hkMemoryRouter.h:370
namespace ns_hkAllocateStack_hkVector4f {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct hkVector4f { uint64_t d[2]; };

hkVector4f* hkAllocateStack_hkVector4f(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(hkVector4f)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (hkVector4f*)cur;
    }
    return (hkVector4f*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkVector4f

// @f4 0x1416a1cf0  Havok/common/base/memory/router/hkMemoryRouter.h:383
namespace ns_hkDeallocateStack_hkVector4f {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The TLS slot holding this thread's scrap heap.  src: reasoned name
extern unsigned long hkMemoryRouter_s_memoryRouter;

// A per-thread bump allocator: blocks grow up from base; top is the next free byte.  src: reasoned name
struct ScrapHeap {
    char pad0[0x10];
    int limit;
    char pad14[0x4];
    char* top;
    char pad20[0x8];
    char* base;
};

void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, int size);

// src: reasoned name
struct hkVector4f {
    char data[0x10];
};

// Frees a block of count entries: pops it off the scrap heap when it is the last block, else hands it back.
void hkDeallocateStack_hkVector4f(hkVector4f* ptr, int n)
{
    int size = (n * (int)sizeof(hkVector4f) + 0x7f) & ~0x7f;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 0xf) & ~0xf;
    if (size <= heap->limit && (char*)ptr + aligned == heap->top && heap->base != (char*)ptr)
        heap->top = (char*)ptr;
    else
        hkLifoAllocator_slowBlockFree(heap, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkVector4f

// @f4 0x1416a1e50  Havok/common/base/container/array/hkarray.inl:618
namespace ns_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_ctor {
// Reference: saved FNV Havok typed array allocation/copy helper; target initializes an inline four-element buffer before copying.
struct hkMemoryAllocator {virtual void slot0();virtual void blockAlloc();virtual void blockFree();virtual void* AllocBytes(int*);template<class T>T* AllocateArray(int& count){int bytes=count*(int)sizeof(T);T* result=(T*)AllocBytes(&bytes);count=bytes/(int)sizeof(T);return result;}};extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct SmallArray_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_ctor {__m128* data;int count,capacity;__m128 inlineData[4];SmallArray_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_ctor(const SmallArray_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_ctor&);};
SmallArray_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_ctor::SmallArray_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_ctor(const SmallArray_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_ctor& a):data(inlineData),count(0),capacity(0x80000004){if(a.count>4){int n=a.count;data=hkContainerHeapAllocator_s_alloc.AllocateArray<__m128>(n);capacity=n;}int n=a.count;count=n;__m128* d=data;const __m128* source=a.data;for(int i=0;i<n;++i)d[i]=source[i];}
}   // namespace ns_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_ctor

// @f4 0x1416a1f10  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkVector4f_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct StackAllocator
{
    void* vtable;
    void* slabState;
    int32_t slabSize;
    char* cursor;
    char* end;
};

void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* allocator, int32_t bytes);

struct hkVector4f
{
    uint64_t first;
    uint64_t second;
};

inline void* AllocateStackEntries(int32_t count)
{
    StackAllocator* allocator = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t bytes = (count * static_cast<int32_t>(sizeof(hkVector4f)) + 127) & ~127;
    char* start = allocator->cursor;
    char* end = start + bytes;
    if (bytes > allocator->slabSize || end > allocator->end)
        return hkLifoAllocator_allocateFromNewSlab(allocator, bytes);
    allocator->cursor = end;
    return start;
}

struct ScratchArray
{
    hkVector4f* entries;
    int32_t count;
    int32_t capacityAndFlags;
    hkVector4f* localStorage;
    int32_t localCapacity;

    ScratchArray* hkLocalArray_hkVector4f_ctor(int32_t capacity);
};

ScratchArray* ScratchArray::hkLocalArray_hkVector4f_ctor(int32_t capacity)
{
    const int32_t kExternalStorage = INT_MIN;
    capacityAndFlags = kExternalStorage;
    localCapacity = capacity;
    entries = 0;
    count = 0;
    hkVector4f* storage = capacity ? static_cast<hkVector4f*>(AllocateStackEntries(capacity)) : 0;
    entries = storage;
    localStorage = storage;
    capacityAndFlags = capacity | kExternalStorage;
    return this;
}
}   // namespace ns_hkLocalArray_hkVector4f_ctor

// @f4 0x1416a2080  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hkVector4f_2_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkInplaceArray_hkVector4f_2_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkInplaceArray_hkVector4f_2_hkContainerHeapAllocator_dtor

// @f4 0x1416a20e0  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_dtor

// @f4 0x1416a2200
extern "C" void MinBoundingSphereFinder_SimplexBoundingSphere_dtor(void* self);

extern "C" void MinBoundingSphereFinder_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x380;
    int count = 4;
    do {
        p -= 0xB0;
        MinBoundingSphereFinder_SimplexBoundingSphere_dtor(p);
        --count;
    } while (count >= 0);
}

// @f4 0x1416a2240
namespace ns_MinBoundingSphereFinder_SimplexBoundingSphere_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct SimplexBoundingSphere{void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;ArrayStorage first;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;ArrayStorage second;void MinBoundingSphereFinder_SimplexBoundingSphere_dtor();};void SimplexBoundingSphere::MinBoundingSphereFinder_SimplexBoundingSphere_dtor(){second.release(16);first.release(16);}
}   // namespace ns_MinBoundingSphereFinder_SimplexBoundingSphere_dtor

// @f4 0x1416a22e0  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_operator_assign {
// Reference: FNV hkpinertiatensorcomputer.cpp copyFromArray and typed allocator wrappers; target SIMD stride 16 and global allocator.
struct hkMemoryAllocator {virtual void slot0();virtual void blockAlloc();virtual void blockFree();virtual void* AllocBytes(int*);virtual void Free(void*,int);template<class T>void FreeArray(T* data,int count){Free(data,count*(int)sizeof(T));}template<class T>T* AllocateArray(int& count){int bytes=count*(int)sizeof(T);T* result=(T*)AllocBytes(&bytes);count=bytes/(int)sizeof(T);return result;}};extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Array {__m128* data;int count,capacity;Array& hkArray_hkVector4f_hkContainerHeapAllocator_operator_assign(const Array&);};
Array& Array::hkArray_hkVector4f_hkContainerHeapAllocator_operator_assign(const Array& a){if((capacity&0x3fffffff)<a.count){if(capacity>=0)hkContainerHeapAllocator_s_alloc.FreeArray(data,capacity&0x3fffffff);int n=a.count;data=hkContainerHeapAllocator_s_alloc.AllocateArray<__m128>(n);capacity=n;}int n=a.count;count=n;__m128* d=data;const __m128* source=a.data;for(int i=0;i<n;++i)d[i]=source[i];return *this;}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_operator_assign

// @f4 0x1416a2390  Havok/common/base/container/array/hkarray.inl:648
namespace ns_hkInplaceArray_hkVector4f_2_hkContainerHeapAllocator_operator_assign {
// Family reference: local matched task-0842. This target was independently reviewed; all four allocator RIP bindings resolve to 0x14382a4d0.
// Reference: FNV hkpinertiatensorcomputer.cpp copyFromArray and typed allocator wrappers; target SIMD stride 16 and global allocator.
struct hkMemoryAllocator {virtual void slot0();virtual void blockAlloc();virtual void blockFree();virtual void* AllocBytes(int*);virtual void Free(void*,int);template<class T>void FreeArray(T* data,int count){Free(data,count*(int)sizeof(T));}template<class T>T* AllocateArray(int& count){int bytes=count*(int)sizeof(T);T* result=(T*)AllocBytes(&bytes);count=bytes/(int)sizeof(T);return result;}};extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Array {__m128* data;int count,capacity;Array& hkInplaceArray_hkVector4f_2_hkContainerHeapAllocator_operator_assign(const Array&);};
Array& Array::hkInplaceArray_hkVector4f_2_hkContainerHeapAllocator_operator_assign(const Array& a){if((capacity&0x3fffffff)<a.count){if(capacity>=0)hkContainerHeapAllocator_s_alloc.FreeArray(data,capacity&0x3fffffff);int n=a.count;data=hkContainerHeapAllocator_s_alloc.AllocateArray<__m128>(n);capacity=n;}int n=a.count;count=n;__m128* d=data;const __m128* source=a.data;for(int i=0;i<n;++i)d[i]=source[i];return *this;}
}   // namespace ns_hkInplaceArray_hkVector4f_2_hkContainerHeapAllocator_operator_assign

// @f4 0x1416a2440  Havok/common/base/container/array/hkarray.inl:648
namespace ns_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_operator_assign {
struct hkMemoryAllocator
{
    virtual void* BlockAlloc(int bytes);
    virtual void BlockFree(void* memory, int bytes);
    virtual void* BufRealloc(void* memory, int oldBytes, int& bytes);
    virtual void* BufAlloc(int& bytes);
    virtual void BufFree(void* memory, int bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct VectorArray
{
    __m128* data;
    int32_t size;
    int32_t capacityAndFlags;

    VectorArray& hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_operator_assign(const VectorArray& source);
};

VectorArray& VectorArray::hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_operator_assign(const VectorArray& a)
{
    hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    const int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < a.size)
    {
        if (capacityAndFlags >= 0)
            allocator->BufFree(data, capacity * static_cast<int>(sizeof(*data)));

        int bytes = a.size * static_cast<int>(sizeof(*data));
        data = static_cast<__m128*>(allocator->BufAlloc(bytes));
        capacityAndFlags = bytes / static_cast<int>(sizeof(*data));
    }

    const int32_t count = a.size;
    __m128* destination = data;
    size = count;
    const __m128* origin = a.data;
    for (int32_t i = 0; i < count; ++i)
        destination[i] = origin[i];
    return *this;
}
}   // namespace ns_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_operator_assign

// @f4 0x1416a24f0
namespace ns_MinBoundingSphereFinder_SimplexBoundingSphere_operator_assign {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* (*Allocate)(Heap*,int*);void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void* Allocate(int* n){return vtable->Allocate(this,n);}void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;struct Array{__m128* data;int count,capacity;Array& operator=(const Array& rhs){if((capacity&0x3fffffff)<rhs.count){if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*16);int bytes=rhs.count*16;data=(__m128*)hkContainerHeapAllocator_s_alloc.Allocate(&bytes);capacity=bytes/16;}count=rhs.count;for(int i=0;i<count;++i)data[i]=rhs.data[i];return *this;}};static void Copy(__m128* dest,const __m128* src,int n){for(int i=0;i<n;++i)dest[i]=src[i];}struct Prefix{__m128 a,b,c;Prefix& operator=(const Prefix& other){a=other.a;b=other.b;c=other.c;return *this;}};struct Object{Prefix prefix;Array first;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;Array second;Object& MinBoundingSphereFinder_SimplexBoundingSphere_operator_assign(const Object&);};Object& Object::MinBoundingSphereFinder_SimplexBoundingSphere_operator_assign(const Object& rhs){prefix=rhs.prefix;if((first.capacity&0x3fffffff)<rhs.first.count){if(first.capacity>=0)hkContainerHeapAllocator_s_alloc.Free(first.data,(first.capacity&0x3fffffff)*16);int bytes=rhs.first.count*16;first.data=(__m128*)hkContainerHeapAllocator_s_alloc.Allocate(&bytes);first.capacity=bytes/16;}first.count=rhs.first.count;Copy(first.data,rhs.first.data,first.count);if((second.capacity&0x3fffffff)<rhs.second.count){if(second.capacity>=0)hkContainerHeapAllocator_s_alloc.Free(second.data,(second.capacity&0x3fffffff)*16);int bytes=rhs.second.count*16;second.data=(__m128*)hkContainerHeapAllocator_s_alloc.Allocate(&bytes);second.capacity=bytes/16;}second.count=rhs.second.count;Copy(second.data,rhs.second.data,second.count);return *this;}
}   // namespace ns_MinBoundingSphereFinder_SimplexBoundingSphere_operator_assign

// @f4 0x1416a2720  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkVector4f_expandBy {
// src: reasoned name
struct hkVector4f {
    char unknown00[0x10];
};

// A growable array: data, size, then capacity with two flag bits on top.  src: modding community (Scaleform ArrayData)
struct ArrayData10 {
    hkVector4f* data;
    int size;
    int capacity;

    hkVector4f* hkArrayBase_hkVector4f_expandBy(void* heap, int count);
};

// The array's allocation policy (stateless).  src: reasoned name
struct ArrayAllocator {
    void hkArrayUtil_reserve(void* heap, void* array, int capacity, int elementSize);
};

// Appends `count` uninitialised elements and returns the first of them.
hkVector4f* ArrayData10::hkArrayBase_hkVector4f_expandBy(void* alloc, int count)
{
    int oldSize = size;
    int needed = oldSize + count;
    int cap = capacity & 0x3fffffff;
    if (cap < needed) {
        int grown = cap * 2;
        if (needed < grown)
            needed = grown;
        ArrayAllocator allocator;
        allocator.hkArrayUtil_reserve(alloc, this, needed, sizeof(hkVector4f));
    }
    size += count;
    return data + oldSize;
}
}   // namespace ns_hkArrayBase_hkVector4f_expandBy

// @f4 0x1416a27c0  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_hkVector4f_copyFromArray {
struct hkMemoryAllocator;struct Vtable {void* slots[3];void* (*Allocate)(hkMemoryAllocator*,int&);void (*Free)(hkMemoryAllocator*,void*,int);};struct hkMemoryAllocator{Vtable* vtable;void* Allocate(int& n){return vtable->Allocate(this,n);}void Free(void* p,int n){vtable->Free(this,p,n);}};
struct Array{__m128* data;int count,capacity;Array& hkArrayBase_hkVector4f_copyFromArray(hkMemoryAllocator&,const Array&);};
Array& Array::hkArrayBase_hkVector4f_copyFromArray(hkMemoryAllocator& alloc,const Array& a){
 int cap=capacity&0x3fffffff;
 if(cap<a.count){if(capacity>=0)alloc.Free(data,cap*16);int bytes=a.count*16;data=(__m128*)alloc.Allocate(bytes);capacity=bytes/16;}
 int n=a.count;count=n;
 __m128* destination=data;const __m128* source=a.data;
 for(int i=0;i<n;++i)destination[i]=source[i];
 return *this;
}
}   // namespace ns_hkArrayBase_hkVector4f_copyFromArray

// @f4 0x1416a2880  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_expandBy {
// src: Havok (hkArray<T>::expandBy -> hkArrayBase<T>::_expandBy for a 16-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

class hkMemoryAllocator;


struct Element
{
    char data[0x10];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class LocalHkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* LocalHkArrayBase<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandBy)
template <class T>
class LocalHkArray : public LocalHkArrayBase<T>
{
public:
    T* expandBy(int n) { return this->_expandBy(hkContainerHeapAllocator_s_alloc, n); }
};

template class LocalHkArray<Element>;
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_expandBy

// @f4 0x142ae0980  Havok/common/internal/convexhull/hkGeometryUtility.cpp:1083
namespace ns_init_epsilon {
extern __m128 epsilon_hkGeometryUtility;

// Static initializer: all four lanes of the vector constant hold 1e-05f.
void init_epsilon()
{
    float value = 1e-05f;
    __m128 v = _mm_load_ss(&value);
    epsilon_hkGeometryUtility = _mm_shuffle_ps(v, v, 0);
}
}   // namespace ns_init_epsilon
